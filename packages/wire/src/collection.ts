/** Only progress and map identifiers cross the network. The browser resolves
 * names, levels and rarity with the tables in its local ROM. */
/** How many of a list the Hero has. */
export interface Tally {
  have: number;
  total: number;
}

export interface TreasureMap {
  /** A regular grotto's map, or a legacy boss's. */
  kind: "regular" | "legacy";
  state: "undiscovered" | "discovered" | "cleared";
  /** Only legacy maps store their boss and level. */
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

/** The best maps first: highest level, a legacy boss's before a regular one of the same level. */
export const byBest = (a: TreasureMap, b: TreasureMap) =>
  b.level - a.level || (a.kind === b.kind ? 0 : a.kind === "legacy" ? -1 : 1);

export type HeroCollection = {
  hero: { name: string; level: number; vocation: number };
  collection: Collection;
};
export type RegistryRow = {
  key: string;
  map: TreasureMap;
  discoverer: string | null;
  clearers: string[];
  clears: number;
};
/** A map's identity in the registry: "g<quality>-<seed>" or "l<boss>-<level>". */
export const mapKey = (m: TreasureMap): string =>
  m.kind === "regular" ? `g${m.quality}-${m.seed}` : `l${m.boss}-${m.level}`;

/**
 * Rarity tiers, rarest first: a map is in the first whose test it passes.
 * Bosses 11 and 12 are the two a grotto rolls least often (weight 10 of
 * 560, rollGrotto), and a level 99 grotto has one of them. Announced tiers
 * are told to everyone online when a Hero discovers or first
 * clears such a map. The registry stores each map's tier by its index
 * here: changing the list means recomputing the stored ones.
 */
export const TIERS = [
  { id: "legendary", name: "Legendary", how: "Level 99", announce: true, test: (m) => m.level >= 99 },
  {
    id: "rare",
    name: "Rare",
    how: "Level 90 and up, or a grotto with one of its two rarest bosses",
    announce: true,
    test: (m) => m.level >= 90 || (m.kind === "regular" && m.boss >= 11),
  },
  { id: "uncommon", name: "Uncommon", how: "Level 60 and up", announce: false, test: (m) => m.level >= 60 },
  { id: "common", name: "Common", how: "The rest", announce: false, test: () => true },
] as const satisfies readonly {
  id: string;
  name: string;
  how: string;
  announce: boolean;
  test: (m: Pick<TreasureMap, "kind" | "level" | "boss">) => boolean;
}[];

export type TierId = (typeof TIERS)[number]["id"];
/** The tier a map is in. */
export const tierOf = (m: Pick<TreasureMap, "kind" | "level" | "boss">) =>
  (TIERS.find((t) => t.test(m)) ?? TIERS[TIERS.length - 1]) as (typeof TIERS)[number];

export const REGISTRY_PAGE = 200;
