/**
 * Times the first visit's build of the game from the ROM (game/build.ts), in
 * a fresh browser profile: ROM picked -> each build phase -> the Hero list,
 * with the browser's peak memory (all its processes, sampled), and the ROM's
 * check alone (rom.ts: from the pick to the build's first step, and the
 * renderer's peak over it). rom.nds may be a .zip with the ROM inside. Through
 * e2e/run.ts (a stack of its own):
 *
 *   bun e2e/run.ts build-time rom.nds [--phone] [--cores n] [--mbps n] [--params a=1&b=2] [--resume]
 *
 * --phone: an iPhone's user agent and size (the app's SMALL_DEVICE path).
 * --resume: reloads the page partway through compiling (as iOS does to a tab
 * it stopped in the background) and checks the build picks up where it was.
 * --cores n: the tab sees n cores. --mbps n: the network at n Mbit/s down.
 * --params: more URL params for the app.
 */
import { execSync } from "node:child_process";
import { mkdtempSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { parseArgs } from "node:util";
import { chromium } from "playwright-core";
import { CHROME } from "./chrome";
import { APP } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    phone: { type: "boolean", default: false },
    cores: { type: "string" },
    params: { type: "string", default: "" },
    mbps: { type: "string" },
    resume: { type: "boolean", default: false },
  },
});
const rom = positionals[0];
if (!rom)
  throw new Error(
    "usage: bun e2e/run.ts build-time rom.nds [--phone] [--cores n] [--mbps n] [--params a=1] [--resume]",
  );

const dir = mkdtempSync(join(tmpdir(), "dqix-build-time-"));
const context = await chromium.launchPersistentContext(dir, {
  channel: CHROME,
  headless: true,
  viewport: opt.phone ? { width: 844, height: 390 } : { width: 1280, height: 800 },
  ...(opt.phone && {
    userAgent:
      "Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.0 Mobile/15E148 Safari/604.1",
  }),
});
const cores = Number(opt.cores);
if (cores)
  await context.addInitScript(
    (n) => Object.defineProperty(navigator, "hardwareConcurrency", { get: () => n }),
    cores,
  );

/** The browser's memory now (MB): its renderers' and all its processes' resident sizes. */
function memory(): { renderer: number; total: number } {
  const rows = execSync("ps -A -o pid=,ppid=,rss=,command=", { maxBuffer: 1 << 26 })
    .toString()
    .trim()
    .split("\n")
    .map((l) => {
      const [pid, ppid, rss, ...cmd] = l.trim().split(/\s+/);
      return { pid: Number(pid), ppid: Number(ppid), rss: Number(rss) / 1024, cmd: cmd.join(" ") };
    });
  const root = rows.find((r) => r.cmd.includes(dir) && !r.cmd.includes("--type="));
  if (!root) return { renderer: 0, total: 0 };
  const tree = new Set([root.pid]);
  for (let grew = true; grew; ) {
    grew = false;
    for (const r of rows)
      if (tree.has(r.ppid) && !tree.has(r.pid)) {
        tree.add(r.pid);
        grew = true;
      }
  }
  const mine = rows.filter((r) => tree.has(r.pid));
  return {
    renderer: Math.round(
      Math.max(0, ...mine.filter((r) => r.cmd.includes("--type=renderer")).map((r) => r.rss)),
    ),
    total: Math.round(mine.reduce((s, r) => s + r.rss, 0)),
  };
}
let last = "";
let start = Date.now();
const at = () => `${((Date.now() - start) / 1000).toFixed(1)}s`;
const peak = { renderer: 0, total: 0 };
let peakAt = "";
/** While the page checks the ROM (until the build's first step): the renderer's peak then. */
let picking = true;
let pickPeak = 0;
const sampler = setInterval(() => {
  const m = memory();
  if (picking) pickPeak = Math.max(pickPeak, m.renderer);
  if (m.renderer > peak.renderer) peakAt = `${at()} (${last.slice(0, 40)})`;
  peak.renderer = Math.max(peak.renderer, m.renderer);
  peak.total = Math.max(peak.total, m.total);
}, 250);

