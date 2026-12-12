/**
 * Runs an e2e script against a stack of its own, never `bun run dev`'s (the
 * game you may be playing): `vite`, the server (`wrangler dev`, its own state)
 * and its shadow host, on free ports, started, waited for and stopped around
 * the script. Several runs can go at once, from one checkout or several.
 *
 *   bun e2e/run.ts [--ref[=REV]] <script> [its arguments...]     e.g. bun e2e/run.ts ghosts rom.nds a.sav b.sav
 *
 * --ref starts a second stack from REV's code (default origin/main, fetched
 * first) in a checkout of it kept in build/ref (e2e/ref.ts), and gives the
 * script its page as APP_REF and its commit as REF_COMMIT: bench.ts measures
 * both, run after run (the only script that reads them).
 *
 * The shadow's game is built from the main checkout's rom/dqix.nds (AGENTS.md)
 * into engine/build/shadow-e2e the first time and after the engine changes (a
 * few minutes; one run builds, the others wait for it). Each run's stack logs
 * to engine/build/e2e-stack/<run>/ (printed at the start, kept). Runs in one
 * checkout share its engine/ and build/: one that changes them (relink) runs
 * alone there. Its toolchain bundle (build/toolchain) must be from engine/'s
 * source; the ref's is made for it.
 * To use a stack already running instead:
 * APP=http://localhost:PORT/ bun e2e/<script>.ts ...
 */
import { type ChildProcess, execFileSync, spawn } from "node:child_process";
import { existsSync, mkdirSync, openSync, readFileSync, rmSync } from "node:fs";
import { createServer, type Server } from "node:net";
import { constants } from "node:os";
import { join } from "node:path";
import { benchLock, holder, lock, unlock } from "./lock";
import { bundleEngine, engineOf, freshBundle, refCheckout } from "./ref";

const argv = process.argv.slice(2);
/** --ref, or --ref=REV: a second stack, from REV's code (default origin/main). */
const refFlag = argv[0]?.match(/^--ref(?:=(.*))?$/);
if (refFlag) argv.shift();
const refRev = refFlag ? refFlag[1] || "origin/main" : null;
const [script, ...args] = argv;
if (!script) throw new Error("usage: bun e2e/run.ts [--ref[=REV]] <script> [its arguments...]");
if (refRev !== null && script.replace(/\.ts$/, "") !== "bench")
  throw new Error("--ref: only bench reads the ref's stack (APP_REF)");

const WEB = join(import.meta.dirname, "..");
const ROOT = join(WEB, "../..");
const SECRET = "e2e";
const rom = join(
  execFileSync("git", ["rev-parse", "--path-format=absolute", "--git-common-dir"], { cwd: ROOT })
    .toString()
    .trim(),
  "../rom/dqix.nds",
);
if (!existsSync(rom))
  throw new Error(`no ${rom}: the server's copy of every game needs the ROM there (AGENTS.md)`);

// A bench holds the machine-wide lock from here, its builds included: another bench's (any project's) would skew it
if (script.replace(/\.ts$/, "") === "bench") await benchLock();

if (refRev !== null && process.env.PREBUILT)
  throw new Error("PREBUILT=1 isn't for --ref: the ref's checkout has no scripts/build-engine-web.sh build");
// (before the stacks: a toolchain bundle may take minutes to build. This checkout's, when older
// than its recipe: the pages build the game from it, and a stale one tests the wrong compiler)
freshBundle(ROOT);
const ref = refRev === null ? null : await refCheckout(ROOT, refRev);

/** This run's stack's output (<name>.log), kept: the script's is what the terminal shows. */
const LOGS = join(
  ROOT,
  "engine/build/e2e-stack",
  `${new Date().toISOString().replace(/[:.]/g, "-")}-${script.replace(/\.ts$/, "")}-${process.pid}`,
);
/** This run's server, shadow (sessions) and vite state, gone at the end. */
const STATE = join(LOGS, "state");
mkdirSync(STATE, { recursive: true });
console.log(`e2e stack logs: ${LOGS}`);

