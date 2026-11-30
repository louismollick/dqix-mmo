import { mkdirSync } from "node:fs";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { verifyTicket } from "@dqix-mmo/protocol/shadow";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";

// The real Worker and Durable Objects locally, with a shadow configured
// (docs/adr/0006-server-shadow.md); no Clerk key: anonymous accounts.
const SECRET = "test-secret";
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;
beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true });
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    bindings: {
      SHADOW_URL: { type: "plain_text", value: "wss://shadow.example" },
      SHADOW_SECRET: { type: "plain_text", value: SECRET },
    },
    dev: { server: { port: 0 }, inspector: false },
  });
  base = (await worker.url).toString();
}, 60_000);
afterAll(() => worker?.dispose());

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
  expect(a.url).toBe("wss://shadow.example");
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

test("a Visit's pages store their own saves (Visits aren't shadowed), only once the Visit started", async () => {
  const ws = base.replace(/^http/, "ws");
  const join = async (anon: string, name: string, hostOf: boolean, hero: { id: string; lease: string }) => {
    const sock = new WebSocket(new URL(`api/visits/SHADOW1/ws?anon=${anon}-${run}`, ws).href);
    const inbox: { t: string; players?: { rtt: number | null }[] }[] = [];
    sock.onmessage = (e) => inbox.push(JSON.parse(String(e.data)));
    await new Promise((r) => (sock.onopen = r));
    sock.send(JSON.stringify({ t: "join", name, host: hostOf, save: btoa("x"), hero }));
    return { sock, inbox };
  };
  const apiA = as("shadow-visit-a");
  const apiB = as("shadow-visit-b");
  const a = await opened(apiA, save(5));
  const b = await opened(apiB, save(5));
  const put = (api: typeof apiA, h: typeof a) =>
    api(`api/heroes/${h.id}/save`, { method: "PUT", body: save(8), headers: { "X-Lease": h.lease } });
  expect((await put(apiB, b)).status).toBe(403);
  const ha = await join("shadow-visit-a", "Adenine", true, a);
  const hb = await join("shadow-visit-b", "Bdenine", false, b);
  hb.sock.send(JSON.stringify({ t: "rtt", ms: 40 }));
  await new Promise((r) => setTimeout(r, 300));
  ha.sock.send(JSON.stringify({ t: "start", delay: 4, rtc: 1760000000, utcOffset: 0, wideSide: 43 }));
  for (let i = 0; i < 50 && !hb.inbox.some((m) => m.t === "start"); i++)
    await new Promise((r) => setTimeout(r, 100));
  expect(hb.inbox.some((m) => m.t === "start")).toBe(true);
  await new Promise((r) => setTimeout(r, 300));
  expect((await put(apiB, b)).status).toBe(204);
  expect((await put(apiA, a)).status).toBe(204);
  const rows = (await (await apiB("api/heroes")).json()) as HeroRow[];
  expect(rows.find((h) => h.id === b.id)?.source).toBe("visit");
  // One writer per lease: the shadow can't write under the one the Visit vouched for.
  expect((await host("api/shadow/save", b.ticket, { method: "PUT", body: save(9) })).status).toBe(409);
  ha.sock.close();
  hb.sock.close();
});
