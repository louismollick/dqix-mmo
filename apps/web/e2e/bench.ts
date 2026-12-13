/**
 * How much of the computer the game takes in the browser, the same way every
 * time, to compare before and after a change (e2e/bench-compare.ts).
 *
 * One page plays a fixed script from a fixed save with the pinned clock
 * (player.ts): the same game frame by frame, every run. It measures fixed
 * windows of FRAMES engine frames, each after a warm-up in its state:
 *
 *   field    standing still in the field
 *   menu     the X menu open
 *   walk     walking right and left in the field
 *   battle   a battle (a monster walked into), waiting at its commands
 *
 * and checks each window is what it says (the Hero free or not, moving or
 * not, a battle or not), so a change that moves the game's timing fails here
 * instead of measuring something else. Then cold starts to the first frame
 * (e2e/first-frame.ts), as many as runs.
 *
 * Needs your ROM and a save standing in the Western Stornway field (never
 * committed): bun scripts/make-test-save.ts base.sav field.sav --place stornway-field.
 * Through e2e/run.ts (a stack of its own):
 *
 *   bun e2e/run.ts --ref bench <rom.nds> <field.sav> [options]
 *
 * measures a change: this checkout against origin/main (--ref=REV another
 * commit), each on a stack of its own, their runs in turn (ref, this, this,
 * ref, ...), then bench-compare.ts's verdict on the two (exits 1 when
 * something is worse). The way to measure a change: this machine drifts by
 * 10-15% over half an hour, so a result made earlier doesn't compare with one
 * made now, while runs in turn see the same drift. Without --ref it measures
 * this checkout alone. The ref's runs have browser profiles of their own
 * (bench-ref, first-frame-ref).
 *
 *   --runs N         measured runs (default 5), each a fresh Chrome; a first,
 *                    profiled run comes before them and isn't counted
 *   --long           the original 600-frame windows at normal pace (always
 *                    on iPhone, whose battery readings are 10-20 s apart).
 *                    Chrome normally samples 300 frames per scene and runs
 *                    between scenes unpaced until 1 s before each window (2 s
 *                    with CPU throttling).
 *   --display D      enhanced (default) or classic
 *   --size S         1080p (default) or phone (an iPhone in landscape, 3x pixels)
 *   --cpu N          the page's main thread N times slower (CDP's CPU throttle), from
 *                    60 frames before each window to its end: 4 is about a
 *                    mid-range Android phone on an M4 Pro, 2 an older iPhone.
 *                    It slows the page's thread only, not the GPU's work
 *   --device iphone  an iPhone paired with this Mac, by cable or Wi-Fi, instead of Chrome
 *                    (e2e/iphone.ts says what to turn on once; Auto-Lock Never, hands
 *                    off while it runs). Its runs play the
 *                    engine each side's checkout built (scripts/build-engine-web.sh, in
 *                    build/ref for the ref), since the page's own build crashes Safari
 *                    too often to measure the game behind it. Then --builds N (default
 *                    3) first starts a side, as a new player's: a new Safari session
 *                    builds the game in the page, timed stage by stage, with the page's
 *                    build log (dev.ts keepConsole) and the phone's crash reports when
 *                    it crashes, and its page's peak memory, then the page opened again
 *                    finds it stored. Measures the page's frame times and pacing, and
 *                    the phone's own (iphone.ts meter, every second): Safari's page and
 *                    GPU processes' CPU, energy impact and memory, the GPU's busy, the
 *                    battery's temperature, and in "play" its watts over each run's
 *                    play (the whole phone's, unplugged: over Wi-Fi the phone runs on
 *                    its battery). No cold-start (Chrome's).
 *   --pick nds|zip   (iPhone, with --builds) each first start from the ROM picker, as a
 *                    new player's: the ROM (or a zip of it) stored under another name,
 *                    the page opened, and that file (on disk, like a picked one) dropped
 *                    on it; the start counts from the drop, and pickMs / pickPeakMB
 *                    measure the ROM's check (rom.ts) up to the build's first step
 *   --picks N        (iPhone, with --pick) N picks a side, in turn, before any build:
 *                    only the ROM's check (scenario pick: pickMs, pickPeakMB), the page
 *                    left as its build starts
 *   --update         (iPhone, with --builds) after each first start, a returning
 *                    player's after a deploy that only changed the build code: a
 *                    comment added at the end of that side's game/build.ts, its dev
 *                    server restarted, the page opened again and timed to the first
 *                    frame (scenario update-start), then the file restored
 *                    --host IP: the Mac's address the phone reaches, if not the
 *                    cable's link (169.254.x.x) or this Mac's Wi-Fi
 *   --only NAMES     some scenarios (comma-separated; cold-start is one)
 *   --top N          functions in each profile (default 12)
 *   --label L        in the result's file name (e.g. before, after)
 *   --params Q       more URL params for both sides' pages (dev: the engine's environment), as a query string
 *
 * Chrome is headless (player.ts HEADED; E2E_HEADED=1 for a real window, which
 * takes the owner's focus). Headless draws on the real GPU (the result's gl
 * names it: SwiftShader would be software) but to no screen, on a fixed 60 Hz
 * clock rather than the display's: compare runs of the same mode
 * (bench-compare.ts says when they aren't). Across modes the engine's own
 * frame times compare; Chrome's CPU, energy, memory and frame intervals don't
 * (headless's 60 Hz outruns the DS's 59.83, so nextFrameTime in engine.ts
 * waits a whole extra tick, 33 ms, about every 6 s).
 *
 * Prints each measure's median, min..max and spread (max-min over the
 * median) over the runs, and each scenario's top self time (CDP Profiler,
 * from the profiled run). Writes it all to e2e/bench/<date>-<commit>-<display>-<size>[-label].json
 * (gitignored), and in a folder of the same name each scenario's end as the
 * game drew it (both DS screens, <scenario>.png) and its profile
 * (<scenario>.cpuprofile, for DevTools). Each window starts at its frame or
 * up to 6 frames later (the script polls every 100 ms): the states are steady.
 * With --ref, two of those (named ...-ref and ...-this). Compare two:
 * bun e2e/bench-compare.ts before.json after.json.
 *
 * Measures: bench-compare.ts MEASURES. A process's footprint (macOS top's
 * MEM: phys_footprint) is what the OS kills tabs over; RSS also counts shared
 * pages and leaves out the GPU's memory. For watts, run
 * `sudo powermetrics --samplers cpu_power,gpu_power -i 1000` alongside.
 * The page is the dev server's (React in dev mode): the
 * engine's numbers are production's, the page's JS a little slower than in
 * production. It holds the machine-wide bench lock (lock.ts benchLock; run.ts
 * takes it before the builds) and waits for a quiet machine before each run:
 * a run whose 1-minute load average went over BENCH_MAX_LOAD (3/4 of the
 * cores by default) is set aside and played again. Each run's line and the
 * result note its highest load.
 */
import { type ChildProcess, execFileSync, spawn } from "node:child_process";
import { createHash } from "node:crypto";
import { mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { cpus, loadavg, release } from "node:os";
import { join } from "node:path";
import { parseArgs } from "node:util";
import type { CDPSession, Page } from "playwright-core";
import { FRAME_TIMES } from "../src/dev";
import { NOT_BATTLE } from "../src/game/ram";
import {
  type BenchResult,
  compare,
  MEASURES,
  type Measure,
  num,
  type ProfileEntry,
  type RunMeasures,
  type Scenario,
  type Start,
  stats,
  values,
} from "./bench-compare";
import { NAME as FIRST_FRAME, firstFrames } from "./first-frame";
import { crashReports, fronts, meter, phoneHost, safari } from "./iphone";
import { benchLock } from "./lock";
import {
  APP,
  BOOT,
  DEV_PARAMS,
  dsScreens,
  HEADED,
  PINNED_CLOCK,
  prepare,
  profileDir,
  profiles,
  type Tab,
  tabOf,
} from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    runs: { type: "string", default: "5" },
    long: { type: "boolean" },
    display: { type: "string", default: "enhanced" },
    size: { type: "string", default: "1080p" },
    device: { type: "string" },
    builds: { type: "string", default: "3" },
    update: { type: "boolean", default: false },
    pick: { type: "string" },
    picks: { type: "string", default: "0" },
    host: { type: "string" },
    cpu: { type: "string", default: "1" },
    only: { type: "string" },
    top: { type: "string", default: "12" },
    label: { type: "string" },
    params: { type: "string", default: "" },
    // (internal: one run in a process of its own, its result to a file; see `own` below)
    child: { type: "string" },
    "child-out": { type: "string" },
    stem: { type: "string" },
    side: { type: "string" },
  },
});
const [rom, save] = positionals;
if (!rom || !save) throw new Error("usage: bun e2e/run.ts bench <rom.nds> <field.sav> [options]");
if (opt.display !== "enhanced" && opt.display !== "classic") throw new Error("--display enhanced or classic");
const DISPLAY: "enhanced" | "classic" = opt.display === "classic" ? "classic" : "enhanced";

