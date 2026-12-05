/**
 * Locks between e2e runs on one machine (several checkouts at once): a file
 * holding its process's pid. A lock whose process is gone is free again, so a
 * run killed mid-way leaves nothing to clean up. Used by run.ts (the shadow's
 * build) and player.ts (browser profiles).
 */
import { readFileSync, rmSync, writeFileSync } from "node:fs";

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

/** Takes `path` unless another live process holds it: true if this process holds it now (until unlock or exit). */
export function lock(path: string): boolean {
  if (held.has(path)) return true;
  try {
    writeFileSync(path, String(process.pid), { flag: "wx" });
    held.add(path);
    return true;
  } catch (e) {
    if ((e as NodeJS.ErrnoException).code !== "EEXIST") throw e;
  }
  let pid = 0; // (0: being written, so held)
  try {
    pid = Number(readFileSync(path, "utf8"));
  } catch {
    return lock(path); // (let go meanwhile)
  }
  if (!pid || alive(pid)) return false;
  rmSync(path, { force: true }); // (its process is gone)
  return lock(path);
}

export function unlock(path: string): void {
  if (held.delete(path)) rmSync(path, { force: true });
}
