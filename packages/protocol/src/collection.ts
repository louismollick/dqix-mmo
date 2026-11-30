/**
 * What a Hero has collected, read from their save: the treasure maps they
 * hold, the item list and wardrobe, the bestiary, alchemy, quests,
 * accolades, the story and their vocations, plus the milestone titles that
 * follow from them. readCollection is a pure function of the save's bytes,
 * so the server can run it again on every stored save whenever it changes
 * (bump COLLECTION_VERSION).
 *
 * Where each part is in a slot (DQIX/editor's layout.js, dq9-rust's
 * save.md and item.md, DQIX/wiki's Accolades and Bookshelves pages), each
 * checked on a real post-game save against the counts the game keeps in
 * its own records block:
 *
 *   11724  the event block's global flags (bit n = flag n). An item's
 *          "obtained" flag is 0xc76 + its compendium number: 1-944 the
 *          wardrobe (equipment), 945-1176 the item list (Item_FlagObtained)
 *   12536  quests cleared, a bit per quest
 *   13784  the defeated monster list: a u32 per monster, its low 10 bits
 *          how many were defeated; the 13 legacy bosses are the last 13
 *   15020  the recipes known: 471 u16 slots, recipe << 2 | made << 1 | known
 *   15964  the accolades earned, bit n for accolade n
 *   16024  the records block: +0x0c the highest grotto level cleared (bits
 *          0-6) and grottos cleared (bits 14-27); +0x90 and +0x92 the hours
 *          and minutes of the first completion (0 before the ending)
 *   24204  the treasure maps held (a count byte, then 99 entries of 28
 *          bytes: dqix-decomp's TreasureMapMetadata)
 *
 * A regular map keeps only its quality and seed; its name and level are
 * what the game rolls from them (dqix-decomp RegularMapData::Populate),
 * with the tables of the cartridge's own tdata_en.pac below.
 */
import { z } from "zod";
import { resumeSlot } from "./save";

/** Bump when readCollection changes: the server reruns it on the saves it holds. */
export const COLLECTION_VERSION = 2;

/** How many of a list the Hero has. */
export interface Tally {
  have: number;
  total: number;
}

export interface TreasureMap {
  /** A regular grotto's map, or a legacy boss's. */
  kind: "regular" | "legacy";
  state: "undiscovered" | "discovered" | "cleared";
  /** As the game's map list names it, without the level: "Granite Tunnel of Woe", "Baramos's Map". */
  name: string;
  level: number;
  /** Where the treasure is buried (1-150, the game's own numbering). */
  location: number;
  /** A regular map's quality (2-248) and seed: they make the grotto. Null on a legacy map. */
  quality: number | null;
  seed: number | null;
  /** The boss, by the game's numbers: a grotto's 1-12 (rollGrotto), a legacy map's 1-13. */
  boss: number;
  discoveredBy: string | null;
  clearedBy: string | null;
}

export interface Collection {
  v: number;
  /** The ending was seen (the records hold a first completion time). */
  storyCleared: boolean;
  /** The Hero's vocations (the game's numbers, 1-12) taken to level 99. */
  mastered: number[];
  tallies: Record<Category, Tally>;
  /** From the records: grottos cleared, and the highest grotto level cleared. */
  grottos: { cleared: number; deepest: number };
  maps: TreasureMap[];
  /** The titles earned (TITLES), best first: the first is the one shown. */
  titles: TitleId[];
}

/** What the Hero list and others' Hero cards carry: the Collection without the whole map list. */
export type CollectionSummary = Omit<Collection, "maps"> & {
  maps: { held: number; cleared: number; legacy: number; best: TreasureMap[] };
};

export const CATEGORIES = [
  "bestiary",
  "items",
  "wardrobe",
  "alchemy",
  "quests",
  "accolades",
  "legacy",
  "vocations",
] as const;
export type Category = (typeof CATEGORIES)[number];

export const CATEGORY_NAMES: Record<Category, string> = {
  bestiary: "Bestiary",
  items: "Item list",
  wardrobe: "Wardrobe",
  alchemy: "Alchemy",
  quests: "Quests",
  accolades: "Accolades",
  legacy: "Legacy bosses",
  vocations: "Vocations at 99",
};

