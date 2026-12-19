/**
 * Every e2e script that checks the game, each through e2e/run.ts (a stack
 * of its own), so a broken one is noticed: run it on main
 * regularly and before a big change. Not here: the measurements (bench,
 * first-frame, build-time, latency), the live site (prod), pictures (a change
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
 * signal); the exit code is 0 only for ALL OK. With --only, the scripts run
 * are named in it (`e2e: ALL OK (ghosts,visit) @ <sha>`), so a part of the
 * suite is never reported as all of it.
 * Up to E2E_JOBS jobs (default 3, or 4 on 12+ cores) run at once, each with
 * its own stack. In parallel runs layout has separate desktop and phone jobs;
 * scripts that share browser profiles (SHARED) run one after another, so each
 * finds its profile's game already built. E2E_JOBS=1 runs one at a time.
 * relink goes last, alone: it changes engine/ while it runs (a change it left in, if
 * it was killed, is undone). A script that runs over an hour is stopped and
 * fails. Every e2e/*.ts is either here or in LEFT_OUT.
 */
import { execFileSync, spawn } from "node:child_process";
import { createWriteStream, existsSync, mkdirSync, readdirSync, readFileSync, writeFileSync } from "node:fs";
import { availableParallelism } from "node:os";
import { delimiter, dirname, join, relative } from "node:path";
import { parseArgs } from "node:util";
import { makeTestSave, playerSave } from "../../../scripts/make-test-save";
import { freshBundle } from "./ref";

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

/** The running run.ts's process groups (each it and its script; its stack is in groups of its own, which it stops). */
const groups = new Set<number>();
/** A signal came: no more scripts. */
let stopping = false;
/** Stops the running script of group `g`: SIGTERM (run.ts stops its stack), then SIGKILL for whatever is left a minute on. */
function stopRun(g: number, signal: NodeJS.Signals = "SIGTERM") {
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
    for (const g of groups) stopRun(g, signal);
    console.log(`${signal}\ne2e: STOPPED @ ${sha}`);
    setTimeout(() => process.exit(1), 5000); // (run.ts's own stop is quick)
  });
// A run that can't go on still ends with its last line (a scheduled run is read by it)
process.on("uncaughtException", (e) => {
  for (const g of groups) stopRun(g);
  console.log(`${e.stack ?? e}\ne2e: STOPPED @ ${sha}`);
  process.exit(1);
});
const ROMS = join(git("rev-parse", "--path-format=absolute", "--git-common-dir"), "../rom");
const rom = join(ROMS, "dqix.nds");
const base = join(ROMS, "base.sav");
/** The Japanese language file (AGENTS.md "The ROM and saves"), for language. */
const japanese = join(ROMS, "ja-language.txt");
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

/** Each script with its arguments, in log and port order. */
const SCRIPTS: [string, ...string[]][] = [
  ["layout", rom, qr, field, pavo],
  ["controls", rom, qr],
  ["touch", rom, qr],
  ["heroes", rom, qr],
  ["same-picture", rom, field],
  ["dqvc", rom, qr],
  ["ghosts", rom, ann, bobbo, cid, dee],
  ["canvass", rom, ann, bobbo],
  ["collection", rom, qr, bobbo],
  ["registry", rom, bobbo, qr],
  ["invite", rom, ann, bobbo],
  ["visit", rom, ann, bobbo, "--end"],
  ["shadow", rom, host, guest],
  ["language", rom, "new", japanese, join(ROOT, "engine/build/e2e-language")],
  ["visit-shadow", rom, host, guest],
  ["relink", rom],
];
/** The other files in e2e/: helpers, measurements, the live site, and pictures (a change against main). */
const LEFT_OUT = [
  "all",
  "run",
  "player",
  "chrome",
  "iphone",
  "lock",
  "ref",
  "compare",
  "bench-compare",
].concat(["bench", "first-frame", "build-time", "latency", "prod", "pictures"]);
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
if (todo.some(([s]) => s === "language") && !existsSync(japanese))
  throw new Error(
    `no ${japanese} (AGENTS.md "The ROM and saves"), for language: or leave it out with --only`,
  );

freshBundle(ROOT);

const LOGS = join(ROOT, "engine/build/e2e-all", new Date().toISOString().replace(/[:.]/g, "-"));
mkdirSync(LOGS, { recursive: true });
const HOUR = 60 * 60_000;
// Every script builds the game in its tab, as players do (relink checks that build)
delete process.env.PREBUILT;

