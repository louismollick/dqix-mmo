/**
 * The shadow end to end (docs/adr/0006-server-shadow.md): players play their
 * Heroes solo in the real app while the server's own copy of each game (the
 * shadow host, apps/shadow) follows it from the journal; then one cheats
 * (their gold set in the page's own memory, as browser devtools would) and
 * gets caught.
 *
 *   1. Honest play, two players on the same field (with party-of-1 saves,
 *      each draws the other as a Ghost in their own look): into the field
 *      (the title's presses), then walking, turning the camera, the menu, and
 *      fighting what they run into, for a few minutes. Each shadow checks
 *      frame after frame and nothing differs; each Hero's save on the server
 *      is one its shadow wrote (the auto-save's quick save: pages store none).
 *   2. The cheat, by player A: within seconds A's page says the game stopped
 *      matching, the server's save still has the gold from before, and
 *      opening the Hero again starts from that last checked save. B plays on.
 * Screenshots: e2e/shadow-playing.png, e2e/shadow-caught.png (gitignored).
 *
 * Needs, besides `vite` (apps/web): the server with a shadow, and the shadow host:
 *   (apps/server) bunx wrangler dev --var SHADOW_URL:ws://localhost:8790 --var SHADOW_SECRET:e2e
 *   (apps/shadow) SHADOW_API=http://localhost:8787 SHADOW_SECRET=e2e DQIX_ROM=rom.nds \
 *                 DQIX_SHADOW_BIN=../../engine/build/shadow/dqix DQIX_SHADOW_EXTRACT=../../engine/build/extract bun src/main.ts
 * (engine/build/shadow: make -f build.mk CFLAGS="-O1 -g -w -DRECOMP_FAST_MEM" OBJ=build/obj-shadow OUT=build/shadow/dqix ...)
 *
 *   bun e2e/shadow.ts <rom.nds> <a.sav> [b.sav] [--minutes N]
 * The saves: the Western Stornway field, e.g.
 *   bun scripts/make-test-save.ts base.sav a.sav --place stornway-field --party 1 --player 1   (b: --player 2)
 */
import { parseArgs } from "node:util";
import { hasQuickSave } from "@dqix-mmo/protocol/save";
import type { Page } from "playwright-core";
import { keptSave, openPlayer, profiles, sleep } from "./player";

const { positionals, values } = parseArgs({
  allowPositionals: true,
  options: { minutes: { type: "string", default: "3" } },
});
const [rom, saveA, saveB] = positionals;
if (!rom || !saveA) throw new Error("usage: bun e2e/shadow.ts <rom.nds> <a.sav> [b.sav] [--minutes N]");

/** The gold on hand, in the game's memory (GameState+0x3970). */
const GOLD = 0xf6d48;
type Dqix = {
  module: { HEAPU8: Uint8Array; HEAPU32: Uint32Array; _dqix_frame(): number; _dqix_ram(): number };
  saver: { checked?: number; stopped: string | null };
  room: { current: { players: Map<string, unknown>; you: string | null } };
};
const game = (page: Page) =>
  page.evaluate((gold) => {
    const d = (window as unknown as { __dqix?: Dqix }).__dqix;
    if (!d) return null;
    const m = d.module;
    return {
      frame: m.HEAPU32[m._dqix_frame() / 4] ?? 0,
      checked: d.saver.checked ?? -1,
      stopped: d.saver.stopped,
      gold: new DataView(m.HEAPU8.buffer, m._dqix_ram() + gold, 4).getUint32(0, true),
      others: [...d.room.current.players.keys()].filter((id) => id !== d.room.current.you).length,
    };
  }, GOLD);
const goldOf = (s: Uint8Array) => new DataView(s.buffer, s.byteOffset).getUint32(0x8000 + 11448, true);

/** A player's few seconds: walk, turn the camera, the menu, and A (fights what it runs into). */
async function play(page: Page, round: number) {
  const walk = ["ArrowLeft", "ArrowUp", "ArrowRight", "ArrowDown"][round % 4] as string;
  await page.keyboard.down(walk);
  await sleep(1500);
  await page.keyboard.up(walk);
  if (round % 3 === 0) {
    await page.keyboard.down("KeyQ");
    await sleep(600);
    await page.keyboard.up("KeyQ");
  }
  if (round % 5 === 2) {
    await page.keyboard.press("Tab"); // the menu
    await sleep(1200);
    await page.keyboard.press("Escape");
    await sleep(600);
  }
  for (let i = 0; i < 4; i++) {
    await page.keyboard.press("Enter"); // a battle's Fight, and on through its lines
    await sleep(400);
  }
}

