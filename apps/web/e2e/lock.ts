/**
 * Locks between e2e runs on one machine (several checkouts at once): a file
 * holding its process's pid. A lock whose process is gone is free again, so a
 * run killed mid-way leaves nothing to clean up. Used by run.ts (the shadow's
 * build) and player.ts (browser profiles). And benchLock, the machine-wide
 * one every bench takes.
 */
import { linkSync, readFileSync, rmSync, statSync, writeFileSync } from "node:fs";
import { createServer } from "node:net";

const held = new Set<string>();
process.on("exit", () => {
  for (const path of held) unlock(path);
});

/** Whether process `pid` still runs. */
function alive(pid: number): boolean {
  try {
    process.kill(pid, 0);
    return true;
  } catch (e) {
    return (e as NodeJS.ErrnoException).code === "EPERM"; // (someone else's: running)
  }
}

/** Creates `path` holding this pid, all at once (a link to a file already written): false if it exists. */
function create(path: string): boolean {
  const tmp = `${path}.${process.pid}`;
  writeFileSync(tmp, String(process.pid));
  try {
    linkSync(tmp, path);
    return true;
  } catch (e) {
    if ((e as NodeJS.ErrnoException).code === "EEXIST") return false;
    throw e;
  } finally {
    rmSync(tmp, { force: true });
  }
}

/** The pid in lock `path`, or null if there's none. */
export function holder(path: string): number | null {
  try {
    return Number(readFileSync(path, "utf8"));
  } catch {
    return null;
  }
}

/** Takes `path` unless another live process holds it: true if this process holds it now (until unlock or exit). */
export function lock(path: string): boolean {
  if (held.has(path)) return true;
  if (create(path)) return take(path);
  const pid = holder(path);
  if (pid === null) return lock(path); // (let go meanwhile)
  if (pid && alive(pid)) return false;
  // Its process is gone: one process at a time takes it over (`.break`; a minute old, its taker died)
  const taking = `${path}.break`;
  try {
    if (Date.now() - statSync(taking).mtimeMs > 60_000) rmSync(taking, { force: true });
  } catch {} // (none)
  if (!create(taking)) return false;
  try {
    if (holder(path) === pid) rmSync(path, { force: true }); // (still the dead one's)
    return create(path) && take(path);
  } finally {
    rmSync(taking, { force: true });
  }
}

function take(path: string): true {
  held.add(path);
  return true;
}

/** Gives `path` up, if this process holds it. */
export function unlock(path: string): void {
  if (held.delete(path)) rmSync(path, { force: true });
}

/** The machine-wide bench lock: a port only a bench listens on while it runs (any project's, e.g. seiyuu-clipper's quiz bench). */
const BENCH_PORT = 3299;

/**
 * Waits until no other bench on this machine runs (this project's from any
 * checkout, or another project's that takes the same port), then holds the
 * lock until this process ends: two benches at once slow each other's runs.
 * The OS frees the port however the process ends. run.ts takes it for a
 * bench's whole run, builds included, and tells bench.ts so (BENCH_LOCKED).
 */
export async function benchLock(): Promise<void> {
  if (process.env.BENCH_LOCKED) return;
  for (let said = false; ; said = true) {
    const held = await new Promise<boolean>((done) => {
      const s = createServer();
      s.once("error", () => done(false));
      s.listen(BENCH_PORT, "127.0.0.1", () => {
        s.unref(); // (held until the process exits; doesn't keep it alive)
        done(true);
      });
    });
    if (held) {
      process.env.BENCH_LOCKED = "1"; // (its child processes, bench.ts, see it)
      return;
    }
    if (!said) console.log(`waiting for another bench on this machine (127.0.0.1:${BENCH_PORT} is taken)`);
    await new Promise((r) => setTimeout(r, 2000));
  }
}
