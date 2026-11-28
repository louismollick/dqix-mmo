/**
 * Two players on a Visit, end to end: two browser profiles, the real web app
 * and the local server. The Host's and the guest's consoles run on both PCs
 * in lockstep, their buttons and fingerprints going through the Visit room.
 *
 * Needs your ROM, two saves standing in the Quester's Rest that never met
 * Pavo, and the scripted presses that walk each to Pavo and start the Visit
 * (the native Visits spike's host.txt and guest.txt; never committed). Each
 * profile builds the game from the ROM first. With `bun run dev`:
 *
 *   bun e2e/visit.ts <rom.nds> <host.sav> <guest.sav> <host.txt> <guest.txt> [options]
 *
 *   --app URL        the site (default http://localhost:5173/)
 *   --fast           run uncapped instead of at the DS's 60 fps
 *   --delay N        fix the input delay (2 matches the spikes' runs)
 *   --native FILE    compare every fingerprint with a reference run's
 *                    ("hash <console> <frame> <hex>" lines, DQIX_HASHLOG)
 *
 * Passes when the guest has arrived in the Host's world (both consoles see a
 * party of two) and both PCs agree on every fingerprint up to there.
 */
import { execSync } from "node:child_process";
import { readFileSync } from "node:fs";
import { parseArgs } from "node:util";
import { type Browser, chromium, type Page } from "playwright-core";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    app: { type: "string", default: "http://localhost:5173/" },
    fast: { type: "boolean", default: false },
    delay: { type: "string" },
    native: { type: "string" },
  },
});
const [rom, hostSave, guestSave, hostScript, guestScript] = positionals;
if (!rom || !hostSave || !guestSave || !hostScript || !guestScript)
  throw new Error(
    "usage: bun e2e/visit.ts <rom.nds> <host.sav> <guest.sav> <host.txt> <guest.txt> [options]",
  );

const CODE = `E2E${Date.now().toString(36).toUpperCase()}`;
/**
 * Heroes in the Visit's party (u8), as each console sees it: 1 alone, 2 once
 * the guest has arrived. Found by diffing RAM around the arrival; the save's
 * own party size (0x020F6D58) stays 1.
 */
const PARTY_SIZE = 0x020f8af9;
const TIMEOUT_S = opt.fast ? 600 : 900;
// Only this browser's processes, for CPU and memory: the one with our marker, and its descendants.
const MARK = `--dqix-visit-e2e=${process.pid}`;

/** Opens the app in a fresh profile with this save, then gives it the ROM. */
async function player(browser: Browser, name: string, host: boolean, save: string, script: string) {
  const page = await (await browser.newContext({ viewport: { width: 960, height: 720 } })).newPage();
  page.on("pageerror", (e) => console.log(`${name} pageerror:`, e.message));
  const q = new URLSearchParams({ visit: CODE, name, DQIX_INPUT: readFileSync(script, "utf8").trim() });
  if (host) q.set("host", "1");
  if (opt.fast) q.set("fps", "0");
  if (opt.delay) q.set("delay", opt.delay);
  q.set("rtc", "1760000000");
  q.set("utc", "0");
  await page.goto(`${opt.app}?${q}`);
  await page.evaluate(
    async (bytes) => {
      const h = await (await navigator.storage.getDirectory()).getFileHandle("dqix.sav", { create: true });
      const w = await h.createWritable();
      await w.write(new Uint8Array(bytes));
      await w.close();
    },
    [...readFileSync(save)],
  );
  await page.locator('input[type="file"]').setInputFiles(rom as string);
  return page;
}

type Probe = {
  status: string;
  reason: string | null;
  frame: number;
  party: number;
  fingerprints: string[];
};
/** What a page's Visit is doing (window.__visit, set in dev). */
const probe = (page: Page) =>
  page.evaluate((party): Probe | null => {
    const v = (
      window as unknown as {
        __visit?: {
          runner: { stats: { frame: number; fingerprints: string[] }; ram: Uint8Array };
          room: { current: { status: string; reason: string | null } };
        };
      }
    ).__visit;
    if (!v) return null;
    return {
      status: v.room.current.status,
      reason: v.room.current.reason,
      frame: v.runner.stats.frame,
      party: v.runner.ram[party - 0x02000000] ?? 0,
      fingerprints: v.runner.stats.fingerprints,
    };
  }, PARTY_SIZE);

