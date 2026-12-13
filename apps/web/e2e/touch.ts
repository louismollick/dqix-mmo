/**
 * The touch controls, end to end in the real app on a phone: the stick moves
 * the cursor of a Yes/No someone asks while talking, in landscape the stick
 * walks (with another finger on A too), a quick tap on X opens the menu
 * and B closes it, a tap on the field doesn't touch the game, a pinch doesn't
 * zoom the page, the chat opens at the top and a key hides the controls; held
 * upright, the game is drawn turned and the stick still walks. On a 16:9
 * phone the minimap shows in the field (it was as big as on a wider phone,
 * over the game's "X Menu", so the HUD hid it until someone talked).
 *
 * Needs your ROM and a save where the Hero can walk (make-test-save.ts
 * --place qr: AGENTS.md "The ROM and saves").
 *
 * Through e2e/run.ts (a stack of its own):
 *
 *   bun e2e/run.ts touch <rom.nds> <save.sav>
 *
 * Screenshots: e2e/touch-field.png, e2e/touch-field-16x9.png, e2e/touch-yes-no.png,
 * e2e/touch-menu.png, e2e/touch-chat.png, e2e/touch-upright.png,
 * e2e/touch-upright-chat.png, e2e/touch-settings.png, e2e/touch-classic.png
 * (and e2e/touch-fail-N.png for each failed check).
 */
import type { CDPSession, Page } from "playwright-core";
import { MSG_WINDOW } from "../src/game/ram";
import { APP, BOOT, DEV_PARAMS, PINNED_CLOCK, prepare, profiles, sleep } from "./player";

const [rom, save] = process.argv.slice(2);
if (!rom || !save) throw new Error("usage: bun e2e/run.ts touch <rom.nds> <save.sav>");

type Hero = { free: number; x: number; z: number };
/** The Hero from the engine (window.__dqix.hero()), or null before there is one. */
const hero = (page: Page) =>
  page.evaluate((): Hero | null => {
    const h = window.__dqix?.hero();
    return h ? { free: h.free, x: h.pose.x, z: h.pose.z } : null;
  });
const moved = (a: Hero | null, b: Hero | null) => (a && b ? Math.hypot(a.x - b.x, a.z - b.z) / 4096 : 0);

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
/** The message window's state (0 closed, 1 a line waits for A, 6 a Yes/No waits) and its Yes/No's cursor (0 Yes, 1 No). */
const talk = (page: Page) =>
  page.evaluate((win) => {
    const r = window.__dqix?.ram();
    const w = r?.u32(win) ?? 0;
    if (!r || w < 0x02000000 || w >= 0x023ff000) return { state: 0, cursor: 0 };
    return { state: r.u32(w + 0x9a0), cursor: r.u8(w + 0x11c) };
  }, MSG_WINDOW);
async function untilTalk(page: Page, state: number, ms = 10_000) {
  for (const end = Date.now() + ms; Date.now() < end; await sleep(200))
    if ((await talk(page)).state === state) return true;
  console.log(`  (timed out waiting: message window state ${state})`);
  return false;
}
/**
 * A key held until the Hero's `axis` reaches `to` (fx32, like Hero's), or 5 s
 * (a wall or a person in the way): it walks to the same spot however fast
 * the page runs.
 */
async function walkTo(page: Page, key: string, axis: "x" | "z", to: number) {
  const from = (await hero(page))?.[axis] ?? to;
  await page.keyboard.down(key);
  for (const end = Date.now() + 5000; Date.now() < end; await sleep(20)) {
    const at = (await hero(page))?.[axis] ?? from;
    if (to < from ? at <= to : at >= to) break;
  }
  await page.keyboard.up(key);
  await sleep(300);
}
/**
 * The engine's own presses (DQIX_INPUT, after BOOT's): up to the lift man by
 * Erinn's counter, and A twice, to his Yes/No. By the game's frame, so the
 * same steps every run however slow the machine: a walk timed or steered from
 * here overshot him under load. The Hero is free by frame 2400 and the checks
 * before his are done by about 3200.
 */
const LIFT = "4000:UP:25;4060:LEFT:50;4120:UP:45;4200:A:5;4400:A:5";
let fails = 0;
async function check(page: Page, ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (ok) return;
  process.exitCode = 1;
  await page.screenshot({ path: `e2e/touch-fail-${++fails}.png` });
}

type Finger = { x: number; y: number; id: number };
/** Fingers down, moved (all those down) or lifted (those lifted; none: all), through the DevTools protocol. */
const fingers = (cdp: CDPSession, type: "touchStart" | "touchMove" | "touchEnd", points: Finger[]) =>
  cdp.send("Input.dispatchTouchEvent", { type, touchPoints: points });
