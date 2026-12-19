/**
 * A language file, end to end in the real app: plays a save, loads the file
 * in the Controls panel (? > Language > Load a language file), starts the
 * game again with it (Restart now), and screenshots the frames asked for (Enhanced: the
 * file's text is drawn over the game's).
 *
 * Needs your ROM, a save, and a language file (docs/language-files.md).
 * Through e2e/run.ts (a stack of its own):
 *
 *   bun e2e/run.ts language <rom.nds> <save.sav> <language file> <out dir> <input> <frame,...>
 *
 * <save.sav> can be `new`: a new Hero, no save, so the game starts in
 * character creation.
 * <input> is the engine's scripted presses after the restart (DQIX_INPUT;
 * player.ts BOOT gets from the title into the field; with `new`, A at
 * 800,900,...,1900 goes through the title and each of character creation's
 * eight pages, one per 100 frames from 1250). DQIX_PICLOG=1 logs the
 * pictures found and gone. Screenshots:
 * <out dir>/controls.png and controls-phone.png (the panel with the file
 * chosen), <out dir>/<frame>.png.
 */
import { readFileSync } from "node:fs";
import type { Page } from "playwright-core";
import { openPlayer, profiles } from "./player";

const [rom, save, file, out, input, frames] = process.argv.slice(2);
if (!rom || !save || !file || !out || !input || !frames)
  throw new Error(
    "usage: bun e2e/run.ts language <rom.nds> <save.sav> <language file> <out dir> <input> <frame,...>",
  );

/** The engine's frame count, or -1 before the game runs (or while the page loads again). */
const frameOf = (page: Page) =>
  page
    .evaluate(() => {
      const d = window.__dqix;
      return d ? (d.module.HEAPU32[d.module._dqix_frame() / 4] ?? 0) : -1;
    })
    .catch(() => -1);
const until = async (page: Page, frame: number) => {
  const t0 = Date.now();
  while ((await frameOf(page)) < frame) {
    if (Date.now() - t0 > 600_000) throw new Error(`the game never got to frame ${frame}`);
    await page.waitForTimeout(30);
  }
};

const browser = profiles();
try {
  // The game starts in English: an earlier run's choice kept in the profile would be the one it starts
  // with, and Restart now shows only for another. (Only on prepare()'s blank page, not the restart's.)
  const english = () => location.pathname.endsWith("/blank") && localStorage.removeItem("dqix.language");
  const page = await openPlayer(
    browser,
    process.env.PROFILE ?? "Language",
    rom,
    save === "new" ? null : save,
    (c) => c.addInitScript(english),
  );
  page.on("console", (m) => /language|\[pics\]/.test(m.text()) && console.log("engine:", m.text()));
  await until(page, 300);
  await page.keyboard.press("?");
  await page.locator(".controls-backdrop input[type=file]").setInputFiles(file);
  // chosen: the file's #name, pressed
  const name = /^#name\s+(.+)$/m.exec(readFileSync(file, "utf8"))?.[1]?.trim() ?? "";
  await page.locator('.controls-backdrop button[aria-pressed="true"]', { hasText: name }).waitFor();
  await page.screenshot({ path: `${out}/controls.png` });
  // and on a phone held sideways (the panel scrolled to the Language row)
  const size = page.viewportSize();
  await page.setViewportSize({ width: 844, height: 390 });
  await page.locator(".controls-backdrop button", { hasText: "Restart now" }).scrollIntoViewIfNeeded();
  await page.screenshot({ path: `${out}/controls-phone.png` });
  if (size) await page.setViewportSize(size);
  // the next start: the game with the file
  const url = new URL(page.url());
  url.searchParams.set("DQIX_INPUT", input);
  if (process.env.LANGLOG) url.searchParams.set("DQIX_LANGLOG", process.env.LANGLOG); // the engine logs each page and what it matched
  for (const [k, v] of Object.entries(process.env))
    if (k.startsWith("DQIX_") && v) url.searchParams.set(k, v); // more of the engine's switches
  // Restart now reloads the page: its URL gets the presses first
  await page.evaluate((href) => history.replaceState(null, "", href), url.href);
  await Promise.all([
    page.waitForEvent("load"),
    page.locator(".controls-backdrop button", { hasText: "Restart now" }).click(),
  ]);
  for (const f of frames.split(",").map(Number)) {
    await until(page, f);
    await page.screenshot({ path: `${out}/${f}.png` });
    console.log(`frame ${f}`);
  }
} finally {
  await browser.close();
}