const browser = profiles();
let failed = false;
const check = (what: string, ok: boolean) => {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  failed ||= !ok;
};
try {
  const pages = await Promise.all(
    [saveA, saveB].flatMap((s, i) => (s ? [openPlayer(browser, `Shadow${"AB"[i]}`, rom, s)] : [])),
  );
  const [a] = pages as [Page];
  // 1. Honest play: into the field, then play for a while.
  const t0 = Date.now();
  for (;;) {
    const gs = await Promise.all(pages.map(game));
    if (gs.every((g) => g && g.frame > 2600)) break;
    if (Date.now() - t0 > 900_000) throw new Error("the game never started");
    await sleep(500);
  }
  const until = Date.now() + Number(values.minutes) * 60_000;
  let sawGhosts = pages.length === 1;
  for (let round = 0; Date.now() < until; round++) {
    await Promise.all(pages.map((p, i) => play(p, round + i)));
    const gs = await Promise.all(pages.map(game));
    console.log(
      gs
        .map((g, i) => `${"AB"[i]}: frame ${g?.frame} checked ${g?.checked}${g?.stopped ? " STOPPED" : ""}`)
        .join(" | "),
    );
    sawGhosts ||= gs.every((g) => (g?.others ?? 0) > 0);
    if (gs.some((g) => g?.stopped)) break;
  }
  const honest = await Promise.all(pages.map(game));
  await a.screenshot({ path: "e2e/shadow-playing.png" });
  for (const [i, g] of honest.entries()) {
    const who = "AB"[i];
    check(
      `${who}: the shadow follows the game (frame ${g?.frame}, checked ${g?.checked})`,
      !!g && g.checked > 2600 && g.frame - g.checked < 600,
    );
    check(`${who}: nothing differed in honest play`, g?.stopped === null);
    check(
      `${who}: the Hero's save on the server is the shadow's (the auto-save's quick save)`,
      hasQuickSave(await keptSave(pages[i] as Page)),
    );
  }
  if (pages.length > 1) check("each saw the other on the field", sawGhosts);

  // 2. The cheat, by A: the gold, written straight into the game's memory.
  const before = (await game(a))?.gold;
  await a.evaluate((gold) => {
    const m = (window as unknown as { __dqix: Dqix }).__dqix.module;
    new DataView(m.HEAPU8.buffer, m._dqix_ram() + gold, 4).setUint32(0, 99_999, true);
  }, GOLD);
  const t1 = Date.now();
  let caught = await game(a);
  while (!caught?.stopped && Date.now() - t1 < 20_000) {
    await sleep(250);
    caught = await game(a);
  }
  console.log(`after the cheat: ${caught?.gold} gold in A's game; stopped: ${caught?.stopped}`);
  check(
    `A caught within ${((Date.now() - t1) / 1000).toFixed(1)} s`,
    !!caught?.stopped && /stopped matching/.test(caught.stopped),
  );
  await a.getByText(/stopped matching/).waitFor();
  await a.screenshot({ path: "e2e/shadow-caught.png" });
  const kept = await keptSave(a);
  check(
    `A: the server's save kept the gold from before (${goldOf(kept)}, the game had ${before})`,
    goldOf(kept) === before,
  );
  const again = await a.evaluate(async () => {
    const hero = new URLSearchParams(location.search).get("hero");
    const r = await fetch(`/api/heroes/${hero}/open?anon=${sessionStorage.getItem("dqix-anon")}`, {
      method: "POST",
    });
    return [...new Uint8Array(await r.arrayBuffer())];
  });
  check("A: the Hero opens again at its last checked save", goldOf(new Uint8Array(again)) === before);
  if (pages[1]) {
    const b0 = await game(pages[1]);
    await play(pages[1], 0);
    await sleep(5000);
    const b1 = await game(pages[1]);
    check(
      `B plays on, still checked (${b0?.checked} -> ${b1?.checked})`,
      !b1?.stopped && (b1?.checked ?? 0) > (b0?.checked ?? 0),
    );
  }
} catch (e) {
  console.log("FAIL", e);
  failed = true;
} finally {
  await browser.close();
}
console.log(failed ? "FAILED" : "ALL OK");
process.exit(failed ? 1 : 0);