const IPHONE =
  "Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.0 Mobile/15E148 Safari/604.1";
/** As e2e/layout.ts's: the phone is one to the page (display.ts SMALL_DEVICE). */
const SIZES = {
  "1080p": { viewport: { width: 1920, height: 1080 }, more: { deviceScaleFactor: 1 } },
  phone: { viewport: { width: 844, height: 390 }, more: { deviceScaleFactor: 3, userAgent: IPHONE } },
} as const;
/** --device iphone: an iPhone plugged in instead of Chrome (iphone.ts). */
const DEVICE = opt.device === undefined ? null : opt.device === "iphone" ? "iphone" : null;
if (opt.device !== undefined && !DEVICE) throw new Error("--device iphone (or none: Chrome)");
const SIZE = DEVICE ?? (opt.size === "phone" || opt.size === "1080p" ? opt.size : null);
if (!SIZE) throw new Error("--size 1080p or phone");
const CPU = Number(opt.cpu);
if (!(CPU >= 1)) throw new Error("--cpu: a slowdown of 1 or more");
if (DEVICE && CPU > 1) throw new Error("--cpu is Chrome's throttle: not with --device");

if (opt.pick !== undefined && opt.pick !== "nds" && opt.pick !== "zip") throw new Error("--pick nds or zip");
const PICK = opt.pick as "nds" | "zip" | undefined;
if (Number(opt.picks) && !PICK) throw new Error("--picks: with --pick nds or zip");

const DS_FRAME_MS = 1000 / 59.8261;
/** Engine frames measured per scenario. */
const long = !!DEVICE || opt.long;
const FRAMES = long ? 600 : 300;
const WARMUP = CPU > 1 ? 120 : 60; // one second at DS pace, then another with the throttle on

/** What a window must be: the Hero free to walk, moved over it, in a battle. */
interface Expect {
  free: boolean;
  moved: boolean;
  battle: boolean;
}
/**
 * Each scenario's measured window starts at `from` (engine frame), after its
 * warm-up in that state. Found by playing the script: the battle is a monster
 * the walk up meets (a battle started any other way, DQIX_BATTLE, is a RAM
 * write the server's copy never sees, and it stops the game).
 */
const SCENARIOS: { name: string; from: number; expect: Expect }[] = [
  { name: "field", from: 2400, expect: { free: true, moved: false, battle: false } },
  { name: "menu", from: 3200, expect: { free: false, moved: false, battle: false } },
  { name: "walk", from: 4020, expect: { free: true, moved: true, battle: false } },
  { name: "battle", from: 5400, expect: { free: false, moved: false, battle: true } },
];
/**
 * The script (engine/runtime/input.c's DQIX_INPUT): into the field (BOOT),
 * the X menu opened and closed, right and left 6 times (back where it
 * started), then up into a monster: the battle comes at about frame 5225 and
 * waits at its commands.
 */
const INPUT = [BOOT, "3100:X:5;3900:B:5", "4000:RIGHT:60@120*6;4060:LEFT:60@120*6", "4800:UP:400"].join(";");

const only = opt.only?.split(",");
for (const name of only ?? [])
  if (name !== "cold-start" && !SCENARIOS.some((s) => s.name === name))
    throw new Error(
      `--only: no scenario ${name} (${[...SCENARIOS.map((s) => s.name), "cold-start"].join(", ")})`,
    );
const scenarios = SCENARIOS.filter((s) => !only || only.includes(s.name));
const cold = !DEVICE && (!only || only.includes("cold-start")); // (first-frame.ts: Chrome's)
const runs = Number(opt.runs);
const OUT = join(import.meta.dirname, "bench");
/** A side's checkout (run.ts: the ref's in build/ref). */
const ROOT = join(import.meta.dirname, "../../..");
const rootOf = (side: SideName) => (side === "ref" ? join(ROOT, "build/ref") : ROOT);
const git = (...a: string[]) => execFileSync("git", a).toString().trim();
const COMMIT = git("rev-parse", "--short", "HEAD");
const DIRTY = git("status", "--porcelain").length > 0;
const DATE = new Date().toISOString();
/** A result's name: e2e/bench/<stem>.json, and its profiles and DS screens in e2e/bench/<stem>/. */
const stemOf = (commit: string, dirty: boolean, label?: string) =>
  `${DATE.slice(0, -1).replace(/[:T.]/g, "-")}-${commit}${dirty ? "+" : ""}-${DISPLAY}-${SIZE}${CPU > 1 ? `-cpu${CPU}` : ""}${label ? `-${label}` : ""}`;

/** Whose stack a run measures: this checkout's, or the ref's (run.ts --ref: APP_REF). */
type SideName = "this" | "ref";
/** A side's browser profiles, its runs' and its cold starts' (first-frame.ts): each keeps the games it built. */
const profileNames = (side: SideName) =>
  side === "ref" ? { runs: "bench-ref", cold: `${FIRST_FRAME}-ref` } : { runs: "bench", cold: FIRST_FRAME };

// ---- Chrome's processes (ps: on macOS and Linux)

interface Proc {
  pid: number;
  ppid: number;
  /** CPU seconds so far. */
  cpu: number;
  rssMB: number;
  kind: "browser" | "renderer" | "gpu" | "other";
}
/** "[[dd-]hh:]mm:ss.cc" to seconds. */
function seconds(t: string): number {
  const [days, rest] = t.includes("-") ? t.split("-") : ["0", t];
  return (rest ?? "").split(":").reduce((s, p) => s * 60 + Number(p), 0) + Number(days) * 86400;
}
/** The Chrome running this profile and every process it started. */
function chromeProcesses(profile: string): Proc[] {
  const rows = execFileSync("ps", ["-A", "-o", "pid=,ppid=,time=,rss=,command="], { maxBuffer: 1 << 26 })
    .toString()
    .split("\n")
    .map((l) => l.trim().match(/^(\d+)\s+(\d+)\s+(\S+)\s+(\d+)\s+(.*)$/))
    .filter((m): m is RegExpMatchArray => !!m)
    .map(([, pid, ppid, time, rss, cmd]) => ({
      pid: +(pid ?? 0),
      ppid: +(ppid ?? 0),
      time: time ?? "",
      rss: +(rss ?? 0),
      cmd: cmd ?? "",
    }));
  const root = rows.find(
    (r) => ` ${r.cmd} `.includes(` --user-data-dir=${profile} `) && !r.cmd.includes("--type="), // (not <name>-2's)
  );
  if (!root) throw new Error(`no Chrome with the profile ${profile} in ps`);
  const tree = new Set([root.pid]);
  for (let grew = true; grew; ) {
    grew = false;
    for (const r of rows)
      if (!tree.has(r.pid) && tree.has(r.ppid)) {
        tree.add(r.pid);
        grew = true;
      }
  }
  return rows
    .filter((r) => tree.has(r.pid))
    .map((r) => ({
      pid: r.pid,
      ppid: r.ppid,
      cpu: seconds(r.time),
      rssMB: r.rss / 1024,
      kind:
        r.pid === root.pid
          ? "browser"
          : r.cmd.includes("--type=renderer")
            ? "renderer"
            : r.cmd.includes("--type=gpu-process")
              ? "gpu"
              : "other",
    }));
}

/** top's MEM ("527M", "2384K", "1.2G", maybe a trailing + or -) in MB. */
function topMB(mem: string): number {
  const m = mem.match(/^([\d.]+)([BKMG])/);
  if (!m) return 0;
  return Number(m[1]) * { B: 2 ** -20, K: 2 ** -10, M: 1, G: 1024 }[m[2] as "B" | "K" | "M" | "G"];
}

/**
 * While a window runs (macOS, no sudo): the processes' energy impact (top's
 * POWER over the window) and footprint (top's MEM at its end), and the
 * machine's GPU busy (ioreg, every second). Nothing elsewhere.
 */
