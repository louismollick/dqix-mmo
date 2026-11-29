/** Shared by the e2e scripts: a player in their own browser profile, in the real app. */
import { readFileSync } from "node:fs";
import type { Browser, Page } from "playwright-core";
import { sealed } from "../src/visit/save";

/** The app under test (`bun run dev`). */
export const APP = process.env.APP ?? "http://localhost:5173/";
/** Scripted presses from the title screen into the field (engine/tests/canvass/run.sh's BOOT). */
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";

/**
 * Opens the app in a fresh profile with this save (a file, or its bytes),
 * then gives it the ROM: the game builds (or comes from OPFS) and boots into
 * the field by itself. `init` runs in the page before the app (e.g. a stand-in controller).
 */
export async function openPlayer(
  browser: Browser,
  name: string,
  rom: string,
  save: string | Uint8Array,
  init?: () => void,
): Promise<Page> {
  const context = await browser.newContext({ viewport: { width: 1024, height: 768 } });
  if (init) await context.addInitScript(init);
  const page = await context.newPage();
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
