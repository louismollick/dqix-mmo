/**
 * Every e2e script that checks the game, one after another, each through
 * e2e/run.ts (a stack of its own), so a broken one is noticed: run it on main
 * regularly and before a big change. Not here: the measurements (bench,
 * first-frame, build-time, latency), the live site (prod) and language (it
 * needs a language file, and only takes screenshots).
 *
 *   bun e2e/all.ts [--only ghosts,visit]
 *
 * First the toolchain bundle, if it's older than engine/'s source, and the
 * saves, from the main checkout's rom/ (AGENTS.md "The ROM and saves") into
 * engine/build/saves/all/. Each script's output goes to
 * engine/build/e2e-all/<run>/<script>.log (its first line names its stack's
 * logs). Then one line per script and a last one, `e2e: ALL OK @ <sha>` or
 * `e2e: N FAILED @ <sha>`; the exit code is 0 only for the first.
 * relink goes last: it changes engine/ while it runs. A script that runs over
 * an hour is stopped and fails.
 */
import { execFileSync, spawn } from "node:child_process";
import { createWriteStream, existsSync, mkdirSync, readFileSync, writeFileSync } from "node:fs";
import { join, relative } from "node:path";
import { parseArgs } from "node:util";
import { makeTestSave, playerSave } from "../../../scripts/make-test-save";
import { engineVersion } from "../../shadow/src/engine-version";

const WEB = join(import.meta.dirname, "..");
const ROOT = join(WEB, "../..");
const git = (...args: string[]) => execFileSync("git", args, { cwd: ROOT }).toString().trim();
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

const { values } = parseArgs({ options: { only: { type: "string" } } });
const only = values.only?.split(",");
for (const name of only ?? [])
  if (!SCRIPTS.some(([s]) => s === name)) throw new Error(`--only: no script ${name}`);
const todo = SCRIPTS.filter(([s]) => !only || only.includes(s));

// run.ts refuses a toolchain bundle older than engine/'s source
const bundle = join(ROOT, "build/toolchain");
const read = (f: string) => (existsSync(f) ? readFileSync(f, "utf8").trim() : "");
if (
  read(join(bundle, read(join(bundle, "version")), "engine-version")) !== engineVersion(join(ROOT, "engine"))
) {
  console.log("building the toolchain bundle (older than engine/'s source)");
  execFileSync(join(ROOT, "scripts/build-toolchain-bundle.sh"), {
    cwd: ROOT,
    stdio: ["ignore", "ignore", "inherit"],
  });
}

const sha = git("rev-parse", "--short", "HEAD") + (git("status", "--porcelain") ? "+changes" : "");
const LOGS = join(ROOT, "engine/build/e2e-all", new Date().toISOString().replace(/[:.]/g, "-"));
mkdirSync(LOGS, { recursive: true });
const HOUR = 60 * 60_000;

/** The child run.ts, so a signal to this run stops it (and its stack) too. */
let child: ReturnType<typeof spawn> | undefined;
for (const signal of ["SIGINT", "SIGTERM", "SIGHUP"] as const)
  process.on(signal, () => {
    child?.kill(signal);
    process.exit(1);
  });

const results: string[] = [];
let failed = 0;
for (const [name, ...args] of todo) {
  const log = join(LOGS, `${name}.log`);
  const t0 = Date.now();
  console.log(`${name}...`);
  const out = createWriteStream(log);
  const run = spawn("bun", ["e2e/run.ts", name, ...args], { cwd: WEB, stdio: ["ignore", "pipe", "pipe"] });
  child = run;
  run.stdout.pipe(out, { end: false });
  run.stderr.pipe(out, { end: false });
  const timer = setTimeout(() => {
    out.write(`\nall.ts: stopped after an hour\n`);
    run.kill("SIGTERM");
  }, HOUR);
  const code = await new Promise<number>((r) => run.on("close", (c) => r(c ?? 1)));
  clearTimeout(timer);
  await new Promise((r) => out.end(r));
  const s = Math.round((Date.now() - t0) / 1000);
  const line = `${code ? "FAIL" : "ok  "} ${name.padEnd(12)} ${`${Math.floor(s / 60)}m${String(s % 60).padStart(2, "0")}s`.padStart(7)}  ${relative(ROOT, log)}`;
  if (code) failed++;
  results.push(line);
  console.log(line);
}

console.log(`\n${results.join("\n")}`);
console.log(failed ? `e2e: ${failed} FAILED @ ${sha}` : `e2e: ALL OK @ ${sha}`);
process.exitCode = failed ? 1 : 0;
