/**
 * The Hero list end to end, in the real web app with the local server: an
 * anonymous player with no Heroes picks their ROM, gets a Hero with a save
 * (made by the script: the list only starts new games), and plays it (the page's URL then names it, ?hero=), and a reload goes
 * straight back into the game. In the field the game auto-saves (a quick
 * save, engine/runtime/autosave.c) and the server gets it; the list then
 * offers Load church save, which plays the church's save. Screenshots of the
 * list at desktop and phone size (e2e/heroes-*.png, gitignored).
 *
 *   bun e2e/heroes.ts <rom.nds> <a.sav>
 */
import { hasQuickSave } from "@dqix-mmo/protocol/save";
import type { Page } from "playwright-core";
import { APP, BOOT, DEV_PARAMS, keptSave, prepare, profiles } from "./player";

const [rom, save] = process.argv.slice(2);
if (!rom || !save) throw new Error("usage: bun e2e/heroes.ts <rom.nds> <a.sav>");

const browser = profiles();
const frameOf = (page: Page) =>
  page.evaluate(() => {
    const d = (window as unknown as { __dqix?: { module: { HEAPU32: Uint32Array; _dqix_frame(): number } } })
      .__dqix;
    return d ? (d.module.HEAPU32[d.module._dqix_frame() / 4] ?? 0) : -1;
  });

try {
  const context = await browser.context("Heroes", { width: 1280, height: 720 });
  const page = context.pages()[0] as Page;
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  // A new anonymous player (a fresh id in this tab), no ROM stored: the app asks for it.
  await page.goto(new URL("@dev-engine/blank", APP).href);
  await page.evaluate(async () => {
    sessionStorage.setItem("dqix-anon", crypto.randomUUID());
    await (await navigator.storage.getDirectory()).removeEntry("rom.nds").catch(() => {});
  });
  // Into the field by itself once a Hero plays (the title's presses, as openPlayer's)
  const into = new URLSearchParams({ DQIX_INPUT: BOOT, DQIX_RTC: "1760000000", ...DEV_PARAMS });
  await page.goto(`${APP}?${into}`);
  await page.locator('input[type="file"]').setInputFiles(rom);

  await page.getByRole("button", { name: "New Hero" }).waitFor({ timeout: 900_000 });
  await page.screenshot({ path: "e2e/heroes-empty.png" });
  // A Hero with this save (always a new game, then the save stored as a played game's), and the ROM again.
  await prepare(page, save);
  await page.goto(`${APP}?${into}`);
  await page.locator('input[type="file"]').setInputFiles(rom);
  const hero = page.locator(".hero-log"); // the picked Hero's log: the first
  await hero.getByText(/Lv \d+/).waitFor({ timeout: 120_000 });
  console.log(`listed: ${(await hero.textContent())?.replace(/\s+/g, " ")}`);

  await hero.getByRole("button", { name: "Play" }).click();
  const t0 = Date.now();
  while ((await frameOf(page)) < 600) {
    if (Date.now() - t0 > 120_000) throw new Error("the game never started");
    await page.waitForTimeout(500);
  }
  const id = new URL(page.url()).searchParams.get("hero");
  if (!id) throw new Error("the page's URL doesn't name the Hero");
  console.log(`playing Hero ${id}`);

  // A reload goes straight back into this Hero's game, without the list.
  await page.reload();
  await page
    .locator('input[type="file"]')
    .setInputFiles(rom)
    .catch(() => {}); // the ROM again if asked
  const t1 = Date.now();
  while ((await frameOf(page)) < 600) {
    if (Date.now() - t1 > 120_000) throw new Error("the reload never got back into the game");
    if (await page.getByRole("button", { name: "New Hero" }).isVisible())
      throw new Error("the reload showed the list");
    await page.waitForTimeout(500);
  }
  console.log("ok   a reload went back into the Hero's game");

  // The auto-save reaches the server (the page stores the card when it changes).
  const t2 = Date.now();
  while (!hasQuickSave(await keptSave(page))) {
    if (Date.now() - t2 > 120_000) throw new Error("no quick save on the server");
    await page.waitForTimeout(1000);
  }
  console.log("ok   the game auto-saved, and the server has the quick save");

  // The list offers the church's save behind it: in a new tab of the same
  // player (a headless tab runs out of memory after three games).
  const anon = await page.evaluate(() => sessionStorage.getItem("dqix-anon"));
  await page.close();
  await context.addInitScript((id) => sessionStorage.setItem("dqix-anon", id ?? ""), anon);
  const list = await context.newPage();
  list.on("pageerror", (e) => console.log("pageerror:", e.message));
  await list.goto(`${APP}?${into}`);
  const church = list.getByRole("button", { name: "Load church save" });
  await church.waitFor({ timeout: 120_000 });
  await list.screenshot({ path: "e2e/heroes-desktop.png" });
  await list.setViewportSize({ width: 390, height: 844 });
  await list.screenshot({ path: "e2e/heroes-phone.png" });
  await list.setViewportSize({ width: 1280, height: 720 });
  await church.click();
  const t3 = Date.now();
  while ((await frameOf(list)) < 600) {
    if (Date.now() - t3 > 120_000) throw new Error("Load church save never started the game");
    await list.waitForTimeout(500);
  }
  if (new URL(list.url()).searchParams.has("church")) throw new Error("?church stayed in the URL");
  console.log("ok   Load church save plays (the title offers Continue)");
  await list.screenshot({ path: "e2e/heroes-church.png" });
  console.log("OK");
} finally {
  await browser.close();
}