/**
 * Each list's size: the compendium's ranges (item.md), the 307 monsters of
 * the list (its 308th word is unused), the 470 recipes (recipe.gp2), the 184
 * quests offered (questorder3.bin), the 442 accolades one Hero can earn
 * (ttldata, per sex), the 13 legacy bosses and the 12 vocations past
 * Guardian.
 */
const TOTALS: Record<Category, number> = {
  bestiary: 307,
  items: 232,
  wardrobe: 944,
  alchemy: 470,
  quests: 184,
  accolades: 442,
  legacy: 13,
  vocations: 12,
};

const FLAGS = 11724;
const OBTAINED = 0xc76;
const QUESTS = 12536;
const MONSTERS = 13784;
const LEGACY_FIRST = 294;
const RECIPES = 15020;
const RECIPE_SLOTS = 471;
const ACCOLADES = 15964;
const RECORDS = 16024;
const MAP_COUNT = 24204;
const MAPS = 24206;
const MAP_SIZE = 28;
const MAP_MAX = 99;
const STANDBY = 7572;
const CHARACTERS = 136;
const CHARACTER = 572;

/**
 * Milestone titles, rarest first. Data-driven: a title is earned when its
 * test holds on the Collection (its titles left out). The first earned is
 * the one others see.
 */
export const TITLES = [
  {
    id: "master-of-all",
    name: "Master of All",
    how: "Every vocation to level 99",
    test: (c) => full(c, "vocations"),
  },
  {
    id: "legacy-slayer",
    name: "Legacy Slayer",
    how: "Beat all 13 legacy bosses",
    test: (c) => full(c, "legacy"),
  },
  { id: "curator", name: "Curator", how: "Every item and wardrobe entry", test: (c) => compendium(c) >= 1 },
  {
    id: "monster-scholar",
    name: "Monster Scholar",
    how: "Complete the bestiary",
    test: (c) => full(c, "bestiary"),
  },
  {
    id: "grand-alchemist",
    name: "Grand Alchemist",
    how: "Make every recipe",
    test: (c) => full(c, "alchemy"),
  },
  { id: "questmaster", name: "Questmaster", how: "Clear every quest", test: (c) => full(c, "quests") },
  {
    id: "abyss-walker",
    name: "Abyss Walker",
    how: "Clear a level 99 grotto",
    test: (c) => c.grottos.deepest >= 99,
  },
  { id: "delver", name: "Delver", how: "Clear 100 grottos", test: (c) => c.grottos.cleared >= 100 },
  {
    id: "collector",
    name: "Collector",
    how: "Half the item and wardrobe lists",
    test: (c) => compendium(c) >= 0.5,
  },
  {
    id: "legacy-hunter",
    name: "Legacy Hunter",
    how: "Beat a legacy boss",
    test: (c) => c.tallies.legacy.have > 0,
  },
  { id: "saviour", name: "Saviour", how: "Clear the story", test: (c) => c.storyCleared },
] as const satisfies readonly {
  id: string;
  name: string;
  how: string;
  test: (c: Omit<Collection, "titles">) => boolean;
}[];

export type TitleId = (typeof TITLES)[number]["id"];

/**
 * A title on the wire (Hero cards, nameplates): any short id, so a page
 * from before a title was added still takes the messages that carry it
 * (titleName shows nothing for one it doesn't know). Trusted, like the save.
 */
export const WireTitle = z.string().max(32).nullable().optional();

/** A title's name ("Legacy Slayer"), or "" for none or one this page doesn't know. */
export const titleName = (id: string | null | undefined): string =>
  TITLES.find((t) => t.id === id)?.name ?? "";

function full(c: Omit<Collection, "titles">, k: Category): boolean {
  const t = c.tallies[k];
  return t.have >= t.total;
}

/** The item list and wardrobe together, 0-1. */
function compendium(c: Omit<Collection, "titles">): number {
  const { items, wardrobe } = c.tallies;
  return (items.have + wardrobe.have) / (items.total + wardrobe.total);
}

