import { mkdirSync } from "node:fs";
import { parseServerMessage, type ServerMessage } from "@dqix-mmo/protocol";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import type { RegistryEntry } from "@dqix-mmo/protocol/registry";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { signTicket } from "@dqix-mmo/protocol/shadow";
import { parseSocialServerMessage } from "@dqix-mmo/protocol/social";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";
import { heroWithSave } from "./test-heroes";

// The real Worker and Durable Objects locally, with nothing kept from earlier runs (the registry
// is one for everyone). No Clerk key: anonymous accounts. Only the shadow's secret, no address
// (wrangler.jsonc's is blanked): the test stands in for the shadow host to store verified saves.
const SECRET = "test-secret";
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;
beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true });
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    bindings: {
      SHADOW_SECRET: { type: "plain_text", value: SECRET },
      SHADOW_URL: { type: "plain_text", value: "" },
    },
    dev: { server: { port: 0 }, inspector: false, persist: false },
  });
  base = (await worker.url).toString();
}, 60_000);
afterAll(() => worker?.dispose());

const run = crypto.randomUUID();
const anon = (name: string) => `${name}-${run}`;
const as = (name: string) => (path: string, init?: RequestInit) =>
  fetch(new URL(`${path}${path.includes("?") ? "&" : "?"}anon=${anon(name)}`, base), init);
async function playerId(name: string): Promise<string> {
  const hash = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(`anon-${anon(name)}`));
  return [...new Uint8Array(hash, 0, 8)].map((b) => b.toString(16).padStart(2, "0")).join("");
}

/** A name in the game's charset (A-Z from 18, a-z from 44). */
const text = (s: string) =>
  [...s].map((c) => (c >= "a" ? c.charCodeAt(0) - 97 + 44 : c.charCodeAt(0) - 65 + 18));

/** `by`: the name it carries as found and cleared by ("": none yet, as a grotto boss hands it out). */
type Map = { state: number; kind: number; q: number; seed?: number; level?: number; by: string };
// Grottos at quality 248 (rollGrotto): Platinum Maze of Dread Lv 99, Sapphire World of Dread Lv 93.
const LV99 = { kind: 1, q: 248, seed: 165 };
const LV93 = { kind: 1, q: 248, seed: 133 };
const LV33 = { kind: 1, q: 100, seed: 0 };
const LV78 = { kind: 1, q: 200, seed: 0 };

/** A save whose Hero is `hero`, holding these maps. */
function save(hero: string, maps: Map[]): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  for (const o of [0, SLOT]) {
    s[o + 21] = 1;
    s.set(text(hero), o + 136 + 320);
    s[o + 136 + 2] = 50;
    s[o + 24204] = maps.length;
    maps.forEach((m, i) => {
      const at = o + 24206 + 28 * i;
      s[at] = m.state | (m.kind << 3);
      s.set(text(m.by), at + 1);
      if (m.state === 4) s.set(text(m.by), at + 11);
      s[at + 21] = 5;
      s[at + 23] = m.q;
      s[at + 24] = m.level ?? 0;
      s[at + 26] = (m.seed ?? 0) & 0xff;
      s[at + 27] = (m.seed ?? 0) >> 8;
    });
    seal(s, o);
  }
  return s;
}

/**
 * A verified Hero (a new game) whose saves the shadow then stores, in order: the test plays the shadow host.
 * `unverified`: stored as a Visit's on which some Hero wasn't verified (visit-room.ts).
 */
async function verified(
  player: string,
  ...saves: (Uint8Array<ArrayBuffer> | { unverified: true })[]
): Promise<HeroRow> {
  const api = as(player);
  const hero = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  const lease = (await api(`api/heroes/${hero.id}/open`, { method: "POST" })).headers.get("X-Lease") ?? "";
  const ticket = await signTicket(SECRET, {
    player: await playerId(player),
    hero: hero.id,
    lease,
    exp: Date.now() + 60_000,
    ...(saves.some((x) => "unverified" in x) && { unverified: true as const }),
  });
  for (const body of saves) {
    if (!(body instanceof Uint8Array)) continue;
    const r = await fetch(new URL(`api/shadow/save?ticket=${encodeURIComponent(ticket)}`, base), {
      method: "PUT",
      body,
      headers: { "X-Shadow-Secret": SECRET },
    });
    expect(r.status).toBe(204);
  }
  return hero;
}

/** The registry's entries as a player sees them (the Account reports after the save is stored: wait for it). */
async function registry(query = "", until: (e: RegistryEntry[]) => boolean = () => true) {
  for (let i = 0; ; i++) {
    const entries = (await (await as("reader")(`api/registry${query}`)).json()) as RegistryEntry[];
    if (until(entries) || i > 50) return entries;
    await new Promise((r) => setTimeout(r, 50));
  }
}
const find = (entries: RegistryEntry[], key: string) => entries.find((e) => e.key === key);

