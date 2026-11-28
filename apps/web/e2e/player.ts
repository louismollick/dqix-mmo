/** Shared by the e2e scripts: a player in their own browser profile, in the real app. */
import { readFileSync } from "node:fs";
import type { Browser, Page } from "playwright-core";

/** The app under test (`bun run dev`). */
export const APP = process.env.APP ?? "http://localhost:5173/";
/** Scripted presses from the title screen into the field (engine/tests/canvass/run.sh's BOOT). */
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";

/**
 * Opens the app in a fresh profile with this save (a file, or its bytes),
 * then gives it the ROM: the game builds (or comes from OPFS) and boots into
 * the field by itself.
 */
export async function openPlayer(
  browser: Browser,
  name: string,
  rom: string,
  save: string | Uint8Array,
): Promise<Page> {
  const page = await (await browser.newContext({ viewport: { width: 1024, height: 768 } })).newPage();
  page.on("pageerror", (e) => console.log(`${name} pageerror:`, e.message));
  await page.goto(`${APP}?DQIX_INPUT=${encodeURIComponent(BOOT)}&DQIX_RTC=1760000000`);
  await page.evaluate(
    async (bytes) => {
      const h = await (await navigator.storage.getDirectory()).getFileHandle("dqix.sav", { create: true });
      const w = await h.createWritable();
      await w.write(new Uint8Array(bytes));
      await w.close();
    },
    [...(typeof save === "string" ? readFileSync(save) : save)],
  );
  await page.locator('input[type="file"]').setInputFiles(rom);
  return page;
}

export const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
