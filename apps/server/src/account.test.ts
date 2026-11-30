import { mkdirSync } from "node:fs";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";

// Runs the real Worker and Durable Objects locally (no Clerk key: anonymous accounts).
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;
beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true });
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    dev: { server: { port: 0 }, inspector: false },
  });
  base = (await worker.url).toString();
}, 60_000);
afterAll(() => worker?.dispose());

/** One account's requests (a new account each run: the local Durable Objects keep their storage). */
const run = crypto.randomUUID();
const as = (anon: string) => (path: string, init?: RequestInit) =>
  fetch(new URL(`${path}?anon=${anon}-${run}`, base), init);

/** A save the title can load: slot 0 sealed, with a Hero named "Ann" at level `level`. */
function save(level: number): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  for (const o of [0, SLOT]) {
    s[o + 21] = 1; // exists
    s.set([18, 57, 57], o + 136 + 320); // "Ann"
    s[o + 136 + 2] = level; // vocation 0's level
    seal(s, o);
  }
  return s;
}

test("a Hero plays on one device at a time, and its save follows the account", async () => {
  const api = as("account-lease");
  const hero = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  expect(hero.summary).toBeNull();
  // Device A opens the new Hero: no save yet (the game starts a new game).
  const a = await api(`api/heroes/${hero.id}/open`, { method: "POST" });
  expect(a.status).toBe(204);
  const leaseA = a.headers.get("X-Lease") ?? "";
  expect(
    (
      await api(`api/heroes/${hero.id}/save`, {
        method: "PUT",
        body: save(5),
        headers: { "X-Lease": leaseA },
      })
    ).status,
  ).toBe(204);

  // Device B opens it: gets A's save, and A's lease is void.
  const b = await api(`api/heroes/${hero.id}/open`, { method: "POST" });
  expect(new Uint8Array(await b.arrayBuffer())).toEqual(save(5));
  const leaseB = b.headers.get("X-Lease") ?? "";
  const late = await api(`api/heroes/${hero.id}/save`, {
    method: "PUT",
    body: save(6),
    headers: { "X-Lease": leaseA },
  });
  expect(late.status).toBe(409);
  expect(
    (
      await api(`api/heroes/${hero.id}/save`, {
        method: "PUT",
        body: save(7),
        headers: { "X-Lease": leaseB },
      })
    ).status,
  ).toBe(204);

  const list = (await (await api("api/heroes")).json()) as HeroRow[];
  expect(list.find((h) => h.id === hero.id)?.summary).toEqual({
    name: "Ann",
    vocation: 0,
    level: 7,
    map: 0,
    quick: false,
  });
  expect(new Uint8Array(await (await api(`api/heroes/${hero.id}/save`)).arrayBuffer())).toEqual(save(7));
});

test("an import must be a save the game can load", async () => {
  const api = as("account-import");
  expect((await api("api/heroes", { method: "POST", body: new Uint8Array(SAVE_SIZE) })).status).toBe(400);
  expect((await api("api/heroes", { method: "POST", body: new Uint8Array(100) })).status).toBe(400);
  const ok = await api("api/heroes", { method: "POST", body: save(9) });
  expect(((await ok.json()) as HeroRow).summary?.level).toBe(9);
});

test("an account has at most 4 Heroes, and one deleted frees its place", async () => {
  const api = as("account-full");
  const made: HeroRow[] = [];
  for (let i = 0; i < 4; i++)
    made.push((await (await api("api/heroes", { method: "POST" })).json()) as HeroRow);
  expect((await api("api/heroes", { method: "POST" })).status).toBe(409);
  expect((await api(`api/heroes/${made[0]?.id}`, { method: "DELETE" })).status).toBe(204);
  expect((await api("api/heroes", { method: "POST" })).status).toBe(200);
});

test("another account can't see or open a Hero", async () => {
  const hero = (await (
    await as("account-owner")("api/heroes", { method: "POST", body: save(3) })
  ).json()) as HeroRow;
  const other = as("account-other");
  expect((await other(`api/heroes/${hero.id}/open`, { method: "POST" })).status).toBe(404);
  expect(((await (await other("api/heroes")).json()) as HeroRow[]).length).toBe(0);
});
