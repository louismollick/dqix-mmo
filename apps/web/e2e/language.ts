/**
 * A language file, end to end in the real app: plays a save, loads the file
 * in the Controls panel (? > Language > Load a language file), starts the
 * game again with it, and screenshots the frames asked for (Enhanced: the
 * file's text is drawn over the game's).
 *
 * Needs your ROM, a save, and a language file (docs/language-files.md). With
 * `bun run dev`:
 *
 *   bun e2e/language.ts <rom.nds> <save.sav> <language file> <out dir> <input> <frame,...>
 *
 * <input> is the engine's scripted presses after the restart (DQIX_INPUT;
 * player.ts BOOT gets from the title into the field). Screenshots:
 * <out dir>/<frame>.png.
 */
import { readFileSync } from "node:fs";
import type { Page } from "playwright-core";
import { openPlayer, profiles } from "./player";

const [rom, save, file, out, input, frames] = process.argv.slice(2);
if (!rom || !save || !file || !out || !input || !frames)
  throw new Error(
    "usage: bun e2e/language.ts <rom.nds> <save.sav> <language file> <out dir> <input> <frame,...>",
  );

/** The engine's frame count, or -1 before the game runs. */
const frameOf = (page: Page) =>
  page.evaluate(() => {
    const d = (window as unknown as { __dqix?: { module: { HEAPU32: Uint32Array; _dqix_frame(): number } } })
      .__dqix;
    return d ? (d.module.HEAPU32[d.module._dqix_frame() / 4] ?? 0) : -1;
  });
const until = async (page: Page, frame: number) => {
  const t0 = Date.now();
  while ((await frameOf(page)) < frame) {
    if (Date.now() - t0 > 600_000) throw new Error(`the game never got to frame ${frame}`);
    await page.waitForTimeout(30);
  }
};

const browser = profiles();
try {
  const page = await openPlayer(browser, process.env.PROFILE ?? "Language", rom, save);
  page.on("console", (m) => /language/.test(m.text()) && console.log("engine:", m.text()));
  await until(page, 300);
  await page.keyboard.press("?");
  await page.locator(".controls-backdrop input[type=file]").setInputFiles(file);
  // chosen: the file's #name, pressed
  const name = /^#name\s+(.+)$/m.exec(readFileSync(file, "utf8"))?.[1]?.trim() ?? "";
  await page.locator('.controls-backdrop button[aria-pressed="true"]', { hasText: name }).waitFor();
  await page.screenshot({ path: `${out}/controls.png` });
  // the next start: the game with the file
  const url = new URL(page.url());
  url.searchParams.set("DQIX_INPUT", input);
  if (process.env.LANGLOG) url.searchParams.set("DQIX_LANGLOG", process.env.LANGLOG); // the engine logs each page and what it matched
  for (const [k, v] of Object.entries(process.env))
    if (k.startsWith("DQIX_") && v) url.searchParams.set(k, v); // more of the engine's switches
  await page.goto(url.href);
  for (const f of frames.split(",").map(Number)) {
    await until(page, f);
    await page.screenshot({ path: `${out}/${f}.png` });
    console.log(`frame ${f}`);
  }
} finally {
  await browser.close();
}
