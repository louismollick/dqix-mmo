/**
 * The Hero list end to end, in the real web app with the local server: an
 * anonymous player with no Heroes picks their ROM and gets the game's own
 * title screen, running, with the Hero list over it. New Hero starts a new
 * game in that same running game (no reload), and asking for another gives
 * back the one that never saved. Then a Hero with a save (made by the script:
 * the list only starts new games): Play puts its save in the running game,
 * whose title the page then presses through, under a black cover, into the
 * field (the page's URL names the Hero; New Hero: into character creation),
 * a reload goes straight back into the Hero's game, and the game's auto-save
 * reaches the server, and a picture of the Hero once they could walk: the
 * list then shows it. With the server's copy of the game (the shadow:
 * e2e/shadow.ts says how to run it), it follows both games without a
 * mismatch, though each was picked a while after the game booted.
 * Screenshots of the list at desktop and phone size (e2e/heroes-*.png,
 * gitignored).
 *
 *   bun e2e/heroes.ts <rom.nds> <a.sav>
 */
import { readFileSync, writeFileSync } from "node:fs";
import { hasQuickSave, summarize } from "@dqix-mmo/protocol/save";
import type { Page } from "playwright-core";
import { APP, DEV_PARAMS, keptSave, prepare, profiles } from "./player";

const [rom, save] = process.argv.slice(2);
if (!rom || !save) throw new Error("usage: bun e2e/heroes.ts <rom.nds> <a.sav>");
const hero = summarize(new Uint8Array(readFileSync(save)));
if (!hero) throw new Error(`${save} has no Hero`);
const PHONE = { width: 390, height: 844 };
const DESKTOP = { width: 1280, height: 720 };

const browser = profiles(["--mute-audio"]);
type Dqix = {
  module: {
    HEAPU8: Uint8Array;
    HEAPU32: Uint32Array;
    _dqix_frame(): number;
    _dqix_ram(): number;
    _dqix_page_title(): number;
  };
};
const dqix = (page: Page) => page.evaluate(() => !!(window as unknown as { __dqix?: unknown }).__dqix);
/** The engine's frame and the Map in its RAM (game/hero.ts PLACE: 0 on the title screen). */
const game = (page: Page) =>
  page.evaluate(() => {
    const d = (window as unknown as { __dqix?: Dqix }).__dqix;
    if (!d) return { frame: -1, map: 0, page: "", title: false };
    const m = d.module;
    const at = m._dqix_ram() + 0xfb3f0;
    const t = m._dqix_page_title();
    return {
      frame: m.HEAPU32[m._dqix_frame() / 4] ?? 0,
      map: (m.HEAPU8[at] ?? 0) | ((m.HEAPU8[at + 1] ?? 0) << 8),
      /** The two-page menu's title (engine/runtime/layout.c): "New character" in character creation. */
      page: String.fromCharCode(...m.HEAPU8.subarray(t, m.HEAPU8.indexOf(0, t))),
      /** The title takes presses (its walk flag 1, no save loaded: game/title.ts). */
      title: m.HEAPU8[m._dqix_ram() + 0x109da4] === 1 && !m.HEAPU32[(m._dqix_ram() + 0xf33e0) / 4],
    };
  });
/** The server's copy of the game (a ShadowSaver: `checked` the frame it has checked to), or checked null without one. */
const following = (page: Page) =>
  page.evaluate(() => {
    const s = (window as unknown as { __dqix?: { saver?: { stopped: string | null; checked?: number } } })
      .__dqix?.saver;
    return { stopped: s?.stopped ?? null, checked: s?.checked ?? null };
  });
/** The page hasn't loaded again since `mark` (a reload clears it). */
const mark = (page: Page) => page.evaluate(() => Object.assign(window, { __kept: true }));
const kept = (page: Page) => page.evaluate(() => (window as unknown as { __kept?: boolean }).__kept === true);
const heroesOnServer = (page: Page) =>
  page.evaluate(async () => {
    const r = await fetch(`/api/heroes?anon=${sessionStorage.getItem("dqix-anon")}`);
    return (await r.json()) as { id: string; summary: unknown; portrait: string | null }[];
  });
