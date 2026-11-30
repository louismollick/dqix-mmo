import { mkdirSync } from "node:fs";
import type { AddressInfo } from "node:net";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { type ShadowVisitIn, type ShadowVisitStart, verifyTicket } from "@dqix-mmo/protocol/shadow";
import type { VisitServerMessage } from "@dqix-mmo/protocol/visit";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";
import { WebSocketServer, type WebSocket as Ws } from "ws";

// The real Worker and Durable Objects locally, with a shadow configured
// (docs/adr/0006-server-shadow.md); no Clerk key: anonymous accounts. A
// stand-in for the shadow host takes the Visit rooms' WebSockets (/visit).
const SECRET = "test-secret";
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;
let shadowUrl: string;
/** The stand-in shadow host: each Visit room's socket, and what it sent. */
const shadowHost = new WebSocketServer({ port: 0, path: "/visit" });
const visits: { ws: Ws; got: (ShadowVisitStart | ShadowVisitIn)[]; secret: string | undefined }[] = [];
shadowHost.on("connection", (ws, req) => {
  const v = {
    ws,
    got: [] as (ShadowVisitStart | ShadowVisitIn)[],
    secret: req.headers["x-shadow-secret"] as string,
  };
  ws.on("message", (data) => v.got.push(JSON.parse(String(data))));
  visits.push(v);
});
beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true });
  shadowUrl = `ws://localhost:${(shadowHost.address() as AddressInfo).port}`;
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    bindings: {
      SHADOW_URL: { type: "plain_text", value: shadowUrl },
      SHADOW_SECRET: { type: "plain_text", value: SECRET },
    },
    dev: { server: { port: 0 }, inspector: false },
  });
  base = (await worker.url).toString();
}, 60_000);
afterAll(async () => {
  await worker?.dispose();
  shadowHost.close();
});

const run = crypto.randomUUID();
const as = (anon: string) => (path: string, init?: RequestInit) =>
  fetch(new URL(`${path}?anon=${anon}-${run}`, base), init);
/** The shadow host's calls: with the secret (unless `secret` says otherwise) and the ticket. */
const host = (path: string, ticket: string, init?: RequestInit, secret = SECRET, extra = "") =>
  fetch(new URL(`${path}?ticket=${encodeURIComponent(ticket)}${extra}`, base), {
    ...init,
    headers: { "X-Shadow-Secret": secret },
  });

/** A save the title can load, with a Hero at `level`. */
function save(level: number): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  for (const o of [0, SLOT]) {
    s[o + 21] = 1;
    s.set([18, 57, 57], o + 136 + 320);
    s[o + 136 + 2] = level;
    seal(s, o);
  }
  return s;
}
const levelOf = async (r: Response) => new Uint8Array(await r.arrayBuffer())[136 + 2];

async function opened(api: ReturnType<typeof as>, body?: Uint8Array<ArrayBuffer>) {
  const hero = (await (await api("api/heroes", { method: "POST", ...(body && { body }) })).json()) as HeroRow;
  const r = await api(`api/heroes/${hero.id}/open`, { method: "POST" });
  return {
    id: hero.id,
    lease: r.headers.get("X-Lease") ?? "",
    url: r.headers.get("X-Shadow-Url"),
    ticket: r.headers.get("X-Shadow-Ticket") ?? "",
  };
}