/** The collection of the slot the title resumes, or null when there is none. */
export function readCollection(save: Uint8Array): Collection | null {
  const o = resumeSlot(save);
  if (o === null) return null;
  const v = new DataView(save.buffer, save.byteOffset, save.byteLength);
  const bit = (at: number, n: number) => ((save[o + at + (n >> 3)] ?? 0) >> (n & 7)) & 1;
  const count = (from: number, to: number, has: (i: number) => boolean) => {
    let n = 0;
    for (let i = from; i < to; i++) if (has(i)) n++;
    return n;
  };
  const defeated = (i: number) => (v.getUint32(o + MONSTERS + 4 * i, true) & 0x3ff) > 0;

  const hero = o + CHARACTERS + CHARACTER * (save[o + STANDBY] ?? 0);
  const mastered: number[] = [];
  for (let voc = 1; voc <= 12; voc++)
    // Level 99, or revoked (the Abbey takes only a level 99 back to 1).
    if (save[hero + 2 + voc] === 99 || (save[hero + 15 + voc] ?? 0) > 0) mastered.push(voc);

  const records = v.getUint32(o + RECORDS + 0x0c, true);
  const tally = (k: Category, have: number): Tally => ({ have: Math.min(have, TOTALS[k]), total: TOTALS[k] });
  const maps = mapRecords(save).flatMap((r) => readMap(r) ?? []);

  const c: Omit<Collection, "titles"> = {
    v: COLLECTION_VERSION,
    storyCleared: v.getUint16(o + RECORDS + 0x90, true) > 0 || (save[o + RECORDS + 0x92] ?? 0) > 0,
    mastered,
    tallies: {
      bestiary: tally(
        "bestiary",
        count(0, TOTALS.bestiary, (i) => defeated(i)),
      ),
      items: tally(
        "items",
        count(945, 945 + TOTALS.items, (n) => bit(FLAGS, OBTAINED + n) === 1),
      ),
      wardrobe: tally(
        "wardrobe",
        count(1, 1 + TOTALS.wardrobe, (n) => bit(FLAGS, OBTAINED + n) === 1),
      ),
      alchemy: tally(
        "alchemy",
        count(0, RECIPE_SLOTS, (i) => (v.getUint16(o + RECIPES + 2 * i, true) & 2) !== 0),
      ),
      quests: tally(
        "quests",
        count(0, 204, (n) => bit(QUESTS, n) === 1),
      ),
      accolades: tally(
        "accolades",
        count(0, 480, (n) => bit(ACCOLADES, n) === 1),
      ),
      legacy: tally(
        "legacy",
        count(LEGACY_FIRST, LEGACY_FIRST + 13, (i) => defeated(i)),
      ),
      vocations: tally("vocations", mastered.length),
    },
    grottos: { cleared: (records >>> 14) & 0x3fff, deepest: records & 0x7f },
    maps,
  };
  return { ...c, titles: TITLES.filter((t) => t.test(c)).map((t) => t.id) };
}

/** The title a save's Hero shows (its best), or null: what the game page puts on the Hero's card. */
export const heroTitle = (save: Uint8Array | null): TitleId | null =>
  (save && readCollection(save)?.titles[0]) ?? null;

/** The Collection as the Hero list keeps it: the three best maps instead of all of them. */
export function summarizeCollection(c: Collection): CollectionSummary {
  const best = [...c.maps].sort(byBest).slice(0, 3);
  return {
    ...c,
    maps: {
      held: c.maps.length,
      cleared: c.maps.filter((m) => m.state === "cleared").length,
      legacy: c.maps.filter((m) => m.kind === "legacy").length,
      best,
    },
  };
}

/** The best maps first: highest level, a legacy boss's before a regular one of the same level. */
export const byBest = (a: TreasureMap, b: TreasureMap) =>
  b.level - a.level || (a.kind === b.kind ? 0 : a.kind === "legacy" ? -1 : 1);