/** CPU seconds and resident memory of this browser's processes. */
function usage() {
  const all = execSync("ps -A -o pid=,ppid=,time=,rss=,command=")
    .toString()
    .split("\n")
    .flatMap((l) => {
      const m = l.trim().match(/^(\d+)\s+(\d+)\s+(\S+)\s+(\d+)\s+(.*)$/);
      if (!m) return [];
      const [mm = "0", ss = "0"] = (m[3] ?? "").split(":");
      return [
        {
          pid: +(m[1] ?? 0),
          ppid: +(m[2] ?? 0),
          cpu: +mm * 60 + +ss,
          rss: +(m[4] ?? 0) * 1024,
          root: !!m[5]?.includes(MARK),
        },
      ];
    });
  const mine = new Set(all.filter((p) => p.root).map((p) => p.pid));
  for (let grew = true; grew; ) {
    grew = false;
    for (const p of all)
      if (!mine.has(p.pid) && mine.has(p.ppid)) {
        mine.add(p.pid);
        grew = true;
      }
  }
  const ps = all.filter((p) => mine.has(p.pid));
  return { cpu: ps.reduce((a, p) => a + p.cpu, 0), rss: ps.reduce((a, p) => a + p.rss, 0) };
}

const browser = await chromium.launch({ channel: "chrome", headless: true, args: [MARK] });
try {
  const host = await player(browser, "Adenine", true, hostSave, hostScript);
  const guest = await player(browser, "Bdenine", false, guestSave, guestScript);
  const t0 = Date.now();
  const start = host.getByRole("button", { name: "Start" });
  await start.waitFor({ timeout: 300_000 });
  console.log(`both built and in the lobby after ${((Date.now() - t0) / 1000).toFixed(0)} s`);
  await start.click();
  const startedAt = Date.now();
  const cpu0 = usage().cpu;
  let peak = 0;
  let arrived: number | null = null;
  for (;;) {
    await new Promise((r) => setTimeout(r, 2000));
    const [h, g] = [await probe(host), await probe(guest)];
    const u = usage();
    peak = Math.max(peak, u.rss);
    const s = (Date.now() - startedAt) / 1000;
    console.log(
      `${s.toFixed(0)}s  host frame ${h?.frame} party ${h?.party}  guest frame ${g?.frame}  ` +
        `fingerprints ${h?.fingerprints.length}/${g?.fingerprints.length}  cpu ${(u.cpu - cpu0).toFixed(0)}s  ${(u.rss / 2 ** 30).toFixed(2)} GB`,
    );
    for (const p of [h, g]) if (p?.status === "ended") throw new Error(`the Visit ended: ${p.reason}`);
    if (h && g && arrived === null && h.party >= 2 && g.party >= 2) arrived = h.frame;
    // Done a little after the arrival, once both PCs have fingerprinted past it.
    if (h && g && arrived !== null && Math.min(h.frame, g.frame) > arrived + 600) {
      const shared = Math.min(h.fingerprints.length, g.fingerprints.length);
      const differ = h.fingerprints.slice(0, shared).filter((x, i) => x !== g.fingerprints[i]);
      if (differ.length) throw new Error(`fingerprints differ: ${differ.slice(0, 3).join(", ")}`);
      const wall = (Date.now() - startedAt) / 1000;
      const cpu = usage().cpu - cpu0;
      await host.screenshot({ path: "e2e/visit-host.png" });
      await guest.screenshot({ path: "e2e/visit-guest.png" });
      console.log(
        `OK: the guest arrived at frame ${arrived}; ${shared} fingerprints agree on both PCs.\n` +
          `  ${wall.toFixed(0)} s from Start, ${cpu.toFixed(0)} s CPU (${(cpu / wall).toFixed(1)} cores), ` +
          `peak ${(peak / 2 ** 30).toFixed(2)} GB for both profiles`,
      );
      if (opt.native) compareNative(opt.native, h.fingerprints);
      break;
    }
    if (s > TIMEOUT_S) throw new Error("timed out");
  }
} finally {
  await browser.close();
}

/** Checks every fingerprint this run made against a reference run's. */
function compareNative(file: string, ours: string[]) {
  const ref = new Map<string, string>();
  for (const l of readFileSync(file, "utf8").split("\n")) {
    const [, k, f, h] = l.trim().split(/\s+/);
    if (k && f && h) ref.set(`${k} ${f}`, h);
  }
  let same = 0;
  const differ: string[] = [];
  for (const x of ours) {
    const [k, f, h] = x.split(" ");
    const want = ref.get(`${k} ${f}`);
    if (want === undefined) continue;
    if (want === h) same++;
    else differ.push(x);
  }
  if (differ.length)
    throw new Error(`${differ.length} fingerprints differ from ${file}: ${differ.slice(0, 3).join(", ")}`);
  console.log(`  ${same} fingerprints equal the reference run's`);
}
