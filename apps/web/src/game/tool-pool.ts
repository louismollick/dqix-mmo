/**
 * Up to `size` workers running one WASI tool (tool-worker.ts): build.ts runs
 * clang on every generated C file through one, and lld through another.
 * Queued runs go biggest first, so the longest compiles don't end up last.
 */
import { reloadForNewSite } from "./stale";
import type { Files, ToolIn, ToolOut } from "./tool-worker";

/** One run: its commands, its files, the file it makes (tool-worker.ts). */
export type ToolJob = Omit<Extract<ToolIn, { t: "run" }>, "t">;

/** Times a failed run runs again before its error is the build's. */
export const RETRIES = 2;

/** The workers' side, so tests can stand in for them. */
type WorkerLike = Pick<Worker, "postMessage" | "terminate" | "onmessage" | "onerror">;
const newWorker = (): WorkerLike =>
  new Worker(new URL("./tool-worker.ts", import.meta.url), { type: "module" });

/**
 * A run that hasn't answered by then has failed (a worker the browser stopped
 * answers nothing). Counted from when the page last showed: iOS stops a hidden
 * page's workers and timers alike.
 */
export const RUN_LIMIT_MS = 4 * 60_000;
let shownAt = 0;
if (typeof document !== "undefined")
  document.addEventListener("visibilitychange", () => {
    if (!document.hidden) shownAt = performance.now();
  });

/**
 * A failed run runs again in a fresh worker, first in line, on the tool
 * compiled again (`recompile`), and from then on half as many run at once.
 * Safari 27 on iPhones ran clang wrong partway through some builds ("invalid
 * LLVM IR input", shown as "/gen/<file>.c: exit 1", or a trap), and from then
 * on every run of that compiled module failed the same way; compiled again, it
 * ran right. That was clang at -O2: at -Os (scripts/build-clang-wasi.sh) it
 * hasn't happened since, and this is the net if it does.
 * (Safari 26 ran out of wasm memory with two at once, one at a time built.)
 * A real compile error fails RETRIES more times.
 */
export function toolPool(
  module: WebAssembly.Module,
  shared: Files,
  size: number,
  recompile: () => Promise<WebAssembly.Module>,
  spawn = newWorker,
) {
  type Queued = { job: ToolJob; weight: number; tries: number; done: (out: ToolOut) => void };
  const queue: Queued[] = [];
  const again: Queued[] = []; // failed runs, before the queue
  const running = new Map<WorkerLike, () => void>(); // each with what stops it
  let recompiling = false;
  let closed = false;
  // A fresh worker per run, started when a run is waiting: a finished run's
  // memory (hundreds of MB) is freed at once with its worker, not whenever it's
  // collected, which piled up while compiling (Chrome, phone path with 2
  // compilers: 1.73 GB peak, 1.31 GB with this; desktop 3.5 GB, 2.5 GB), for
  // about 5% more time.
  const pump = () => {
    while (running.size < size && !recompiling && !closed) {
      const item = again.shift() ?? queue.shift();
      if (!item) return;
      const worker = spawn();
      const tool = module;
      const started = performance.now();
      let ended = false;
      const stop = () => {
        ended = true;
        clearTimeout(limit);
        worker.terminate();
        running.delete(worker);
      };
      running.set(worker, stop);
      const finish = (out: ToolOut) => {
        if (ended) return; // (an error and a reply both, or a reply after the limit: once)
        stop();
        if (!out.ok && item.tries < RETRIES) {
          item.tries++;
          size = Math.max(1, Math.floor(size / 2));
          // (the whole error stays in this tab's console: a trap's stack, for a bug report)
          console.warn(
            `[build] ${item.job.runs[0]?.at(-1)}: ${out.error.split("\n")[0]}, trying again, ${size} at once`,
            out.error,
          );
          again.push(item);
          // (once for the runs that failed on the same one)
          if (tool === module && !recompiling) recompiling = true;
          else return pump();
          recompile()
            .then((m) => {
              module = m;
            })
            .catch(() => {}) // (the one it has, then)
            .finally(() => {
              recompiling = false;
              pump();
            });
        } else item.done(out);
        pump();
      };
      let from = started; // (the limit counts from here)
      let due = started + RUN_LIMIT_MS;
      const wait = () => {
        const now = performance.now();
        // hidden, or this timer late (the page was stopped): from now, whichever event comes first
        if (now - due > 10_000 || (typeof document !== "undefined" && document.hidden)) from = now;
        from = Math.max(from, shownAt);
        const left = RUN_LIMIT_MS - (now - from);
        if (left <= 0) return finish({ ok: false, error: "no answer" });
        due = now + left;
        limit = setTimeout(wait, left);
      };
      let limit = setTimeout(wait, RUN_LIMIT_MS);
      worker.onmessage = ({ data }: MessageEvent<ToolOut>) => finish(data);
      // (errors in it come as messages: this is its script not loading, a deploy since the tab opened)
      worker.onerror = (e) => reloadForNewSite(e) || finish({ ok: false, error: e.message });
      worker.postMessage({ t: "init", module, shared } satisfies ToolIn);
      worker.postMessage({ t: "run", ...item.job } satisfies ToolIn);
    }
  };
  return {
    /**
     * @param weight how long it runs, about (bigger first)
     * @param label what failed, in its error: by default the file it compiles
     */
    run(job: ToolJob, weight: number, label = job.runs[0]?.at(-1)): Promise<Uint8Array<ArrayBuffer>> {
      return new Promise((resolve, reject) => {
        const done = (out: ToolOut) => {
          if (out.ok) return resolve(out.output);
          // clang's diagnostics quote the generated C (the game's code): they stay in this
          // tab's console, the error (shown, and reported) has only the file and exit code
          console.error(out.error);
          reject(new Error(`${label}: ${out.error.split("\n")[0]}`));
        };
        queue.push({ job, weight, tries: 0, done });
        queue.sort((a, b) => b.weight - a.weight);
        pump();
      });
    },
    close: () => {
      closed = true;
      queue.length = again.length = 0;
      for (const stop of running.values()) stop();
    },
  };
}
