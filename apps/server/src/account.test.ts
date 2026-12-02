import { mkdirSync } from "node:fs";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";
import { heroWithSave } from "./test-heroes";

// Runs the real Worker and Durable Objects locally (no Clerk key: anonymous accounts).
const ADMIN = "test-admin";
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;
beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true });
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    bindings: { ADMIN_SECRET: { type: "plain_text", value: ADMIN } },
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
  });
  expect(new Uint8Array(await (await api(`api/heroes/${hero.id}/save`)).arrayBuffer())).toEqual(save(7));
});

test("a Hero starts as a new game: a save sent with it is ignored", async () => {
  const api = as("account-import");
  const hero = (await (await api("api/heroes", { method: "POST", body: save(9) })).json()) as HeroRow;
  expect(hero.summary).toBeNull();
  expect((await api(`api/heroes/${hero.id}/save`)).status).toBe(204);
});

test("New Hero gives back the Hero that never saved rather than making another", async () => {
  const api = as("account-unsaved");
  const a = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  const b = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  expect(b.id).toBe(a.id);
  expect(((await (await api("api/heroes")).json()) as HeroRow[]).length).toBe(1);
});

test("an account has at most 4 Heroes, and one deleted frees its place", async () => {
  const api = as("account-full");
  const made: HeroRow[] = [];
  for (let i = 0; i < 4; i++) made.push(await heroWithSave(api, save(i + 1)));
  expect((await api("api/heroes", { method: "POST" })).status).toBe(409);
  expect((await api(`api/heroes/${made[0]?.id}`, { method: "DELETE" })).status).toBe(204);
  expect((await api("api/heroes", { method: "POST" })).status).toBe(200);
});

test("another account can't see or open a Hero", async () => {
  const hero = await heroWithSave(as("account-owner"), save(3));
  const other = as("account-other");
  expect((await other(`api/heroes/${hero.id}/open`, { method: "POST" })).status).toBe(404);
  expect(((await (await other("api/heroes")).json()) as HeroRow[]).length).toBe(0);
});

test("a Hero's older save is kept, and the admin can put it back", async () => {
  const anon = `account-backup-${run}`;
  const api = as("account-backup");
  const adminApi = (path: string, method = "GET", secret = ADMIN) =>
    fetch(new URL(`api/admin/players/anon-${anon}${path}`, base), {
      method,
      headers: { "X-Admin-Secret": secret },
    });
  const hero = await heroWithSave(api, save(5));
  const audited = async () =>
    (
      (await (await adminApi("")).json()) as { heroes: { id: string; backupAt: number | null }[] }
    ).heroes.find((h) => h.id === hero.id);
  expect((await audited())?.backupAt).toBeNull(); // only a save it replaces becomes the backup
  const restore = (secret = ADMIN) => adminApi(`/heroes/${hero.id}/restore`, "POST", secret);
  expect((await restore()).status).toBe(409); // no backup yet

  // The game goes on saving: 5 becomes the backup, and stays it for the hour (6 isn't rotated in).
  const open = await api(`api/heroes/${hero.id}/open`, { method: "POST" });
  const lease = open.headers.get("X-Lease") ?? "";
  const put = (level: number) =>
    api(`api/heroes/${hero.id}/save`, { method: "PUT", body: save(level), headers: { "X-Lease": lease } });
  expect((await put(6)).status).toBe(204);
  const firstBackup = (await audited())?.backupAt;
  expect(firstBackup).toBeTypeOf("number");
  expect((await put(7)).status).toBe(204);
  expect((await audited())?.backupAt).toBe(firstBackup);

  // Only the admin may restore.
  expect((await restore("wrong")).status).toBe(403);
  expect((await as("account-backup")(`api/admin/players/anon-${anon}`)).status).toBe(403);

  // Level 7 went wrong: put 5 back. The game still playing 7 can't overwrite it.
  expect((await restore()).status).toBe(204);
  expect((await put(8)).status).toBe(409);
  const list = (await (await api("api/heroes")).json()) as HeroRow[];
  expect(list.find((h) => h.id === hero.id)?.summary?.level).toBe(5);
  const reopened = await api(`api/heroes/${hero.id}/open`, { method: "POST" });
  expect(new Uint8Array(await reopened.arrayBuffer())).toEqual(save(5));

  // The replaced save became the backup: restoring again undoes it.
  expect((await restore()).status).toBe(204);
  expect(new Uint8Array(await (await api(`api/heroes/${hero.id}/save`)).arrayBuffer())).toEqual(save(7));
});

test("the page playing a Hero sets its portrait; another device's lease can't", async () => {
  const api = as("account-portrait");
  const hero = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  expect(hero.portrait).toBeNull();
  const lease = (await api(`api/heroes/${hero.id}/open`, { method: "POST" })).headers.get("X-Lease") ?? "";
  const jpeg = new Uint8Array([0xff, 0xd8, 0xff, 0xe0, 1, 2, 3, 0xff, 0xd9]);
  const put = (body: Uint8Array, l: string) =>
    api(`api/heroes/${hero.id}/portrait`, { method: "PUT", body, headers: { "X-Lease": l } });
  expect((await put(jpeg, lease)).status).toBe(204);
  expect((await put(new Uint8Array([1, 2, 3]), lease)).status).toBe(400); // not a JPEG
  expect((await put(jpeg.subarray(0, 6), lease)).status).toBe(400); // cut off: the one before stays
  expect((await put(jpeg, "another")).status).toBe(409);
  const listed = ((await (await api("api/heroes")).json()) as HeroRow[]).find((h) => h.id === hero.id);
  expect(listed?.portrait).toBe(`data:image/jpeg;base64,${btoa(String.fromCharCode(...jpeg))}`);
});
