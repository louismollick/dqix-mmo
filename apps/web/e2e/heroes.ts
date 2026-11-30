/**
 * The Hero list end to end, in the real web app with the local server: an
 * anonymous player with no Heroes picks their ROM, imports a save as a Hero,
 * plays it (the page's URL then names it, ?hero=), and a reload goes
 * straight back into the game. Screenshots of the list at desktop and phone
 * size (e2e/heroes-*.png, gitignored).
 *
 *   bun e2e/heroes.ts <rom.nds> <a.sav>
 */
import type { Page } from "playwright-core";
import { APP, DEV_PARAMS, profiles } from "./player";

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
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  await page.locator('input[type="file"]').setInputFiles(rom);

  await page.getByRole("button", { name: "New Hero" }).waitFor({ timeout: 900_000 });
  await page.screenshot({ path: "e2e/heroes-empty.png" });
  await page.locator('input[accept=".sav"]').setInputFiles(save);
  const hero = page.locator(".hero-row").first();
  await hero.getByText(/Lv \d+/).waitFor();
  console.log(`imported: ${(await hero.textContent())?.replace(/\s+/g, " ")}`);
  await page.screenshot({ path: "e2e/heroes-desktop.png" });
  await page.setViewportSize({ width: 390, height: 844 });
  await page.screenshot({ path: "e2e/heroes-phone.png" });
  await page.setViewportSize({ width: 1280, height: 720 });

  await hero.locator("button.link").click();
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
  console.log("OK: imported, played, and a reload went back into the Hero's game");
} finally {
  await browser.close();
}