/** The middle of an element on the screen. */
async function middle(page: Page, selector: string) {
  const b = await page.locator(selector).boundingBox();
  if (!b) throw new Error(`${selector} isn't shown`);
  return { x: b.x + b.width / 2, y: b.y + b.height / 2 };
}
/** A finger on the stick pushed (dx, dy) on the screen for `ms`, while `also` fingers stay down. */
async function push(cdp: CDPSession, page: Page, dx: number, dy: number, ms: number, also: Finger[] = []) {
  const at = await middle(page, ".stick-area");
  const f = { ...at, id: 1 };
  const to = { ...f, x: f.x + dx, y: f.y + dy };
  await fingers(cdp, "touchStart", [...also, f]);
  for (let i = 1; i <= 4; i++) {
    await fingers(cdp, "touchMove", [...also, { ...f, x: f.x + (dx * i) / 4, y: f.y + (dy * i) / 4 }]);
    await sleep(30);
  }
  await sleep(ms);
  await fingers(cdp, "touchEnd", [to]); // (touchEnd lists the fingers lifted)
}
/** A tap with no time between down and up: the hardest case. */
async function tap(cdp: CDPSession, at: { x: number; y: number }) {
  await fingers(cdp, "touchStart", [{ ...at, id: 9 }]);
  await fingers(cdp, "touchEnd", []);
}