/** The raw 28-byte entries of the map list in the slot the title resumes (none without one). */
export function mapRecords(save: Uint8Array): Uint8Array[] {
  const o = resumeSlot(save);
  if (o === null) return [];
  const held = Math.min(save[o + MAP_COUNT] ?? 0, MAP_MAX);
  return Array.from({ length: held }, (_, i) =>
    save.subarray(o + MAPS + MAP_SIZE * i, o + MAPS + MAP_SIZE * (i + 1)),
  );
}

const STATES = { 1: "undiscovered", 2: "discovered", 4: "cleared" } as const;

/** One 28-byte map entry, or null for one the game couldn't have made. */
export function readMap(m: Uint8Array): TreasureMap | null {
  const kind = ((m[0] ?? 0) >> 3) & 3;
  const state = STATES[((m[0] ?? 0) & 7) as keyof typeof STATES];
  const location = m[21] ?? 0;
  const quality = m[23] ?? 0;
  const seed = (m[26] ?? 0) | ((m[27] ?? 0) << 8);
  if (!state || location < 1 || location > 150) return null;
  const names = { discoveredBy: gameText(m.subarray(1, 11)), clearedBy: gameText(m.subarray(11, 21)) };
  if (kind === 1 && quality >= 2 && quality <= 248) {
    const { name, level, boss } = rollGrotto(seed, quality);
    return { kind: "regular", state, name, level, location, quality, seed, boss, ...names };
  }
  const boss = LEGACY_BOSSES[quality - 1];
  const level = m[24] ?? 0;
  if (kind === 2 && boss && level >= 1 && level <= 99)
    return {
      kind: "legacy",
      state,
      name: `${boss}'s Map`,
      level,
      location,
      quality: null,
      seed: null,
      boss: quality,
      ...names,
    };
  return null;
}

/**
 * A name as the game writes it (10 bytes, 0-terminated): 0-9 from 8, A-Z
 * from 18, a-z from 44 (as save.ts reads the Hero's); null when empty.
 */
function gameText(bytes: Uint8Array): string | null {
  let s = "";
  for (const c of bytes) {
    if (c === 0) break;
    s +=
      c >= 44 && c < 70
        ? String.fromCharCode(97 + c - 44)
        : c >= 18 && c < 44
          ? String.fromCharCode(65 + c - 18)
          : c >= 8 && c < 18
            ? String(c - 8)
            : "?";
  }
  return s || null;
}

// The cartridge's treasure map tables (data/tmap: tdata_en.pac, read as
// dqix-decomp's TreasureMapLanguageDataOffsets lays it out). A range row is
// [from, to, low, high]: for a value in from..to, a roll in low..high.
const ENVIRONS = [30, 40, 10, 10, 10]; // the chance in 100 of environs 1-5
type Rows = readonly (readonly [number, number, number, number])[];
const FLOORS: Rows = [
  [2, 55, 2, 4],
  [56, 75, 4, 6],
  [76, 100, 6, 10],
  [101, 120, 8, 12],
  [121, 140, 10, 14],
  [141, 180, 10, 16],
  [181, 200, 11, 16],
  [201, 220, 12, 16],
  [221, 248, 14, 16],
];
const MONSTER_RANKS: Rows = [
  [2, 55, 1, 3],
  [56, 75, 2, 4],
  [76, 100, 3, 5],
  [101, 140, 4, 6],
  [141, 180, 5, 7],
  [181, 200, 6, 9],
  [201, 220, 8, 9],
  [221, 248, 9, 9],
];
const BOSSES: Rows = [
  [2, 60, 1, 3],
  [61, 80, 2, 5],
  [81, 100, 3, 7],
  [101, 120, 4, 7],
  [121, 140, 5, 9],
  [141, 160, 6, 9],
  [161, 180, 7, 10],
  [181, 200, 8, 12],
  [201, 248, 1, 12],
];
const BOSS_WEIGHTS = [100, 100, 75, 75, 50, 50, 30, 20, 20, 20, 10, 10]; // bosses 1-12
const PREFIXES_BY_RANK: Rows = [
  [1, 2, 1, 5],
  [3, 4, 4, 8],
  [5, 6, 7, 12],
  [7, 8, 7, 16],
  [9, 9, 12, 16],
];
const SUFFIXES_BY_BOSS: Rows = [
  [1, 3, 1, 6],
  [4, 6, 4, 9],
  [7, 9, 7, 12],
  [10, 12, 10, 16],
];
const LOCALES_BY_FLOORS: Rows = [
  [2, 3, 1, 2],
  [4, 5, 1, 3],
  [6, 7, 1, 4],
  [8, 9, 2, 5],
  [10, 11, 2, 6],
  [12, 13, 3, 7],
  [14, 15, 4, 8],
  [16, 16, 6, 8],
];
const PREFIXES =
  "Clay Rock Granite Basalt Graphite Iron Copper Bronze Steel Silver Gold Platinum Ruby Emerald Sapphire Diamond".split(
    " ",
  );