let failed = false;
function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) failed = true;
}
async function shots(page: Page, name: string) {
  await page.setViewportSize(DESKTOP);
  await page.waitForTimeout(300);
  await page.screenshot({ path: `e2e/heroes-${name}-desktop.png` });
  await page.setViewportSize(PHONE);
  await page.waitForTimeout(300);
  await page.screenshot({ path: `e2e/heroes-${name}-phone.png` });
  const width = await page.evaluate(() => document.documentElement.scrollWidth);
  check(width <= PHONE.width, `no sideways scroll at phone width (${name}: ${width}px)`);
  await page.setViewportSize(DESKTOP);
}
/** Waits for `done` (checked every half second), or fails with `what`. */
async function until(page: Page, done: () => Promise<boolean>, what: string, ms = 120_000) {
  const t = Date.now();
  while (!(await done())) {
    if (Date.now() - t > ms) throw new Error(what);
    await page.waitForTimeout(500);
  }
}

try {
  const context = await browser.context("Heroes", DESKTOP);
  const page = context.pages()[0] as Page;
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  // A new anonymous player (a fresh id in this tab), no ROM stored: the app asks for it.
  await page.goto(new URL("@dev-engine/blank", APP).href);
  await page.evaluate(async () => {
    sessionStorage.setItem("dqix-anon", crypto.randomUUID());
    await (await navigator.storage.getDirectory()).removeEntry("rom.nds").catch(() => {});
  });
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  await page.locator('input[type="file"]').setInputFiles(rom);

  // 1. No Heroes: the title screen runs under the list, whose one row is New Hero.
  const newHero = page.locator(".heroes .new-hero");
  await newHero.waitFor({ timeout: 900_000 });
  check(await dqix(page), "the game runs under the Hero list");
  await page.waitForTimeout(20_000); // the title screen up behind it, as a player would find it
  await shots(page, "empty");
  await mark(page);
  await newHero.click();
  await page.locator(".heroes").waitFor({ state: "detached" });
  const first = new URL(page.url()).searchParams.get("hero");
  check(!!first && (await kept(page)), "New Hero plays in the running game (no reload), its id in the URL");
  await until(
    page,
    async () => (await game(page)).page === "New character",
    "New Hero never got to character creation",
  );
  check(true, "the title pressed through for New Hero: character creation");
  await page.waitForTimeout(1000);
  await page.screenshot({ path: "e2e/heroes-new-character.png" });
  const list = await heroesOnServer(page);
  check(list.length === 1 && list[0]?.id === first && list[0]?.summary === null, "one Hero, not saved yet");
  const again = await page.evaluate(async () => {
    const r = await fetch(`/api/heroes?anon=${sessionStorage.getItem("dqix-anon")}`, { method: "POST" });
    return ((await r.json()) as { id: string }).id;
  });
  check(again === first, "asking for another New Hero gives back that one");
  // With the server's copy of the game: it follows the new game from the title screen on.
  await page.waitForTimeout(30_000);
  const fresh = await following(page);
  if (fresh.checked !== null)
    check(
      fresh.stopped === null && fresh.checked > 0,
      `the server's copy follows the new game (checked to frame ${fresh.checked})`,
    );

  // 2. A Hero with this save (into the slot that never saved), and the ROM again.
  await prepare(page, save);
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  await page.locator('input[type="file"]').setInputFiles(rom);
  const row = page.locator(".heroes .hero-row.on");
  await row.getByText(/Lv \d+/).waitFor({ timeout: 120_000 });
  console.log(`listed: ${(await page.locator(".heroes").textContent())?.replace(/\s+/g, " ")}`);
  check((await row.textContent())?.includes(hero.name) ?? false, `the list shows ${hero.name}, picked`);
  check(await newHero.isVisible(), "and New Hero under it");
  // Two minutes on the list: the server's copy then gets over 7000 frames of title screen at once.
  await page.waitForTimeout(120_000);
  await shots(page, "list");
  await mark(page);
  const at = await game(page);
  await row.getByRole("button", { name: "Play" }).click();
  await page.locator(".heroes").waitFor({ state: "detached" });
  const id = new URL(page.url()).searchParams.get("hero");
  check(
    id === first && (await kept(page)),
    `Play put the save in the running game at frame ${at.frame} (no reload)`,
  );
  // The title pressed through under the cover: never its menu (both screens), then the field.
  const cover = page.locator(".title-cover");
  await cover.waitFor({ timeout: 10_000 });
  let shown = "";
  await until(
    page,
    async () => {
      const g = await game(page);
      if (g.title && !(await cover.isVisible())) shown ||= `the title at frame ${g.frame}`;
      return g.map === hero.map;
    },
    `the game never reached map ${hero.map}`,
  );
  check(true, `the title loaded ${hero.name}'s save: map ${hero.map}`);
  check(shown === "", `the title never showed uncovered (${shown || "covered"})`);
  await cover.waitFor({ state: "hidden" });
  await page.waitForTimeout(3000);
  await page.screenshot({ path: "e2e/heroes-field.png" });
  // The player has the buttons: their keys close the innkeeper's lines, so the Hero is free to walk (and auto-saves).
  for (const key of ["Enter", "Enter", "Enter", "Enter", "Escape", "Escape"]) {
    await page.keyboard.press(key, { delay: 80 });
    await page.waitForTimeout(1500);
  }

  // The auto-save reaches the server (the page stores the card when it changes).
  await until(page, async () => hasQuickSave(await keptSave(page)), "no quick save on the server");
  check(true, "the game auto-saved, and the server has the quick save");
  const followed = await following(page);
  if (followed.checked !== null)
    check(
      followed.stopped === null && followed.checked > 0,
      `the server's copy follows it (checked to frame ${followed.checked})`,
    );
  // A picture of the Hero, taken once they could walk: their portrait on the list.
  let portrait = "";
  await until(
    page,
    async () => {
      portrait = (await heroesOnServer(page)).find((h) => h.id === id)?.portrait ?? "";
      return portrait !== "";
    },
    "no portrait on the server",
  );
  writeFileSync("e2e/heroes-portrait.jpg", Buffer.from(portrait.split(",")[1] ?? "", "base64"));
  check(
    portrait.startsWith("data:image/jpeg"),
    "the server has the Hero's portrait (e2e/heroes-portrait.jpg)",
  );

  // A reload goes straight back into this Hero's game, without the list.
  await page.reload();
  await page
    .locator('input[type="file"]')
    .setInputFiles(rom)
    .catch(() => {}); // the ROM again if asked
  await until(
    page,
    async () => (await game(page)).map === hero.map,
    "the reload never got back into the game",
  );
  check(
    !(await page.locator(".heroes").isVisible()),
    "a reload went back into the Hero's game, title pressed through",
  );

  // The list again: the Hero in their portrait.
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  await page
    .locator('input[type="file"]')
    .setInputFiles(rom)
    .catch(() => {});
  const img = page.locator(".heroes .hero-row img.portrait");
  await img.waitFor({ timeout: 120_000 });
  const size = await img.evaluate(async (i: HTMLImageElement) => {
    await i.decode();
    return `${i.naturalWidth}x${i.naturalHeight}`;
  });
  check(size === "96x128", `the list shows the Hero's portrait (${size})`);
  await page.waitForTimeout(3000);
  await shots(page, "portrait");

  console.log(failed ? "FAILED" : "OK");
  if (failed) process.exitCode = 1;
} finally {
  await browser.close();
}