// The screen's wake lock (wake.ts): how many the page holds now, in window.__wakeLocks
await context.addInitScript(() => {
  const w = window as Window & { __wakeLocks?: number };
  w.__wakeLocks = 0;
  const request = navigator.wakeLock?.request.bind(navigator.wakeLock);
  if (!request) return;
  navigator.wakeLock.request = async (type) => {
    const lock = await request(type);
    w.__wakeLocks = (w.__wakeLocks ?? 0) + 1;
    lock.addEventListener("release", () => {
      w.__wakeLocks = (w.__wakeLocks ?? 0) - 1;
    });
    return lock;
  };
});
const wakeLocks = () => page.evaluate(() => (window as Window & { __wakeLocks?: number }).__wakeLocks ?? 0);
let awakeWhileCompiling = false;
const page = context.pages()[0] ?? (await context.newPage());
// --mbps n: the network throttled to n Mbit/s down (a phone's), with 60 ms of latency
if (opt.mbps) {
  const cdp = await context.newCDPSession(page);
  await cdp.send("Network.enable");
  await cdp.send("Network.emulateNetworkConditions", {
    offline: false,
    latency: 60,
    downloadThroughput: (Number(opt.mbps) * 1e6) / 8,
    uploadThroughput: 5e6 / 8,
  });
}
let built = false;
let reused = 0; // files the build after the reload didn't compile again
page.on("console", (m) => {
  const text = m.text();
  if (!text.startsWith("[build]")) return;
  console.log(`${at()} ${text}`);
  if (text.startsWith("[build] {")) built = true; // (its timings: the last line)
  const kept = text.match(/^\[build\] (\d+) of \d+ files compiled on an earlier try/);
  if (kept) reused = Number(kept[1]);
});
/** The objects the build has kept so far (build.ts PARTIAL). */
const keptObjects = () =>
  page.evaluate(async () => {
    let n = 0;
    const walk = async (d: FileSystemDirectoryHandle): Promise<void> => {
      for await (const h of d.values())
        if (h.kind === "directory") await walk(h);
        else if (h.name.endsWith(".o")) n++;
    };
    const builds = await (await navigator.storage.getDirectory()).getDirectoryHandle("builds", {
      create: true,
    });
    for await (const h of builds.values())
      if (h.kind === "directory" && h.name.endsWith(".partial")) await walk(h);
    return n;
  });
let reloaded = false;
page.on("pageerror", (e) => console.log("pageerror:", e.message));
await page.goto(`${APP}?${opt.params}`);
await page.locator('input[type="file"]').waitFor({ state: "attached" });
start = Date.now();
await page.locator('input[type="file"]').setInputFiles(rom);
for (;;) {
  // what the build's bar says it's doing (in the landing page's drop zone), else the page's first line of text
  const text = await page.evaluate(
    () =>
      document.querySelector("[role=progressbar]")?.getAttribute("aria-label") ??
      // biome-ignore lint/performance/useDomNodeTextContent: the text as shown, its first line
      document.body.innerText.split("\n")[0] ??
      "",
  );
  if (text !== last) {
    console.log(`${at()}  ${text.slice(0, 80)}`);
    last = text;
    if (picking && text && !/Checking your ROM/.test(text)) {
      picking = false;
      pickPeak = Math.max(pickPeak, memory().renderer);
      console.log(`picked: the ROM checked in ${at()}, renderer at ${pickPeak} MB at most`);
    }
  }
  if (/Couldn|failed|Error|went wrong|exit /i.test(text)) throw new Error(`the build failed: ${text}`);
  if (opt.resume && !reloaded && /Compiling/.test(text) && (await keptObjects()) >= 5) {
    console.log(`${at()}  reloading, ${await keptObjects()} files compiled`);
    reloaded = true;
    await page.reload();
  }
  if (/Compiling/.test(text) && !awakeWhileCompiling) awakeWhileCompiling = (await wakeLocks()) > 0;
  if (built && !/Saving|Linking/.test(text)) break;
  if (Date.now() - start > 15 * 60_000) throw new Error("timed out");
  await new Promise((r) => setTimeout(r, 100));
}
if (!awakeWhileCompiling) throw new Error("the screen wasn't kept on while compiling");
if (await wakeLocks()) throw new Error("the screen is still kept on after the build");
if (opt.resume && !reused) throw new Error("the build after the reload compiled every file again");
console.log(
  `total ${at()}  peak memory: renderer ${peak.renderer} MB at ${peakAt}, browser ${peak.total} MB`,
);
clearInterval(sampler);
await context.close();
rmSync(dir, { recursive: true, force: true });
