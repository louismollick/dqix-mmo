/**
 * Does Enhanced still draw the same pictures as main? layout.ts's
 * screenshots, taken in a checkout of REF (its own layout.ts, stack and
 * toolchain bundle) and in this one, then put side by side by compare.ts,
 * which fails the run when a picture differs beyond the noise (MAX), is of
 * another size, or is on one side only. Only frame-locked shots count: the
 * game is held at a set frame for each; the Classic switch and context-loss
 * shots (layout.ts switches()) are taken while it runs, so they're left out
 * (layout.ts still checks what they show). No stored pictures: REF's are
 * taken again each time, on this machine's Chrome and GPU.
 *
 *   bun e2e/pictures.ts <rom.nds> <qr.sav> <field.sav> <pavo.sav> [--ref REF] [--only SIZES] [--runs NAMES]
 *
 *   saves     layout.ts's three (its header: make-test-save.ts --place qr,
 *             --place stornway-field, --place qr --party 1)
 *   --ref     the commit to compare with (default origin/main, fetched first)
 *   --only, --runs   passed to layout.ts on both sides
 *
 * REF's checkout is build/ref (e2e/ref.ts, as bench's --ref: kept between
 * runs, its toolchain bundle and shadow's game built when REF's change; the
 * first run builds them, some minutes). This checkout's bundle is built too
 * when older than engine/ or its recipe (ref.ts). The pictures go to engine/build/pictures/shots-{ref,tree},
 * the sheet to engine/build/pictures/compare.png (and .html): look at it
 * whatever the verdict. REF's browser profiles are apart from this tree's
 * (E2E_PROFILES/ref), so neither rebuilds the game in its tab for the other.
 * A change to layout.ts's runs or shots differs from REF's by design. One
 * run at a time per checkout (ref.ts's lock), and no other layout.ts run in
 * this one meanwhile (it writes the same screenshots). Both sides build the
 * game in the tab from their bundle (PREBUILT is ignored). Headless unless
 * E2E_HEADED=1 (player.ts).
 */
import { spawnSync } from "node:child_process";
import {
  copyFileSync,
  existsSync,
  mkdirSync,
  readdirSync,
  readFileSync,
  rmSync,
  statSync,
  writeFileSync,
} from "node:fs";
import { homedir } from "node:os";
import { join, resolve } from "node:path";
import { parseArgs } from "node:util";
import { bundleEngine, engineOf, recipe, refCheckout } from "./ref";

/**
 * The share of a picture's pixels (%, compare.ts --max) that may differ: none.
 * Measured on the owner's Mac (Chrome, Apple GPU, Dec 2026): main against
 * itself, three runs (93, 114 and 114 frame-locked pictures), not one pixel
 * moved past compare.ts's 24 of 255. Real bugs are small: a re-broken #77
 * (letters over the 3D drawn black) changed 0.03-0.04% of 8 pictures, and
 * #89's fix 0.026% of one and a few pixels of 7 others, so any allowance
 * would let some through. If a machine shows noise here (main against
 * itself, again), measure it and raise this above it.
 */
const MAX = 0;
/** layout.ts's shots taken while the game runs (switches()): their timing differs run to run. */
const UNTIMED = /-720p-(classic|context-lost)\.png$/;

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    ref: { type: "string", default: "origin/main" },
    only: { type: "string" },
    runs: { type: "string" },
  },
});
if (positionals.length !== 4)
  throw new Error(
    "usage: bun e2e/pictures.ts <rom.nds> <qr.sav> <field.sav> <pavo.sav> [--ref REF] [--only SIZES] [--runs NAMES]",
  );
const files = positionals.map((f) => resolve(f)); // (layout.ts runs in REF's checkout too)
const layoutArgs = [
  ...files,
  ...(opt.only ? ["--only", opt.only] : []),
  ...(opt.runs ? ["--runs", opt.runs] : []),
];

const WEB = join(import.meta.dirname, "..");
const ROOT = join(WEB, "../..");
const OUT = join(ROOT, "engine/build/pictures");

const t = (ms: number) => `${(ms / 1000).toFixed(0)} s`;
/** Runs a command to its end, its output shown: whether it succeeded. */
function run(cmd: string, args: string[], cwd: string, env: Record<string, string> = {}): boolean {
  return spawnSync(cmd, args, { cwd, stdio: "inherit", env: { ...process.env, ...env } }).status === 0;
}
const times: string[] = [];
async function timed<T>(what: string, f: () => T | Promise<T>): Promise<T> {
  const t0 = Date.now();
  try {
    return await f();
  } finally {
    times.push(`${what} ${t(Date.now() - t0)}`);
  }
}

const ref = await timed("REF's checkout", () => refCheckout(ROOT, opt.ref));
console.log(`${opt.ref} (${ref.commit}) vs this tree`);
// (older than engine/'s source or its recipe: as all.ts's)
await timed("this tree's bundle", () => {
  const stamp = join(ROOT, "build/toolchain/recipe");
  const stamped = existsSync(stamp) ? readFileSync(stamp, "utf8").trim() : "";
  if (bundleEngine(ROOT) === engineOf(ROOT) && stamped === recipe(ROOT)) return;
  if (!run("scripts/build-toolchain-bundle.sh", [], ROOT))
    throw new Error("building this checkout's toolchain bundle");
  writeFileSync(stamp, `${recipe(ROOT)}\n`);
});

/**
 * layout.ts in `checkout` (through its run.ts: a stack of its own), its
 * frame-locked screenshots copied to OUT/<side>: whether it passed. What it
 * took before failing is kept too, for the sheet.
 */
async function layout(side: "ref" | "tree", checkout: string, env: Record<string, string> = {}) {
  const web = join(checkout, "apps/web");
  const t0 = Date.now() - 1000; // (a file's mtime may be a little behind the clock)
  const ok = await timed(`${side}'s layout.ts`, () =>
    // (PREBUILT off: neither side has a prebuilt engine of its own source for certain)
    run("bun", ["e2e/run.ts", "layout", ...layoutArgs], web, { PREBUILT: "", ...env }),
  );
  const dir = join(OUT, `shots-${side}`);
  rmSync(dir, { recursive: true, force: true });
  mkdirSync(dir);
  const shots = join(web, "e2e");
  for (const f of readdirSync(shots))
    if (/^layout-.*\.png$/.test(f) && !UNTIMED.test(f) && statSync(join(shots, f)).mtimeMs >= t0)
      copyFileSync(join(shots, f), join(dir, f));
  if (!ok) console.log(`FAIL ${side}'s layout.ts failed`);
  return ok;
}
const profiles = process.env.E2E_PROFILES ?? join(homedir(), ".cache", "dqix-mmo-e2e"); // (player.ts PROFILES)
const refOk = await layout("ref", ref.root, { E2E_PROFILES: join(profiles, "ref") });
const treeOk = await layout("tree", ROOT);
const same = await timed("compare", () =>
  run(
    "bun",
    [
      "e2e/compare.ts",
      join(OUT, "shots-ref"),
      join(OUT, "shots-tree"),
      join(OUT, "compare"),
      "--max",
      String(MAX),
    ],
    WEB,
  ),
);
console.log(times.join(", "));
console.log(`the sheet: ${join(OUT, "compare.png")}`);
const ok = refOk && treeOk && same;
console.log(ok ? `OK the same pictures as ${opt.ref}` : `FAIL pictures differ from ${opt.ref}'s`);
process.exitCode = ok ? 0 : 1;