const browser = profiles();
try {
  const context = await browser.context(
    "Touch",
    { width: 844, height: 390 },
    { hasTouch: true, isMobile: true, deviceScaleFactor: 2 },
  );
  const page = context.pages()[0] as Page;
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  const id = await prepare(page, save);
  await page.goto(
    `${APP}?${new URLSearchParams({ hero: id, DQIX_INPUT: `${BOOT};${LIFT}`, ...PINNED_CLOCK, ...DEV_PARAMS })}`,
  );
  await page.locator('input[type="file"]').setInputFiles(rom);
  const cdp = await context.newCDPSession(page);
  let ready = 0;
  for (const start = Date.now(); ready < 2; await sleep(3000)) {
    ready = (await hero(page))?.free === 1 ? ready + 1 : 0;
    if (Date.now() - start > 360_000) throw new Error("timed out");
  }
  const start = await hero(page); // (before LIFT walks)
  if (!start) throw new Error("no Hero");

  await check(page, await page.locator("[data-button=a]").isVisible(), "the touch controls show on a phone");
  await page.screenshot({ path: "e2e/touch-field.png" });

  await page.setViewportSize({ width: 667, height: 375 });
  await sleep(1500);
  await check(
    page,
    await page.locator(".minimap:not(.off)").isVisible(),
    "the minimap shows in the field on a 16:9 phone",
  );
  await page.screenshot({ path: "e2e/touch-field-16x9.png" });
  await page.setViewportSize({ width: 844, height: 390 });
  await sleep(1500);

  // The lift man by Erinn's counter asks a Yes/No. The game's walk flag stays
  // "free" while an ordinary person talks, so the stick used to drag the
  // stylus there instead of pressing Down: on a phone, No couldn't be picked.
  await check(page, await untilTalk(page, 6, 60_000), "the lift man asks a Yes/No (LIFT)");
  await push(cdp, page, 0, 40, 50); // (Down held ~10 frames: not long enough to repeat back to Yes)
  await sleep(300);
  await check(page, (await talk(page)).cursor === 1, "the stick moves the Yes/No's cursor down to No");
  await page.screenshot({ path: "e2e/touch-yes-no.png" });
  for (let i = 0; i < 8 && (await talk(page)).state !== 0; i++) {
    await tap(cdp, await middle(page, "[data-button=a]"));
    await sleep(1500);
  }
  await check(page, await untilTalk(page, 0), "the talk ends");
  // Back to Erinn's counter, with keys (a tap on the field brings the controls back)
  await walkTo(page, "KeyS", "z", start.z - 1.3 * 4096);
  await walkTo(page, "KeyD", "x", start.x);
  await walkTo(page, "KeyS", "z", start.z);
  await tap(cdp, { x: 422, y: 200 });

  let before = await hero(page);
  await push(cdp, page, 40, 0, 800);
  await sleep(300);
  await check(page, moved(before, await hero(page)) > 0.5, "the stick walks");

  // (B held stops the game's stylus walk, as on a controller: A is what's held while walking, to talk)
  const a = { ...(await middle(page, "[data-button=a]")), id: 2 };
  await fingers(cdp, "touchStart", [a]);
  before = await hero(page);
  await push(cdp, page, -40, 0, 800, [a]);
  await fingers(cdp, "touchEnd", []);
  await sleep(300);
  await check(page, moved(before, await hero(page)) > 0.5, "the stick walks while another finger holds A");

  await sleep(500);
  await tap(cdp, await middle(page, "[data-button=x]"));
  await check(page, await until(page, "the menu", (h) => h.free !== 1), "a quick tap on X opens the menu");
  await sleep(1000);
  await page.screenshot({ path: "e2e/touch-menu.png" });
  await tap(cdp, await middle(page, "[data-button=b]"));
  await check(page, await until(page, "free again", (h) => h.free === 1), "B closes it");

  await sleep(500);
  before = await hero(page);
  for (const at of [
    { x: 422, y: 200 },
    { x: 600, y: 120 },
  ]) {
    await fingers(cdp, "touchStart", [{ ...at, id: 3 }]);
    await sleep(400);
    await fingers(cdp, "touchEnd", []);
  }
  await sleep(800);
  const after = await hero(page);
  await check(
    page,
    moved(before, after) < 0.1 && after?.free === 1,
    "a tap on the field doesn't touch the game",
  );

  await fingers(cdp, "touchStart", [
    { x: 400, y: 200, id: 4 },
    { x: 440, y: 200, id: 5 },
  ]);
  for (let i = 1; i <= 5; i++)
    await fingers(cdp, "touchMove", [
      { x: 400 - 40 * i, y: 200, id: 4 },
      { x: 440 + 40 * i, y: 200, id: 5 },
    ]);
  await fingers(cdp, "touchEnd", []);
  await sleep(300);
  await check(
    page,
    (await page.evaluate(() => visualViewport?.scale)) === 1,
    "a pinch doesn't zoom the page",
  );

  await page.locator("button[title=Chat]").tap();
  await sleep(300);
  const chat = await page.evaluate(() => ({
    typing: document.activeElement?.tagName === "INPUT",
    top: document.querySelector(".chat")?.getBoundingClientRect().top ?? -1,
    controls: !!document.querySelector(".touch-controls"),
  }));
  await check(page, chat.typing && chat.top < 20, "the chat opens at the top, typing");
  await check(page, !chat.controls, "and the controls hide while typing");
  await page.screenshot({ path: "e2e/touch-chat.png" });
  await page.getByText("Close", { exact: true }).tap();
  await sleep(300);

  await page.keyboard.press("KeyW");
  await sleep(200);
  await check(page, !(await page.locator(".touch-controls").count()), "a key hides the controls");
  await tap(cdp, { x: 422, y: 200 });
  await sleep(200);
  await check(page, await page.locator(".touch-controls").isVisible(), "a touch brings them back");

  await page.setViewportSize({ width: 390, height: 844 });
  await sleep(1500);
  const turned = await page.evaluate(
    () => getComputedStyle(document.querySelector(".game") as Element).transform,
  );
  await check(page, turned !== "none", "held upright, the game is drawn turned");
  await page.screenshot({ path: "e2e/touch-upright.png" });
  before = await hero(page);
  await push(cdp, page, 0, 40, 800); // down the upright screen: right in the turned game
  await sleep(300);
  await check(page, moved(before, await hero(page)) > 0.5, "and the stick walks");
  await page.locator("button[title=Chat]").tap();
  await sleep(300);
  const upright = await page.evaluate(() => {
    const r = document.querySelector(".chat")?.getBoundingClientRect();
    return r ? { top: r.top, wide: r.width > r.height } : null;
  });
  await check(page, !!upright && upright.top < 20 && upright.wide, "the chat opens upright, at the top");
  await page.screenshot({ path: "e2e/touch-upright-chat.png" });
  await page.getByText("Close", { exact: true }).tap();
  await page.setViewportSize({ width: 844, height: 390 });
  await sleep(1000);
  await page.locator("button[title^=Controls]").tap();
  await sleep(300);
  await check(page, await page.getByText("Display").isVisible(), "? opens the settings");
  await page.screenshot({ path: "e2e/touch-settings.png" });
  // Classic: the picture fills the middle, and the chat and ? stay (? is the way back to Enhanced).
  await page.getByText("Classic", { exact: true }).tap();
  await page.locator(".controls-backdrop").tap({ position: { x: 5, y: 5 } });
  await sleep(1500);
  await check(page, await page.locator("button[title^=Controls]").isVisible(), "in Classic, ? stays");
  await page.screenshot({ path: "e2e/touch-classic.png" });
  await page.locator("button[title^=Controls]").tap();
  await page.getByText("Enhanced", { exact: true }).tap();
} finally {
  await browser.close();
}
