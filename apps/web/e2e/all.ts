/**
 * Every e2e script that checks the game, one after another, each through
 * e2e/run.ts (a stack of its own), so a broken one is noticed: run it on main
 * regularly and before a big change. Not here: the measurements (bench,
 * first-frame, build-time, latency), the live site (prod), language (it
 * needs a language file, and only takes screenshots), pictures (a change
 * against main: layout's pictures, compared), and these scripts'
 * other modes: invite --restart/--crash/--crash-host, visit --leave/--hud/
 * --walk, visit-shadow --leave, layout's phone-portrait.
 *
 *   bun e2e/all.ts [--only ghosts,visit]
 *
 * Run it in a checkout nothing else uses meanwhile (not one with `bun run dev`
 * or other e2e runs): relink changes its engine/ and toolchain bundle. Needs
 * what any e2e run does: Google Chrome (not Chromium), scripts/setup-toolchain.sh
 * once, and bun.
 *
 * First the toolchain bundle, if it's older than engine/'s source or its
 * recipe (e2e/ref.ts), and the saves, from the main checkout's rom/
 * (AGENTS.md "The ROM and saves"), into engine/build/saves/all/. Each script's output goes to
 * engine/build/e2e-all/<run>/<script>.log (its first line names its stack's
 * logs). Then one line per script and a last one, `e2e: ALL OK @ <sha>` or
 * `e2e: N FAILED @ <sha>` (or `e2e: STOPPED @ <sha>`: setup failed, or a
 * signal); the exit code is 0 only for ALL OK.
 * relink goes last: it changes engine/ while it runs (a change it left in, if
 * it was killed, is undone). A script that runs over an hour is stopped and
 * fails. Every e2e/*.ts is either here or in LEFT_OUT.
 */
import { execFileSync, spawn } from "node:child_process";
import { createWriteStream, existsSync, mkdirSync, readdirSync, readFileSync, writeFileSync } from "node:fs";
import { delimiter, dirname, join, relative } from "node:path";
import { parseArgs } from "node:util";
import { makeTestSave, playerSave } from "../../../scripts/make-test-save";
import { bundleEngine, engineOf, recipe } from "./ref";

const WEB = join(import.meta.dirname, "..");
const ROOT = join(WEB, "../..");
const git = (...args: string[]) => execFileSync("git", args, { cwd: ROOT }).toString().trim();
// Every bun this run starts is this one (cron's PATH has none: run.ts and ref.ts start `bun`; each
// child gets env: process.env, as Bun's default is the environment it started with)
process.env.PATH = `${dirname(process.execPath)}${delimiter}${process.env.PATH ?? ""}`;
/** relink's change to engine/ (e2e/relink.ts), undone if a killed run left it in. */
const REPORT = join(ROOT, "engine/runtime/report.c");
function undoRelink() {
  const c = readFileSync(REPORT, "utf8");
  if (c.includes("built (relink e2e)"))
    writeFileSync(REPORT, c.replace('"built (relink e2e): %s %s\\n"', '"built: %s %s\\n"'));
}
undoRelink();

const sha = git("rev-parse", "--short", "HEAD") + (git("status", "--porcelain") ? "+changes" : "");

/** The running run.ts's process group (it and its script; its stack is in groups of its own, which it stops). */
let group = 0;
/** A signal came: no more scripts. */
let stopping = false;
/** Stops the running script: SIGTERM (run.ts stops its stack), then SIGKILL for whatever is left a minute on. */
function stopRun(signal: NodeJS.Signals = "SIGTERM") {
  const g = group;
  try {
    process.kill(-g, signal);
  } catch {} // (gone already)
  setTimeout(() => {
    try {
      process.kill(-g, "SIGKILL");
    } catch {}
  }, 60_000).unref();
}
for (const signal of ["SIGINT", "SIGTERM", "SIGHUP"] as const)
  process.on(signal, () => {
    if (stopping) return; // (a second Ctrl-C)
    stopping = true;
    if (group) stopRun(signal);
    console.log(`${signal}\ne2e: STOPPED @ ${sha}`);
    setTimeout(() => process.exit(1), 5000); // (run.ts's own stop is quick)
  });
// A run that can't go on still ends with its last line (a scheduled run is read by it)
process.on("uncaughtException", (e) => {
  if (group) stopRun();
  console.log(`${e.stack ?? e}\ne2e: STOPPED @ ${sha}`);
  process.exit(1);
});
const ROMS = join(git("rev-parse", "--path-format=absolute", "--git-common-dir"), "../rom");
const rom = join(ROMS, "dqix.nds");
const base = join(ROMS, "base.sav");
for (const f of [rom, base]) if (!existsSync(f)) throw new Error(`no ${f} (AGENTS.md "The ROM and saves")`);

