/**
 * Runs an e2e script against a stack of its own, never `bun run dev`'s (the
 * game you may be playing): `vite`, the server (`wrangler dev`, its own state)
 * and its shadow host (its own build of the game), on ports of their own,
 * started, waited for and stopped around the script.
 *
 *   bun e2e/run.ts <script> [its arguments...]     e.g. bun e2e/run.ts ghosts rom.nds a.sav b.sav
 *
 * The shadow host builds the game from the main checkout's rom/dqix.nds
 * (AGENTS.md) into engine/build/shadow-e2e the first time and after the engine
 * changes (a few minutes). The stack's own output goes to engine/build/e2e-stack/.
 * E2E_PORT_OFFSET=n moves its ports n up, beside another checkout's stack.
 * To use a stack already running instead:
 * APP=http://localhost:PORT/ bun e2e/<script>.ts ...
 */
import { type ChildProcess, execFileSync, spawn } from "node:child_process";
import { existsSync, mkdirSync, openSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { engineVersion } from "../../shadow/src/engine-version";

const [script, ...args] = process.argv.slice(2);
if (!script) throw new Error("usage: bun e2e/run.ts <script> [its arguments...]");

const WEB = join(import.meta.dirname, "..");
const ROOT = join(WEB, "../..");
// E2E_PORT_OFFSET=n: every port n higher, so a second stack (another checkout's) can run alongside
const OFFSET = Number(process.env.E2E_PORT_OFFSET ?? 0);
const PORTS = { vite: 5199 + OFFSET, api: 8799 + OFFSET, shadow: 8798 + OFFSET };
const SECRET = "e2e";
const rom = join(
  execFileSync("git", ["rev-parse", "--path-format=absolute", "--git-common-dir"], { cwd: ROOT })
    .toString()
    .trim(),
  "../rom/dqix.nds",
);
if (!existsSync(rom))
  throw new Error(`no ${rom}: the server's copy of every game needs the ROM there (AGENTS.md)`);

/** The stack's own output (engine/build/e2e-stack/<name>.log): the script's is what the terminal shows. */
const LOGS = join(ROOT, "engine/build/e2e-stack");
mkdirSync(LOGS, { recursive: true });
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

const procs: ChildProcess[] = [];
/** The first of the stack to exit early, and how: the run stops there. */
let died: string | null = null;
function start(name: string, [cmd = "", ...rest]: string[], cwd: string, env: Record<string, string> = {}) {
  // each in a process group of its own, so stopping it stops what it started too (wrangler's workerd)
  const p = spawn(cmd, rest, {
    cwd,
    env: { ...process.env, ...env },
    stdio: ["ignore", openSync(join(LOGS, `${name}.log`), "w"), openSync(join(LOGS, `${name}.log`), "a")],
    detached: true,
  });
  p.on("exit", (code) => {
    died ??= `${name} exited (${code}): see ${join(LOGS, `${name}.log`)}`;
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
process.on("SIGINT", () => {
  stop();
  process.exit(130);
});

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
  for (const port of Object.values(PORTS))
    if (await answers(`http://localhost:${port}/`))
      throw new Error(`port ${port} is in use: stop what runs there first`);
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
      "--persist-to",
      join(ROOT, "engine/build/e2e-server"),
      "--var",
      `SHADOW_URL:ws://localhost:${PORTS.shadow}`,
      "--var",
      `SHADOW_SECRET:${SECRET}`,
    ],
    join(ROOT, "apps/server"),
  );
  start("shadow", ["bun", "src/main.ts"], join(ROOT, "apps/shadow"), {
    PORT: String(PORTS.shadow),
    SHADOW_API: `http://localhost:${PORTS.api}`,
    SHADOW_SECRET: SECRET,
    DQIX_ROM: rom,
    DQIX_DATA: join(ROOT, "engine/build/shadow-e2e"),
    SHADOW_ANY_CLOCK: "1", // (the scripts pin the clock: player.ts)
  });
  start("vite", ["bunx", "vite", "--port", String(PORTS.vite), "--strictPort"], WEB, {
    DQIX_API: `http://localhost:${PORTS.api}`,
  });
  await ready(`http://localhost:${PORTS.vite}/`, 1);
  await ready(`http://localhost:${PORTS.api}/api/online`, 1);
  await ready(`http://localhost:${PORTS.shadow}/health`, 15); // (its first build of the game)
  console.log(`e2e stack up (its logs: ${LOGS})`);
  const run = spawn("bun", [join(WEB, "e2e", `${script.replace(/\.ts$/, "")}.ts`), ...args], {
    cwd: WEB,
    env: { ...process.env, APP: `http://localhost:${PORTS.vite}/`, SHADOW_SECRET: SECRET },
    stdio: "inherit",
  });
  process.exitCode = await new Promise<number>((r) => run.on("exit", (code) => r(code ?? 1)));
} finally {
  stop();
}
