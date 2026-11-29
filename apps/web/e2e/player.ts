/**
 * Shared by the e2e scripts: a player in their own browser profile, in the
 * real app. Profiles are kept between runs (in the OS's temp dir, one per
 * profile name), so each builds the game once per toolchain version instead
 * of every run; at most JOBS compilers at a time when it does.
 */
import { readFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { type BrowserContext, chromium, type Page } from "playwright-core";
import { sealed } from "../src/visit/save";

/** The app under test (`bun run dev`). */
export const APP = process.env.APP ?? "http://localhost:5173/";
/** Scripted presses from the title screen into the field (engine/tests/canvass/run.sh's BOOT). */
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";
/** Compilers at once when a profile builds the game (the page's ?jobs, game/build.ts). */
export const JOBS = "4";

const contexts: BrowserContext[] = [];

/** A page in the kept browser profile `profile` (extra Chrome `args`, e.g. a marker for ps). */
export async function playerPage(
  profile: string,
  viewport = { width: 1024, height: 768 },
  args: string[] = [],
): Promise<Page> {
  const dir = join(tmpdir(), `dqix-e2e-${profile}`);
  const ctx = await chromium.launchPersistentContext(dir, {
    channel: "chrome",
    headless: true,
    viewport,
    args,
  });
  contexts.push(ctx);
  return ctx.pages()[0] ?? ctx.newPage();
}

/** Closes every profile playerPage opened. */
export async function closePlayers() {
  await Promise.all(contexts.splice(0).map((c) => c.close()));
}

/**
 * Opens `url` (the app; ?jobs is added) with this save (a file, or its
 * bytes) as the profile's dqix.sav. A profile's first run is given the ROM
 * and builds the game; later ones start with the ROM and game it kept.
 */
export async function startGame(page: Page, url: string, rom: string, save: string | Uint8Array) {
  // the save goes in from a page of the site that doesn't start the game (it reads the save as it starts)
  await page.goto(new URL("/toolchain/", url).href);
  await page.evaluate(
    async (bytes) => {
      const h = await (await navigator.storage.getDirectory()).getFileHandle("dqix.sav", { create: true });
      const w = await h.createWritable();
      await w.write(new Uint8Array(bytes));
      await w.close();
    },
    [...(typeof save === "string" ? readFileSync(save) : save)],
  );
  const u = new URL(url);
  u.searchParams.set("jobs", JOBS);
  await page.goto(u.href);
  await page.waitForFunction(() => (document.getElementById("root")?.childElementCount ?? 0) > 0);
  const picker = page.locator('input[type="file"]');
  if (await picker.count()) await picker.setInputFiles(rom);
}

/**
 * Opens the app in the profile `name` with this save, booting into the
 * field by itself (scripted presses).
 */
export async function openPlayer(name: string, rom: string, save: string | Uint8Array): Promise<Page> {
  const page = await playerPage(name);
  page.on("pageerror", (e) => console.log(`${name} pageerror:`, e.message));
  await startGame(page, `${APP}?DQIX_INPUT=${encodeURIComponent(BOOT)}&DQIX_RTC=1760000000`, rom, save);
  return page;
}

export const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

/** The save this profile keeps (dqix.sav in its storage). */
export async function keptSave(page: Page): Promise<Uint8Array> {
  return new Uint8Array(
    await page.evaluate(async () => {
      const f = await (await (await navigator.storage.getDirectory()).getFileHandle("dqix.sav")).getFile();
      return [...new Uint8Array(await f.arrayBuffer())];
    }),
  );
}

/** Play time in seconds of the save's normal slot (u16 hours, u8 minutes, u8 seconds at +16024), or null if it isn't sealed. */
export function playTime(save: Uint8Array): number | null {
  if (save.length < 0x8000 || !sealed(save, 0)) return null;
  const v = new DataView(save.buffer, save.byteOffset, save.byteLength);
  return v.getUint16(16024, true) * 3600 + v.getUint8(16026) * 60 + v.getUint8(16027);
}