function sampleMachine(procs: Proc[], secs: number) {
  const pids = procs.map((p) => p.pid);
  if (process.platform !== "darwin") return { stop: async () => ({}) as RunMeasures };
  let top = "";
  const t: ChildProcess = spawn(
    "top",
    ["-l", "2", "-s", String(secs), "-stats", "pid,power,mem", ...pids.flatMap((p) => ["-pid", String(p)])],
    { stdio: ["ignore", "pipe", "ignore"] },
  );
  t.stdout?.on("data", (d) => (top += d));
  const topDone = new Promise((r) => t.on("close", r));
  const busy: number[] = [];
  const timer = setInterval(() => {
    const out = execFileSync("ioreg", ["-r", "-d", "1", "-w", "0", "-c", "IOAccelerator"]).toString();
    const m = out.match(/"Device Utilization %"=(\d+)/);
    if (m) busy.push(Number(m[1]));
  }, 1000);
  return {
    async stop(): Promise<RunMeasures> {
      clearInterval(timer);
      await Promise.race([topDone, new Promise((r) => setTimeout(r, 3000))]);
      // gone, pipes and all, before Chrome next opens any: a late cleanup of them broke a later Chrome's pipe
      t.kill();
      await topDone;
      // the second sample (after its second "PID POWER MEM" header) is over the window
      const second = top.split(/^PID\s+POWER\s+MEM\s*$/m)[2] ?? "";
      const rows = second
        .split("\n")
        .map((l) => l.trim().split(/\s+/))
        .filter(([pid, p, mem]) => pid && pids.includes(Number(pid)) && p !== undefined && mem !== undefined);
      const energy = rows.reduce((s, [, p]) => s + Number(p), 0);
      const footprint = (kind?: Proc["kind"]) =>
        rows
          .filter(([pid]) => !kind || procs.find((q) => q.pid === Number(pid))?.kind === kind)
          .reduce((s, [, , mem]) => s + topMB(mem ?? ""), 0);
      return {
        ...(second && {
          energy,
          chromeFootprintMB: footprint(),
          rendererFootprintMB: footprint("renderer"),
          gpuFootprintMB: footprint("gpu"),
        }),
        ...(busy.length && { gpuBusyPct: busy.reduce((a, b) => a + b, 0) / busy.length }),
      };
    },
  };
}

// ---- the page

const frameOf = (tab: Tab) =>
  tab.evaluate(() => {
    const m = window.__dqix?.module;
    return m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1;
  }, null);
/** Until the engine is at frame f (polled every 100 ms: a little main-thread work, the same every run). */
async function untilFrame(tab: Tab, f: number, timeout = 120_000) {
  await tab.until(
    (n) => {
      const m = window.__dqix?.module;
      return !!m && (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) >= n;
    },
    f,
    timeout,
  );
}
/**
 * The page now, in one call (so the game is at one frame for all of it): the
 * engine's frame, the frame log's count, wasm memory, the Hero (free to walk,
 * where), whether a battle is on, and whether Enhanced draws (not Classic, or
 * software after a failure).
 */
const look = (tab: Tab) =>
  tab.evaluate((notBattle) => {
    const d = window.__dqix;
    const m = d?.module;
    const h = d?.hero();
    return {
      frame: m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1,
      logged: window.__dqixFrames?.count ?? 0,
      skipped: window.__dqixFrames?.skipped ?? 0, // (a page from before frame skip: none)
      wasm: m?.HEAPU8.buffer.byteLength ?? 0,
      free: !!h?.free,
      x: h?.pose.x ?? 0,
      z: h?.pose.z ?? 0,
      battle: d?.ram().u8(notBattle) === 0,
      enhanced: !!m?._dqix_gl_enhanced(),
    };
  }, NOT_BATTLE);
type Look = Awaited<ReturnType<typeof look>>;

interface Snapshot {
  /** The page's state at the snapshot (look). */
  state: Look;
  /** dev.ts FrameLog count. */
  logged: number;
  wasmMB: number;
  /** Chrome only: Performance.getMetrics' Timestamp, TaskDuration (s), JSHeapUsedSize (bytes), and its processes. */
  chrome?: { wall: number; task: number; heapMB: number; procs: Proc[] };
}
async function snapshot(tab: Tab, chrome: ChromeRun | null): Promise<Snapshot> {
  const p = await look(tab);
  const state = { state: p, logged: p.logged, wasmMB: p.wasm / 2 ** 20 };
  if (!chrome) return state;
  const { metrics } = await chrome.cdp.send("Performance.getMetrics");
  const metric = (name: string) => metrics.find((m) => m.name === name)?.value ?? 0;
  return {
    ...state,
    chrome: {
      wall: metric("Timestamp"),
      task: metric("TaskDuration"),
      heapMB: metric("JSHeapUsedSize") / 2 ** 20,
      procs: chromeProcesses(chrome.dir),
    },
  };
}

const percentile = (xs: number[], p: number) => {
  const s = [...xs].sort((a, b) => a - b);
  return s[Math.min(s.length - 1, Math.floor(p * s.length))] ?? 0;
};
const mean = (xs: number[]) => xs.reduce((a, b) => a + b, 0) / (xs.length || 1);

/** The window's measures, from its two snapshots and the page's frame log between them. */
async function measure(tab: Tab, a: Snapshot, b: Snapshot): Promise<RunMeasures> {
  const times = await tab.evaluate(
    ({ from, to, k }) => {
      const l = window.__dqixFrames;
      if (!l) throw new Error("no window.__dqixFrames (dev.ts FrameLog): not the dev server's page?");
      const n = l.times.length / k;
      if (l.count - from > n) throw new Error("the window's first frames are gone from the frame log");
      const out: number[] = [];
      for (let i = from; i < to; i++) for (let j = 0; j < k; j++) out.push(l.times[(i % n) * k + j] ?? 0);
      return out;
    },
    { from: a.logged, to: b.logged, k: FRAME_TIMES },
  );
  const at = (i: number, k: number) => times[i * FRAME_TIMES + k] ?? 0;
  const frames = times.length / FRAME_TIMES;
  const engine: number[] = [];
  const own: number[] = [];
  const interval: number[] = [];
  for (let i = 1; i < frames; i++) {
    engine.push(at(i, 0) - at(i - 1, 3));
    own.push(at(i, 1) - at(i, 0) + (at(i, 3) - at(i, 2)));
    interval.push(at(i, 0) - at(i - 1, 0));
  }
  const span = at(frames - 1, 0) - at(0, 0);
  const pacing: RunMeasures = {
    engineMs: mean(engine),
    engineP95Ms: percentile(engine, 0.95),
    pageMs: mean(own),
    fps: ((frames - 1) / span) * 1000,
    behindFrames: span / DS_FRAME_MS - (frames - 1),
    intervalP99Ms: percentile(interval, 0.99),
    lateFramesPct: (interval.filter((t) => t > 1.5 * DS_FRAME_MS).length / interval.length) * 100,
    skippedPct: ((b.state.skipped - a.state.skipped) / (b.logged - a.logged)) * 100,
    intervalMaxMs: Math.max(...interval),
    wasmMB: b.wasmMB,
  };
  if (!a.chrome || !b.chrome) return pacing;
  const [ca, cb] = [a.chrome, b.chrome];
  const wall = cb.wall - ca.wall;
  // (the busy share of each frame's interval)
  const busyMs = ((cb.task - ca.task) / wall) * (span / (frames - 1));
  // CPU per process kind: seconds over the window (a process new in it counts from 0)
  const cpu = { browser: 0, renderer: 0, gpu: 0, other: 0 };
  const rss = { browser: 0, renderer: 0, gpu: 0, other: 0 };
  for (const p of cb.procs) {
    cpu[p.kind] += p.cpu - (ca.procs.find((q) => q.pid === p.pid)?.cpu ?? 0);
    rss[p.kind] += p.rssMB;
  }
  const pct = (s: number) => (s / wall) * 100;
  return {
    ...pacing,
    busyPct: ((cb.task - ca.task) / wall) * 100,
    busyMs,
    otherMs: busyMs - mean(engine) - mean(own),
    chromeCpuPct: pct(cpu.browser + cpu.renderer + cpu.gpu + cpu.other),
    rendererCpuPct: pct(cpu.renderer),
    gpuCpuPct: pct(cpu.gpu),
    browserCpuPct: pct(cpu.browser),
    otherCpuPct: pct(cpu.other),
    chromeMB: rss.browser + rss.renderer + rss.gpu + rss.other,
    rendererMB: rss.renderer,
    gpuMB: rss.gpu,
    jsHeapMB: cb.heapMB,
  };
}

// ---- the profile (CDP Profiler)

interface CpuProfile {
  nodes: { id: number; callFrame: { functionName: string; url: string; lineNumber: number } }[];
  startTime: number;
  endTime: number;
  samples?: number[];
  timeDeltas?: number[];
}
/**
 * Self time by function, and by kind, % of the window: wasm (the engine; its
 * module is a blob: URL), js (the page's and the engine's JS glue), native
 * (the browser's own: GL calls, (program), wasm-to-js), gc, idle.
 */
