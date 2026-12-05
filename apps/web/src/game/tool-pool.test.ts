import { expect, test, vi } from "vitest";
import { RETRIES, RUN_LIMIT_MS, toolPool } from "./tool-pool";
import type { ToolIn, ToolOut } from "./tool-worker";

/**
 * Workers that answer when the test says: `answer(file, out)` ends the run
 * of that file. `started` lists the files in the order their runs started,
 * `modules` the tool each ran.
 */
function fakeWorkers() {
  const started: string[] = [];
  const modules: unknown[] = [];
  const live = new Map<string, (out: ToolOut) => void>();
  const spawn = () => {
    const w = {
      onmessage: null as ((e: MessageEvent<ToolOut>) => void) | null,
      onerror: null,
      terminate() {},
      postMessage(msg: ToolIn) {
        if (msg.t === "init") modules.push(msg.module);
        if (msg.t !== "run") return;
        const file = msg.runs[0]?.at(-1) ?? "";
        started.push(file);
        live.set(file, (out) => w.onmessage?.({ data: out } as MessageEvent<ToolOut>));
      },
    };
    return w as unknown as Worker;
  };
  const answer = (file: string, out: ToolOut) => {
    const reply = live.get(file);
    if (!reply) throw new Error(`${file} isn't running`);
    live.delete(file);
    reply(out);
  };
  const running = () => [...live.keys()];
  return { spawn, started, modules, answer, running };
}

const ok: ToolOut = { ok: true, output: new Uint8Array([1]) };
const oom: ToolOut = { ok: false, error: "exit -1\nLLVM ERROR: out of memory" };
const job = (file: string) => ({ runs: [["clang", file]], files: {}, output: "/out/x.o" });

const first = { first: true } as unknown as WebAssembly.Module;
const fresh = { fresh: true } as unknown as WebAssembly.Module;
const recompile = () => Promise.resolve(fresh);
const settle = () => new Promise((r) => setTimeout(r));

test("a run that failed runs again, first in line, with half as many at once, on the tool compiled again", async () => {
  vi.spyOn(console, "warn").mockImplementation(() => {});
  const w = fakeWorkers();
  const pool = toolPool(first, {}, 2, recompile, w.spawn);
  const a = pool.run(job("a.c"), 4);
  const b = pool.run(job("b.c"), 3);
  const c = pool.run(job("c.c"), 2);
  expect(w.running()).toEqual(["a.c", "b.c"]);

  w.answer("a.c", oom);
  // b is still running: a waits for it, then runs alone before c
  expect(w.running()).toEqual(["b.c"]);
  w.answer("b.c", ok);
  await settle(); // (the tool compiled again)
  expect(w.running()).toEqual(["a.c"]);
  w.answer("a.c", ok);
  expect(w.running()).toEqual(["c.c"]);
  w.answer("c.c", ok);

  await expect(Promise.all([a, b, c])).resolves.toHaveLength(3);
  expect(w.started).toEqual(["a.c", "b.c", "a.c", "c.c"]);
  // Safari has been seen to run a tool wrong from some point on, every instance of the module alike
  expect(w.modules).toEqual([first, first, fresh, fresh]);
});

test("a run that keeps failing fails the build with its first line", async () => {
  vi.spyOn(console, "warn").mockImplementation(() => {});
  vi.spyOn(console, "error").mockImplementation(() => {});
  const w = fakeWorkers();
  const pool = toolPool(first, {}, 1, recompile, w.spawn);
  const a = pool.run(job("a.c"), 1);
  for (let i = 0; i <= RETRIES; i++) {
    await settle();
    w.answer("a.c", oom);
  }
  await expect(a).rejects.toThrow("a.c: exit -1");
  expect(w.started).toHaveLength(RETRIES + 1);
});

test("a run that never answers fails at the limit, and runs again", async () => {
  vi.useFakeTimers();
  vi.spyOn(console, "warn").mockImplementation(() => {});
  const w = fakeWorkers();
  const pool = toolPool(first, {}, 1, recompile, w.spawn);
  const a = pool.run(job("a.c"), 1);
  await vi.advanceTimersByTimeAsync(RUN_LIMIT_MS); // (and the tool compiled again)
  vi.useRealTimers();
  expect(w.started).toEqual(["a.c", "a.c"]);
  w.answer("a.c", ok);
  await expect(a).resolves.toEqual(ok.output);
});

test("a closed pool starts nothing more, even when its runs' limits pass", async () => {
  vi.useFakeTimers();
  const w = fakeWorkers();
  let recompiled = 0;
  const pool = toolPool(
    first,
    {},
    2,
    () => {
      recompiled++;
      return Promise.resolve(fresh);
    },
    w.spawn,
  );
  void pool.run(job("a.c"), 2);
  void pool.run(job("b.c"), 1);
  pool.close();
  await vi.advanceTimersByTimeAsync(RUN_LIMIT_MS * 2);
  vi.useRealTimers();
  expect(w.started).toEqual(["a.c", "b.c"]);
  expect(recompiled).toBe(0);
});

test("runs that failed on the same tool compile it again once", async () => {
  vi.spyOn(console, "warn").mockImplementation(() => {});
  const w = fakeWorkers();
  let recompiled = 0;
  const pool = toolPool(
    first,
    {},
    2,
    () => {
      recompiled++;
      return Promise.resolve(fresh);
    },
    w.spawn,
  );
  const a = pool.run(job("a.c"), 2);
  const b = pool.run(job("b.c"), 1);
  w.answer("a.c", oom);
  w.answer("b.c", oom);
  await settle();
  w.answer("a.c", ok);
  await settle();
  w.answer("b.c", ok);
  await expect(Promise.all([a, b])).resolves.toHaveLength(2);
  expect(recompiled).toBe(1);
});
