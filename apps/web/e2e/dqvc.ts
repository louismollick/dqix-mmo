/**
 * DQVC in the browser, on the server's week (packages/protocol/src/dqvc.ts):
 * a player in the Quester's Rest talks to Sellma, connects to the built-in
 * Wi-Fi (engine/runtime/wfc.c, in the page's WebAssembly), gets this week's
 * stock, and buys the first item. The presses are frame-exact (DQIX_INPUT),
 * from a new Hero made from the save.
 *
 * The server's copy follows the whole connection: anything the Wi-Fi adds
 * that differs between the page's engine and the shadow's native one is
 * caught here (as libslirp's checksums were, built for 4-byte pointers as
 * for 8).
 *
 *   bun e2e/run.ts dqvc <rom.nds> <qr-adenine.sav>
 *
 * The save: in the Quester's Rest lobby, Sellma not met yet (other saves walk
 * elsewhere): make-test-save.ts --place qr (AGENTS.md "The ROM and saves").
 *
 * Screenshot: e2e/dqvc-week<N>.png, the stock's first page.
 */
import { parseArgs } from "node:util";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import type { Page } from "playwright-core";
import { BOOT, openPlayer, profiles, sleep } from "./player";

const { positionals } = parseArgs({ allowPositionals: true });
const [rom, save] = positionals;
if (!rom || !save) throw new Error("usage: bun e2e/run.ts dqvc <rom.nds> <qr-adenine.sav>");

/** After BOOT: to Sellma, through her first talk (No to hearing it again), Connect, DQVC's news, the first item, Buy, equip it. */
const TO_SELLMA = [
  "1949:RIGHT:42;1991:UP:25;2016:LEFT:9;2026:UP:18;2865:RIGHT:4;2870:UP:12;2882:A:12",
  ...[3798, 3931, 4062, 4194, 4325, 4457, 4590, 4721, 4853, 4984, 5117, 5249, 5381, 5513, 5644, 5777, 5909]
    .concat([6040, 6172, 6305, 6436, 6569, 6700, 6832, 6965, 7096, 7228, 7360, 7492, 7624, 8753, 8904, 9971])
    .concat([10134, 10296, 10458, 10622, 10784])
    .map((f) => `${f}:A:12`),
  "12018:DOWN:12;12090:A:13;12271:A:13;12452:A:12", // No, then Connect: Yes
  ...[15313, 15498, 15682, 15866, 17066].map((f) => `${f}:A:12`), // the news, to the stock
  ...[17250, 17435, 17619, 17804, 17988].map((f) => `${f}:A:12`), // the first item, Buy, Yes, equip
].join(";");
/** The stock's first page is up (between the last news press and picking the first item). */
const STOCK_AT = 17200;
const DONE_AT = 19000;

const week = String(dqvcWeek());
/** The gold on hand, in the game's memory (GameState+0x3970, as e2e/shadow.ts). */
const GOLD = 0xf6d48;
const game = (page: Page) =>
  page.evaluate((gold) => {
    const d = window.__dqix;
    if (!d) return null;
    const m = d.module;
    const s = d.saver;
    /** How far the server's copy has checked. */
    const checked = s?.checked;
    return {
      frame: m.HEAPU32[m._dqix_frame() / 4] ?? 0,
      gold: new DataView(m.HEAPU8.buffer, m._dqix_ram() + gold, 4).getUint32(0, true),
      checked: checked ?? -1,
      stopped: s?.stopped ?? null,
    };
  }, GOLD);
const until = async (page: Page, frame: number) => {
  const t0 = Date.now();
  for (;;) {
    const g = await game(page);
    if (g && g.frame >= frame) return g;
    if (Date.now() - t0 > 600_000) throw new Error(`the game never got to frame ${frame}`);
    await sleep(100);
  }
};

const browser = profiles();
let failed = false;
const check = (what: string, ok: boolean) => {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  failed ||= !ok;
};
try {
  // Run every press unpaced, holding the stock until its screenshot is taken.
  const page = await openPlayer(
    browser,
    "Dqvc",
    rom,
    save,
    (ctx) => ctx.addInitScript((f) => Object.assign(window, { __dqixPause: f }), STOCK_AT),
    { fast: "1", DQIX_INPUT: `${BOOT};${TO_SELLMA}`, DQIX_NETLOG: "1" },
  );
  const wfc: string[] = [];
  page.on("console", (m) => {
    const line = m.text().match(/wfc: (.*)/)?.[1];
    if (line && !line.includes(" now http")) wfc.push(line);
  });
  const at = await until(page, STOCK_AT);
  if (at.frame !== STOCK_AT) throw new Error(`missed the stock at frame ${STOCK_AT}`);
  await page.screenshot({ path: `e2e/dqvc-week${week}.png` });
  // Leave two more 120-frame fingerprints for the shadow.
  await page.evaluate((f) => Object.assign(window, { __dqixPause: f }), DONE_AT + 240);
  const g = await until(page, DONE_AT);
  check(`the first item was bought (gold ${at.gold} -> ${g.gold})`, g.gold < at.gold);
  // The server may still be catching up with the unpaced part of the replay.
  let end = g;
  for (const start = Date.now(); end.checked < DONE_AT && !end.stopped && Date.now() - start < 60_000; ) {
    await sleep(250);
    end = (await game(page)) ?? end;
  }
  console.log(wfc.join("\n"));
  check(
    "connected: the built-in server answered the login",
    wfc.some((l) => l.startsWith("login (svcloc")),
  );
  check(
    "the download list is DQVC's stock alone (none of Nintendo's files)",
    wfc.some((l) => l.endsWith("count attr //: 1 file")),
  );
  // week N's stock is that Friday's file: dqvc_d<days since 1 July 2010>, Friday 16 July 2010 + 7N
  // (the week then or now: a run over Friday's restock may have opened the Hero on either side of it)
  const files = [week, String(dqvcWeek())].map(
    (w) => `dqvc_d${String(15 + 7 * Number(w)).padStart(5, "0")}.bin`,
  );
  const sent = files.find((f) => wfc.includes(`download YDQE ${f} (sent)`));
  check(`this week's stock was sent (${sent ?? files[0]})`, sent !== undefined);
  check(
    `the shadow followed it all, the purchase too (checked ${end?.checked} of ${end?.frame})`,
    end?.stopped === null && (end?.checked ?? 0) >= DONE_AT,
  );
} catch (e) {
  console.log("FAIL", e);
  failed = true;
} finally {
  await browser.close();
}
console.log(failed ? "FAILED" : "ALL OK");
process.exit(failed ? 1 : 0);
