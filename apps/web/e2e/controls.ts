/**
 * The PC controls, end to end in the real app: WASD walks, Tab opens the
 * menu and Esc cancels it, and a controller (a stand-in for the Gamepad API)
 * walks with its left stick and opens and closes the menu with its buttons.
 * Also opens the Controls panel (?).
 *
 * Needs your ROM and a save standing in the field (e.g. the canvass test's
 * qr-adenine.sav). With `bun run dev`:
 *
 *   bun e2e/controls.ts <rom.nds> <save.sav>
 *
 * Screenshots: e2e/controls-menu.png, e2e/controls-panel.png and e2e/controls-panel-phone.png
 * (and e2e/controls-fail-N.png for each failed check).
 */
import { chromium, type Page } from "playwright-core";
import { openPlayer, sleep } from "./player";

const [rom, save] = process.argv.slice(2);
if (!rom || !save) throw new Error("usage: bun e2e/controls.ts <rom.nds> <save.sav>");

type Hero = { free: number; x: number; z: number };
/** The Hero from the engine (engine/runtime/ghost.h: free, then x y z), or null before there is one. */
const hero = (page: Page) =>
  page.evaluate((): Hero | null => {
    type Module = { HEAPU8: Uint8Array; _dqix_hero(): number };
    const m = (window as unknown as { __dqix?: { module: Module } }).__dqix?.module;
    const at = m?._dqix_hero();
    if (!m || !at) return null;
    const w = new Int32Array(m.HEAPU8.buffer, at, 5);
    return { free: w[1] ?? 0, x: w[2] ?? 0, z: w[4] ?? 0 };
  });
const moved = (a: Hero | null, b: Hero | null) => (a && b ? Math.hypot(a.x - b.x, a.z - b.z) / 4096 : 0);

/** A controller the page sees through navigator.getGamepads: set window.__pad's buttons and axes. */
const PAD = () => {
  const pad = {
    connected: true,
    mapping: "standard",
    buttons: Array.from({ length: 17 }, () => ({ pressed: false })),
    axes: [0, 0, 0, 0],
  };
  Object.assign(window, { __pad: pad });
  navigator.getGamepads = () => [pad as unknown as Gamepad];
};
const setPad = (page: Page, axes: number[], pressed: number[] = []) =>
  page.evaluate(
    ([axes, pressed]) => {
      const pad = (window as unknown as { __pad: { axes: number[]; buttons: { pressed: boolean }[] } }).__pad;
      pad.axes = axes;
      pad.buttons.forEach((b, i) => {
        b.pressed = pressed.includes(i);
      });
    },
    [axes, pressed] as const,
  );

async function until(page: Page, what: string, ok: (h: Hero) => boolean, ms = 10_000) {
  const end = Date.now() + ms;
  while (Date.now() < end) {
    const h = await hero(page);
    if (h && ok(h)) return true;
    await sleep(200);
  }
  console.log(`  (timed out waiting: ${what})`);
  return false;
}
let fails = 0;
/** Logs a check; a failed one also saves what the page showed (e2e/controls-fail-N.png). */
async function check(page: Page, ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (ok) return;
  process.exitCode = 1;
  await page.screenshot({ path: `e2e/controls-fail-${++fails}.png` });
}
/** A key tapped as a player would (about 5 frames), not in an instant. */
const tap = (page: Page, key: string) => page.keyboard.press(key, { delay: 80 });

const browser = await chromium.launch({ channel: "chrome", headless: true });
try {
  const page = await openPlayer(browser, "P", rom, save, PAD);
  // In the field and free to walk, twice in a row (the opening chatter can take the Hero for a moment).
  let ready = 0;
  for (const start = Date.now(); ready < 2; await sleep(3000)) {
    ready = (await hero(page))?.free === 1 ? ready + 1 : 0;
    if (Date.now() - start > 360_000) throw new Error("timed out");
  }

  for (const k of ["KeyA", "KeyD"]) {
    const before = await hero(page);
    await page.keyboard.down(k);
    await sleep(600);
    await page.keyboard.up(k);
    await sleep(300);
    await check(page, moved(before, await hero(page)) > 0.5, `${k.slice(3)} walks`);
  }

  // Instant taps (down and up between two frames), the hardest case: three times, to catch a press the game misses.
  for (let i = 1; i <= 3; i++) {
    await page.keyboard.press("Tab");
    await check(page, await until(page, "the menu", (h) => h.free !== 1), `Tab opens the menu (${i})`);
    await sleep(1000);
    if (i === 1) await page.screenshot({ path: "e2e/controls-menu.png" });
    await page.keyboard.press("Escape");
    await check(page, await until(page, "free again", (h) => h.free === 1), `Esc closes it (${i})`);
    await sleep(500);
  }

  // The left stick, pushed less than its D-pad threshold (16000 of 32767) but past the walk's (9000): only
  // the walk in any direction moves the Hero.
  await sleep(500);
  const before = await hero(page);
  await setPad(page, [0.35, 0.2, 0, 0]);
  await sleep(800);
  await setPad(page, [0, 0, 0, 0]);
  await sleep(300);
  const after = await hero(page);
  await check(page, moved(before, after) > 0.5, "the left stick walks");
  // The top button is the menu (DS X), the right one cancels (DS B).
  await setPad(page, [0, 0, 0, 0], [3]);
  await sleep(200);
  await setPad(page, [0, 0, 0, 0]);
  await check(page, await until(page, "the menu", (h) => h.free !== 1), "the top button opens the menu");
  await sleep(1000);
  await setPad(page, [0, 0, 0, 0], [1]);
  await sleep(200);
  await setPad(page, [0, 0, 0, 0]);
  await check(page, await until(page, "free again", (h) => h.free === 1), "the right button closes it");

  // The panel over the open menu: Esc, held (a repeat), closes the panel, and the menu stays open.
  await sleep(500); // the menu just closed: the game takes X again a moment later
  await tap(page, "Tab");
  await check(page, await until(page, "the menu", (h) => h.free !== 1), "Tab opens the menu again");
  await sleep(1000);
  await tap(page, "?");
  await check(page, await page.locator("table.controls").isVisible(), "? opens the Controls panel");
  await page.screenshot({ path: "e2e/controls-panel.png" });
  await page.keyboard.down("Escape");
  await sleep(100);
  await page.keyboard.down("Escape"); // a repeat
  await sleep(100);
  await page.keyboard.up("Escape");
  await check(page, !(await page.locator("table.controls").isVisible()), "Esc closes the panel");
  await sleep(1000);
  await check(page, (await hero(page))?.free !== 1, "and doesn't reach the game: the menu is still open");
  await tap(page, "Escape");
  await check(page, await until(page, "free again", (h) => h.free === 1), "the next Esc closes the menu");
  await tap(page, "?");
  await page.setViewportSize({ width: 390, height: 844 });
  await sleep(300);
  await page.screenshot({ path: "e2e/controls-panel-phone.png" });
} finally {
  await browser.close();
}