/** Someone online, collecting the Social room's notices. */
async function online(name: string) {
  const ws = new WebSocket(new URL(`api/social/ws?anon=${anon(name)}`, base.replace(/^http/, "ws")).href);
  const notices: string[] = [];
  ws.onmessage = (e) => {
    const m = parseSocialServerMessage(e.data);
    if (m?.t === "notice") notices.push(m.text);
  };
  await new Promise((r) => (ws.onopen = r));
  return { ws, notices };
}

test("the first verified Hero to discover a map is credited; canvassed copies, namesakes and unverified saves aren't", async () => {
  const watcher = await online("watcher");

  // Ann (verified) got the Lv 99 and Lv 93 from grotto bosses (nameless), then found and cleared
  // the Lv 99, found the Lv 93, and holds a map Zed found.
  const ann = await verified(
    "ann",
    save("Ann", [
      { ...LV99, state: 1, by: "" },
      { ...LV93, state: 1, by: "" },
    ]),
    save("Ann", [
      { ...LV99, state: 4, by: "Ann" },
      { ...LV93, state: 2, by: "Ann" },
      { ...LV33, state: 4, by: "Zed" },
    ]),
  );
  let all = await registry("", (e) => !!find(e, "g248-165")?.discoverer);
  expect(find(all, "g248-165")).toMatchObject({
    name: "Platinum Maze of Dread",
    level: 99,
    tier: "legendary",
    foundBy: "Ann",
    discoverer: { player: await playerId("ann"), hero: ann.id, name: "Ann" },
    clearers: [{ name: "Ann", hero: ann.id }],
    clears: 1,
  });
  expect(find(all, "g248-133")).toMatchObject({ tier: "rare", discoverer: { name: "Ann" }, clears: 0 });
  expect(find(all, "g100-0")).toMatchObject({ tier: "common", foundBy: "Zed", discoverer: null });
  // Everyone online hears of the Legendary and the Rare (not of the Common).
  expect(watcher.notices).toEqual([
    "Ann discovered and cleared Platinum Maze of Dread Lv 99, a Legendary map!",
    "Ann discovered Sapphire World of Dread Lv 93, a Rare map!",
  ]);

  // Bob (verified) got Ann's Lv 99 by Canvassing and cleared it: a clear, not a discovery.
  // Another verified "Ann" dug up the Lv 93: Ann was first.
  const bob = await verified("bob", save("Bob", [{ ...LV99, state: 4, by: "Ann" }]));
  await verified("ann2", save("Ann", [{ ...LV93, state: 4, by: "Ann" }]));
  all = await registry("", (e) => find(e, "g248-165")?.clears === 2 && find(e, "g248-133")?.clears === 1);
  expect(find(all, "g248-165")?.discoverer?.hero).toBe(ann.id);
  expect(find(all, "g248-165")?.clearers.map((c) => c.hero)).toEqual([ann.id, bob.id]);
  expect(find(all, "g248-133")?.discoverer?.hero).toBe(ann.id);
  expect(watcher.notices.slice(2)).toEqual([
    "Ann is the first to clear Sapphire World of Dread Lv 93, a Rare map!",
  ]);

  // Cat (verified) holds a map found by "Cat" that she never held nameless: one canvassed to her
  // from a namesake (her own imported save, say). Listed, not credited, even beside a nameless
  // copy in the same save (only an earlier save's nameless copy counts).
  await verified(
    "cat",
    save("Cat", [
      { ...LV78, state: 1, by: "" },
      { ...LV78, state: 2, by: "Cat" },
    ]),
  );
  all = await registry("", (e) => !!find(e, "g200-0"));
  expect(find(all, "g200-0")).toMatchObject({ foundBy: "Cat", discoverer: null });

  // A page's own save (unverified, on a server without a shadow) is listed, its clear counted, but credits and announces nothing.
  await heroWithSave(as("forger"), save("Eve", [{ kind: 2, q: 13, level: 99, state: 4, by: "Eve" }]));
  all = await registry("", (e) => !!find(e, "l13-99"));
  expect(find(all, "l13-99")).toMatchObject({
    name: "Rhapthorne's Map",
    tier: "legendary",
    foundBy: "Eve",
    discoverer: null,
    clearers: [],
    clears: 1,
  });
  await new Promise((r) => setTimeout(r, 200));
  expect(watcher.notices).toHaveLength(3);
  expect(find(await registry(), "g200-0")?.discoverer).toBeNull();

  // Dan (verified) brought Rhapthorne to Lv 99 and beat him: the first verified clear, announced.
  // A legacy map is never a discovery (its level rises on a copy that already has a name).
  const dan = await verified("dan", save("Dan", [{ kind: 2, q: 13, level: 99, state: 4, by: "Dan" }]));
  all = await registry("", (e) => find(e, "l13-99")?.clears === 2);
  expect(find(all, "l13-99")).toMatchObject({ discoverer: null, clearers: [{ hero: dan.id }], clears: 2 });
  expect(watcher.notices.slice(3)).toEqual([
    "Dan is the first to clear Rhapthorne's Map Lv 99, a Legendary map!",
  ]);

  // The page's filters: tier, part of a name (the map's or its finder's), lowest level.
  const keys = (e: RegistryEntry[]) => e.map((x) => x.key);
  expect(keys(await registry("?tier=legendary"))).toEqual(["g248-165", "l13-99"]);
  expect(keys(await registry("?q=sapphire"))).toEqual(["g248-133"]);
  expect(keys(await registry("?q=zed"))).toEqual(["g100-0"]);
  expect(keys(await registry("?tier=uncommon"))).toEqual(["g200-0"]);
  expect(keys(await registry("?min=90"))).toEqual(["g248-165", "l13-99", "g248-133"]);
  expect((await as("reader")("api/registry?tier=nonsense")).status).toBe(200); // a bad filter is ignored
  watcher.ws.close();
});