// The saves, made fresh each run (README "Testing"; each script's header says which it needs)
const SAVES = join(ROOT, "engine/build/saves/all");
mkdirSync(SAVES, { recursive: true });
const baseSave = new Uint8Array(readFileSync(base));
const save = (name: string, bytes: Uint8Array) => {
  writeFileSync(join(SAVES, name), bytes);
  return join(SAVES, name);
};
const qr = save("qr.sav", makeTestSave(baseSave, { place: "qr" })); // Adenine, the base's Hero
const [ann, bobbo, cid, dee] = [0, 1, 2, 3].map((k) =>
  save(`qr-p${k}.sav`, playerSave(baseSave, k, { place: "qr" })),
) as [string, string, string, string];
const field = save("field.sav", makeTestSave(baseSave, { place: "stornway-field" }));
const pavo = save("pavo.sav", makeTestSave(baseSave, { place: "qr", party: 1 }));
const host = save("field-p1.sav", playerSave(baseSave, 1, { place: "stornway-field", party: 1 }));
const guest = save("field-p2.sav", playerSave(baseSave, 2, { place: "stornway-field", party: 1 }));

/** Each script with its arguments, in the order they run. */
const SCRIPTS: [string, ...string[]][] = [
  ["controls", rom, qr],
  ["touch", rom, qr],
  ["heroes", rom, qr],
  ["layout", rom, qr, field, pavo],
  ["dqvc", rom, qr],
  ["ghosts", rom, ann, bobbo, cid, dee],
  ["canvass", rom, ann, bobbo],
  ["collection", rom, qr, bobbo],
  ["registry", rom, bobbo, qr],
  ["invite", rom, ann, bobbo],
  ["visit", rom, ann, bobbo, "--end"],
  ["shadow", rom, host, guest],
  ["visit-shadow", rom, host, guest],
  ["relink", rom],
];
/** The other files in e2e/: helpers, measurements, the live site, language (needs a language file, only screenshots), and pictures (a change against main). */
const LEFT_OUT = ["all", "run", "player", "chrome", "lock", "ref", "compare", "bench-compare"].concat([
  "bench",
  "first-frame",
  "build-time",
  "latency",
  "prod",
  "language",
  "pictures",
]);
for (const f of readdirSync(import.meta.dirname).filter((f) => f.endsWith(".ts"))) {
  const name = f.slice(0, -3);
  if (!SCRIPTS.some(([s]) => s === name) && !LEFT_OUT.includes(name))
    throw new Error(`e2e/${f}: add it to all.ts's SCRIPTS (with its arguments) or LEFT_OUT`);
}

const { values } = parseArgs({ options: { only: { type: "string" } } });
const only = values.only?.split(",");
for (const name of only ?? [])
  if (!SCRIPTS.some(([s]) => s === name)) throw new Error(`--only: no script ${name}`);
const todo = SCRIPTS.filter(([s]) => !only || only.includes(s));

// run.ts refuses a toolchain bundle older than engine/'s source; one from an older recipe is stale too
const stamp = join(ROOT, "build/toolchain/recipe"); // (as ref.ts's)
const read = (f: string) => (existsSync(f) ? readFileSync(f, "utf8").trim() : "");
if (bundleEngine(ROOT) !== engineOf(ROOT) || read(stamp) !== recipe(ROOT)) {
  console.log("building the toolchain bundle (older than engine/'s source or its recipe)");
  execFileSync(join(ROOT, "scripts/build-toolchain-bundle.sh"), {
    cwd: ROOT,
    env: process.env,
    stdio: ["ignore", "ignore", "inherit"],
  });
  writeFileSync(stamp, `${recipe(ROOT)}\n`);
}

const LOGS = join(ROOT, "engine/build/e2e-all", new Date().toISOString().replace(/[:.]/g, "-"));
mkdirSync(LOGS, { recursive: true });
const HOUR = 60 * 60_000;
// Every script builds the game in its tab, as players do (relink checks that build)
delete process.env.PREBUILT;

const results: string[] = [];
let failed = 0;
for (const [name, ...args] of todo) {
  const log = join(LOGS, `${name}.log`);
  const t0 = Date.now();
  console.log(`${name}...`);
  const out = createWriteStream(log);
  const run = spawn("bun", ["e2e/run.ts", name, ...args], {
    cwd: WEB,
    env: process.env,
    stdio: ["ignore", "pipe", "pipe"],
    detached: true, // (a group of its own: stopped whole)
  });
  group = run.pid ?? 0;
  run.stdout.pipe(out, { end: false });
  run.stderr.pipe(out, { end: false });
  const timer = setTimeout(() => {
    out.write(`\nall.ts: stopped after an hour\n`);
    stopRun();
  }, HOUR);
  const code = await new Promise<number>((r) => run.on("close", (c) => r(c ?? 1)));
  clearTimeout(timer);
  group = 0;
  undoRelink();
  await new Promise((r) => out.end(r));
  if (stopping) process.exit(1);
  const s = Math.round((Date.now() - t0) / 1000);
  const line = `${code ? "FAIL" : "ok  "} ${name.padEnd(12)} ${`${Math.floor(s / 60)}m${String(s % 60).padStart(2, "0")}s`.padStart(7)}  ${relative(ROOT, log)}`;
  if (code) failed++;
  results.push(line);
  console.log(line);
}

console.log(`\n${results.join("\n")}`);
console.log(failed ? `e2e: ${failed} FAILED @ ${sha}` : `e2e: ALL OK @ ${sha}`);
process.exitCode = failed ? 1 : 0;
