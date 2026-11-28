import { unzipSync } from "fflate";

/** The game built from the player's ROM: the engine and the code taken out of the ROM. */
export interface GameBuild {
  engineUrl: string;
  extract: ReadonlyMap<string, Uint8Array>;
}

/**
 * Finds the game build.
 *
 * For now this is a local developer build in /game (made by
 * scripts/build-engine-web.sh, never committed or deployed). Building it in
 * the browser from the player's ROM replaces this once that pipeline exists.
 */
export async function loadGameBuild(): Promise<
  { ok: true; build: GameBuild } | { ok: false; reason: string }
> {
  const res = await fetch("/game/extract.zip");
  if (!res.ok || res.headers.get("content-type")?.includes("text/html")) {
    return { ok: false, reason: "No game build yet. Run scripts/build-engine-web.sh with your ROM." };
  }
  const files = unzipSync(new Uint8Array(await res.arrayBuffer()));
  const extract = new Map(Object.entries(files).filter(([path]) => !path.endsWith("/")));
  return { ok: true, build: { engineUrl: "/game/dqix.js", extract } };
}