/** Checkout `root`'s shadow's game, built once per checkout and engine version (the slow part of a stack). */
async function shadowGame(root: string): Promise<{ bin: string; extract: string }> {
  const builds = join(root, "engine/build/shadow-e2e");
  mkdirSync(builds, { recursive: true });
  const buildLock = join(builds, "build.lock");
  for (let said = false; !lock(buildLock); said = true) {
    if (!said)
      console.log(
        `waiting for another run's build of the shadow's game (${buildLock}: pid ${holder(buildLock)})`,
      );
    await new Promise((r) => setTimeout(r, 2000));
  }
  try {
    return JSON.parse(
      execFileSync("bun", ["src/build.ts", rom, builds], {
        cwd: join(root, "apps/shadow"),
        stdio: ["ignore", "pipe", "inherit"],
      })
        .toString()
        .trim(),
    );
  } finally {
    unlock(buildLock);
  }
}

/**
 * The stack's ports but vite's, picked now (after the build, so nothing takes
 * them meanwhile), each held until all are, on both of localhost's addresses
 * (node takes ::1 for it, Bun 127.0.0.1).
 */
async function pickPorts() {
  const held: Server[] = [];
  const listen = (port: number, host: string) =>
    new Promise<number | null>((ok) => {
      const s = createServer().once("error", () => ok(null));
      s.listen(port, host, () => {
        held.push(s);
        const a = s.address();
        ok(a && typeof a === "object" ? a.port : null);
      });
    });
  const any = async () => {
    for (let i = 0; i < 10; i++) {
      const port = await listen(0, "::1");
      if (port && (await listen(port, "127.0.0.1"))) return port;
    }
    throw new Error("no free port");
  };
  const ports = { api: await any(), shadow: await any(), inspector: await any() };
  await Promise.all(held.map((s) => new Promise((r) => s.close(r))));
  return ports;
}
const procs: ChildProcess[] = [];
/** The script, once it runs. */
let running: ChildProcess | undefined;
/** The first of the stack to exit early, and how: the run stops there. */
let died: string | null = null;
function start(name: string, [cmd = "", ...rest]: string[], cwd: string, env: Record<string, string> = {}) {
  // each in a process group of its own, so stopping it stops what it started too (wrangler's workerd)
  const log = openSync(join(LOGS, `${name}.log`), "a"); // (one for both: neither writes over the other)
  const p = spawn(cmd, rest, {
    cwd,
    env: { ...process.env, ...env },
    stdio: ["ignore", log, log],
    detached: true,
  });
  p.on("exit", (code) => {
    died ??= `${name} exited (${code}): see ${join(LOGS, `${name}.log`)}`;
    running?.kill(); // (the run fails: no use going on)
  });
  procs.push(p);
}
function stop() {
  for (const p of procs)
    try {
      if (p.pid && p.exitCode === null) process.kill(-p.pid, "SIGTERM");
    } catch {} // (gone already)
}
const answers = (url: string) =>
  fetch(url).then(
    () => true,
    () => false,
  );
for (const signal of ["SIGINT", "SIGTERM", "SIGHUP"] as const)
  process.on(signal, () => {
    running?.kill(signal);
    stop();
    rmSync(STATE, { recursive: true, force: true, maxRetries: 5 });
    process.exit(128 + constants.signals[signal]);
  });

/** Waits until part `name` of the stack logs `line`, up to `minutes`: its first group. */
async function logged(name: string, line: RegExp, minutes: number): Promise<string> {
  const until = Date.now() + minutes * 60_000;
  for (;;) {
    if (died) throw new Error(died);
    const got = readFileSync(join(LOGS, `${name}.log`), "utf8").match(line)?.[1];
    if (got) return got;
    if (Date.now() > until) throw new Error(`${name} never logged ${line}`);
    await new Promise((r) => setTimeout(r, 250));
  }
}

/** Waits until `url` answers (any status), up to `minutes`. */
async function ready(url: string, minutes: number) {
  const until = Date.now() + minutes * 60_000;
  for (;;) {
    if (died) throw new Error(died);
    if (await answers(url)) return;
    if (Date.now() > until) throw new Error(`${url} didn't come up`);
    await new Promise((r) => setTimeout(r, 500));
  }
}

