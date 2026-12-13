/**
 * Compares two e2e/bench.ts results (before, after): for every scenario and
 * measure in both, the medians, the change, and a flag where the change is
 * beyond the noise: every run of one side is beyond every run of the other,
 * and the medians differ by more than 1% and by more than the measure's
 * `floor` (with 5 runs each, identical code puts one measure's runs apart
 * about 1 time in 126; with this many measures, the floors keep small ones
 * quiet). A heuristic, not a test: runs made at different times
 * aren't alike (heat, other programs: the same commit half an hour later
 * came out 10-15% slower), so measure both in one session, run after run
 * (bench.ts through run.ts --ref, which prints this at its end). To see
 * this machine's noise, compare a commit with itself that way. At least 3
 * runs a side. "worse" and
 * "better" follow what is better for that measure (lower, except frames per
 * second).
 *
 *   bun e2e/bench-compare.ts <before.json> <after.json> [--all]
 *
 * --all prints every measure, not only the flagged ones. It says when the two
 * ran differently (another machine, Chrome, GL renderer, save, display, size, CPU slowdown,
 * headless or not, display refresh rate), since then they don't compare. Exits 1 when
 * something is worse. Doesn't need a stack: run it straight with bun.
 */
import { readFileSync } from "node:fs";
import { parseArgs } from "node:util";

/**
 * What bench.ts measures, per scenario and run. Lower is better unless
 * `higher`. `floor`: the smallest change (in its unit) that bench-compare.ts
 * calls a change.
 */
export const MEASURES = {
  busyPct: { label: "main thread busy, % of wall time", unit: "%", floor: 0.3 },
  busyMs: { label: "main thread per frame", unit: "ms", floor: 0.05 },
  engineMs: { label: "  the engine's frame (wasm, its glue, GL calls)", unit: "ms", floor: 0.05 },
  engineP95Ms: { label: "  the engine's frame, 95th percentile", unit: "ms", floor: 0.1 },
  pageMs: { label: "  the page's own frame work (onFrame)", unit: "ms", floor: 0.02 },
  otherMs: { label: "  other tasks (React, network, timers, GC)", unit: "ms", floor: 0.05 },
  fps: { label: "engine frames per second", unit: "fps", higher: true, floor: 0.1 },
  behindFrames: { label: "frames behind the DS's 59.83 fps", unit: "frames", floor: 1 },
  intervalP99Ms: { label: "frame interval, 99th percentile", unit: "ms", floor: 0.5 },
  intervalMaxMs: { label: "frame interval, longest", unit: "ms", floor: 2 },
  lateFramesPct: { label: "engine frames over 1.5 DS frames apart, %", unit: "%", floor: 0.5 },
  skippedPct: { label: "pictures skipped to keep the pace (frame skip), %", unit: "%", floor: 0.5 },
  chromeCpuPct: { label: "Chrome CPU, all processes (100 = a core)", unit: "%", floor: 1 },
  rendererCpuPct: { label: "  renderer (the page)", unit: "%", floor: 1 },
  gpuCpuPct: { label: "  GPU process", unit: "%", floor: 0.5 },
  browserCpuPct: { label: "  browser process", unit: "%", floor: 0.5 },
  otherCpuPct: { label: "  other (network, audio, storage)", unit: "%", floor: 0.5 },
  energy: { label: "energy impact, Chrome (macOS top POWER)", unit: "", floor: 1 },
  gpuBusyPct: { label: "GPU busy, whole machine (Mac: ioreg; iPhone: its own)", unit: "%", floor: 1 },
  phonePageCpuPct: { label: "iPhone: Safari's page process CPU (100 = a core)", unit: "%", floor: 1 },
  phoneGpuCpuPct: { label: "  Safari's GPU process CPU", unit: "%", floor: 0.5 },
  phonePageMB: { label: "iPhone: page process memory (footprint)", unit: "MB", floor: 5 },
  phoneGpuMB: { label: "  GPU process memory (footprint)", unit: "MB", floor: 5 },
  phonePower: {
    label: "iPhone: energy impact, page and GPU processes (sysmon powerScore)",
    unit: "",
    floor: 1,
  },
  phoneTempC: {
    label: "iPhone: battery temperature, its latest reading at the window's end",
    unit: "°C",
    floor: 0.3,
  },
  phoneWatts: {
    label: "iPhone: battery drain over a run's play, whole phone (unplugged)",
    unit: "W",
    floor: 0.05,
  },
  chromeMB: { label: "Chrome memory, all processes (RSS)", unit: "MB", floor: 5 },
  rendererMB: { label: "  renderer", unit: "MB", floor: 5 },
  gpuMB: { label: "  GPU process", unit: "MB", floor: 5 },
  chromeFootprintMB: { label: "Chrome memory, all processes (footprint)", unit: "MB", floor: 5 },
  rendererFootprintMB: { label: "  renderer", unit: "MB", floor: 5 },
  gpuFootprintMB: { label: "  GPU process (with the GPU's memory)", unit: "MB", floor: 5 },
  jsHeapMB: { label: "JS heap used", unit: "MB", floor: 1 },
  wasmMB: { label: "wasm memory", unit: "MB", floor: 1 },
  firstFrameMs: { label: "cold start to the first frame (e2e/first-frame.ts)", unit: "ms", floor: 10 },
  buildStartMs: {
    label: "first start: the page to the first frame, the game built in it",
    unit: "ms",
    floor: 500,
  },
  buildPeakMB: {
    label: "first start: page process memory, peak while it built (iPhone)",
    unit: "MB",
    floor: 10,
  },
  pickMs: {
    label: "first start: the ROM dropped to the build's first step (bench --pick)",
    unit: "ms",
    floor: 100,
  },
  pickPeakMB: {
    label: "first start: page process memory, peak while the ROM was checked",
    unit: "MB",
    floor: 10,
  },
  startMs: { label: "start: the page to the first frame, the game stored", unit: "ms", floor: 100 },
  updateStartMs: {
    label: "start after an update of the build code alone: the page to the first frame",
    unit: "ms",
    floor: 100,
  },
} as const satisfies Record<string, { label: string; unit: string; floor: number; higher?: true }>;
export type Measure = keyof typeof MEASURES;
export type RunMeasures = Partial<Record<Measure, number>>;

