/**
 * The engine's version as both copies of a game see it: a hash of the
 * engine's source the game is built from (the same paths the shadow's image
 * copies, apps/shadow/Dockerfile). The page's build (apps/web/vite.config.ts)
 * bakes it in and sends it with ShadowStart; the shadow host computes it from
 * the source it builds with. Two different engines can compute two different
 * games, so a session whose versions differ isn't checked at all (an error,
 * never a catch).
 */
import { createHash } from "node:crypto";
import { readdirSync, readFileSync, statSync } from "node:fs";
import { join } from "node:path";

export const ENGINE_SOURCES = [
  "build.mk",
  "hle.txt",
  "hle7.txt",
  "interpret.txt",
  "patches.txt",
  "tags.txt",
  "wrap.txt",
  "runtime",
  "recomp",
  "tools",
  "config",
  "third_party/libslirp",
];

/** What the image doesn't have (.dockerignore) or Python leaves behind: never part of the version. */
const SKIP = /^(\..*|__pycache__|node_modules|.*\.(nds|sav|pyc))$/;

/**
 * Whether a change to `file` (an absolute path) is to one of `watched` (files
 * or folders) and not to something engineVersion skips. Only the part below
 * the watched entry counts: a checkout may be in a dot folder itself
 * (~/.t3/worktrees/...). vite.config.ts restarts the dev server on these.
 */
export function watchedChange(watched: string[], file: string): boolean {
  const w = watched.find((w) => file === w || file.startsWith(`${w}/`));
  return (
    w !== undefined &&
    !file
      .slice(w.length)
      .split("/")
      .some((name) => SKIP.test(name))
  );
}

export function engineVersion(engine: string): string {
  const hash = createHash("sha256");
  const walk = (rel: string) => {
    const path = join(engine, rel);
    if (statSync(path).isDirectory()) {
      for (const name of readdirSync(path).sort()) if (!SKIP.test(name)) walk(join(rel, name));
    } else hash.update(rel).update("\0").update(readFileSync(path)).update("\0");
  };
  for (const p of ENGINE_SOURCES) walk(p);
  return hash.digest("hex").slice(0, 16);
}