function selfTime(p: CpuProfile, top: number): { entries: ProfileEntry[]; kinds: Record<string, number> } {
  const byId = new Map(p.nodes.map((n) => [n.id, n.callFrame]));
  const self = new Map<string, ProfileEntry>();
  const kinds: Record<string, number> = { wasm: 0, js: 0, native: 0, gc: 0, idle: 0 };
  const samples = p.samples ?? [];
  const deltas = p.timeDeltas ?? [];
  for (let i = 0; i < samples.length; i++) {
    const f = byId.get(samples[i] ?? -1);
    if (!f) continue;
    const ms = (deltas[i + 1] ?? 0) / 1000;
    const wasm = f.url.startsWith("blob:") || f.url.startsWith("wasm://");
    const where = wasm
      ? "wasm"
      : f.url
        ? `${f.url.replace(/^.*\//, "").replace(/\?.*$/, "")}:${f.lineNumber + 1}`
        : "";
    const name = f.functionName || "(anonymous)";
    const key = `${name} ${where}`;
    const e = self.get(key) ?? { name, where, ms: 0, pct: 0 };
    e.ms += ms;
    self.set(key, e);
    const kind =
      name === "(idle)"
        ? "idle"
        : name === "(garbage collector)"
          ? "gc"
          : wasm
            ? "wasm"
            : f.url
              ? "js"
              : "native";
    kinds[kind] = (kinds[kind] ?? 0) + ms;
  }
  const wall = (p.endTime - p.startTime) / 1000;
  for (const k of Object.keys(kinds)) kinds[k] = ((kinds[k] ?? 0) / wall) * 100;
  const entries = [...self.values()]
    .filter((e) => e.name !== "(idle)")
    .sort((x, y) => y.ms - x.ms)
    .slice(0, top)
    .map((e) => ({ ...e, pct: (e.ms / wall) * 100 }));
  return { entries, kinds };
}

// ---- a run

type RunResult = Record<string, { measures: RunMeasures; profile?: ReturnType<typeof selfTime> }>;
/** What a run gives: each scenario's, and what it ran on. */
interface RunOut {
  result: RunResult;
  /** The browser's version. */
  chrome: string;
  rafHz: number;
  gl: string;
}

/** The iPhone's Safari (iphone.ts). */
type Safari = Awaited<ReturnType<typeof safari>>;

/** Chrome's own in a run: CDP (the throttle, the profiler, task time), its page (DS screens) and its profile's processes. */
interface ChromeRun {
  cdp: CDPSession;
  page: Page;
  /** Its browser profile's dir (chromeProcesses). */
  dir: string;
}

/** The display's refresh rate as the page sees it (requestAnimationFrame over a second). */
const rafRate = (tab: Tab) =>
  tab.evaluate(
    () =>
      new Promise<number>((done) => {
        let n = 0;
        const t0 = performance.now();
        const tick = (t: number) => {
          n++;
          if (t - t0 < 1000) requestAnimationFrame(tick);
          else done((n / (t - t0)) * 1000);
        };
        requestAnimationFrame(tick);
      }),
    null,
  );
/** The GPU the browser draws with, which WebGL hides from the engine's line: SwiftShader is software. */
const gpuName = (tab: Tab) =>
  tab.evaluate(() => {
    const c = document.createElement("canvas").getContext("webgl2");
    const info = c?.getExtension("WEBGL_debug_renderer_info");
    const name = c && info ? String(c.getParameter(info.UNMASKED_RENDERER_WEBGL)) : "?";
    c?.getExtension("WEBGL_lose_context")?.loseContext(); // (its GPU memory not measured)
    return name;
  }, null);

/** The app's page for a run: the bench's script from the save, the clock pinned. */
const runUrl = (app: string, hero: string, prebuilt = false) =>
  `${app}?${new URLSearchParams({
    hero,
    DQIX_INPUT: INPUT,
    ...PINNED_CLOCK,
    ...(!long && { fast: "1" }),
    ...DEV_PARAMS,
    ...(prebuilt && { prebuilt: "1" }),
    DQIX_BOOTSKIP: "1", // (power-on to the title unpaced: nothing measured there)
    ...Object.fromEntries(new URLSearchParams(opt.params)),
  })}`;

/**
 * One fresh Chrome through every scenario, in browser profile `profile`. The
 * profiled run also saves each one's DS screens and profile in e2e/bench/<stem>/.
 */
async function run(profiled: boolean, profile: string, stem: string): Promise<RunOut> {
  const browser = profiles(["--mute-audio"]);
  const size = SIZES[SIZE as keyof typeof SIZES];
  const ctx = await browser.context(profile, size.viewport, size.more);
  try {
    await ctx.addInitScript((mode) => localStorage.setItem("dqix.display", mode), DISPLAY);
    const page = ctx.pages()[0] ?? (await ctx.newPage());
    const tab = tabOf(page);
    page.on("pageerror", (e) => console.log("pageerror:", e.message));
    let gl = ""; // (Enhanced logs its renderer: "GL renderer: ..., 3D at 2x")
    page.on("console", (m) => {
      if (m.text().startsWith("GL renderer:")) gl = m.text().slice(13);
    });
    const first = scenarios[0];
    if (!long && first)
      await page.addInitScript((f) => Object.assign(window, { __dqixPause: f }), first.from - WARMUP);
    const hero = await prepare(page, save as string);
    await page.goto(runUrl(APP, hero));
    await page.bringToFront(); // (E2E_HEADED=1: a window behind others may be drawn less)
    await page.locator('input[type="file"]').setInputFiles(rom as string);
    await untilFrame(tab, 1, 15 * 60_000); // (the first run on a profile builds the game)
    // A player's first press starts the page's sound (engine/audio.ts resumes on one): Z, bound to nothing
    await page.keyboard.press("KeyZ");
    if (!(await page.evaluate(() => navigator.userActivation.hasBeenActive)))
      throw new Error("the page took no press: its sound would stay off");
    const cdp = await ctx.newCDPSession(page);
    await cdp.send("Performance.enable");
    const chrome = (await cdp.send("Browser.getVersion")).product;
    // Measure refresh rate at rest, not while fast-forwarding to the first scene.
    if (!long && first) await untilFrame(tab, first.from - WARMUP);
    const rafHz = await rafRate(tab);
    const gpu = await gpuName(tab);
    if (profiled) {
      await cdp.send("Profiler.enable");
      await cdp.send("Profiler.setSamplingInterval", { interval: 250 });
    }
    const result = await play(tab, profiled, stem, { cdp, page, dir: profileDir(profile) });
    return { result, chrome, rafHz, gl: gl ? `${gpu} | ${gl}` : gpu };
  } finally {
    await within(browser.close(), 30_000, "closing Chrome");
  }
}

/**
 * The app on the iPhone from scratch: a new Hero with the save, the ROM
 * stored where the app keeps a picked one (storage.ts), the page opened
 * and on to its first frame. `prebuilt`: the engine this Mac built
 * (scripts/build-engine-web.sh, game/build.ts ?prebuilt) instead of the one
 * the page builds or stored. `opening`: called as the app's page opens.
 */
/** --picks: each page's Hero (pickOnly), made once. */
const heroes = new Map<string, string>();

async function openOnPhone(
  phone: Safari,
  app: string,
  romUrl: string,
  prebuilt: boolean,
  opening?: () => void,
  onStage?: (stage: string, ms: number) => boolean | undefined,
) {
  // Safari reuses the tab. Give each new game its own account so the warm-up
  // and three runs don't fill all four Hero slots. Picks share a single Hero.
  let hero = heroes.get(app);
  if (hero && PICK) await phone.goto(new URL("@dev-engine/blank", app).href);
  else hero = await prepare(phone, save as string, app, crypto.randomUUID());
  await phone.evaluate(
    async ({ url, mode, pick }) => {
      const root = await navigator.storage.getDirectory();
      // (--pick: under another name, streamed to it: the page holds no copy when it's dropped)
      if (pick) {
        await root.removeEntry("rom.nds").catch(() => {}); // (a ROM stored by an earlier pick: the page would skip its picker)
        const r = await fetch(url.replace(/\.nds$/, `.${pick}`));
        const w = await (await root.getFileHandle(`bench-pick.${pick}`, { create: true })).createWritable();
        await r.body?.pipeTo(w);
      } else {
        const rom = await (await fetch(url)).arrayBuffer();
        const w = await (await root.getFileHandle("rom.nds", { create: true })).createWritable();
        await w.write(rom);
        await w.close();
      }
      localStorage.setItem("dqix.display", mode);
    },
    { url: romUrl, mode: DISPLAY, pick: prebuilt ? null : (PICK ?? null) },
  );
  const url = runUrl(app, hero, prebuilt);
  if (Number(opt.picks) && PICK && !prebuilt) heroes.set(app, hero);
  if (prebuilt || !PICK) {
    const t0 = Date.now();
    opening?.();
    await phone.goto(url);
    return { url, start: await startUp(phone, t0, onStage) };
  }
  await phone.goto(url);
  for (
    let i = 0;
    !(await phone.evaluate(() => !!document.querySelector('input[type="file"]'), undefined));
    i++
  ) {
    if (i > 240) throw new Error("the page never showed its ROM picker");
    await new Promise((r) => setTimeout(r, 250));
  }
  const t0 = Date.now();
  opening?.();
  await phone.evaluate(async (pick) => {
    const root = await navigator.storage.getDirectory();
    const file = await (await root.getFileHandle(`bench-pick.${pick}`)).getFile();
    const dt = new DataTransfer();
    dt.items.add(file);
    window.dispatchEvent(new DragEvent("drop", { dataTransfer: dt, cancelable: true }));
  }, PICK);
  return { url, start: await startUp(phone, t0, onStage) };
}