test("a solo Hero's saves come from the shadow; a caught game's lease is void and nothing after it is kept", async () => {
  const api = as("shadow-solo");
  const a = await opened(api, save(5));
  expect(a.url).toBe(shadowUrl);
  expect(await verifyTicket(SECRET, a.ticket)).toMatchObject({ hero: a.id, lease: a.lease });

  // The page's own writes are refused.
  const own = await api(`api/heroes/${a.id}/save`, {
    method: "PUT",
    body: save(99),
    headers: { "X-Lease": a.lease },
  });
  expect(own.status).toBe(403);

  // The shadow host: only with the secret; it starts from the Hero's save, and stores what its copy saves.
  expect((await host("api/shadow/save", a.ticket, undefined, "wrong")).status).toBe(403);
  expect((await host("api/shadow/save", "forged.ticket")).status).toBe(403);
  expect(await levelOf(await host("api/shadow/save", a.ticket))).toBe(5);
  const sourceOf = async () =>
    ((await (await api("api/heroes")).json()) as HeroRow[]).find((h) => h.id === a.id)?.source;
  expect(await sourceOf()).toBe("import");
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(6) })).status).toBe(204);
  expect(await levelOf(await api(`api/heroes/${a.id}/save`))).toBe(6);
  expect(await sourceOf()).toBe("shadow");
  // An imported Hero stays unverified even once the shadow saves it: it didn't earn its start there.
  const rowOf = async () =>
    ((await (await api("api/heroes")).json()) as HeroRow[]).find((h) => h.id === a.id);
  expect((await rowOf())?.verified).toBe(false);

  // Caught: the lease is void, so nothing more is stored from this session...
  expect((await host("api/shadow/caught", a.ticket, { method: "POST" }, SECRET, "&frame=2520")).status).toBe(
    204,
  );
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(99) })).status).toBe(409);
  // ...and the Hero opens again at its last checked save.
  const again = await api(`api/heroes/${a.id}/open`, { method: "POST" });
  expect(await levelOf(again)).toBe(6);
});

test("a new game played only under the shadow stays verified", async () => {
  const api = as("shadow-verified");
  const a = await opened(api);
  const verified = async () =>
    ((await (await api("api/heroes")).json()) as HeroRow[]).find((h) => h.id === a.id)?.verified;
  expect(await verified()).toBe(true);
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(2) })).status).toBe(204);
  expect(await verified()).toBe(true);
});

test("a ticket is for its own lease: once the Hero is opened elsewhere, its session stores nothing", async () => {
  const api = as("shadow-taken");
  const a = await opened(api, save(5));
  await api(`api/heroes/${a.id}/open`, { method: "POST" }); // another device
  expect((await host("api/shadow/save", a.ticket)).status).toBe(409);
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(7) })).status).toBe(409);
});

/** Waits until `ok` holds (polling). */
async function until<T>(get: () => T | Promise<T>, ok: (x: T) => boolean, ms = 5000): Promise<T> {
  const t0 = Date.now();
  for (;;) {
    const x = await get();
    if (ok(x) || Date.now() - t0 > ms) return x;
    await new Promise((r) => setTimeout(r, 50));
  }
}

/** A verified Hero with a save (a new game, then a save its shadow stored) and the Visit page's lease. */
async function verifiedHero(api: ReturnType<typeof as>, level: number) {
  const solo = await opened(api);
  await host("api/shadow/save", solo.ticket, { method: "PUT", body: save(level) });
  const r = await api(`api/heroes/${solo.id}/open`, { method: "POST" }); // the Visit page's
  // (`ticket`: the solo one that open hands that page too, which a Visit's lease doesn't take)
  return {
    id: solo.id,
    lease: r.headers.get("X-Lease") ?? "",
    ticket: r.headers.get("X-Shadow-Ticket") ?? "",
  };
}

/** Two pages in a Visit with Heroes, started; the stand-in shadow host's side of it. */
type Hero = { id: string; lease: string };
async function shadowedVisit(code: string, [anonA, a]: [string, Hero], [anonB, b]: [string, Hero]) {
  const ws = base.replace(/^http/, "ws");
  const join = async (anon: string, name: string, hostOf: boolean, hero: { id: string; lease: string }) => {
    const sock = new WebSocket(new URL(`api/visits/${code}/ws?anon=${anon}-${run}`, ws).href);
    const inbox: VisitServerMessage[] = [];
    let closed: string | null = null;
    sock.onmessage = (e) => inbox.push(JSON.parse(String(e.data)));
    sock.onclose = (e) => {
      closed = e.reason;
    };
    await new Promise((r) => (sock.onopen = r));
    sock.send(JSON.stringify({ t: "join", name, host: hostOf, save: btoa("x"), hero, engine: "e1" }));
    const send = (m: object) => sock.send(JSON.stringify(m));
    return { sock, inbox, send, closed: () => closed };
  };
  const before = visits.length;
  const pa = await join(anonA, "Adenine", true, a);
  const pb = await join(anonB, "Bdenine", false, b);
  await new Promise((r) => setTimeout(r, 300));
  pa.send({ t: "start", delay: 4, rtc: 1760000000, utcOffset: 0, wideSide: 43 });
  await until(
    () => pb.inbox,
    (x) => x.some((m) => m.t === "start"),
  );
  const v = visits[before];
  if (!v)
    throw new Error(
      `no Visit on the shadow host: ${JSON.stringify([pa.inbox, pb.inbox, pa.closed(), pb.closed()])}`,
    );
  return { pa, pb, v };
}

