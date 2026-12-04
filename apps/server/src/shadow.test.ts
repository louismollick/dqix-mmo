import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { type ShadowVisitStart, verifyTicket } from "@dqix-mmo/protocol/shadow";
import type { VisitServerMessage } from "@dqix-mmo/protocol/visit";
import { expect, test } from "vitest";
import { ADMIN, SECRET, until, useWorker } from "./test-worker";

// The stand-in shadow host (test-worker.ts) takes the Visit rooms' sockets; the tests play its HTTP side.
const w = useWorker();
const { host } = w;

const run = crypto.randomUUID();
const as = (anon: string) => w.api(`${anon}-${run}`);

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

async function opened(api: ReturnType<typeof as>) {
  const hero = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  return { id: hero.id, ...(await w.openHero(api, hero.id)) };
}

test("a solo Hero's saves come from the shadow; a caught game's lease is void and nothing after it is kept", async () => {
  const api = as("shadow-solo");
  const a = await opened(api);
  expect(a.url).toBe(w.shadowUrl);
  expect(await verifyTicket(SECRET, a.ticket)).toMatchObject({ hero: a.id, lease: a.lease });

  // The page has no way to store a save of its own.
  const own = await api(`api/heroes/${a.id}/save`, {
    method: "PUT",
    body: save(99),
    headers: { "X-Lease": a.lease },
  });
  expect(own.status).toBe(404);

  // The shadow host: only with the secret; it starts from the Hero's save, and stores what its copy saves.
  expect((await host("api/shadow/save", a.ticket, undefined, "wrong")).status).toBe(403);
  expect((await host("api/shadow/save", "forged.ticket")).status).toBe(403);
  expect((await host("api/shadow/save", a.ticket)).status).toBe(204); // a new game: no save yet
  const rowOf = async () =>
    ((await (await api("api/heroes")).json()) as HeroRow[]).find((h) => h.id === a.id);
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(5) })).status).toBe(204);
  expect(await levelOf(await host("api/shadow/save", a.ticket))).toBe(5);
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(6) })).status).toBe(204);
  expect(await levelOf(await api(`api/heroes/${a.id}/save`))).toBe(6);
  expect((await rowOf())?.source).toBe("shadow");

  // Caught: the lease is void, so nothing more is stored from this session...
  expect((await host("api/shadow/caught", a.ticket, { method: "POST" }, SECRET, "&frame=2520")).status).toBe(
    204,
  );
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(99) })).status).toBe(409);
  // ...and the Hero opens again at its last checked save.
  const again = await api(`api/heroes/${a.id}/open`, { method: "POST" });
  expect(await levelOf(again)).toBe(6);
});

test("a ticket is for its own lease: once the Hero is opened elsewhere, its session stores nothing", async () => {
  const api = as("shadow-taken");
  const a = await opened(api);
  await api(`api/heroes/${a.id}/open`, { method: "POST" }); // another device
  expect((await host("api/shadow/save", a.ticket)).status).toBe(409);
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(7) })).status).toBe(409);
});

test("a backup the admin puts back can't be overwritten by the shadow session still playing", async () => {
  const api = as("shadow-restore");
  const a = await opened(api);
  for (const level of [5, 6])
    expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(level) })).status).toBe(204);
  const restore = await fetch(
    new URL(`api/admin/players/anon-shadow-restore-${run}/heroes/${a.id}/restore`, w.base),
    {
      method: "POST",
      headers: { "X-Admin-Secret": ADMIN },
    },
  );
  expect(restore.status).toBe(204);
  expect((await host("api/shadow/save", a.ticket, { method: "PUT", body: save(7) })).status).toBe(409);
  expect(await levelOf(await api(`api/heroes/${a.id}/open`, { method: "POST" }))).toBe(5);
});

/** A Hero with a save (a new game, then a save its shadow stored) and the Visit page's lease. */
async function savedHero(api: ReturnType<typeof as>, level: number) {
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
  const join = async (anon: string, name: string, hostOf: boolean, hero: { id: string; lease: string }) => {
    const sock = new WebSocket(new URL(`api/visits/${code}/ws?anon=${anon}-${run}`, w.ws).href);
    const inbox: VisitServerMessage[] = [];
    let closed: string | null = null;
    sock.onmessage = (e) => inbox.push(JSON.parse(String(e.data)));
    sock.onclose = (e) => {
      closed = e.reason;
    };
    await new Promise((r) => (sock.onopen = r));
    // (the guest plays in French)
    const language = hostOf ? 1 : 2;
    sock.send(
      JSON.stringify({ t: "join", name, host: hostOf, save: btoa("x"), hero, engine: "e1", language }),
    );
    const send = (m: object) => sock.send(JSON.stringify(m));
    return { sock, inbox, send, closed: () => closed };
  };
  const pa = await join(anonA, "Adenine", true, a);
  const pb = await join(anonB, "Bdenine", false, b);
  await new Promise((r) => setTimeout(r, 300));
  pa.send({ t: "start", delay: 4, rtc: 1760000000, utcOffset: 0, wideSide: 43 });
  await until(
    () => pb.inbox,
    (x) => x.some((m) => m.t === "start"),
  );
  return { pa, pb, v: await w.visitOf(a.id) };
}

test("a Visit runs on the server's copy: it starts from the stored saves, gets every button, and stores its saves", async () => {
  const apiA = as("visit-a");
  const apiB = as("visit-b");
  const a = await savedHero(apiA, 5);
  const b = await savedHero(apiB, 6);
  const { pa, pb, v } = await shadowedVisit("SHADOW1", ["visit-a", a], ["visit-b", b]);

  // The shadow host: the secret, then the start with each Hero's stored save (not the page's) and its ticket.
  expect(v.secret).toBe(SECRET);
  const start = v.got[0] as ShadowVisitStart;
  expect(start).toMatchObject({ t: "start", delay: 4, rtc: 1760000000, utcOffset: 0, wideSide: 43 });
  expect(start.players.map((p) => p.engine)).toEqual(["e1", "e1"]);
  expect(start.players.map((p) => p.language)).toEqual([1, 2]);
  const levels = start.players.map((p) => Uint8Array.from(atob(p.save), (c) => c.charCodeAt(0))[136 + 2]);
  expect(levels).toEqual([5, 6]);
  const tickets = await Promise.all(start.players.map((p) => verifyTicket(SECRET, p.ticket)));
  expect(tickets.map((t) => [t?.hero, t?.lease, t?.visit])).toEqual([
    [a.id, a.lease, true],
    [b.id, b.lease, true],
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
  expect(own.status).toBe(404);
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
  expect(row).toMatchObject({ source: "shadow" });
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

test("a page whose own console stops matching the server's copy is caught: its lease is void, the others play on", async () => {
  const apiA = as("visit-caught-a");
  const apiB = as("visit-caught-b");
  const a = await savedHero(apiA, 5);
  const b = await savedHero(apiB, 6);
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
