/// <reference types="node" />
import { readdirSync, readFileSync } from "node:fs";
import { expect, test } from "vitest";
import { readCollection, readMap, rollGrotto, summarizeCollection, titleName } from "./collection";
import { resumeSlot, SAVE_SIZE, SLOT, seal } from "./save";
import { parseSocialClientMessage } from "./social";

/** A sealed save (both slots alike) with `edit` applied to slot 0's bytes. */
function save(edit: (s: Uint8Array, v: DataView) => void = () => {}): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  const v = new DataView(s.buffer);
  s[21] = 1; // exists
  s.set([18, 57, 57], 136 + 320); // the Hero, "Ann"
  edit(s, v);
  seal(s, 0);
  s.set(s.subarray(16, SLOT), SLOT + 16);
  return s;
}
const flag = (s: Uint8Array, n: number) => {
  s[11724 + (n >> 3)] = (s[11724 + (n >> 3)] ?? 0) | (1 << (n & 7));
};

/** A map entry: state bits, kind, location, quality (or legacy boss), level, seed. */
function map(o: { state: number; kind: number; location: number; q: number; level?: number; seed?: number }) {
  const m = new Uint8Array(28);
  m[0] = o.state | (o.kind << 3);
  m.set([18, 57, 57], 1); // discovered by Ann
  m[21] = o.location;
  m[23] = o.q;
  m[24] = o.level ?? 0;
  m[26] = (o.seed ?? 0) & 0xff;
  m[27] = (o.seed ?? 0) >> 8;
  return m;
}

test("a regular map's name and level are the game's: the story's first map is the Granite Tunnel of Woe, Lv 1", () => {
  // Quality 2, seed 50: the map Stornway's soldier hands out.
  expect(rollGrotto(50, 2)).toEqual({ name: "Granite Tunnel of Woe", level: 1, boss: 1 });
  // From the demo save's list (DQIX/editor and Grotto-Searcher roll the same).
  expect(rollGrotto(13830, 187)).toMatchObject({ name: "Bronze Nest of Doom", level: 88 });
});

test("map entries: regular, legacy, and ones the game couldn't have made", () => {
  expect(readMap(map({ state: 4, kind: 1, location: 5, q: 2, seed: 50 }))).toEqual({
    kind: "regular",
    state: "cleared",
    name: "Granite Tunnel of Woe",
    level: 1,
    location: 5,
    quality: 2,
    seed: 50,
    boss: 1,
    discoveredBy: "Ann",
    clearedBy: null,
  });
  expect(readMap(map({ state: 1, kind: 2, location: 139, q: 3, level: 12 }))).toMatchObject({
    kind: "legacy",
    state: "undiscovered",
    name: "Baramos's Map",
    level: 12,
    quality: null,
  });
  expect(readMap(map({ state: 4, kind: 1, location: 0, q: 2 }))).toBeNull(); // no location
  expect(readMap(map({ state: 4, kind: 2, location: 9, q: 14, level: 1 }))).toBeNull(); // boss 14
  expect(readMap(map({ state: 0, kind: 1, location: 9, q: 2 }))).toBeNull(); // no state
});