const SUFFIXES =
  "Joy Bliss Glee Doubt Woe Dolour Regret Bane Fear Dread Hurt Gloom Doom Evil Ruin Death".split(" ");
/** Locale names by locale 1-8, then environ 1-5 (caves, ruins, ice, water, fire). */
const LOCALES = [
  "Cave Tunnel Cave Cave Cave",
  "Mine Mine Crevasse Marsh Mine",
  "Lair Lair Icepit Lake Crater",
  "Path Path Snowhall Moor Dungeon",
  "Crypt Crypt Crypt Crypt Crypt",
  "Nest Ruins Tundra Waterway Nest",
  "World World World World World",
  "Abyss Maze Glacier Chasm Void",
].map((r) => r.split(" "));
const LEGACY_BOSSES =
  "Dragonlord Malroth Baramos Zoma Psaro Estark Nimzo Murdaw Mortamor Nokturnus Orgodemir Dhoulmagus Rhapthorne".split(
    " ",
  );

/**
 * A regular map's name, level and boss (1-12), as the game rolls them from
 * its seed and quality: its rand() (the C library's LCG) seeded with the
 * map's seed, then one draw per step in Populate's order.
 */
export function rollGrotto(seed: number, quality: number): { name: string; level: number; boss: number } {
  let x = seed >>> 0;
  const rand = () => {
    x = (Math.imul(x, 1103515245) + 12345) >>> 0;
    return (x >>> 16) & 0x7fff;
  };
  const roll = (rows: Rows, value: number) => {
    const r = rows.find(([from, to]) => from <= value && value <= to);
    return r ? r[2] + (rand() % (r[3] - r[2] + 1)) : 0;
  };
  for (let i = 0; i < 12; i++) rand(); // GenerateUnknownData: 12 draws, none of which can hit
  const e = rand() % 100;
  let environ = 0;
  for (let i = 0, sum = 0; i < ENVIRONS.length && !environ; i++) {
    sum += ENVIRONS[i] ?? 0;
    if (e < sum) environ = i + 1;
  }
  const floors = roll(FLOORS, quality);
  const rank = roll(MONSTER_RANKS, quality);
  let boss = 0;
  const b = BOSSES.find(([from, to]) => from <= quality && quality <= to);
  if (b) {
    const weights = BOSS_WEIGHTS.slice(b[2] - 1, b[3]);
    let w = rand() % weights.reduce((a, n) => a + n, 0);
    let i = 0;
    while (w >= (weights[i] ?? Infinity)) w -= weights[i++] ?? 0;
    boss = b[2] + i;
  }
  for (let i = 0; i < 12; i++) rand(); // GenerateUnusedChestRanks
  const prefix = roll(PREFIXES_BY_RANK, rank);
  const suffix = roll(SUFFIXES_BY_BOSS, boss);
  const locale = roll(LOCALES_BY_FLOORS, floors);
  const level = Math.min(99, Math.max(1, (rand() % 11) - 5 + (floors + rank + boss - 4) * 3));
  const place = LOCALES[locale - 1]?.[environ - 1];
  return { name: `${PREFIXES[prefix - 1]} ${place} of ${SUFFIXES[suffix - 1]}`, level, boss };
}