/** One function's share of a profiled window (CDP Profiler, self time). */
export interface ProfileEntry {
  name: string;
  /** "wasm", a JS file:line, or "" for the browser's own (GL calls, (program), (garbage collector)). */
  where: string;
  ms: number;
  /** Of the window's wall time. */
  pct: number;
}

export interface Scenario {
  /** The engine frames measured, from and to (fixed; bench.ts SCENARIOS). */
  frames?: [number, number];
  runs: RunMeasures[];
  /** Self time by function, from the profiled run (not one of `runs`). */
  profile?: ProfileEntry[];
  /** Self time by kind over the profiled window, % of wall: wasm, js, native (the browser's own), gc, idle. */
  kinds?: Record<string, number>;
}

/** A start on the iPhone: what the page showed when, and when the game drew its first frame. */
export interface Start {
  run: string;
  /** The game was built (not stored): a first start. */
  built: boolean;
  stages: [text: string, ms: number][];
  /** The page's console lines then (dev.ts keepConsole: the build's retries and phase times). */
  log?: [text: string, ms: number][];
  firstFrameMs: number;
}

export interface BenchResult {
  meta: {
    date: string;
    commit: string;
    dirty: boolean;
    machine: string;
    os: string;
    chrome: string;
    /** The display's refresh rate the page saw (requestAnimationFrame per second). */
    rafHz: number;
    /** The GPU Chrome drew with (SwiftShader is software), then Enhanced's own line ("... 3D at 2x"; none in Classic). */
    gl: string;
    /** Each measured run's highest 1-minute load average (bench.ts sets aside runs over maxLoad). */
    load: number[];
    /** BENCH_MAX_LOAD the runs were held to. */
    maxLoad?: number;
    /** Held to a looser load than the machine's default: for a look, not a comparison. */
    diagnostic?: boolean;
    /** sha256 of the save, first 12 hex. */
    save: string;
    display: string;
    size: string;
    /** --cpu: the page's main thread this many times slower (CDP), 1 when unset (older results: absent). */
    cpu?: number;
    headless: boolean;
    prebuilt: boolean;
    /** --device iphone: each start's stages (the page's progress bar: its text, ms from the page's open), in run order. */
    starts?: Start[];
    /** --device iphone: runs that failed (the page crashed, the session ended), and the phone's crash reports then. */
    failures?: {
      run: string;
      error: string;
      crashes: string[];
      /** The page's process's peak memory (footprint, MB) until then: a first build's, on the iPhone. */
      peakMB?: number;
      stages?: Start["stages"];
      log?: Start["log"];
    }[];
  };
  scenarios: Record<string, Scenario>;
}