/**
 * Starts checkout `root`'s stack (its parts' logs and state named
 * <tag>server, <tag>shadow, <tag>vite) and waits until it answers: its page.
 */
async function stack(root: string, tag: string): Promise<string> {
  // The dev page refuses a toolchain bundle older than the engine's source (vite.config.ts): say so now, not
  // after the players wait on a game that never loads.
  if (bundleEngine(root) !== engineOf(root))
    throw new Error(
      `${root}'s toolchain bundle is older than its engine/'s source: run scripts/build-toolchain-bundle.sh there`,
    );
  const web = join(root, "apps/web");
  mkdirSync(join(web, "dist"), { recursive: true }); // (the server serves the site from there: apps/server dev does the same)
  const game = await shadowGame(root);
  const ports = await pickPorts(); // (after the build, so nothing takes them meanwhile)
  start(
    `${tag}server`,
    [
      "bunx",
      "wrangler",
      "dev",
      "-c",
      "wrangler.jsonc",
      "-c",
      "wrangler.visits.jsonc",
      "--port",
      String(ports.api),
      "--inspector-port",
      String(ports.inspector),
      "--persist-to",
      join(STATE, `${tag}server`),
      "--var",
      `SHADOW_URL:ws://localhost:${ports.shadow}`,
      "--var",
      `SHADOW_SECRET:${SECRET}`,
    ],
    join(root, "apps/server"),
    { WRANGLER_REGISTRY_PATH: join(STATE, `${tag}registry`) }, // (not shared with other wranglers: bun run dev's)
  );
  start(`${tag}shadow`, ["bun", "src/main.ts"], join(root, "apps/shadow"), {
    PORT: String(ports.shadow),
    SHADOW_API: `http://localhost:${ports.api}`,
    SHADOW_SECRET: SECRET,
    DQIX_ROM: rom,
    DQIX_DATA: join(STATE, `${tag}shadow`), // (its sessions: main.ts wipes them at start)
    DQIX_SHADOW_BIN: game.bin,
    DQIX_SHADOW_EXTRACT: game.extract,
    SHADOW_ANY_CLOCK: "1", // (the scripts pin the clock: player.ts)
  });
  // Vite takes the first free port from 5199 (E2E_VITE_PORT: from there) itself: it is the page's origin,
  // and a browser profile keeps the game it built per origin, so a run alone gets the same one each time
  start(`${tag}vite`, ["bunx", "vite", "--port", process.env.E2E_VITE_PORT ?? "5199"], web, {
    DQIX_API: `http://localhost:${ports.api}`,
    DQIX_VITE_CACHE: join(STATE, `${tag}vite`),
    NO_COLOR: "1", // (its port, read from its log, isn't bold even if FORCE_COLOR is set)
  });
  const vite = await logged(`${tag}vite`, /http:\/\/localhost:(\d+)\//, 1);
  await ready(`http://localhost:${vite}/`, 1);
  await ready(`http://localhost:${ports.api}/api/online`, 1);
  await ready(`http://localhost:${ports.shadow}/health`, 1);
  console.log(`e2e ${tag}stack up: ${JSON.stringify({ vite, ...ports })}`);
  return `http://localhost:${vite}/`;
}

try {
  const app = await stack(ROOT, "");
  // (after this one's: its vite takes the next port)
  const appRef = ref && (await stack(ref.root, "ref-"));
  const run = spawn("bun", [join(WEB, "e2e", `${script.replace(/\.ts$/, "")}.ts`), ...args], {
    cwd: WEB,
    env: {
      ...process.env,
      APP: app,
      SHADOW_SECRET: SECRET,
      // (both always: not a ref of an earlier run's left in the environment)
      APP_REF: appRef ?? "",
      REF_COMMIT: ref?.commit ?? "",
    },
    stdio: "inherit",
  });
  running = run;
  const code = await new Promise<number>((r) => run.on("exit", (code) => r(code ?? 1)));
  // A part of the stack that stopped meanwhile fails the run too (a page may not have noticed)
  if (died) console.log(`FAIL ${died}`);
  process.exitCode = died ? code || 1 : code;
} finally {
  stop();
  rmSync(STATE, { recursive: true, force: true, maxRetries: 5 }); // (retried: the stack may still be stopping)
}