test("a new save collected nothing; each part reads from its place", () => {
  const empty = readCollection(save());
  expect(empty?.storyCleared).toBe(false);
  expect(empty?.titles).toEqual([]);
  expect(Object.values(empty?.tallies ?? {}).every((t) => t.have === 0)).toBe(true);
  expect(readCollection(new Uint8Array(SAVE_SIZE))).toBeNull();

  const c = readCollection(
    save((s, v) => {
      flag(s, 0xc76 + 1); // wardrobe: the copper sword
      flag(s, 0xc76 + 945); // items: the first one
      flag(s, 0xc76 + 946);
      s[12536] = 0b101; // quests 0 and 2 cleared
      v.setUint32(13784, 3, true); // 3 of monster 1 defeated
      v.setUint32(13784 + 4 * 296, 1, true); // Baramos, a legacy boss
      v.setUint16(15020, (17 << 2) | 3, true); // recipe 17 known and made
      v.setUint16(15022, (18 << 2) | 1, true); // recipe 18 only known
      s[15964] = 0b1100; // accolades 2 and 3
      v.setUint32(16024 + 0x0c, (7 << 14) | 99, true); // 7 grottos cleared, the deepest level 99
      v.setUint16(16024 + 0x90, 34, true); // the ending, at 34 h
      const hero = 136;
      s[hero + 2 + 2] = 99; // Priest at 99
      s[hero + 15 + 5] = 1; // Thief revoked once
      s[24204] = 2;
      s.set(map({ state: 4, kind: 1, location: 5, q: 2, seed: 50 }), 24206);
      s.set(map({ state: 4, kind: 2, location: 139, q: 3, level: 1 }), 24206 + 28);
    }),
  );
  expect(c?.tallies).toMatchObject({
    wardrobe: { have: 1, total: 944 },
    items: { have: 2, total: 232 },
    quests: { have: 2, total: 184 },
    bestiary: { have: 2, total: 307 },
    legacy: { have: 1, total: 13 },
    alchemy: { have: 1, total: 470 },
    accolades: { have: 2, total: 442 },
    vocations: { have: 2, total: 12 },
  });
  expect(c?.mastered).toEqual([2, 5]);
  expect(c?.storyCleared).toBe(true);
  expect(c?.grottos).toEqual({ cleared: 7, deepest: 99 });
  expect(c?.titles).toEqual(["abyss-walker", "legacy-hunter", "saviour"]);
  expect(titleName(c?.titles[0])).toBe("Abyss Walker");
  const sum = c && summarizeCollection(c);
  expect(sum?.maps).toMatchObject({ held: 2, cleared: 2, legacy: 1 });
  expect(sum?.maps.best.map((m) => m.name)).toEqual(["Baramos's Map", "Granite Tunnel of Woe"]);
});

/**
 * Real saves, when DQIX_SAVES names a folder of them (never in git): what
 * each holds, and every count against the one the game keeps itself.
 */
test.skipIf(!process.env.DQIX_SAVES)("real saves: the counts are the game's own", () => {
  const dir = process.env.DQIX_SAVES ?? "";
  for (const f of readdirSync(dir).filter((f) => f.endsWith(".sav"))) {
    const s = new Uint8Array(readFileSync(`${dir}/${f}`));
    const c = readCollection(s);
    const o = resumeSlot(s);
    if (!c || o === null) continue;
    const v = new DataView(s.buffer, s.byteOffset);
    const u16 = (at: number) => v.getUint16(o + at, true);
    // The records block's counters (DQIX/editor's layout.js names them).
    expect(c.tallies.bestiary.have).toBe(u16(16044) & 0x1ff);
    expect(c.tallies.items.have).toBe((u16(16045) & 0x3fe) >> 1);
    expect(c.tallies.wardrobe.have).toBe((u16(16046) & 0x1ffc) >> 2);
    expect(c.tallies.alchemy.have).toBe(u16(16042) >> 7);
    expect(c.tallies.accolades.have).toBe(u16(16040) & 0x1ff);
    expect(c.tallies.quests.have).toBe(s[o + 16035]);
    // The deepest grotto cleared is one of the maps held, or one given away since.
    const deepest = Math.max(0, ...c.maps.filter((m) => m.state === "cleared").map((m) => m.level));
    expect(deepest).toBeLessThanOrEqual(c.grottos.deepest);
    const tallies = Object.entries(c.tallies).map(([k, t]) => `${k} ${t.have}/${t.total}`);
    console.log(
      `${f}: ${tallies.join(", ")}; story ${c.storyCleared}; mastered ${c.mastered}; grottos ${c.grottos.cleared} (deepest ${c.grottos.deepest}, best held ${deepest}); maps ${c.maps.length}; titles ${c.titles}`,
    );
  }
});

test("a Hero card with a title this page doesn't know (a newer build's) still parses, and shows none", () => {
  const hero = { name: "Ann", vocation: 2, level: 9, title: "some-new-title" };
  expect(parseSocialClientMessage(JSON.stringify({ t: "hero", hero }))).toEqual({ t: "hero", hero });
  expect(titleName(hero.title)).toBe("");
});