/** In the page, count the display's refreshes over one second for bench.ts. */
export function refreshRate(): Promise<number> {
  return new Promise((done) => {
    // Use complete intervals between callback timestamps. The first wait can be a fraction of a frame.
    let t0: number | undefined;
    let n = 0;
    const tick = (t: number) => {
      if (t0 === undefined) t0 = t;
      else n++;
      if (t - t0 < 1000) requestAnimationFrame(tick);
      else done((n / (t - t0)) * 1000);
    };
    requestAnimationFrame(tick);
  });
}

export interface Stats {
  median: number;
  min: number;
  max: number;
  /** (max - min) / median, as a fraction. */
  spread: number;
}
export function stats(xs: number[]): Stats {
  const s = [...xs].sort((a, b) => a - b);
  const n = s.length;
  const median = n % 2 ? (s[(n - 1) / 2] ?? 0) : ((s[n / 2 - 1] ?? 0) + (s[n / 2] ?? 0)) / 2;
  const min = s[0] ?? 0;
  const max = s[n - 1] ?? 0;
  return { median, min, max, spread: median ? (max - min) / Math.abs(median) : 0 };
}

export const values = (sc: Scenario, m: Measure) =>
  sc.runs.map((r) => r[m]).filter((v): v is number => v !== undefined);

/** A number for a table: 3 significant digits, at most 2 decimals. */
export function num(v: number): string {
  const a = Math.abs(v);
  return a >= 100 ? v.toFixed(0) : a >= 10 ? v.toFixed(1) : v.toFixed(2);
}

/** For results from before bench.ts set busy runs aside: a load over this as a run started skewed it. */
const BUSY = 4;
/** Runs a side needs for a verdict. */
const MIN_RUNS = 3;

/** "worse", "better" or null (within the noise, or too few runs): see the header. */
export function verdict(m: Measure, before: number[], after: number[]): "worse" | "better" | null {
  const b = stats(before);
  const a = stats(after);
  if (before.length < MIN_RUNS || after.length < MIN_RUNS) return null;
  const up = a.min > b.max;
  const down = a.max < b.min;
  if (!up && !down) return null;
  const change = Math.abs(a.median - b.median);
  if (change <= MEASURES[m].floor || change <= 0.01 * Math.abs(b.median)) return null;
  const higher = "higher" in MEASURES[m];
  return up === higher ? "better" : "worse";
}

/**
 * Prints the comparison of two results (see the header), `before` and `after`
 * named as given: how many measures are worse.
 */
