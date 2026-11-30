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
 */
import type { HeroSummary } from "./save";

/** Heroes per account (PokeMMO-style character slots). */
export const MAX_HEROES = 4;

export interface HeroRow {
  id: string;
  /** Unix ms. `updated` is the last stored save (null: never saved). */
  created: number;
  updated: number | null;
  /** From the slot the title resumes (null before the first save). */
  summary: HeroSummary | null;
}

export const HEROES_PATH = "/api/heroes";
export const heroPath = (id: string, what: "" | "/open" | "/save" = "") => `${HEROES_PATH}/${id}${what}`;
/** A Hero id, as the server makes them (crypto.randomUUID). */
export const HERO_ID = /^[0-9a-f-]{36}$/;
/** The header carrying a lease. */
export const LEASE_HEADER = "X-Lease";