test("a map found on a Visit is credited when every Hero on it was verified, not otherwise", async () => {
  // The server's copy of a Visit stores each player's save with their ticket (visit-room.ts):
  // Fay's Visit had only verified Heroes, Gil's had one that wasn't.
  const nameless = (seed: number) => ({ kind: 1, q: 200, seed, state: 1, by: "" });
  const found = (seed: number, by: string) => ({ kind: 1, q: 200, seed, state: 2, by });
  const fay = await verified("fay", save("Fay", [nameless(7)]), save("Fay", [found(7, "Fay")]));
  await verified("gil", { unverified: true }, save("Gil", [nameless(9)]), save("Gil", [found(9, "Gil")]));
  const all = await registry("", (e) => !!find(e, "g200-7")?.discoverer && !!find(e, "g200-9"));
  expect(find(all, "g200-7")?.discoverer?.hero).toBe(fay.id);
  expect(find(all, "g200-9")).toMatchObject({ foundBy: "Gil", discoverer: null });
});

/** A Map room client that queues what the room sends it. */
async function join(player: string, map: number) {
  const ws = new WebSocket(
    new URL(`api/maps/${map}/ws?anon=${anon(player)}`, base.replace(/^http/, "ws")).href,
  );
  const inbox: ServerMessage[] = [];
  const waiters: Array<() => void> = [];
  ws.onmessage = (e) => {
    const m = parseServerMessage(e.data);
    if (m) inbox.push(m);
    for (const w of waiters.splice(0)) w();
  };
  await new Promise((r) => (ws.onopen = r));
  const next = async <T extends ServerMessage["t"]>(t: T): Promise<Extract<ServerMessage, { t: T }>> => {
    for (;;) {
      const i = inbox.findIndex((m) => m.t === t);
      if (i >= 0) return inbox.splice(i, 1)[0] as Extract<ServerMessage, { t: T }>;
      await new Promise<void>((r) => waiters.push(r));
    }
  };
  return { ws, next, send: (m: object) => ws.send(JSON.stringify(m)) };
}

test("a guest card's map reaches others only when it is one of the sender's cleared maps", async () => {
  const kept = save("Cid", [{ ...LV99, state: 4, by: "Cid" }]);
  const hero = await heroWithSave(as("cid"), kept);
  const cid = await join("cid", 4321);
  await cid.next("welcome");
  const other = await join("dee", 4321);
  await other.next("welcome");
  const look = { name: "Cid", vocation: 1, level: 50, appearance: Array(28).fill(0), hero: hero.id };
  cid.send({ t: "look", l: look });
  await other.next("look");

  const card = (map: Uint8Array | null) => {
    const c = new Uint8Array(232);
    c.set(text("Cid"), 0);
    if (map) {
      c.set(map, 80);
      c[80] = ((c[80] ?? 0) & 0xd8) | 1; // as Canvassing shares it
      c[11] = 0x80;
    }
    return btoa(String.fromCharCode(...c));
  };
  const entry = (s: Uint8Array) => s.slice(24206, 24206 + 28);
  const bytes = (b64: string) => Uint8Array.from(atob(b64), (c) => c.charCodeAt(0));

  // Cid's own Lv 99, as the save holds it: relayed whole.
  const real = card(entry(kept));
  cid.send({ t: "card", card: real });
  expect((await other.next("card")).card).toBe(real);

  // A map Cid's save doesn't hold: the card arrives without it.
  const forged = card(entry(save("Cid", [{ ...LV93, state: 4, by: "Cid" }])));
  cid.send({ t: "card", card: forged });
  const got = bytes((await other.next("card")).card);
  expect((got[11] ?? 0) & 0x80).toBe(0);
  expect(got.subarray(80, 108).every((b) => b === 0)).toBe(true);
  expect(got[0]).toBe(text("Cid")[0]);
  // A newcomer sees the checked card too.
  const late = await join("eve", 4321);
  const w = await late.next("welcome");
  expect(w.players.find((p) => p.look?.name === "Cid")?.card).toBe(btoa(String.fromCharCode(...got)));
  for (const c of [cid, other, late]) c.ws.close();
});
