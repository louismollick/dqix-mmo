/**
 * The Heroes API: each account's Heroes and their saves, on the server
 * (apps/server/src/account.ts). Plain HTTP with the same sign-in as the
 * rooms (`token`, or `anon` without accounts).
 *
 *   GET    /api/heroes               the list (HeroRow[])
 *   POST   /api/heroes               a new Hero (HeroRow); body: a .sav to import, or nothing for a new game
 *   POST   /api/heroes/:id/open      play it here: its save (204: a new game) and a lease (X-Lease)
 *   PUT    /api/heroes/:id/save      body: the save, X-Lease: the lease (409: opened on another device since)
 *   GET    /api/heroes/:id/save      download its save (204: none yet)
 *   DELETE /api/heroes/:id
 *   GET    /api/collections/:player/:id   a Hero's collection (HeroCollection): anyone's, by the
 *                                         PlayerId and Hero id on their Hero card, or `me` for ours
 */
import type { Collection, CollectionSummary } from "./collection";
import type { HeroSummary } from "./save";

/** Heroes per account (PokeMMO-style character slots). */
export const MAX_HEROES = 4;

/**
 * Where a Hero's stored save came from: the server's own copy of the game
 * ("shadow": a solo session or a Visit it checked,
 * docs/adr/0006-server-shadow.md), a Visit ("visit": its page's own on a
 * server without a shadow, or the server's copy's on a Visit with a Hero
 * that wasn't verified), the player's page on a server without a shadow, or
 * an imported .sav. Only "shadow" saves keep a Hero verified.
 */
export type SaveSource = "shadow" | "visit" | "page" | "import";

export interface HeroRow {
  id: string;
  /** Unix ms. `updated` is the last stored save (null: never saved). */
  created: number;
  updated: number | null;
  /** From the slot the title resumes (null before the first save). */
  summary: HeroSummary | null;
  /** What it has collected (collection.ts), from the same save. */
  collection: CollectionSummary | null;
  /** Where the stored save came from (null: none yet). */
  source: SaveSource | null;
  /**
   * Every save this Hero ever had came from the server's copy (a new game
   * played only shadowed, solo or on Visits): what it holds was all earned
   * under the shadow. An import, a page's own save or a Visit with a Hero
   * that wasn't verified ends that for good.
   */
  verified: boolean;
}

/** A Hero's collection page: who, and everything their save holds. */
export interface HeroCollection {
  hero: Pick<HeroSummary, "name" | "vocation" | "level">;
  collection: Collection;
}

export const HEROES_PATH = "/api/heroes";
export const heroPath = (id: string, what: "" | "/open" | "/save" = "") => `${HEROES_PATH}/${id}${what}`;
/** `player`: a PlayerId, or "me". */
export const collectionPath = (player: string, id: string) => `/api/collections/${player}/${id}`;
/** The header carrying a lease. */
export const LEASE_HEADER = "X-Lease";
