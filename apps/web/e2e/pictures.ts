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
 * REF's checkout is a git worktree in engine/build/pictures/checkout, kept for the
 * next run (its toolchain bundle is built again only when REF's engine/
 * changes; the first run builds it, and REF's shadow game, for some minutes).
 * This checkout's bundle is built too when stale. The pictures go to
 * engine/build/pictures/shots-{ref,tree}, the sheet to engine/build/pictures/compare.png
 * (and .html): look at it whatever the verdict. REF's browser profiles are
 * apart from this tree's (E2E_PROFILES/ref), so neither rebuilds the game
 * in its tab for the other. A change to layout.ts's runs or shots differs from
 * REF's by design. One run at a time per checkout, and no other layout.ts
 * run in this one meanwhile (it writes the same screenshots). Both sides
 * build the game in the tab from their bundle (PREBUILT is ignored). The
 * bundles are kept by engine-version, as run.ts checks them: a change to
 * what else goes in one (engine/fonts, scripts/web-env.sh) needs
 * scripts/build-toolchain-bundle.sh by hand. Headless unless E2E_HEADED=1
 * (player.ts).
 */
import { spawnSync } from "node:child_process";
import {
  copyFileSync,
  cpSync,
  existsSync,
  mkdirSync,
  readdirSync,
  readFileSync,
  rmSync,
  statSync,
  symlinkSync,
} from "node:fs";
import { homedir } from "node:os";
import { join, resolve } from "node:path";
import { parseArgs } from "node:util";
import { holder, lock } from "./lock";

/**
 * The share of a picture's pixels (%, compare.ts --max) that may differ.
 * Measured: main against itself, 3 runs of every size on this Mac (Chrome,
 * Apple GPU): at most CALIBRATED% of any frame-locked picture; a re-broken
 * #77 (letters over the 3D drawn black) changes 0.2-3% of 8 pictures.
 */
const MAX = 0.05;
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
const REF = join(OUT, "checkout");
mkdirSync(OUT, { recursive: true });
if (!lock(join(OUT, "run.lock")))
  throw new Error(`another pictures.ts run uses ${OUT} (pid ${holder(join(OUT, "run.lock"))})`);

const t = (ms: number) => `${(ms / 1000).toFixed(0)} s`;
/** Runs a command to its end, its output shown: whether it succeeded. */
function run(cmd: string, args: string[], cwd: string, env: Record<string, string> = {}): boolean {
  return spawnSync(cmd, args, { cwd, stdio: "inherit", env: { ...process.env, ...env } }).status === 0;
}
function git(...args: string[]): string {
  const r = spawnSync("git", args, { cwd: ROOT, encoding: "utf8" });
  if (r.status !== 0) throw new Error(`git ${args.join(" ")}: ${r.stderr}`);
  return r.stdout.trim();
}
const times: string[] = [];
function timed<T>(what: string, f: () => T): T {
  const t0 = Date.now();
  try {
    return f();
  } finally {
    times.push(`${what} ${t(Date.now() - t0)}`);
  }
}

// REF, checked out
if (opt.ref.startsWith("origin/") && !run("git", ["fetch", "-q", "origin", opt.ref.slice(7)], ROOT))
  console.log(`(git fetch failed: comparing with ${opt.ref} as it was)`);
const sha = git("rev-parse", "--verify", `${opt.ref}^{commit}`);
console.log(`${opt.ref} (${sha.slice(0, 7)}) vs this tree (${git("rev-parse", "--short", "HEAD")})`);
timed("checkout", () => {
  // (only with its own .git: else git would find this checkout's, its parent, and check it out here)
  if (!existsSync(join(REF, ".git")) || !run("git", ["checkout", "-q", "--force", "--detach", sha], REF)) {
    // (none yet, or no longer a worktree git knows: -f takes over its registration)
    rmSync(REF, { recursive: true, force: true });
    git("worktree", "add", "-q", "--force", "--detach", REF, sha);
  }
  if (!run("bun", ["install", "--frozen-lockfile", "--silent"], REF)) throw new Error("bun install in REF");
});

/** Builds `checkout`'s toolchain bundle unless it is from its engine/ as it is (run.ts's check). */
function bundle(checkout: string) {
  const tools = join(checkout, ".tools");
  if (!existsSync(tools)) {
    // (the main checkout's, as other worktrees link it: scripts/setup-toolchain.sh installs it there)
    const main = resolve(git("rev-parse", "--path-format=absolute", "--git-common-dir"), "../.tools");
    if (!existsSync(main)) throw new Error(`no ${main}: run scripts/setup-toolchain.sh in the main checkout`);
    rmSync(tools, { force: true }); // (a link to where it no longer is)
    symlinkSync(main, tools);
  }
  const dir = join(checkout, "build/toolchain");
  const read = (f: string) => (existsSync(f) ? readFileSync(f, "utf8").trim() : "");
  // (by the checkout's own engine-version.ts, as its bundle script stamps it)
  const version = spawnSync(
    "bun",
    [
      "-e",
      'import { engineVersion } from "./apps/shadow/src/engine-version"; console.log(engineVersion("engine"))',
    ],
    { cwd: checkout, encoding: "utf8" },
  ).stdout.trim();
  if (version && read(join(dir, read(join(dir, "version")), "engine-version")) === version) return;
  // (its downloads, the same pinned files: this tree's, if REF's checkout has none yet)
  const downloads = (c: string) => join(c, "build/toolchain-downloads");
  if (!existsSync(downloads(checkout)) && existsSync(downloads(ROOT)))
    cpSync(downloads(ROOT), downloads(checkout), { recursive: true });
  if (!run("scripts/build-toolchain-bundle.sh", [], checkout))
    throw new Error(`building ${checkout}'s toolchain bundle`);
}
timed("REF's bundle", () => bundle(REF));
timed("this tree's bundle", () => bundle(ROOT));

/**
 * layout.ts in `checkout` (through its run.ts: a stack of its own), its
 * frame-locked screenshots copied to OUT/<side>: whether it passed. What it
 * took before failing is kept too, for the sheet.
 */
function layout(side: "ref" | "tree", checkout: string, env: Record<string, string> = {}): boolean {
  const web = join(checkout, "apps/web");
  const t0 = Date.now() - 1000; // (a file's mtime may be a little behind the clock)
  const ok = timed(`${side}'s layout.ts`, () =>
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
const refOk = layout("ref", REF, { E2E_PROFILES: join(profiles, "ref") });
const treeOk = layout("tree", ROOT);
const same = timed("compare", () =>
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
