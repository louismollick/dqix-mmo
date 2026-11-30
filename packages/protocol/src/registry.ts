/**
 * The treasure-map registry: every map seen in a stored save, how rare it
 * is, the first verified Hero to discover it and who has cleared it
 * (apps/server/src/registry.ts keeps it; the site's registry page reads it).
 *
 *   GET /api/registry?tier=&q=&min=   the maps (RegistryEntry[]), rarest and highest first
 *
 * A map's identity: a regular map's (quality, seed), which make its grotto
 * (rollGrotto; where it is buried is the copy's, not the grotto's); a legacy
 * map's boss and level (the game raises the level as it is beaten, so each
 * level is a map of its own).
 */
import { z } from "zod";
import { readMap, type TreasureMap } from "./collection";

/** A map's identity in the registry: "g<quality>-<seed>" or "l<boss>-<level>". */
export const mapKey = (m: TreasureMap): string =>
  m.kind === "regular" ? `g${m.quality}-${m.seed}` : `l${m.boss}-${m.level}`;

/**
 * Rarity tiers, rarest first: a map is in the first whose test it passes.
 * Bosses 11 and 12 are the two a grotto rolls least often (weight 10 of
 * 560, rollGrotto), and a level 99 grotto has one of them. Announced tiers
 * are told to everyone online when a verified Hero discovers or first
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
export const TierId = z.enum(TIERS.map((t) => t.id) as [TierId, ...TierId[]]);

/** The tier a map is in. */
export const tierOf = (m: Pick<TreasureMap, "kind" | "level" | "boss">) =>
  (TIERS.find((t) => t.test(m)) ?? TIERS[TIERS.length - 1]) as (typeof TIERS)[number];

/** The Hero a stored save belongs to, as the registry credits it. */
export interface Holder {
  player: string;
  hero: string;
  name: string;
  /** HeroRow.verified when the save was stored. */
  verified: boolean;
}

/** One map of a stored save, as the registry takes it. */
export interface Sighting {
  key: string;
  map: TreasureMap;
  /**
   * The Hero holds it nameless (verified): as a grotto's boss or a quest
   * hands a map out. Canvassing only passes on cleared maps, which carry
   * their finder's name, so a map held nameless first is the Hero's own.
   */
  fresh: boolean;
  /**
   * The Hero discovered this map: verified, and the map's own discoveredBy
   * is them. It earns credit only if they held it fresh before (the
   * registry keeps that), never for a copy canvassed to a namesake.
   */
  discovers: boolean;
  /** The Hero cleared their copy (a canvassed copy arrives undiscovered, so it is their own clear). */
  clears: boolean;
}

/**
 * What a stored save's maps tell the registry, one per map identity. Only
 * a verified Hero can be credited with a discovery; whether it held the
 * map fresh before and is the first is the registry's call (the order
 * maps appear in verified saves).
 */
export function sightings(holder: Pick<Holder, "name" | "verified">, maps: TreasureMap[]): Sighting[] {
  const seen = new Map<string, Sighting>();
  for (const map of maps) {
    const key = mapKey(map);
    const s: Sighting = {
      key,
      map,
      fresh: holder.verified && map.discoveredBy === null,
      // A legacy map's level rises on a copy that already carries its finder's name, so it is never
      // held nameless at the level it is filed under: legacy maps are credited by their clears.
      discovers:
        holder.verified &&
        map.kind === "regular" &&
        map.state !== "undiscovered" &&
        map.discoveredBy === holder.name,
      clears: map.state === "cleared",
    };
    const had = seen.get(key);
    seen.set(
      key,
      had
        ? {
            ...had,
            map: had.map.discoveredBy ? had.map : map, // (the copy with its finder's name)
            fresh: had.fresh || s.fresh,
            discovers: had.discovers || s.discovers,
            clears: had.clears || s.clears,
          }
        : s,
    );
  }
  return [...seen.values()];
}

/** A Hero on the registry page: the PlayerId and Hero id lead to its collection. */
export type RegistryHero = {
  player: string;
  hero: string;
  name: string;
  /** Unix ms. */
  at: number;
};

export interface RegistryEntry {
  key: string;
  kind: TreasureMap["kind"];
  name: string;
  level: number;
  tier: TierId;
  /** Where the first copy seen is buried. */
  location: number;
  /** The name the first copy seen carries as its discoverer (anyone's: unverified saves count here). */
  foundBy: string | null;
  /** The first verified Hero to discover it, or null. */
  discoverer: RegistryHero | null;
  /** Verified Heroes who cleared it, first first (the first few). */
  clearers: RegistryHero[];
  /** Every Hero who cleared it, verified or not. */
  clears: number;
  /** When it was first seen (Unix ms). */
  seen: number;
}

export const REGISTRY_PATH = "/api/registry";
/** Rows the registry page gets at most. */
export const REGISTRY_PAGE = 200;

/** The registry page's filters, as query parameters. */
export const RegistryQuery = z.object({
  tier: TierId.optional().catch(undefined),
  /** Part of the name, any case. */
  q: z.string().trim().max(40).optional().catch(undefined),
  /** The lowest level. */
  min: z.coerce.number().int().min(1).max(99).optional().catch(undefined),
});
export type RegistryQuery = z.infer<typeof RegistryQuery>;

/** Where a guest card's treasure map is (Canvassing, engine/runtime/canvass.c): 28 bytes, flagged at byte 11. */
const CARD_MAP = 80;
const MAP_SIZE = 28;
const HOLDS_MAP = 0x80;

/** A map entry as Canvassing hands it on: undiscovered again (canvass.c map_reset). */
const shared = (m: Uint8Array) => {
  const out = new Uint8Array(m);
  out[0] = ((out[0] ?? 0) & 0xd8) | 1;
  return out;
};

/** The guest card carries a treasure map. */
export const cardHoldsMap = (card: Uint8Array) => ((card[11] ?? 0) & HOLDS_MAP) !== 0;

/**
 * A guest card with its treasure map checked against the maps the sender
 * holds (their stored save's, mapRecords): kept if it is one of their
 * cleared maps as Canvassing shares it, else dropped (the card stays, as
 * the engine's card_ok does with a map it couldn't have made). The same
 * array when there is nothing to change.
 */
export function checkCardMap(card: Uint8Array, held: Uint8Array[]): Uint8Array {
  if (!cardHoldsMap(card)) return card;
  const map = card.subarray(CARD_MAP, CARD_MAP + MAP_SIZE);
  const ok = held.some((m) => readMap(m)?.state === "cleared" && shared(m).every((b, i) => b === map[i]));
  if (ok) return card;
  const out = new Uint8Array(card);
  out[11] = (out[11] ?? 0) & ~HOLDS_MAP;
  out.fill(0, CARD_MAP, CARD_MAP + MAP_SIZE);
  return out;
}
