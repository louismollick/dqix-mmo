/**
 * Times the first visit's build of the game from the ROM (game/build.ts), in
 * a fresh browser profile: ROM picked -> each build phase -> the Hero list,
 * with the browser's peak memory (all its processes, sampled).
 *
 *   bun e2e/run.ts build-time rom.nds [--phone] [--cores n] [--mbps n] [--params a=1&b=2]
 *
 * --phone: an iPhone's user agent and size (the app's SMALL_DEVICE path).
 * --cores n: the tab sees n cores. --mbps n: the network at n Mbit/s down.
 * --params: more URL params for the app. docs/spikes/first-build-time.md has numbers.
 * Through e2e/run.ts (a stack of its own):
 */
import { execSync } from "node:child_process";
import { mkdtempSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { parseArgs } from "node:util";
import { chromium } from "playwright-core";
import { APP } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    phone: { type: "boolean", default: false },
    cores: { type: "string" },
    params: { type: "string", default: "" },
    mbps: { type: "string" },
  },
});
const rom = positionals[0];
if (!rom)
  throw new Error("usage: bun e2e/run.ts build-time rom.nds [--phone] [--cores n] [--mbps n] [--params a=1]");

const dir = mkdtempSync(join(tmpdir(), "dqix-build-time-"));
const context = await chromium.launchPersistentContext(dir, {
  channel: "chrome",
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
const sampler = setInterval(() => {
  const m = memory();
  if (m.renderer > peak.renderer) peakAt = `${at()} (${last.slice(0, 40)})`;
  peak.renderer = Math.max(peak.renderer, m.renderer);
  peak.total = Math.max(peak.total, m.total);
}, 250);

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
page.on("console", (m) => {
  if (!m.text().startsWith("[build]")) return;
  built = true;
  console.log(`${at()} ${m.text()}`);
});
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
  }
  if (/Couldn|failed|Error|went wrong/i.test(text)) break;
  if (built && !/Saving|Linking/.test(text)) break;
  if (Date.now() - start > 15 * 60_000) throw new Error("timed out");
  await new Promise((r) => setTimeout(r, 100));
}
console.log(
  `total ${at()}  peak memory: renderer ${peak.renderer} MB at ${peakAt}, browser ${peak.total} MB`,
);
clearInterval(sampler);
await context.close();
rmSync(dir, { recursive: true, force: true });