/**
 * One run on the iPhone (iphone.ts): the app opened again in its Safari, on
 * the engine this Mac built (the page's own build crashes Safari too often
 * to measure the game behind it: firstStarts), through every scenario. Its
 * sound stays off: WebDriver has no press for the page to take (the same on
 * both sides).
 */
async function runIphone(tab: Safari, app: string, romUrl: string): Promise<RunOut> {
  await openOnPhone(tab, app, romUrl, true);
  const rafHz = await rafRate(tab);
  const gl = await gpuName(tab);
  const whole = phone?.meter.window(); // (watts: over the play, minutes long: the battery reads every 10-20 s)
  const result = await play(tab, false, "", null);
  const phoneWatts = whole?.watts();
  if (phoneWatts !== undefined) result.play = { measures: { phoneWatts } };
  return { result, chrome: tab.version, rafHz, gl };
}

/**
 * The iPhone's first start, as a new player's: in a new Safari session (its
 * storage empty) the page builds the game, timed stage by stage; when it
 * gets to the game, the page is opened again and finds it stored (a start).
 * A crash is noted with the phone's crash reports, not played again: how
 * often the build crashes is part of what this measures.
 */
async function firstStart(
  side: Side,
  attempt: number,
  app: string,
  romUrl: string,
  p: NonNullable<typeof phone>,
) {
  let run = `build ${attempt}`;
  const since = new Date(Date.now() - 2000);
  // (its page's peak memory, from its open, not the ROM stored before it: kept for a build that crashes too)
  let building: ReturnType<typeof p.meter.window> | undefined;
  try {
    await p.tab.close();
    p.tab = await safari();
    // (--pick: the ROM's check, from the drop to the build's first step, and the page's peak over it)
    let pick: { pickMs: number; pickPeakMB?: number } | undefined;
    const { url, start: built } = await openOnPhone(
      p.tab,
      app,
      romUrl,
      false,
      () => {
        building = p.meter.window();
      },
      (stage, ms) => {
        if (!PICK || pick || stage === "Checking your ROM") return;
        const peak = building?.peakMB() ?? 0;
        pick = { pickMs: ms, ...(peak && { pickPeakMB: peak }) };
        return false;
      },
    );
    if (!built.built) throw new Error("the page didn't build the game: was it stored already?");
    side.meta.starts?.push({ run, ...built });
    const peak = building?.peakMB() ?? 0;
    side.scenarios["first-start"]?.runs.push({
      buildStartMs: built.firstFrameMs,
      ...(peak && { buildPeakMB: peak }),
      ...pick,
    });
    // (--update: the objects a build keeps for a relink, written once the game starts, before the page goes)
    if (opt.update) await objectsKept(p.tab);
    run = `${run}, opened again`; // (a failure from here on isn't the build's)
    const t0 = Date.now();
    await p.tab.goto(url);
    const again = await startUp(p.tab, t0);
    side.meta.starts?.push({ run, ...again });
    side.scenarios.start?.runs.push({ startMs: again.firstFrameMs });
    console.log(
      said(
        side,
        `build ${attempt}: built and drew in ${(built.firstFrameMs / 1000).toFixed(1)} s${peak ? ` (its page at ${num(peak)} MB at most)` : ""}, opened again in ${(again.firstFrameMs / 1000).toFixed(1)} s`,
      ),
    );
    if (opt.update)
      await editedBuildCode(side, async () => {
        run = `build ${attempt}, after an update`;
        const t1 = Date.now();
        await p.tab.goto(url);
        const up = await startUp(p.tab, t1);
        side.meta.starts?.push({ run, ...up });
        side.scenarios["update-start"]?.runs.push({ updateStartMs: up.firstFrameMs });
        console.log(
          said(
            side,
            `build ${attempt}: after an update of the build code, ${up.built ? "built again" : "drew"} in ${(up.firstFrameMs / 1000).toFixed(1)} s`,
          ),
        );
      });
  } catch (e) {
    const error = (e instanceof Error ? e.message : String(e)).split("\n")[0] ?? "";
    await new Promise((r) => setTimeout(r, 10_000)); // (the phone writes its crash report)
    const crashes = crashReports(p.tab.udid, since);
    const peakMB = building?.peakMB() ?? 0;
    side.meta.failures?.push({
      run,
      error,
      crashes,
      ...(peakMB && { peakMB }),
      ...(e instanceof StartFailed && { stages: e.stages, ...(e.log && { log: e.log }) }),
    });
    console.log(said(side, `${run} failed: ${error}`));
    for (const c of crashes) console.log(`    ${c}`);
  }
}

/** Waits until the page kept the objects its build compiled (game/build.ts), up to a minute. */
async function objectsKept(tab: Safari) {
  for (let i = 0; i < 120; i++) {
    const kept = await tab.evaluate(async () => {
      const dir = await (await navigator.storage.getDirectory())
        .getDirectoryHandle("objects")
        .catch(() => null);
      if (!dir) return false;
      for await (const name of dir.keys())
        if ((await (await dir.getFileHandle(name)).getFile()).size > 1e6) return true;
      return false;
    }, undefined);
    if (kept) return;
    await new Promise((r) => setTimeout(r, 500));
  }
  console.log("  (no objects kept a minute after the game started: the update builds again)");
}

/**
 * Runs `go` while `side`'s build code has an edit that changes nothing it
 * does (a comment at the end of game/build.ts), once its dev server serves
 * it (vite.config.ts restarts for it: a new VITE_BUILD_CODE_VERSION); then
 * the file as it was, served again.
 */
async function editedBuildCode(side: Side, go: () => Promise<void>) {
  const file = join(rootOf(side.name), "apps/web/src/game/build.ts");
  const code = readFileSync(file, "utf8");
  const served = async () => {
    const r = await fetch(new URL("src/game/build.ts", side.app)).catch(() => null);
    return (r?.ok ? await r.text() : "").match(/"VITE_BUILD_CODE_VERSION":\s*"(\w+)"/)?.[1] ?? "";
  };
  const until = async (ok: (v: string) => boolean) => {
    for (let i = 0; !ok(await served()); i++) {
      if (i > 240) throw new Error(`${side.name}'s dev server never served its edited build code`);
      await new Promise((r) => setTimeout(r, 500));
    }
  };
  const before = await served();
  if (!before) throw new Error(`${side.name}'s build.ts has no VITE_BUILD_CODE_VERSION`);
  try {
    writeFileSync(file, `${code}// (bench --update: an edit to the build code alone)\n`);
    await until((v) => !!v && v !== before);
    await go();
  } finally {
    writeFileSync(file, code);
    await until((v) => v === before);
  }
}

/**
 * Empties the page's storage on the phone (OPFS: the ROMs, the game, its
 * objects, hundreds of MB). Each run's pages are new sites to Safari (new
 * ports), and their files stay with the phone: a night of runs filled its
 * storage, and the pages' writes failed ("UnknownError ... out of memory").
 */
async function clearSite(tab: Safari, page: string) {
  try {
    await tab.goto(new URL("@dev-engine/blank", page).href);
    await tab.evaluate(async () => {
      const root = await navigator.storage.getDirectory();
      const names: string[] = [];
      for await (const n of root.keys()) names.push(n);
      for (const n of names) await root.removeEntry(n, { recursive: true }).catch(() => {});
    }, undefined);
  } catch (e) {
    console.log(`  (couldn't empty ${page}'s storage on the phone: ${String(e).split("\n")[0]})`);
  }
}

/** --picks: the ROM dropped on the picker and checked (rom.ts), timed to the build's first step, then left. */
async function pickOnly(
  side: Side,
  attempt: number,
  app: string,
  romUrl: string,
  p: NonNullable<typeof phone>,
) {
  let window: ReturnType<typeof p.meter.window> | undefined;
  let got: RunMeasures | undefined;
  try {
    await openOnPhone(
      p.tab,
      app,
      romUrl,
      false,
      () => {
        window = p.meter.window();
      },
      (stage, ms) => {
        if (stage === "Checking your ROM") return false;
        const peak = window?.peakMB() ?? 0;
        got = { pickMs: ms, ...(peak && { pickPeakMB: peak }) };
        return true;
      },
    );
    if (!got) throw new Error("the page never got past the ROM's check");
    side.scenarios.pick?.runs.push(got);
    console.log(
      said(
        side,
        `pick ${attempt}: ${num((got.pickMs ?? 0) / 1000)} s, page at ${num(got.pickPeakMB ?? 0)} MB at most`,
      ),
    );
  } catch (e) {
    const error = (e instanceof Error ? e.message : String(e)).split("\n")[0] ?? "";
    side.meta.failures?.push({ run: `pick ${attempt}`, error, crashes: [] });
    console.log(said(side, `pick ${attempt} failed: ${error}`));
    await p.tab.close().catch(() => {});
    p.tab = await safari();
    return;
  }
  await p.tab.goto("about:blank"); // (its build stops)
}