export function compare(
  before: BenchResult,
  after: BenchResult,
  names: { before: string; after: string },
  all = false,
): number {
  console.log(`before: ${names.before} (${before.meta.commit}${before.meta.dirty ? "+changes" : ""})`);
  console.log(`after:  ${names.after} (${after.meta.commit}${after.meta.dirty ? "+changes" : ""})`);
  for (const k of [
    "machine",
    "chrome",
    "save",
    "display",
    "size",
    "cpu",
    "headless",
    "prebuilt",
    "rafHz",
    "gl",
  ] as const)
    if (String(before.meta[k] ?? (k === "cpu" ? 1 : "")) !== String(after.meta[k] ?? (k === "cpu" ? 1 : "")))
      console.log(`! ran differently: ${k} ${before.meta[k]} vs ${after.meta[k]} (not a fair comparison)`);
  for (const [k, m] of [
    ["before", before],
    ["after", after],
  ] as const)
    if (m.meta.diagnostic)
      console.log(
        `! ${k} ran with BENCH_MAX_LOAD ${m.meta.maxLoad}, over the default: for a look, not a comparison`,
      );
    else if (m.meta.maxLoad === undefined && Math.max(...m.meta.load) > BUSY)
      console.log(
        `! the machine was busy ${k}: load ${m.meta.load.map((l) => l.toFixed(1)).join(", ")} as its runs started (over ${BUSY} skews them)`,
      );
  for (const [k, m] of [
    ["before", before],
    ["after", after],
  ] as const)
    for (const f of m.meta.failures ?? [])
      console.log(`! ${k}: run ${f.run} failed: ${f.error}${f.crashes.map((c) => `\n    ${c}`).join("")}`);

  let worse = 0;
  for (const [name, b] of Object.entries(before.scenarios)) {
    const a = after.scenarios[name];
    if (!a) {
      console.log(`\n${name}: only in before`);
      continue;
    }
    if (String(b.frames) !== String(a.frames))
      throw new Error(
        `${name}: different engine frames (${b.frames} vs ${a.frames}). Use the same bench and --long setting on both sides.`,
      );
    const rows: string[] = [];
    for (const m of Object.keys(MEASURES) as Measure[]) {
      const bv = values(b, m);
      const av = values(a, m);
      if (!bv.length || !av.length) continue;
      const v = verdict(m, bv, av);
      if (!v && !all) continue;
      if (v === "worse") worse++;
      const bs = stats(bv);
      const as = stats(av);
      const change = bs.median ? ((as.median - bs.median) / Math.abs(bs.median)) * 100 : 0;
      const sign = change >= 0 ? "+" : "";
      rows.push(
        `  ${MEASURES[m].label.padEnd(52)} ${num(bs.median).padStart(7)} -> ${num(as.median).padStart(7)} ${MEASURES[m].unit.padEnd(6)} ${`${sign}${change.toFixed(1)}%`.padStart(8)}  ${v ? v.toUpperCase() : ""}`,
      );
    }
    console.log(`\n${name} (${b.runs.length} vs ${a.runs.length} runs)`);
    if (b.runs.length < MIN_RUNS || a.runs.length < MIN_RUNS)
      console.log(`  too few runs for a verdict (${MIN_RUNS} a side)`);
    console.log(rows.length ? rows.join("\n") : "  no change beyond the noise");
  }
  for (const name of Object.keys(after.scenarios))
    if (!before.scenarios[name]) console.log(`\n${name}: only in after`);
  // The iPhone's first builds (bench.ts --builds): crashing more often is worse, whatever the times say
  const tried = (m: BenchResult) => (m.scenarios["first-start"]?.runs.length ?? 0) + crashed(m);
  const crashed = (m: BenchResult) => (m.meta.failures ?? []).filter((f) => /^build \d+$/.test(f.run)).length;
  if (tried(before) || tried(after)) {
    const more = crashed(after) > crashed(before);
    if (more) worse++;
    console.log(
      `\nfirst builds failed: ${crashed(before)}/${tried(before)} -> ${crashed(after)}/${tried(after)}  ${more ? "WORSE" : ""}`,
    );
  }
  console.log(worse ? `\n${worse} measure(s) worse` : "\nnothing worse");
  return worse;
}

if (import.meta.main) {
  const { values: opt, positionals } = parseArgs({
    allowPositionals: true,
    options: { all: { type: "boolean", default: false } },
  });
  const [beforePath, afterPath] = positionals;
  if (!beforePath || !afterPath)
    throw new Error("usage: bun e2e/bench-compare.ts <before.json> <after.json> [--all]");
  const read = (path: string) => JSON.parse(readFileSync(path, "utf8")) as BenchResult;
  const worse = compare(read(beforePath), read(afterPath), { before: beforePath, after: afterPath }, opt.all);
  process.exitCode = worse ? 1 : 0;
}
