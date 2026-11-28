/**
 * Two players meet in the Quester's Rest and canvass each other, end to end:
 * two browser profiles, the real web app and the local server.
 *
 * Needs your ROM and two saves standing in the Quester's Rest lobby with
 * different player IDs (never committed). Each profile builds the game from
 * the ROM first (scripts/build-toolchain-bundle.sh once). With `bun run dev`:
 *
 *   bun e2e/canvass.ts <rom.nds> <a.sav> <b.sav>
 */
import { readFileSync } from "node:fs";
import { type Browser, chromium, type Page } from "playwright-core";

const [rom, saveA, saveB] = process.argv.slice(2);
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/canvass.ts <rom.nds> <a.sav> <b.sav>");
const APP = "http://localhost:5173/";
// Scripted presses from the title screen into the field (engine/tests/canvass/run.sh's BOOT).
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";
const GUEST_COUNT = 0xfd764; // offset in main RAM

/** Opens the app in a fresh profile with this save, then gives it the ROM. */
async function player(browser: Browser, name: string, save: string): Promise<Page> {
  const page = await (await browser.newContext({ viewport: { width: 1024, height: 768 } })).newPage();
  page.on("pageerror", (e) => console.log(`${name} pageerror:`, e.message));
  await page.goto(`${APP}?DQIX_INPUT=${encodeURIComponent(BOOT)}&DQIX_RTC=1760000000`);
  await page.evaluate(
    async (bytes) => {
      const h = await (await navigator.storage.getDirectory()).getFileHandle("dqix.sav", { create: true });
      const w = await h.createWritable();
      await w.write(new Uint8Array(bytes));
      await w.close();
    },
    [...readFileSync(save)],
  );
  await page.locator('input[type="file"]').setInputFiles(rom as string);
  return page;
}

type Probe = { map: number | null; others: number; guests: number };
const probe = (page: Page) =>
  page.evaluate((): Probe | null => {
    const d = (
      window as unknown as {
        __dqix?: {
          module: { HEAPU8: Uint8Array; _dqix_ram(): number };
          room: { current: { map: number | null; players: Map<string, unknown> } };
        };
      }
    ).__dqix;
    if (!d) return null;
    const ram = d.module._dqix_ram();
    return {
      map: d.room.current.map,
      others: d.room.current.players.size,
      guests: d.module.HEAPU8[ram + 0xfd764] ?? 0,
    };
  });

const browser = await chromium.launch({ channel: "chrome", headless: true });
try {
  const a = await player(browser, "A", saveA);
  const b = await player(browser, "B", saveB);
  const start = Date.now();
  for (;;) {
    const [pa, pb] = [await probe(a), await probe(b)];
    console.log(
      `${((Date.now() - start) / 1000).toFixed(0)}s  A ${JSON.stringify(pa)}  B ${JSON.stringify(pb)}`,
    );
    if (pa && pb && pa.guests >= 1 && pb.guests >= 1) break;
    if (Date.now() - start > 360_000) throw new Error("timed out");
    await new Promise((r) => setTimeout(r, 5000));
  }
  await a.screenshot({ path: "e2e/canvass-a.png" });
  console.log(`OK: each canvassed the other (guest count at RAM +0x${GUEST_COUNT.toString(16)})`);
} finally {
  await browser.close();
}
