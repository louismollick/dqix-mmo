/**
 * Runs an e2e script against a stack of its own, never `bun run dev`'s (the
 * game you may be playing): `vite`, the server (`wrangler dev`, its own state)
 * and its shadow host, on free ports, started, waited for and stopped around
 * the script. Several runs can go at once, from one checkout or several.
 *
 *   bun e2e/run.ts <script> [its arguments...]     e.g. bun e2e/run.ts ghosts rom.nds a.sav b.sav
 *
 * The shadow's game is built from the main checkout's rom/dqix.nds (AGENTS.md)
 * into engine/build/shadow-e2e the first time and after the engine changes (a
 * few minutes; one run builds, the others wait for it). Each run's stack logs
 * to engine/build/e2e-stack/<run>/ (printed at the start, kept). Runs in one
 * checkout share its engine/ and build/: one that changes them (relink) runs
 * alone there.
 * To use a stack already running instead:
 * APP=http://localhost:PORT/ bun e2e/<script>.ts ...
 */
import { type ChildProcess, execFileSync, spawn } from "node:child_process";
import { existsSync, mkdirSync, openSync, readFileSync, rmSync } from "node:fs";
import { createServer, type Server } from "node:net";
import { constants } from "node:os";
import { join } from "node:path";
import { engineVersion } from "../../shadow/src/engine-version";
import { holder, lock, unlock } from "./lock";

const [script, ...args] = process.argv.slice(2);
if (!script) throw new Error("usage: bun e2e/run.ts <script> [its arguments...]");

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
mkdirSync(join(WEB, "dist"), { recursive: true }); // (the server serves the site from there: apps/server dev does the same)
// The dev page refuses a toolchain bundle older than the engine's source (vite.config.ts): say so now, not
// after the players wait on a game that never loads.
const bundle = join(ROOT, "build/toolchain");
const built = (f: string) => (existsSync(f) ? readFileSync(f, "utf8").trim() : "");
if (
  built(join(bundle, built(join(bundle, "version")), "engine-version")) !==
  engineVersion(join(ROOT, "engine"))
)
  throw new Error(
    "the toolchain bundle is older than engine/'s source: run scripts/build-toolchain-bundle.sh",
  );

// The shadow's game, built once per checkout and engine version (its build is the slow part of a stack)
const SHADOW = join(ROOT, "apps/shadow");
const BUILDS = join(ROOT, "engine/build/shadow-e2e");
mkdirSync(BUILDS, { recursive: true });
const BUILD_LOCK = join(BUILDS, "build.lock");
for (let said = false; !lock(BUILD_LOCK); said = true) {
  if (!said)
    console.log(
      `waiting for another run's build of the shadow's game (${BUILD_LOCK}: pid ${holder(BUILD_LOCK)})`,
    );
  await new Promise((r) => setTimeout(r, 2000));
}
const game = JSON.parse(
  execFileSync("bun", ["src/build.ts", rom, BUILDS], { cwd: SHADOW, stdio: ["ignore", "pipe", "inherit"] })
    .toString()
    .trim(),
) as { bin: string; extract: string };
unlock(BUILD_LOCK);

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
const PORTS = await pickPorts();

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

try {
  start(
    "server",
    [
      "bunx",
      "wrangler",
      "dev",
      "-c",
      "wrangler.jsonc",
      "-c",
      "wrangler.visits.jsonc",
      "--port",
      String(PORTS.api),
      "--inspector-port",
      String(PORTS.inspector),
      "--persist-to",
      join(STATE, "server"),
      "--var",
      `SHADOW_URL:ws://localhost:${PORTS.shadow}`,
      "--var",
      `SHADOW_SECRET:${SECRET}`,
    ],
    join(ROOT, "apps/server"),
    { WRANGLER_REGISTRY_PATH: join(STATE, "registry") }, // (not shared with other wranglers: bun run dev's)
  );
  start("shadow", ["bun", "src/main.ts"], SHADOW, {
    PORT: String(PORTS.shadow),
    SHADOW_API: `http://localhost:${PORTS.api}`,
    SHADOW_SECRET: SECRET,
    DQIX_ROM: rom,
    DQIX_DATA: join(STATE, "shadow"), // (its sessions: main.ts wipes them at start)
    DQIX_SHADOW_BIN: game.bin,
    DQIX_SHADOW_EXTRACT: game.extract,
    SHADOW_ANY_CLOCK: "1", // (the scripts pin the clock: player.ts)
  });
  // Vite takes the first free port from 5199 itself: it is the page's origin, and a browser profile keeps
  // the game it built per origin, so a run alone gets the same one each time
  start("vite", ["bunx", "vite", "--port", "5199"], WEB, {
    DQIX_API: `http://localhost:${PORTS.api}`,
    DQIX_VITE_CACHE: join(STATE, "vite"),
    NO_COLOR: "1", // (its port, read from its log, isn't bold even if FORCE_COLOR is set)
  });
  const vite = await logged("vite", /http:\/\/localhost:(\d+)\//, 1);
  await ready(`http://localhost:${vite}/`, 1);
  await ready(`http://localhost:${PORTS.api}/api/online`, 1);
  await ready(`http://localhost:${PORTS.shadow}/health`, 1);
  console.log(`e2e stack up: ${JSON.stringify({ vite, ...PORTS })}`);
  const run = spawn("bun", [join(WEB, "e2e", `${script.replace(/\.ts$/, "")}.ts`), ...args], {
    cwd: WEB,
    env: { ...process.env, APP: `http://localhost:${vite}/`, SHADOW_SECRET: SECRET },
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