/** A start that failed, with what it saw until then (bench-compare.ts's failures keep it). */
class StartFailed extends Error {
  constructor(
    message: string,
    readonly stages: Start["stages"],
    readonly log: Start["log"],
  ) {
    super(message);
  }
}

/** A start whose progress bar doesn't move for this long has failed (a build stuck in a run, say). */
const STALL_MS = 10 * 60_000;

/**
 * The page from its open (t0) to the game's first frame, polled every 250
 * ms: each step its progress bar showed (RomPicker.tsx, game/build.ts) and
 * when. The first run of a Safari session builds the game (its storage
 * starts empty). Fails on the page's error (role=alert), on a bar that
 * doesn't move for STALL_MS, or after 30 minutes;
 * a crash of the page ends the session, which fails the next poll.
 */
async function startUp(
  tab: Tab,
  t0: number,
  onStage?: (stage: string, ms: number) => boolean | undefined,
): Promise<Omit<Start, "run">> {
  const stages: Start["stages"] = [];
  const log: NonNullable<Start["log"]> = [];
  let logged = false; // (the page keeps its console: dev.ts keepConsole, which an older ref's lacks)
  const fail = (why: string) => new StartFailed(why, stages, logged ? log : undefined);
  /** The console lines read so far, of the page opened at `page` (its timeOrigin). */
  let read = { page: 0, lines: 0 };
  /** The progress bar's last step and percent, and when it moved last. */
  let progress = { at: "", since: Date.now() };
  for (;;) {
    const asked = tab
      .evaluate((read) => {
        const m = window.__dqix?.module;
        // (a page opened again starts its lines again)
        // (to the millisecond: WebDriver's numbers don't come back to the last digit)
        const from = Math.abs(performance.timeOrigin - read.page) < 1 ? read.lines : 0;
        return {
          page: performance.timeOrigin,
          logged: !!window.__dqixConsole,
          lines: window.__dqixConsole?.length ?? 0,
          frame: m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1,
          console: window.__dqixConsole?.slice(from) ?? [],
          stage: document.querySelector("[role=progressbar]")?.getAttribute("aria-label") ?? null,
          percent: document.querySelector("[role=progressbar]")?.getAttribute("aria-valuenow") ?? null,
          alert: document.querySelector("[role=alert]")?.textContent ?? null,
        };
      }, read)
      .catch((e) => (/invalid session id/.test(String(e)) ? ("ended" as const) : null)); // (else: the page between two)
    // (a page that doesn't answer, frozen say, is no answer: the stall cutoff still counts)
    let timer: ReturnType<typeof setTimeout> | undefined;
    const now = await Promise.race([
      asked,
      new Promise<null>((r) => (timer = setTimeout(() => r(null), 30_000))),
    ]);
    clearTimeout(timer);
    if (now === "ended") {
      const [stage, at] = stages.at(-1) ?? ["opening", 0];
      throw fail(
        `the session ended (the page crashed?) ${((Date.now() - t0) / 1000).toFixed(0)} s after the page's open, at "${stage}" (from ${(at / 1000).toFixed(0)} s)`,
      );
    }
    const ms = Date.now() - t0;
    if (now?.logged) logged = true;
    const last = stages.at(-1)?.[0];
    if (now) read = { page: now.page, lines: now.lines };
    for (const line of now?.console ?? []) {
      log.push([line, ms]);
      console.log(`  ${(ms / 1000).toFixed(1).padStart(6)} s  > ${line.slice(0, 300)}`);
    }
    if (now?.stage && now.stage !== last) {
      stages.push([now.stage, ms]);
      // (onStage says when it has seen enough: the start so far, not to its first frame)
      if (onStage?.(now.stage, ms)) return { built: false, stages, ...(logged && { log }), firstFrameMs: ms };
      console.log(`  ${(ms / 1000).toFixed(1).padStart(6)} s  ${now.stage}`);
    }
    if (now?.alert) throw fail(`the page said: ${now.alert} (after ${stages.map(([t]) => t).join(", ")})`);
    if (now && now.frame >= 1)
      return {
        built: stages.some(([t]) => /compil/i.test(t)),
        stages,
        ...(logged && { log }),
        firstFrameMs: ms,
      };
    const at = now ? `${now.stage}, ${now.percent}%` : progress.at;
    if (at !== progress.at) progress = { at, since: Date.now() };
    if (Date.now() - progress.since > STALL_MS)
      throw fail(
        `stuck at "${at || "no answer"}" for ${STALL_MS / 60_000} minutes (${(ms / 1000).toFixed(0)} s after the page's open)`,
      );
    if (ms > 30 * 60_000) throw fail(`no first frame after 30 minutes, at "${last}"`);
    await new Promise((r) => setTimeout(r, 250));
  }
}

/** Every scenario in turn, in a page at the game's start: what each measured. */
async function play(tab: Tab, profiled: boolean, stem: string, chrome: ChromeRun | null): Promise<RunResult> {
  const result: RunResult = {};
  for (const s of scenarios) {
    // Run the identical input script through the gaps. Restore normal pacing
    // before the throttle and all measurements, including the profiled run.
    if (chrome && !long) {
      const warmup = s.from - WARMUP;
      await chrome.page.evaluate(
        (f) => Object.assign(window, { __dqixPaced: false, __dqixPause: f }),
        warmup,
      );
      await untilFrame(tab, warmup);
      await chrome.page.evaluate(() => Object.assign(window, { __dqixPaced: true, __dqixPause: undefined }));
    }
    const settle = CPU > 1 ? 60 : 0; // (frames slowed before the window: it starts in a steady state)
    if ((await frameOf(tab)) >= s.from - settle)
      throw new Error(
        `${s.name}: the game is past frame ${s.from - settle} already (the run before it was slow)`,
      );
    if (CPU > 1 && chrome) {
      await untilFrame(tab, s.from - settle);
      await chrome.cdp.send("Emulation.setCPUThrottlingRate", { rate: CPU });
    }
    await untilFrame(tab, s.from);
    const want = s.expect;
    const a = await snapshot(tab, chrome);
    const before = a.state;
    const machine = a.chrome
      ? sampleMachine(a.chrome.procs, Math.round(FRAMES / 59.8261))
      : phone?.meter.window();
    let middle: Look;
    let after: Look;
    let b: Snapshot;
    let cpu: CpuProfile | null = null;
    let sampled: RunMeasures = {};
    try {
      if (profiled && chrome) await chrome.cdp.send("Profiler.start");
      await untilFrame(tab, s.from + FRAMES / 2);
      middle = await look(tab);
      await untilFrame(tab, s.from + FRAMES);
      if (profiled && chrome) cpu = (await chrome.cdp.send("Profiler.stop")).profile as CpuProfile;
      if (CPU > 1 && chrome) await chrome.cdp.send("Emulation.setCPUThrottlingRate", { rate: 1 });
      b = await snapshot(tab, chrome);
      after = b.state;
      if (profiled && chrome) {
        await dsScreens(chrome.page, join(OUT, stem, `${s.name}.png`));
        writeFileSync(join(OUT, stem, `${s.name}.cpuprofile`), JSON.stringify(cpu));
      }
    } finally {
      if (machine) sampled = await machine.stop();
    }
    // (moved: on both halves of the window, for the walk; neither, for the rest)
    const step = (p: typeof before, q: typeof before) => Math.hypot(q.x - p.x, q.z - p.z) > 0;
    const moved = want.moved
      ? step(before, middle) && step(middle, after)
      : step(before, middle) || step(middle, after);
    const seen = [before, middle, after];
    const wrong = [
      seen.some((x) => x.free !== want.free) && `the Hero ${want.free ? "not free to walk" : "free to walk"}`,
      moved !== want.moved && (want.moved ? "the Hero didn't move" : "the Hero moved"),
      seen.some((x) => x.battle !== want.battle) && (want.battle ? "no battle" : "a battle"),
      seen.some((x) => x.enhanced !== (DISPLAY === "enhanced")) &&
        `not ${DISPLAY} (Enhanced fell back to software?)`,
    ].filter(Boolean);
    if (wrong.length)
      throw new Error(
        `${s.name}, frames ${s.from}-${s.from + FRAMES}: ${wrong.join(", ")} (${JSON.stringify(seen)}): the script no longer plays this scenario (bench.ts SCENARIOS)`,
      );
    result[s.name] = {
      measures: { ...(await measure(tab, a, b)), ...sampled },
      ...(cpu && { profile: selfTime(cpu, Number(opt.top)) }),
    };
  }
  return result;
}

/** `p`, or an error saying `what` took too long (a run stuck somewhere stops the bench instead of hanging it). */
function within<T>(p: Promise<T>, ms: number, what: string): Promise<T> {
  let timer: ReturnType<typeof setTimeout> | undefined;
  return Promise.race([
    p,
    new Promise<never>((_, reject) => {
      timer = setTimeout(() => reject(new Error(`${what} took over ${ms / 1000} s`)), ms);
    }),
  ]).finally(() => clearTimeout(timer));
}

