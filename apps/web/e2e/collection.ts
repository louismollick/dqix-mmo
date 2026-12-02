/**
 * Collections and titles end to end, in the real web app with the local
 * server: A's Hero list shows the title A's save earned; A plays and opens
 * their own Progress (the collection page) from their name in the party
 * window; then B, on the same Map, sees A's title on A's nameplate and Hero
 * card, and opens A's Progress from the card.
 *
 * Needs your ROM and two saves standing in the Quester's Rest lobby (e.g.
 * the canvass test's qr-adenine.sav and qr-bobbo.sav). With `bun run dev`:
 *
 *   bun e2e/collection.ts <rom.nds> <a.sav> <b.sav>
 *
 * Screenshots, desktop and phone: e2e/collection-*.png (gitignored).
 */
import type { Page } from "playwright-core";
import { APP, BOOT, DEV_PARAMS, openPlayer, prepare, profiles, sleep } from "./player";

const [rom, saveA, saveB] = process.argv.slice(2);
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/collection.ts <rom.nds> <a.sav> <b.sav>");

const PHONE = { width: 390, height: 844 };
const DESKTOP = { width: 1280, height: 800 };
function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) process.exitCode = 1;
}
/** Desktop and phone screenshots of what the page shows now. */
async function shots(page: Page, name: string) {
  await page.setViewportSize(DESKTOP);
  await page.screenshot({ path: `e2e/collection-${name}-desktop.png` });
  await page.setViewportSize(PHONE);
  await sleep(300);
  await page.screenshot({ path: `e2e/collection-${name}-phone.png` });
  await page.setViewportSize(DESKTOP);
}
/** Ghosts on in the engine's table (engine/runtime/ghost.h). */
const ghosts = (page: Page) =>
  page.evaluate(() => {
    type Module = { HEAPU8: Uint8Array; _dqix_ghosts(): number };
    const m = (window as unknown as { __dqix?: { module: Module } }).__dqix?.module;
    if (!m) return -1;
    const t = new Int32Array(m.HEAPU8.buffer, m._dqix_ghosts(), 8 * 20);
    return [0, 1, 2, 3, 4, 5, 6, 7].filter((s) => t[s * 20]).length;
  });

/** The Hero's position (engine/runtime/ghost.h's pose, after `free`), as text. */
const heroAt = (page: Page) =>
  page.evaluate(() => {
    type Module = { HEAPU8: Uint8Array; _dqix_hero(): number };
    const m = (window as unknown as { __dqix?: { module: Module } }).__dqix?.module;
    const h = m?._dqix_hero();
    return m && h ? [...new Int32Array(m.HEAPU8.buffer, h + 8, 3)].join() : null;
  });

const browser = profiles();
try {
  // A's Hero list: the title by the name.
  const ctx = await browser.context("CollectionA", DESKTOP);
  const a = ctx.pages()[0] as Page;
  a.on("pageerror", (e) => console.log("A pageerror:", e.message));
  await prepare(a, saveA);
  await a.goto(`${APP}?${new URLSearchParams({ DQIX_INPUT: BOOT, DQIX_RTC: "1760000000", ...DEV_PARAMS })}`);
  await a.locator('input[type="file"]').setInputFiles(rom);
  const row = a.locator(".hero-log"); // the picked Hero's log (the first)
  await row.getByText(/Lv \d+/).waitFor({ timeout: 900_000 });
  const title = (await row.locator(".title").textContent()) ?? "";
  console.log(`A's Hero: ${(await row.textContent())?.replace(/\s+/g, " ")}`);
  check(title.length > 0, `the Hero list shows A's title (${title})`);
  await shots(a, "list");

  // A plays, and opens their own Progress over the game: their name in the party window, then their Hero card.
  await row.getByRole("button", { name: "Play" }).click();
  await a.locator(".hero-name").click({ timeout: 900_000 });
  await a.locator(".card").getByRole("button", { name: "Progress" }).click();
  await a.locator(".collection .tallies").waitFor();
  console.log(
    `A's collection: ${((await a.locator(".collection .tallies").textContent()) ?? "").replace(/\n/g, " | ")}`,
  );
  await shots(a, "page");
  await a.locator(".collection").getByRole("button", { name: "Maps", exact: true }).click();
  const maps = await a.locator(".collection .maps tbody tr").count();
  console.log(
    `maps listed: ${maps}; first: ${await a.locator(".collection .maps tbody tr").first().textContent()}`,
  );
  check(maps > 0, "the collection page lists A's treasure maps");
  await shots(a, "maps");
  await a.getByRole("button", { name: "Close" }).click();

  // B comes to the same Map.
  const b = await openPlayer(browser, "CollectionB", rom, saveB);
  const t0 = Date.now();
  while ((await ghosts(a)) < 1 || (await ghosts(b)) < 1) {
    if (Date.now() - t0 > 360_000) throw new Error("A and B never saw each other");
    await sleep(3000);
  }
  await sleep(8000); // the lobby's opening chatter, and the looks: the card shots show the nameplate too

  // Over A's nameplate on B's screen the mouse shows a hand (it opens A's Hero card).
  await b.setViewportSize(DESKTOP);
  let over = false;
  for (let y = 30; y < 600 && !over; y += 10)
    for (let x = 300; x < 1000 && !over; x += 16) {
      await b.mouse.move(x, y);
      over =
        (await b.locator("canvas.over").evaluate((c) => (c as HTMLCanvasElement).style.cursor)) === "pointer";
    }
  check(over, "the mouse shows a hand over A's nameplate");
  await b.mouse.move(5, 5);

  // B opens A's Hero card from the who-list (at each size), then A's collection from it.
  const card = b.locator(".card");
  for (const [size, viewport] of [
    ["phone", PHONE],
    ["desktop", DESKTOP],
  ] as const) {
    await b.setViewportSize(viewport);
    await sleep(300);
    await b.locator(".who button.link").first().click();
    await card.waitFor();
    const box = await card.boundingBox();
    check(!!box && box.x >= 0 && box.x + box.width <= viewport.width, `the card fits the window (${size})`);
    await b.screenshot({ path: `e2e/collection-card-${size}.png` });
    if (size === "phone") await b.keyboard.press("Escape");
  }
  const cardTitle = (await card.locator(".title").textContent()) ?? "";
  check(cardTitle === title, `A's Hero card on B shows A's title (${cardTitle})`);
  await card.getByRole("button", { name: "Progress" }).click();
  await b.locator(".collection").getByRole("button", { name: "Maps", exact: true }).click();
  await b.locator(".collection .maps").waitFor();
  check(
    (await b.locator(".collection .maps tbody tr").count()) === maps,
    "B sees the same maps on A's collection",
  );
  await shots(b, "over-game");

  // The page has the keyboard: the arrows don't walk B's Hero under it, Escape closes it.
  const at = await heroAt(b);
  await b.keyboard.down("ArrowLeft");
  await sleep(1000);
  await b.keyboard.up("ArrowLeft");
  check(at !== null && at === (await heroAt(b)), "the arrows don't walk the Hero under the collection");
  await b.keyboard.press("Escape");
  check((await b.locator(".collection").count()) === 0, "Escape closes it");
  await b.keyboard.down("ArrowLeft");
  await sleep(1000);
  await b.keyboard.up("ArrowLeft");
  check(at !== (await heroAt(b)), "closed, the arrows walk the Hero again");
} finally {
  await browser.close();
}