/** Scripts that share browser profiles (A, B): run one after another, never side by side. */
const SHARED = [["ghosts", "canvass", "invite"]];
const JOBS = Math.max(1, Math.floor(Number(process.env.E2E_JOBS) || (availableParallelism() >= 12 ? 4 : 3)));

const results = new Map<string, string>();
let failed = 0;
/** Runs one script through run.ts, its output to its log, and records its line. */
async function runScript([name, ...args]: [string, ...string[]], port: number) {
  const log = join(LOGS, `${name}.log`);
  const t0 = Date.now();
  console.log(`${name}...`);
  const out = createWriteStream(log);
  const script = name === "layout-phone" ? "layout" : name;
  const run = spawn("bun", ["e2e/run.ts", script, ...args], {
    cwd: WEB,
    env: { ...process.env, E2E_VITE_PORT: String(port) },
    stdio: ["ignore", "pipe", "pipe"],
    detached: true, // (a group of its own: stopped whole)
  });
  const group = run.pid ?? 0;
  groups.add(group);
  run.stdout.pipe(out, { end: false });
  run.stderr.pipe(out, { end: false });
  const timer = setTimeout(() => {
    out.write(`\nall.ts: stopped after an hour\n`);
    stopRun(group);
  }, HOUR);
  const code = await new Promise<number>((r) => run.on("close", (c) => r(c ?? 1)));
  clearTimeout(timer);
  groups.delete(group);
  await new Promise((r) => out.end(r));
  if (stopping) return;
  const s = Math.round((Date.now() - t0) / 1000);
  const line = `${code ? "FAIL" : "ok  "} ${name.padEnd(12)} ${`${Math.floor(s / 60)}m${String(s % 60).padStart(2, "0")}s`.padStart(7)}  ${relative(ROOT, log)}`;
  if (code) failed++;
  results.set(name, line);
  console.log(line);
}

// Each lane: the scripts that share profiles, in SCRIPTS order; every other script alone. Each
// lane's vite port (the page's origin) is its own on every run, so its profiles' built game is found
// (from 5300: a run.ts alone takes 5199 and up)
const laneOf = (name: string) => SHARED.find((g) => g.includes(name))?.[0] ?? name;
const port = (name: string) =>
  5300 + (name === "layout-phone" ? SCRIPTS.length : SCRIPTS.findIndex(([s]) => s === laneOf(name)));
// Desktop and phone need separate stacks so neither player appears as a
// Ghost in the other's screenshots. Both count against E2E_JOBS.
const jobs = todo.flatMap<(typeof todo)[number]>(([name, ...args]) =>
  name === "layout" && JOBS > 1
    ? [
        ["layout", ...args, "--only", "1080p,720p"],
        ["layout-phone", ...args, "--only", "phone"],
      ]
    : [[name, ...args]],
);
const lanes = new Map<string, typeof todo>();
for (const script of jobs.filter(([s]) => s !== "relink"))
  lanes.set(laneOf(script[0]), [...(lanes.get(laneOf(script[0])) ?? []), script]);
// Start long replays early so the last worker is not left playing alone for minutes.
// Keep port order stable: another origin would make each profile rebuild its game.
const early = ["layout", "layout-phone", "shadow", "heroes", "visit-shadow", "ghosts"];
const queue = [...new Set([...early, ...lanes.keys()])].flatMap((name) => {
  const lane = lanes.get(name);
  return lane ? [lane] : [];
});
await Promise.all(
  Array.from({ length: JOBS }, async () => {
    for (let lane = queue.shift(); lane && !stopping; lane = queue.shift())
      for (const script of lane) if (!stopping) await runScript(script, port(script[0]));
  }),
);
const relink = todo.find(([s]) => s === "relink");
if (relink && !stopping) await runScript(relink, port("relink"));
undoRelink();
if (stopping) process.exit(1);

console.log(`\n${jobs.flatMap(([s]) => results.get(s) ?? []).join("\n")}`);
const ran = only ? ` (${todo.map(([s]) => s).join(",")})` : "";
console.log(failed ? `e2e: ${failed} FAILED${ran} @ ${sha}` : `e2e: ALL OK${ran} @ ${sha}`);
process.exitCode = failed ? 1 : 0;