// ---- the runs

/** What one side's runs measured so far. */
interface Side {
  name: SideName;
  /** Its stack's page. */
  app: string;
  meta: Pick<
    BenchResult["meta"],
    "commit" | "dirty" | "chrome" | "rafHz" | "gl" | "load" | "starts" | "failures"
  >;
  stem: string;
  scenarios: Record<string, Scenario>;
}

/**
 * Each Chrome in a Bun process of its own: in one process, the third Chrome
 * or so lost its DevTools pipe a second after it started and the run hung
 * (Bun and Chrome's --remote-debugging-pipe; first-frame.ts's later runs too).
 * `kind`: a run's number (0, the profiled one), "cold-setup" (first-frame.ts's
 * untimed setup) or "cold" (one cold start); against `side`'s stack.
 */
/** The run's process now (own), stopped with this one: no Chrome of it outlives the bench lock. */
let running: ChildProcess | undefined;
for (const signal of ["SIGINT", "SIGTERM", "SIGHUP"] as const)
  process.on(signal, () => {
    running?.kill(signal);
    process.exit(1);
  });
async function own<T>(kind: string, minutes: number, side: Side): Promise<T> {
  const out = join(OUT, `.child-${process.pid}.json`);
  const p = spawn(
    process.execPath,
    [
      import.meta.filename,
      ...process.argv.slice(2),
      ...["--child", kind, "--child-out", out, "--stem", side.stem, "--side", side.name],
    ],
    // FRESH=1 empties a profile before its first run only (player.ts), not before each
    {
      stdio: "inherit",
      env: {
        ...process.env,
        APP: side.app,
        FRESH: kind === "0" || kind === "cold-setup" ? process.env.FRESH : "",
      },
    },
  );
  running = p;
  const code = await within(
    new Promise<number | null>((r) => p.on("exit", r)),
    minutes * 60_000,
    `run ${kind}`,
  ).catch((e) => {
    p.kill();
    throw e;
  });
  if (code !== 0) throw new Error(`run ${kind} failed (exit ${code})`);
  const result = JSON.parse(readFileSync(out, "utf8")) as T;
  rmSync(out);
  return result;
}

if (opt.child) {
  const names = profileNames(opt.side === "ref" ? "ref" : "this");
  const size = SIZES[SIZE === "iphone" ? "phone" : SIZE]; // (never the iPhone's: its runs are in this process)
  const chromeOpts = {
    viewport: size.viewport,
    more: size.more,
    display: DISPLAY,
    profile: names.cold,
  };
  const out =
    opt.child === "cold-setup"
      ? await firstFrames(rom, { runs: 0, ...chromeOpts })
      : opt.child === "cold"
        ? await firstFrames(rom, { runs: 1, setup: false, ...chromeOpts })
        : await run(opt.child === "0", names.runs, opt.stem ?? "");
  writeFileSync(opt["child-out"] ?? "", JSON.stringify(out));
  process.exit(0);
}

// The machine-wide lock (run.ts took it already for a run through it), then quiet runs only
await benchLock();
/** BENCH_MAX_LOAD: a run starts once the 1-minute load average is under it, and is set aside if it went over (default 3/4 of the cores). */
const DEFAULT_MAX_LOAD = Math.round(cpus().length * 0.75);
const MAX_LOAD = Number(process.env.BENCH_MAX_LOAD ?? DEFAULT_MAX_LOAD);
if (!(MAX_LOAD > 0)) throw new Error("BENCH_MAX_LOAD: a load average above 0");
/**
 * `go` once the machine is quiet (waiting up to 15 minutes for its load to
 * fall under MAX_LOAD), sampling the load every second meanwhile: what it
 * gave and the load's highest, or null if it went over MAX_LOAD (then it is
 * played again, up to 3 times; another program was busy).
 */
async function quiet<T>(what: string, go: () => Promise<T>): Promise<{ out: T; load: number }> {
  for (let tries = 1; ; tries++) {
    for (let waited = 0; (loadavg()[0] ?? 0) > MAX_LOAD && waited < 15 * 60; waited += 5) {
      if (!waited)
        console.log(`waiting for the machine's load (${loadavg()[0]?.toFixed(1)}) to fall under ${MAX_LOAD}`);
      await new Promise((r) => setTimeout(r, 5000));
    }
    let load = loadavg()[0] ?? 0;
    const sampler = setInterval(() => (load = Math.max(load, loadavg()[0] ?? 0)), 1000);
    const out = await go().finally(() => clearInterval(sampler));
    if (load <= MAX_LOAD) return { out, load };
    console.log(
      `${what} set aside: load up to ${load.toFixed(1)}, over BENCH_MAX_LOAD ${MAX_LOAD} (something else was busy)`,
    );
    if (tries >= 3) throw new Error(`${what}: the machine stayed too busy for a fair run`);
  }
}

/** Measured sides: the ref's (run.ts --ref), then this checkout's. */
const sides: Side[] = [];
const newSide = (name: SideName, app: string, commit: string, dirty: boolean, label?: string): Side => ({
  name,
  app,
  meta: {
    commit,
    dirty,
    chrome: "",
    rafHz: 0,
    gl: "",
    load: [],
    ...(DEVICE && { starts: [], failures: [] }),
  },
  stem: stemOf(commit, dirty, label),
  scenarios: Object.fromEntries([
    ...scenarios.map((s) => [s.name, { frames: [s.from, s.from + FRAMES], runs: [] } satisfies Scenario]),
    // (the iPhone's starts: a first one builds the game, the others find it stored)
    // (and its battery's watts over each run's play)
    ...(DEVICE
      ? [
          "play",
          "first-start",
          "start",
          ...(opt.update ? ["update-start"] : []),
          ...(Number(opt.picks) ? ["pick"] : []),
        ].map((n) => [n, { runs: [] } satisfies Scenario])
      : []),
  ]),
});
// (in turn, each result's name ends with its side: the two commits may be one)
const REF = process.env.APP_REF;
// Older dev pages understand ?fast but cannot return to normal pacing.
if (
  REF &&
  !long &&
  scenarios.length &&
  !readFileSync(join(rootOf("ref"), "apps/web/src/engine/engine.ts"), "utf8").includes("__dqixPaced")
)
  throw new Error("This ref cannot resume normal pacing. Use --long to compare both sides at normal pace.");
const sideLabel = (side: SideName) => (REF ? [opt.label, side].filter(Boolean).join("-") : opt.label);
if (REF) sides.push(newSide("ref", REF, process.env.REF_COMMIT || "?", false, sideLabel("ref")));
sides.push(newSide("this", APP, COMMIT, DIRTY, sideLabel("this")));
const ab = sides.length > 1;
/**
 * The sides in run i's order: ref first on even runs, last on odd ones (ABBA),
 * so a machine slowing down over the session weighs on both alike.
 */
const order = (i: number) => (i % 2 ? [...sides].reverse() : sides);
const said = (side: Side, what: string) => (ab ? `${side.name}: ${what}` : what);

for (const side of sides) {
  mkdirSync(join(OUT, side.stem), { recursive: true });
  // The profiles every run (a child process: player.ts passes them on) uses, held until the end
  profileDir(profileNames(side.name).runs);
  profileDir(profileNames(side.name).cold);
}
console.log(
  `bench: ${DISPLAY}, ${SIZE}${CPU > 1 ? `, CPU ${CPU}x slower` : ""}, ${DEVICE ? "on the iPhone" : HEADED ? "headed" : "headless"}, ${runs} runs (+1 ${DEVICE ? "not counted" : "profiled"})${ab ? `, ref ${process.env.REF_COMMIT} and this checkout in turn` : ""}`,
);
/**
 * --device iphone: its Safari, one session for every run (the games it
 * builds stay for it), and each side's page over the cable (iphone.ts).
 */
const phone = DEVICE
  ? await (async () => {
      for (const side of sides) {
        // (its runs play the engine this Mac built: runIphone)
        const r = await fetch(new URL("@dev-engine/dqix.wasm", side.app), { method: "HEAD" });
        // (no file: the dev server's page instead, 200 text/html)
        if (!r.ok || !r.headers.get("content-type")?.includes("wasm"))
          throw new Error(
            `${side.name}'s stack has no engine built here (${r.status} ${await r.text()}): scripts/build-engine-web.sh <rom.nds> in ${side.name === "ref" ? "build/ref" : "this checkout"}`,
          );
      }
      const host = phoneHost(opt.host);
      const f = await fronts(
        host,
        sides.map((side) => side.app),
        rom,
      );
      const tab = await safari().catch((e) => {
        f.close();
        throw e;
      });
      console.log(`iPhone: ${tab.device}, ${tab.version}, its pages from ${f.pages.join(", ")}`);
      const m = await meter(tab.udid).catch(async (e) => {
        await tab.close();
        f.close();
        throw e;
      });
      const p = {
        /** Its hardware (iphone.ts meter): each window's CPU, memory, GPU and battery. */
        meter: m,
        /** The session now (go() opens another after a crash). */
        tab,
        pages: new Map(sides.map((side, i) => [side, f.pages[i] ?? ""])),
        romUrl: f.romUrl,
        stop: async () => {
          m.stop();
          await p.tab.close();
          f.close();
        },
      };
      // (safaridriver goes with this process whatever stops it: iphone.ts)
      for (const signal of ["SIGINT", "SIGTERM", "SIGHUP"] as const)
        process.prependListener(signal, () => f.close());
      return p;
    })()
  : null;