test("a Visit runs on the server's copy: it starts from the stored saves, gets every button, and its saves keep a Hero verified", async () => {
  const apiA = as("visit-a");
  const apiB = as("visit-b");
  const a = await verifiedHero(apiA, 5);
  const b = await verifiedHero(apiB, 6);
  const { pa, pb, v } = await shadowedVisit("SHADOW1", ["visit-a", a], ["visit-b", b]);

  // The shadow host: the secret, then the start with each Hero's stored save (not the page's) and its ticket.
  expect(v.secret).toBe(SECRET);
  const start = v.got[0] as ShadowVisitStart;
  expect(start).toMatchObject({ t: "start", delay: 4, rtc: 1760000000, utcOffset: 0, wideSide: 43 });
  expect(start.players.map((p) => p.engine)).toEqual(["e1", "e1"]);
  const levels = start.players.map((p) => Uint8Array.from(atob(p.save), (c) => c.charCodeAt(0))[136 + 2]);
  expect(levels).toEqual([5, 6]);
  const tickets = await Promise.all(start.players.map((p) => verifyTicket(SECRET, p.ticket)));
  expect(tickets.map((t) => [t?.hero, t?.lease, t?.unverified])).toEqual([
    [a.id, a.lease, undefined],
    [b.id, b.lease, undefined],
  ]);
  // The pages boot the same saves.
  const pageStart = pb.inbox.find((m) => m.t === "start");
  expect(pageStart?.t === "start" && pageStart.players.map((p) => p.save)).toEqual(
    start.players.map((p) => p.save),
  );

  // Every console's buttons go to the server's copy too.
  pb.send({ t: "in", f: 0, v: [0, 0, 16] });
  expect(
    await until(
      () => v.got,
      (g) => g.length > 1,
    ),
  ).toContainEqual({ t: "in", k: 1, f: 0, v: [0, 0, 16] });
  // One writer per lease: a solo shadow session with that page's own ticket can't start or store.
  expect((await host("api/shadow/save", b.ticket)).status).toBe(409);
  expect((await host("api/shadow/save", b.ticket, { method: "PUT", body: save(98) })).status).toBe(409);
  // Pages store nothing: a Visit's saves are the server's copy's.
  const own = await apiB(`api/heroes/${b.id}/save`, {
    method: "PUT",
    body: save(99),
    headers: { "X-Lease": b.lease },
  });
  expect(own.status).toBe(403);
  // Fingerprints that agree with the server's copy's are fine.
  const fp = ["0000000000000001", "0000000000000002"];
  pa.send({ t: "fp", f: 120, h: fp });
  pb.send({ t: "fp", f: 120, h: fp });
  v.ws.send(JSON.stringify({ t: "fp", f: 120, h: fp }));

  // B is home: the shadow host stores what B keeps with B's ticket, and B's page hears it's saved.
  const r = await host("api/shadow/save", start.players[1]?.ticket ?? "", { method: "PUT", body: save(7) });
  expect(r.status).toBe(204);
  v.ws.send(JSON.stringify({ t: "saved", k: 1 }));
  expect(
    await until(
      () => pb.inbox,
      (x) => x.some((m) => m.t === "saved"),
    ),
  ).toContainEqual({ t: "saved" });
  const row = ((await (await apiB("api/heroes")).json()) as HeroRow[]).find((h) => h.id === b.id);
  expect(row).toMatchObject({ source: "shadow", verified: true });
  expect(await levelOf(await apiB(`api/heroes/${b.id}/save`))).toBe(7);

  // Everyone home and gone: the server's copy is told the Visit is over.
  pb.send({ t: "bye" });
  pa.send({ t: "bye" });
  expect(
    await until(
      () => v.got,
      (g) => g.some((m) => m.t === "end"),
    ),
  ).toContainEqual({ t: "end" });
  for (const p of [pa, pb]) p.sock.close();
}, 30_000);

