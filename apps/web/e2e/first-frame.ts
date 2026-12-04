/**
 * Times a returning player's wait, page load to the engine's first frame,
 * cold: each run is a fresh browser process (a reload would reuse the wasm
 * it compiled) on a profile that already has the ROM and the game built from
 * it in OPFS. Prints each run's time (ms since navigation), the page's
 * performance marks with it, and their median.
 *
 *   bun e2e/run.ts first-frame rom.nds [--runs n] [--hero] [--rtt ms] [--slow n] [--params a=1&b=2]
 *
 * --hero: the Hero in the URL (?hero=, a reload's way back in: the server opens
 * it), else the title screen with the Hero list. --rtt ms: the server's
 * answers (/api/) come that much later, as from a distant server. --slow n:
 * the CPU n times slower (Chrome's throttling; not storage). --params: more URL params.
 * The profile is ~/.cache/dqix-mmo-e2e/first-frame (player.ts): its first run
 * stores the ROM there and builds the game, untimed.
 */
import { statSync } from "node:fs";
import { parseArgs } from "node:util";
import type { BrowserContext } from "playwright-core";
import { APP, DEV_PARAMS, profiles } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    runs: { type: "string", default: "5" },
    hero: { type: "boolean", default: false },
    rtt: { type: "string", default: "0" },
    slow: { type: "string", default: "1" },
    params: { type: "string", default: "" },
  },
});
const rom = positionals[0];
if (!rom)
  throw new Error(
    "usage: bun e2e/run.ts first-frame rom.nds [--runs n] [--hero] [--rtt ms] [--slow n] [--params a=1]",
  );

const NAME = "first-frame";
// The tab's anonymous player (net/url.ts anonId) lives in sessionStorage, which a new browser process
// doesn't keep: every run is this one, so it owns the Hero.
const ANON = "e2e-first-frame";

/** Before the app: the same anonymous player, and the time the engine first publishes a frame (dev.ts __dqix). */
async function instrument(c: BrowserContext) {
  await c.addInitScript((anon) => {
    sessionStorage.setItem("dqix-anon", anon);
    let first: number | null = null;
    let value: unknown;
    Object.defineProperty(window, "__dqix", {
      configurable: true,
      get: () => value,
      set: (v) => {
        first ??= performance.now();
        value = v;
      },
    });
    Object.defineProperty(window, "__firstFrame", { get: () => first });
  }, ANON);
}
const firstFrame = () => (window as unknown as { __firstFrame: number | null }).__firstFrame;

// Untimed: the ROM stored in the profile (the picker stores it, App.tsx), the game built or read, a Hero.
let hero = "";
{
  const browser = profiles(["--mute-audio"]);
  const c = await browser.context(NAME);
  await instrument(c);
  const page = c.pages()[0] ?? (await c.newPage());
  await page.goto(new URL("@dev-engine/blank", APP).href);
  const stored = () =>
    page.evaluate(async () => {
      const f = await (await navigator.storage.getDirectory()).getFileHandle("rom.nds").catch(() => null);
      return (await f?.getFile())?.size ?? 0;
    });
  const size = statSync(rom).size;
  const storing = (await stored()) !== size;
  // (once to the first frame either way: it builds the game when this toolchain hasn't yet)
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  if (storing) await page.locator('input[type="file"]').setInputFiles(rom);
  await page.waitForFunction(firstFrame, null, { timeout: 10 * 60_000 });
  for (let tries = 0; storing && (await stored()) !== size; tries++) {
    if (tries > 120) throw new Error("the page didn't store the ROM (OPFS rom.nds)");
    await page.waitForTimeout(500);
  }
  if (opt.hero)
    hero = await page.evaluate(async (anon) => {
      const r = await fetch(`/api/heroes?anon=${anon}`, { method: "POST" });
      if (!r.ok) throw new Error(`creating the Hero: ${r.status} ${await r.text()}`);
      return ((await r.json()) as { id: string }).id;
    }, ANON);
  await browser.close();
}
delete process.env.FRESH; // (FRESH=1 empties the profile for the setup above, not before every run)

const url = `${APP}?${new URLSearchParams({
  ...(hero && { hero }),
  ...DEV_PARAMS,
  ...Object.fromEntries(new URLSearchParams(opt.params)),
})}`;
const times: number[] = [];
for (let i = 0; i < Number(opt.runs); i++) {
  const browser = profiles(["--mute-audio"]);
  const c = await browser.context(NAME);
  await instrument(c);
  const page = c.pages()[0] ?? (await c.newPage());
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  const rtt = Number(opt.rtt);
  if (rtt) await c.route("**/api/**", (r) => setTimeout(() => r.continue(), rtt));
  const slow = Number(opt.slow);
  if (slow > 1) await (await c.newCDPSession(page)).send("Emulation.setCPUThrottlingRate", { rate: slow });
  await page.goto(url);
  await page.waitForFunction(firstFrame, null, { timeout: 60_000 });
  const ms = Math.round((await page.evaluate(firstFrame)) ?? 0);
  const marks = await page.evaluate(() =>
    performance.getEntriesByType("mark").map((m) => `${m.name} ${Math.round(m.startTime)}`),
  );
  times.push(ms);
  console.log(`run ${i + 1}: first frame at ${ms} ms${marks.length ? ` (${marks.join(", ")})` : ""}`);
  await browser.close();
}
times.sort((a, b) => a - b);
console.log(`median ${times[Math.floor(times.length / 2)]} ms, min ${times[0]}, max ${times.at(-1)}`);
