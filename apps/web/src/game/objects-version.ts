/**
 * The version of what a toolchain bundle compiles the game's objects with:
 * a hash of every bundle file except the ones only the link reads. Two
 * bundles with the same objects version compile the same objects from the
 * same ROM, so a browser that kept them only links them again with the new
 * runtime (game/build.ts) instead of building the game from the ROM.
 *
 * Run on the bundle as it is staged (scripts/build-toolchain-bundle.sh),
 * before sdk/ is zipped and with the big files brotli'd (<file>.br). A file
 * added to the bundle is in the hash unless it's listed here: forgetting one
 * here costs a rebuild, while a file missing from the hash could relink
 * objects a full build wouldn't make.
 */
import { createHash } from "node:crypto";
import { readdirSync, readFileSync, statSync } from "node:fs";
import { join } from "node:path";

/** What only the link reads (paths in the staged bundle). */
const LINK_ONLY =
  /^(lld\.wasm(\.br)?|dqix\.js(\.br)?|engine-version|objects-version|fonts\/.*|sdk\/link\/.*|sdk\/link\.rsp)$/;

export function objectsVersion(stage: string): string {
  const files: string[] = [];
  const walk = (rel: string) => {
    for (const name of readdirSync(join(stage, rel)).sort()) {
      const path = rel ? `${rel}/${name}` : name;
      if (statSync(join(stage, path)).isDirectory()) walk(path);
      else if (!LINK_ONLY.test(path)) files.push(path);
    }
  };
  walk("");
  const hash = createHash("sha256");
  for (const f of files)
    hash
      .update(f)
      .update("\0")
      .update(readFileSync(join(stage, f)))
      .update("\0");
  return hash.digest("hex").slice(0, 16);
}