test("a Visit with a Hero that isn't verified: what the server's copy stores isn't either", async () => {
  const apiA = as("visit-unverified-a");
  const apiB = as("visit-unverified-b");
  const a = await opened(apiA, save(5)); // imported: not verified
  const b = await verifiedHero(apiB, 6);
  const { pa, pb, v } = await shadowedVisit("SHADOW2", ["visit-unverified-a", a], ["visit-unverified-b", b]);
  const start = v.got[0] as ShadowVisitStart;
  const ticket = start.players[1]?.ticket ?? "";
  expect((await verifyTicket(SECRET, ticket))?.unverified).toBe(true);
  expect((await host("api/shadow/save", ticket, { method: "PUT", body: save(7) })).status).toBe(204);
  const row = ((await (await apiB("api/heroes")).json()) as HeroRow[]).find((h) => h.id === b.id);
  expect(row).toMatchObject({ source: "visit", verified: false });
  for (const p of [pa, pb]) p.sock.close();
}, 30_000);

test("a page whose own console stops matching the server's copy is caught: its lease is void, the others play on", async () => {
  const apiA = as("visit-caught-a");
  const apiB = as("visit-caught-b");
  const a = await verifiedHero(apiA, 5);
  const b = await verifiedHero(apiB, 6);
  const { pa, pb, v } = await shadowedVisit("SHADOW3", ["visit-caught-a", a], ["visit-caught-b", b]);
  const start = v.got[0] as ShadowVisitStart;
  pb.send({ t: "in", f: 0, v: [0, 0, 0] });
  pa.send({ t: "ready" });
  pb.send({ t: "ready" });
  await until(
    () => v.got,
    (g) => g.length > 1,
  );
  // B's PC computed something else for its own console (a cheat); A's agrees with the server's copy.
  v.ws.send(JSON.stringify({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000002"] }));
  pa.send({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000002"] });
  pb.send({ t: "fp", f: 240, h: ["0000000000000001", "00000000000000ff"] });
  expect(await until(pb.closed, (c) => c !== null)).toMatch(/stopped matching the server's copy/);
  // A plays on: B's console is gone after its last frame, and A's PC fills it for the server's copy.
  expect(
    await until(
      () => pa.inbox,
      (x) => x.some((m) => m.t === "gone"),
    ),
  ).toContainEqual({
    t: "gone",
    k: 1,
    f: 2,
  });
  const relayed = (f: number) =>
    until(
      () => v.got,
      (g) => g.some((m) => m.t === "in" && m.k === 1 && m.f === f),
    );
  // Only the gone markers: never buttons for a player who isn't there.
  pa.send({ t: "fill", k: 1, f: 3, v: [16] });
  expect(
    await until(
      () => pa.inbox,
      (x) => x.some((m) => m.t === "error"),
    ),
  ).toContainEqual({
    t: "error",
    message: "bad message",
  });
  // A fill after frames its PC's copy wrote itself (the bot's nothing-pressed) goes on from there.
  pa.send({ t: "fill", k: 1, f: 5, v: [0xbfffe000, 0xbfffe000] });
  expect(await relayed(5)).toContainEqual({ t: "in", k: 1, f: 5, v: [0xbfffe000, 0xbfffe000] });
  // B's fingerprints still waiting from before it was caught don't catch it again (nor move its fills back).
  pb.send({ t: "fp", f: 360, h: ["0000000000000001", "00000000000000ff"] }); // (closed: never arrives)
  v.ws.send(JSON.stringify({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000002"] }));
  pa.send({ t: "fill", k: 1, f: 7, v: [0xbfffe000] });
  expect(await relayed(7)).toContainEqual({ t: "in", k: 1, f: 7, v: [0xbfffe000] });
  expect(pa.inbox.filter((m) => m.t === "gone")).toHaveLength(1);
  // Nothing from this Visit is kept for B: its ticket's lease is void.
  const r = await host("api/shadow/save", start.players[1]?.ticket ?? "", { method: "PUT", body: save(9) });
  expect(r.status).toBe(409);
  expect(await levelOf(await apiB(`api/heroes/${b.id}/save`))).toBe(6);
  pa.sock.close();
}, 30_000);
