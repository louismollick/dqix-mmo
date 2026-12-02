/**
 * The Heroes API: each account's Heroes and their saves, on the server
 * (apps/server/src/account.ts). Plain HTTP with the same sign-in as the
 * rooms (`token`, or `anon` without accounts).
 *
 *   GET    /api/heroes               the list (HeroRow[])
 *   POST   /api/heroes               a new Hero (HeroRow): always a new game
 *   POST   /api/heroes/:id/open      play it here: its save (204: a new game) and a lease (X-Lease)
 *   PUT    /api/heroes/:id/save      body: the save, X-Lease: the lease (409: opened on another device since)
 *   GET    /api/heroes/:id/save      download its save (204: none yet)
 *   PUT    /api/heroes/:id/portrait  body: a JPEG of the Hero as last seen (PORTRAIT_MAX), X-Lease: the lease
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
 * ("shadow": a solo session or a Visit, docs/adr/0006-server-shadow.md), or
 * the player's page on a server without a shadow (local dev). The deployed
 * server always has one, so its saves are all the shadow's.
 */
export type SaveSource = "shadow" | "page";

export interface HeroRow {
  id: string;
  /** Unix ms. `updated` is the last stored save (null: never saved). */
  created: number;
  updated: number | null;
  /** From the slot the title resumes (null before the first save). */
  summary: HeroSummary | null;
  /** What it has collected (collection.ts), from the same save. */
  collection: CollectionSummary | null;
  /** Where the stored save came from (null: none yet, a backup the admin put back, or an old Visit's). */
  source: SaveSource | null;
  /** The Hero as last seen playing, in their outfit (a JPEG data URL), or null before one was taken. */
  portrait: string | null;
}

/** A portrait's size (pixels, 3:4) and its largest upload (bytes). */
export const PORTRAIT = { width: 96, height: 128 } as const;
export const PORTRAIT_MAX = 32 * 1024;

/** A Hero's collection page: who, and everything their save holds. */
export interface HeroCollection {
  hero: Pick<HeroSummary, "name" | "vocation" | "level">;
  collection: Collection;
}

export const HEROES_PATH = "/api/heroes";
export const heroPath = (id: string, what: "" | "/open" | "/save" | "/portrait" = "") =>
  `${HEROES_PATH}/${id}${what}`;
/** `player`: a PlayerId, or "me". */
export const collectionPath = (player: string, id: string) => `/api/collections/${player}/${id}`;
/** The header carrying a lease. */
export const LEASE_HEADER = "X-Lease";
