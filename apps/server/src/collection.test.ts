import { mkdirSync } from "node:fs";
import type { HeroCollection, HeroRow } from "@dqix-mmo/protocol/heroes";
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

const run = crypto.randomUUID();
const anon = (name: string) => `${name}-${run}`;
const as = (name: string) => (path: string, init?: RequestInit) =>
  fetch(new URL(`${path}?anon=${anon(name)}`, base), init);
/** A player's public id, as the Worker makes it from their account (index.ts playerId). */
async function playerId(name: string): Promise<string> {
  const hash = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(`anon-${anon(name)}`));
  return [...new Uint8Array(hash, 0, 8)].map((b) => b.toString(16).padStart(2, "0")).join("");
}

/** A save with the ending seen and one cleared map: the story's first, the Granite Tunnel of Woe. */
function save(): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  const v = new DataView(s.buffer);
  for (const o of [0, SLOT]) {
    s[o + 21] = 1;
    s.set([18, 57, 57], o + 136 + 320); // "Ann"
    s[o + 136 + 2] = 30;
    v.setUint16(o + 16024 + 0x90, 20, true); // first completion at 20 h
    s[o + 24204] = 1;
    s[o + 24206] = 4 | (1 << 3); // cleared, regular
    s[o + 24206 + 21] = 5;
    s[o + 24206 + 23] = 2;
    s[o + 24206 + 26] = 50;
    seal(s, o);
  }
  return s;
}

test("a stored save's collection is on its Hero row, and anyone signed in can see its page", async () => {
  const mine = as("collector");
  const hero = (await (await mine("api/heroes", { method: "POST", body: save() })).json()) as HeroRow;
  expect(hero.collection?.titles).toEqual(["saviour"]);
  expect(hero.collection?.maps.best[0]).toMatchObject({ name: "Granite Tunnel of Woe", level: 1 });
  const listed = (await (await mine("api/heroes")).json()) as HeroRow[];
  expect(listed[0]?.collection).toEqual(hero.collection);

  const own = (await (await mine(`api/collections/me/${hero.id}`)).json()) as HeroCollection;
  expect(own.hero.name).toBe("Ann");
  expect(own.collection.maps).toHaveLength(1);

  // Another player, from the Hero card: the owner's PlayerId and the Hero's id.
  const other = as("onlooker");
  const theirs = await other(`api/collections/${await playerId("collector")}/${hero.id}`);
  expect(((await theirs.json()) as HeroCollection).collection).toEqual(own.collection);
  expect((await other(`api/collections/me/${hero.id}`)).status).toBe(404); // not their Hero

  // A new game has no collection until it saves.
  const fresh = (await (await mine("api/heroes", { method: "POST" })).json()) as HeroRow;
  expect(fresh.collection).toBeNull();
  expect((await mine(`api/collections/me/${fresh.id}`)).status).toBe(404);
});