/**
 * Run `kind` ("0": the first, unmeasured on an iPhone) of `side`, in its own
 * Chrome or on the iPhone. There, a run that fails (the page crashed: the
 * session ends with it) is noted with the phone's crash reports and played
 * again, up to 3 times, in a new session (on the engine this Mac built, like
 * every iPhone run: nothing to build).
 */
async function go(kind: string, minutes: number, side: Side): Promise<RunOut> {
  if (!phone) return own<RunOut>(kind, minutes, side);
  for (let attempt = 1; ; attempt++) {
    const since = new Date(Date.now() - 2000);
    try {
      return await within(
        runIphone(phone.tab, phone.pages.get(side) ?? "", phone.romUrl),
        minutes * 60_000,
        `run ${kind}`,
      );
    } catch (e) {
      const error = (e instanceof Error ? e.message : String(e)).split("\n")[0] ?? "";
      if (error.includes("creating the Hero: 409")) throw e; // a full account, never a Safari crash to retry
      await new Promise((r) => setTimeout(r, 10_000)); // (the phone writes its crash report)
      const crashes = crashReports(phone.tab.udid, since);
      side.meta.failures?.push({
        run: kind,
        error,
        crashes,
        ...(e instanceof StartFailed && { stages: e.stages, ...(e.log && { log: e.log }) }),
      });
      console.log(said(side, `run ${kind} failed (try ${attempt}): ${error}`));
      for (const c of crashes) console.log(`    ${c}`);
      if (attempt >= 3) throw e;
      await phone.tab.close();
      phone.tab = await safari();
    }
  }
}
if (scenarios.length)
  for (let i = 0; i <= runs; i++)
    for (const side of order(i)) {
      const t0 = Date.now();
      // (the first run on a profile builds the game: minutes; not measured, so not set aside.
      // The iPhone's: no load of this Mac's to wait for)
      const { out: r, load } =
        i === 0 || phone
          ? {
              out: await go(String(i), i === 0 && !phone ? (CPU > 1 ? 30 : 20) : 12, side),
              load: loadavg()[0] ?? 0,
            }
          : await quiet(said(side, `run ${i}`), () => go(String(i), CPU > 1 ? 12 : 5, side));
      if (i > 0 && !phone) side.meta.load.push(load); // (this Mac's: not what an iPhone run measures)
      const stopped = phone?.meter.error();
      if (stopped) throw new Error(`the iPhone's meter stopped, and its measures with it: ${stopped}`);
      side.meta.chrome = r.chrome;
      side.meta.rafHz = Math.round(r.rafHz);
      if (side.meta.gl && r.gl !== side.meta.gl)
        throw new Error(said(side, `run ${i} drew with another GL renderer: ${r.gl}, not ${side.meta.gl}`));
      side.meta.gl = r.gl;
      for (const [name, { measures, profile }] of Object.entries(r.result)) {
        const sc = side.scenarios[name];
        if (!sc) continue;
        if (profile) {
          sc.profile = profile.entries;
          sc.kinds = profile.kinds;
        } else if (i > 0) sc.runs.push(measures);
      }
      const busy = Object.entries(r.result)
        .map(([n, x]) =>
          n === "play"
            ? `the phone at ${num(x.measures.phoneWatts ?? 0)} W`
            : phone
              ? `${n} ${num(x.measures.fps ?? 0)} fps, engine ${num(x.measures.engineMs ?? 0)} ms, page CPU ${num(x.measures.phonePageCpuPct ?? 0)}%`
              : `${n} ${num(x.measures.busyPct ?? 0)}%`,
        )
        .join(", ");
      console.log(
        said(
          side,
          `${i === 0 ? (phone ? "first run (not counted)" : "profiled run") : `run ${i}`} (${((Date.now() - t0) / 1000).toFixed(0)} s, load up to ${load.toFixed(1)}): ${phone ? "" : "main thread busy "}${busy}`,
        ),
      );
    }
if (phone) for (const side of sides) await clearSite(phone.tab, phone.pages.get(side) ?? ""); // (the runs' ROM)
if (phone)
  for (let i = 1; i <= Number(opt.picks); i++)
    for (const side of order(i)) {
      await pickOnly(side, i, phone.pages.get(side) ?? "", phone.romUrl, phone);
      await clearSite(phone.tab, phone.pages.get(side) ?? "");
    }
if (phone) heroes.clear(); // (the builds' sessions are new: a Hero of their own)
if (phone)
  for (let i = 1; i <= Number(opt.builds); i++)
    for (const side of order(i)) {
      await firstStart(side, i, phone.pages.get(side) ?? "", phone.romUrl, phone);
      await clearSite(phone.tab, phone.pages.get(side) ?? "");
      const stopped = phone.meter.error();
      if (stopped) throw new Error(`the iPhone's meter stopped, and its measures with it: ${stopped}`);
    }
await phone?.stop();
if (cold)
  try {
    // (the ROM stored in first-frame's profile, the game built: once a side)
    for (const side of sides) await own("cold-setup", 15, side);
    const times = new Map(sides.map((side) => [side, [] as number[]]));
    for (let i = 0; i < runs; i++)
      for (const side of order(i))
        times
          .get(side)
          ?.push(...(await quiet(said(side, "cold start"), () => own<number[]>("cold", 5, side))).out);
    for (const [side, t] of times)
      side.scenarios["cold-start"] = { runs: t.map((firstFrameMs) => ({ firstFrameMs })) };
  } catch (e) {
    console.log(`! no cold starts: ${e instanceof Error ? e.message : e}`);
    process.exitCode = 1; // (the rest is still written below)
  }

// ---- the report

const files = new Map<Side, { file: string; result: BenchResult }>();
for (const side of sides) {
  const result: BenchResult = {
    meta: {
      date: DATE,
      ...side.meta,
      maxLoad: MAX_LOAD,
      diagnostic: MAX_LOAD > DEFAULT_MAX_LOAD,
      machine: phone ? phone.tab.device : `${cpus()[0]?.model ?? "?"}, ${cpus().length} cores`,
      os: `${process.platform} ${release()}`,
      save: createHash("sha256").update(readFileSync(save)).digest("hex").slice(0, 12),
      display: DISPLAY,
      size: SIZE,
      cpu: CPU,
      headless: !phone && !HEADED,
      prebuilt: !!phone || !!process.env.PREBUILT,
    },
    scenarios: side.scenarios,
  };
  if (ab) console.log(`\n==== ${side.name} (${side.meta.commit}${side.meta.dirty ? "+changes" : ""})`);
  for (const [name, sc] of Object.entries(side.scenarios)) {
    console.log(
      `\n${name}${sc.frames ? ` (engine frames ${sc.frames.join("-")})` : ""}, ${sc.runs.length} runs`,
    );
    console.log(
      `  ${"".padEnd(52)} ${"median".padStart(7)} ${"".padEnd(6)} ${"min..max".padStart(15)}  spread`,
    );
    for (const m of Object.keys(MEASURES) as Measure[]) {
      const v = values(sc, m);
      if (!v.length) continue;
      const s = stats(v);
      console.log(
        `  ${MEASURES[m].label.padEnd(52)} ${num(s.median).padStart(7)} ${MEASURES[m].unit.padEnd(6)} ${`${num(s.min)}..${num(s.max)}`.padStart(15)}  ${(s.spread * 100).toFixed(1)}%`,
      );
    }
    if (sc.kinds)
      console.log(
        `  profiled, self time, % of wall: ${Object.entries(sc.kinds)
          .map(([k, v]) => `${k} ${v.toFixed(1)}`)
          .join(", ")}`,
      );
    for (const e of sc.profile ?? [])
      console.log(`    ${e.pct.toFixed(1).padStart(5)}%  ${e.name}${e.where ? `  (${e.where})` : ""}`);
  }
  const file = join(OUT, `${side.stem}.json`);
  writeFileSync(file, `${JSON.stringify(result, null, 2)}\n`);
  files.set(side, { file, result });
}
const [a, b] = sides.map((side) => files.get(side));
if (a && b) {
  // Run after run: the fair comparison (bench-compare.ts)
  console.log(`\n==== ref -> this (bench-compare.ts)\n`);
  if (compare(a.result, b.result, { before: a.file, after: b.file })) process.exitCode = 1;
} else if (a) console.log(`\n${a.file}\ncompare: bun e2e/bench-compare.ts <before.json> ${a.file}`);
