/**
 * Locks between e2e runs on one machine (several checkouts at once): a file
 * holding its process's pid. A lock whose process is gone is free again, so a
 * run killed mid-way leaves nothing to clean up. Used by run.ts (the shadow's
 * build) and player.ts (browser profiles).
 */
import { linkSync, readFileSync, rmSync, statSync, writeFileSync } from "node:fs";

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

/**
 * Takes `path` unless another live process holds it: true if this process
 * holds it now (until unlock or exit). Its parent's lock is its own too (bench's
 * runs are child processes), without letting it go.
 */
export function lock(path: string): boolean {
  if (held.has(path)) return true;
  if (create(path)) return take(path);
  const pid = holder(path);
  if (pid === null) return lock(path); // (let go meanwhile)
  if (pid === process.ppid) return true;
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
