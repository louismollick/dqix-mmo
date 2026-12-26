import type { Database } from "bun:sqlite";
import { existsSync } from "node:fs";
import { delimiter, join, resolve } from "node:path";
import type { Program } from "./console.ts";
import { Game } from "./game.ts";
import { Visit } from "./visit.ts";

export type Release = { program: Program; Game: typeof Game; Visit: typeof Visit };

// Only the operator supplies these trusted, read-only release directories.
// A database row can select a digest, never an import path. Keep the game,
// journal replay and party implementation together across a build change.
export async function previousReleases(rom: string, paths = process.env.DQIX_PREVIOUS) {
  const releases = new Map<string, Release>();
  for (const root of paths?.split(delimiter).filter(Boolean) ?? []) {
    const src = resolve(root, "server/src");
    const { loadProgram }: typeof import("./console.ts") = await import(join(src, "console.ts"));
    const games: typeof import("./game.ts") = await import(join(src, "game.ts"));
    const visits: typeof import("./visit.ts") = await import(join(src, "visit.ts"));
    const shop = join(root, "local/shop.json");
    const program = loadProgram(rom, existsSync(shop) ? shop : "", join(root, "game/build"));
    releases.set(program.version, { program, Game: games.Game, Visit: visits.Visit });
  }
  return releases;
}

export function releaseFor(
  db: Database,
  hero: string,
  current: Program,
  previous?: ReadonlyMap<string, Release>,
): Release {
  const row = db.query<{ version: string }, [string]>("SELECT version FROM games WHERE hero=?").get(hero);
  if (!row || row.version === current.version) return { program: current, Game, Visit };
  const old = previous?.get(row.version);
  if (!old || old.program.version !== row.version)
    throw new Error(`Missing previous game build ${row.version}`);
  return old;
}
