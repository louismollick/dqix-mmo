/**
 * Time an e2e command from apps/web, also in another checkout. For example:
 * bun /path/to/scripts/time-e2e.ts e2e/all.ts
 * bun /path/to/scripts/time-e2e.ts e2e/run.ts --ref bench <rom> <field>
 *
 * Use the same timer for both checkouts. Include builds, exclude lock waits.
 * The suite can itself fill the machine compiling, so sample CPU outside the
 * command's process tree rather than rejecting it for its own load.
 */
import { execFileSync, spawn } from "node:child_process";
import { cpus } from "node:os";
import { benchLock } from "../apps/web/e2e/lock";

function otherCpu() {
  const children = new Map<number, number[]>();
  const cpu = new Map<number, number>();
  const rows = execFileSync("ps", ["-A", "-o", "pid=,ppid=,%cpu="], { encoding: "utf8" });
  for (const row of rows.trim().split("\n")) {
    const [pid, parent, pct] = row.trim().split(/\s+/).map(Number);
    if (pid === undefined || parent === undefined || pct === undefined) throw new Error(row);
    cpu.set(pid, pct);
    const list = children.get(parent) ?? [];
    list.push(pid);
    children.set(parent, list);
  }
  const own = [process.pid];
  for (const pid of own) {
    cpu.delete(pid);
    own.push(...(children.get(pid) ?? []));
  }
  return [...cpu.values()].reduce((a, b) => a + b, 0) / 100;
}

const args = process.argv.slice(2);
if (!args.length) throw new Error("expected a script and its arguments");
await benchLock();
const limit = Math.max(1, cpus().length / 4);
for (let waited = false; otherCpu() > limit; waited = true) {
  if (!waited) console.log("timer: waiting for a quiet machine");
  await new Promise((done) => setTimeout(done, 5000));
}
const start = performance.now();
const child = spawn(process.execPath, args, { stdio: "inherit", env: process.env });
// Hold the lock while the command stops its browsers and servers.
for (const signal of ["SIGINT", "SIGTERM", "SIGHUP"] as const) process.on(signal, () => child.kill(signal));
// A brief burst like opening an app is common over a whole suite. Set aside
// sustained contention. bench.ts also checks load within each gameplay sample.
let busy = 0;
let peak = 0;
const check = setInterval(() => {
  const cpu = otherCpu();
  peak = Math.max(peak, cpu);
  busy = cpu > limit ? busy + 1 : 0;
  if (busy === 12) console.error("timer: busy for a minute, set this run aside");
  if (busy >= 12) process.exitCode = 2;
}, 5000);
const code = await new Promise<number>((done) => child.once("close", (code) => done(code ?? 1)));
clearInterval(check);
console.log(
  JSON.stringify({ seconds: (performance.now() - start) / 1000, code, peak, busy: !!process.exitCode }),
);
if (code) process.exitCode = code;
