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
 *   bun e2e/run.ts language <rom.nds> new <language file> <out dir>
 *
 * <save.sav> can be `new`: a new Hero, no save, so the game starts in
 * character creation.
 * <input> is the engine's scripted presses after the restart (DQIX_INPUT;
 * player.ts BOOT gets from the title into the field). DQIX_PICLOG=1 logs the
 * pictures found and gone. Screenshots:
 * <out dir>/controls.png and controls-phone.png (the panel with the file
 * chosen), <out dir>/<frame>.png.
 *
 * With `new` and no <input>: goes through character creation's eight pages
 * (CREATION) and checks the file's pictures were drawn over each, failing
 * if not (e2e/all.ts runs this, with the Japanese file in rom/: AGENTS.md).
 * It catches a file whose pictures the engine no longer finds (or, run
 * with a file made again, a tool that stops making them): the page then
 * shows the English game's pictures
 * (an English highlighted line and "Male" button, once), which no other
 * check sees, since none loads a language file.
 */
import { readFileSync } from "node:fs";
import type { Page } from "playwright-core";
import { openPlayer, profiles } from "./player";

/**
 * Character creation's eight pages with the Japanese file, as the engine logs them (DQIX_PICLOG): A
 * through the title and each page, one page per 100 frames from 1250; on each, by its frame, the
 * pictures that must be drawn over it, at least as many different ones as the file drew once
 * (more is fine: a file that covers more). `narrow`: the strips the game copies in row by row (the
 * top screen's highlighted line, the selected button); `map`: a whole screen's picture; `sheet`:
 * sprite cells (the faces).
 */
const CREATION = {
  input: "800:A:5@100*12",
  pages: [
    // the highlighted line and both buttons (Male and Female share rows); the screens: the top's two
    // and the page's own (its title); the faces
    { frame: 1250, what: "1 gender", narrow: 3, map: 3, sheet: 1 },
    { frame: 1390, what: "2 body", narrow: 1, map: 3, sheet: 1 },
    { frame: 1490, what: "3 hair", narrow: 1, map: 3, sheet: 1 },
    { frame: 1590, what: "4 hair colour", narrow: 1, map: 3, sheet: 1 },
    { frame: 1690, what: "5 face", narrow: 2, map: 3, sheet: 1 },
    { frame: 1790, what: "6 skin", narrow: 1, map: 3, sheet: 1 },
    { frame: 1890, what: "7 eyes", narrow: 1, map: 3, sheet: 1 },
    // its keyboard's map, for the heading (なまえ; the keys stay English: docs/language-files.md)
    { frame: 1990, what: "8 name", narrow: 1, map: 3, sheet: 1 },
  ],
};

const [rom, save, file, out, ...rest] = process.argv.slice(2);
const checking = save === "new" && !rest.length;
const [input, frames] = checking ? [CREATION.input, CREATION.pages.map((p) => p.frame).join(",")] : rest;
if (!rom || !save || !file || !out || !input || !frames)
  throw new Error(
    "usage: bun e2e/run.ts language <rom.nds> <save.sav|new> <language file> <out dir> [<input> <frame,...>]",
  );
if (checking) process.env.DQIX_PICLOG = "1";

/** pics.c's log lines (DQIX_PICLOG) since the restart, in order. */
const picLog: string[] = [];
/** What the engine had drawn over the game at `frame`, from picLog: each kind's different pictures. */
function drawnAt(frame: number) {
  const live = new Set<string>(); // "pair 14 (map) at block 10048", "narrow 1 row 3 at 8f21e"
  for (const line of picLog) {
    const m =
      /\[pics\] f(\d+) (found|gone): ((?:pair \d+ \(\w+\)|narrow \d+ row \d+) at (?:block )?-?\w+)/.exec(
        line,
      );
    if (!m?.[3] || Number(m[1]) > frame) continue;
    if (m[2] === "gone") live.delete(m[3]);
    else live.add(m[3]);
  }
  const kinds = { narrow: new Set<string>(), map: new Set<string>(), sheet: new Set<string>() };
  for (const place of live) {
    const [, pair, kind, narrow] = /^(?:pair (\d+) \((map|sheet)\)|narrow (\d+))/.exec(place) ?? [];
    if (narrow) kinds.narrow.add(narrow);
    else if (kind === "map" || kind === "sheet") kinds[kind].add(pair ?? "");
  }
  // (`all`: a page stuck, its next one's pictures never coming, shows the same)
  return {
    narrow: kinds.narrow.size,
    map: kinds.map.size,
    sheet: kinds.sheet.size,
    all: [...live].sort().join(),
  };
}
let failed = false;
function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) failed = true;
}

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
  page.on("console", (m) => {
    const t = m.text();
    if (/\[pics\]/.test(t)) picLog.push(t);
    if (/language|\[pics\]/.test(t) && !checking) console.log("engine:", t);
  });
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
  if (process.env.LANGLOG) url.searchParams.set("DQIX_LANGLOG", process.env.LANGLOG); // the engine logs each page and what it matched
  for (const [k, v] of Object.entries(process.env))
    if (k.startsWith("DQIX_") && v) url.searchParams.set(k, v); // more of the engine's switches
  url.searchParams.set("DQIX_INPUT", input);
  // Restart now reloads the page: its URL gets the presses first
  await page.evaluate((href) => history.replaceState(null, "", href), url.href);
  await Promise.all([
    page.waitForEvent("load"),
    page.locator(".controls-backdrop button", { hasText: "Restart now" }).click(),
  ]);
  picLog.length = 0; // (the game before the restart, without the file)
  for (const f of frames.split(",").map(Number)) {
    await until(page, f);
    await page.screenshot({ path: `${out}/${f}.png` });
    console.log(`frame ${f}`);
  }
  if (checking) {
    let before = "";
    for (const p of CREATION.pages) {
      const d = drawnAt(p.frame);
      check(
        d.narrow >= p.narrow && d.map >= p.map && d.sheet >= p.sheet && d.all !== before,
        `page ${p.what} at frame ${p.frame}: the file's pictures drawn (strips ${d.narrow}, screens ${d.map}, sprite sheets ${d.sheet}; want at least ${p.narrow}, ${p.map}, ${p.sheet}${d.all === before ? "; the same as the page before: stuck" : ""})`,
      );
      before = d.all;
    }
    console.log(failed ? "FAILED" : "OK");
    if (failed) process.exitCode = 1;
  }
} finally {
  await browser.close();
}
