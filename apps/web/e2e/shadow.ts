/**
 * The shadow end to end (docs/adr/0006-server-shadow.md): players play their
 * Heroes solo in the real app while the server's own copy of each game (the
 * shadow host, apps/shadow) follows it from the journal; then one cheats
 * (their gold set in the page's own memory, as browser devtools would) and
 * gets caught.
 *
 *   1. Honest play, two players on the same field (with party-of-1 saves,
 *      each draws the other as a Ghost in their own look): into the field
 *      (the title's presses, unpaced: `?fast`), then at the DS's pace
 *      walking, turning the camera, the menu, and fighting what they run
 *      into, for 15 seconds and until one of them has fought a battle to
 *      its end (at most 3 minutes, and none is luck, not a failure;
 *      --minutes N plays N minutes at least, for a mismatch that comes
 *      late). Each shadow checks
 *      frame after frame and nothing differs; each Hero's save on the server
 *      is one its shadow wrote (the auto-save's quick save: pages store none).
 *   2. A short suspend, by player A: their page stops (as a phone's tab does
 *      when its screen locks) and its connection to the shadow host drops
 *      meanwhile, which the page only finds out once it runs again; then the
 *      connection drops again while it plays (a network blip). Each time the
 *      page goes back to the same server's copy, which goes on checking it
 *      and storing its saves. (This caught saving ending for good after a
 *      phone's screen lock: the host saw the socket close with 1006.)
 *   3. The cheat, by player A: within seconds A's page says the game stopped
 *      matching, the server's save still has the gold from before, and
 *      opening the Hero again starts from that last checked save, as does
 *      the stop's "Restart now?" Yes; caught again, its No plays on unsaved.
 *      B plays on.
 * Screenshots: e2e/shadow-playing.png, e2e/shadow-resumed.png (A just after the suspend),
 * e2e/shadow-caught.png, e2e/shadow-caught-phone.png, e2e/shadow-not-saving.png (gitignored).
 *
 * Through e2e/run.ts (a stack of its own: the server, its shadow host and `vite`).
 *
 *   bun e2e/run.ts shadow <rom.nds> <a.sav> [b.sav] [--minutes N]
 * The saves: the Western Stornway field, e.g.
 *   bun scripts/make-test-save.ts base.sav a.sav --place stornway-field --party 1 --player 1   (b: --player 2)
 */
import { type AddressInfo, connect, createServer, type Socket } from "node:net";
import { parseArgs } from "node:util";
import { hasQuickSave } from "@dqix-mmo/protocol/save";
import { SHADOW_URL_HEADER } from "@dqix-mmo/protocol/shadow";
import type { BrowserContext, Page } from "playwright-core";
import { NOT_BATTLE } from "../src/game/ram";
import { BOOT, keptSave, openPlayer, profiles, romIfAsked, sleep } from "./player";

const { positionals, values } = parseArgs({
  allowPositionals: true,
  options: { minutes: { type: "string", default: "0.25" } },
});
const [rom, saveA, saveB] = positionals;
if (!rom || !saveA) throw new Error("usage: bun e2e/run.ts shadow <rom.nds> <a.sav> [b.sav] [--minutes N]");

/** The gold on hand, in the game's memory (GameState+0x3970). */
const GOLD = 0xf6d48;
const game = (page: Page) =>
  page.evaluate((gold) => {
    const d = window.__dqix;
    if (!d) return null;
    const m = d.module;
    const s = d.saver;
    /** How far the server's copy has checked (a ShadowSaver's `checked`), or undefined without one. */
    const checked = s?.checked;
    const room = d.room?.current;
    return {
      free: !!d.hero()?.free,
      frame: m.HEAPU32[m._dqix_frame() / 4] ?? 0,
      checked: checked ?? -1,
      stopped: s?.stopped ?? null,
      gold: new DataView(m.HEAPU8.buffer, m._dqix_ram() + gold, 4).getUint32(0, true),
      others: room ? [...room.players.keys()].filter((id) => id !== room.you).length : 0,
    };
  }, GOLD);
/**
 * A line between a player's page and the shadow host that the script can cut
 * as a phone's network does: the TCP connection closes without a WebSocket
 * close, so the host sees 1006, and a paused page sees it only when it runs
 * again. `route` points the player's Hero at it (the open's SHADOW_URL_HEADER).
 */
async function cuttable() {
  let target: URL | null = null;
  const live = new Set<Socket>();
  const proxy = createServer((page) => {
    if (!target) return void page.destroy();
    const host = connect(Number(target.port), target.hostname);
    for (const s of [page, host]) {
      live.add(s);
      s.on("close", () => live.delete(s));
      s.on("error", () => {});
    }
    page.pipe(host).pipe(page);
  });
  await new Promise<void>((r) => proxy.listen(0, "localhost", r));
  const { port } = proxy.address() as AddressInfo;
  return {
    route: (c: BrowserContext) =>
      c.route("**/api/heroes/*/open**", async (route) => {
        const r = await route.fetch();
        const headers = r.headers();
        const url = headers[SHADOW_URL_HEADER.toLowerCase()];
        if (url) {
          target = new URL(url);
          headers[SHADOW_URL_HEADER.toLowerCase()] = `ws://localhost:${port}`;
        }
        await route.fulfill({ response: r, headers });
      }),
    /** Drops every connection through it (new ones get through). */
    cut: () => {
      for (const s of live) s.destroy();
    },
    stop: () => {
      for (const s of live) s.destroy();
      proxy.close();
    },
  };
}
const lineA = await cuttable();

/** Past BOOT's last press (the title's, into the field): each load runs unpaced up to here, then at the DS's pace. */
const FIELD_AT = Number(BOOT.split(";").at(-1)?.split(":")[0]) + 250;
/**
 * An init script (each load: a Restart's too): `?fast` up to `frame`, held there a moment, then the DS's
 * pace (engine.ts). From then on, window.__battles counts the battles fought to their end (`notBattle`:
 * ram.ts NOT_BATTLE).
 */
function unpacedTo({ frame, notBattle }: { frame: number; notBattle: number }) {
  Object.assign(window, { __dqixPause: frame, __battles: 0 });
  let paced = false;
  let fighting = false;
  /** NOT_BATTLE read 1 once: the field is up (a load can read 0 before it). */
  let field = false;
  setInterval(() => {
    const d = window.__dqix;
    const m = d?.module;
    if (!d || !m) return;
    if (!paced && (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) >= frame) {
      Object.assign(window, { __dqixPaced: true, __dqixPause: undefined });
      paced = true;
    }
    if (!paced) return;
    const now = d.ram().u8(notBattle) === 0;
    field ||= !now;
    if (!field) return;
    if (fighting && !now) Object.assign(window, { __battles: battles() + 1 });
    fighting = now;
  }, 20);
  function battles() {
    return (window as { __battles?: number }).__battles ?? 0;
  }
}
const battles = (page: Page) => page.evaluate(() => (window as { __battles?: number }).__battles ?? 0);
/** Honest play goes on at most this long, waiting for a battle. */
const BATTLE_BY_MS = 180_000;

/** Until A's server copy checks frames past `frame` (its page plays meanwhile), or why not. */
async function checkedPast(page: Page, frame: number, ms = 30_000): Promise<string | null> {
  const t = Date.now();
  for (let round = 0; Date.now() - t < ms; round++) {
    const g = await game(page);
    if (g?.stopped) return `stopped: ${g.stopped}`;
    if ((g?.checked ?? 0) > frame) return null;
    await play(page, round);
  }
  return `checked only up to ${(await game(page))?.checked}`;
}

const goldOf = (s: Uint8Array) => new DataView(s.buffer, s.byteOffset).getUint32(0x8000 + 11448, true);

/** The cheat: 99,999 gold written straight into the game's memory, as browser devtools would. */
const cheat = (page: Page) =>
  page.evaluate((gold) => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    new DataView(m.HEAPU8.buffer, m._dqix_ram() + gold, 4).setUint32(0, 99_999, true);
  }, GOLD);

/** A player's few seconds: walk, turn the camera, the menu, and A (fights what it runs into). */
async function play(page: Page, round: number) {
  const walk = ["ArrowLeft", "ArrowUp", "ArrowRight", "ArrowDown"][round % 4] as string;
  // In a battle, arrows can move Fight to Tactics and leave us there pressing A forever.
  if ((await game(page))?.free) {
    await page.keyboard.down(walk);
    await sleep(1500);
    await page.keyboard.up(walk);
  }
  if (round % 3 === 0) {
    await page.keyboard.down("KeyQ");
    await sleep(600);
    await page.keyboard.up("KeyQ");
  }
  if (round % 5 === 2 && (await game(page))?.free) {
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

const browser = profiles([], { cheats: true }); // (A cheats in 2.)
let failed = false;
const check = (what: string, ok: boolean) => {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  failed ||= !ok;
};
try {
  const pages = await Promise.all(
    [saveA, saveB].flatMap((s, i) =>
      s
        ? [
            openPlayer(
              browser,
              `Shadow${"AB"[i]}`,
              rom,
              s,
              async (c) => {
                if (i === 0) await lineA.route(c);
                await c.addInitScript(unpacedTo, { frame: FIELD_AT, notBattle: NOT_BATTLE });
              },
              { fast: "1" },
            ),
          ]
        : [],
    ),
  );
  const [a] = pages as [Page];
  // 1. Honest play: into the field, then play for a while.
  const t0 = Date.now();
  for (;;) {
    const gs = await Promise.all(pages.map(game));
    if (gs.every((g) => g && g.frame > FIELD_AT + 150)) break;
    if (Date.now() - t0 > 900_000) throw new Error("the game never started");
    await sleep(500);
  }
  const start = Date.now();
  const until = start + Number(values.minutes) * 60_000;
  let sawGhosts = pages.length === 1;
  let fought = 0;
  for (let round = 0; Date.now() < until || (!fought && Date.now() - start < BATTLE_BY_MS); round++) {
    await Promise.all(pages.map((p, i) => play(p, round + i)));
    const gs = await Promise.all(pages.map(game));
    console.log(
      gs
        .map((g, i) => `${"AB"[i]}: frame ${g?.frame} checked ${g?.checked}${g?.stopped ? " STOPPED" : ""}`)
        .join(" | "),
    );
    sawGhosts ||= gs.every((g) => (g?.others ?? 0) > 0);
    fought = (await Promise.all(pages.map(battles))).reduce((a, b) => a + b, 0);
    if (gs.some((g) => g?.stopped)) break;
  }
  const honest = await Promise.all(pages.map(game));
  await a.screenshot({ path: "e2e/shadow-playing.png" });
  for (const [i, g] of honest.entries()) {
    const who = "AB"[i];
    check(
      `${who}: the shadow follows the game (frame ${g?.frame}, checked ${g?.checked})`,
      !!g && g.checked > FIELD_AT + 150 && g.frame - g.checked < 600,
    );
    check(`${who}: nothing differed in honest play`, g?.stopped === null);
    check(
      `${who}: the Hero's save on the server is the shadow's (the auto-save's quick save)`,
      hasQuickSave(await keptSave(pages[i] as Page)),
    );
  }
  if (pages.length > 1) check("each saw the other on the field", sawGhosts);
  // (not a check: encounters are luck, and CI's runner once walked 3 minutes without one)
  const played = ((Date.now() - start) / 1000).toFixed(0);
  console.log(
    `     ${fought ? `a battle fought to its end, followed (${fought} in ${played} s)` : `no battle in ${played} s`}`,
  );

  // 2. A short suspend: A's page stops (the debugger pauses it: no frame, no event runs, as a
  // phone's locked tab), its connection drops meanwhile, and it runs again 20 s later.
  const cdp = await a.context().newCDPSession(a);
  await cdp.send("Debugger.enable");
  const atPause = (await game(a))?.frame ?? 0;
  const paused = new Promise((r) => cdp.once("Debugger.paused", r));
  await cdp.send("Debugger.pause");
  await paused;
  lineA.cut();
  await sleep(20_000);
  await cdp.send("Debugger.resume");
  await cdp.send("Debugger.disable");
  // the player is told while the page gets back to it (GameView's banner)
  const retrying = a.getByText(/retrying/);
  const told = await retrying.waitFor({ timeout: 5000 }).then(
    () => true,
    () => false,
  );
  await a.screenshot({ path: "e2e/shadow-resumed.png" });
  const suspended = await checkedPast(a, atPause + 600);
  check(`A: after a 20 s suspend, the server's copy goes on checking (${suspended ?? "ok"})`, !suspended);
  check("A: told it's retrying meanwhile, and not once it's back", told && !(await retrying.isVisible()));
  // ...and while it plays (a network blip): what it sent that never got there is sent again
  const atBlip = (await game(a))?.frame ?? 0;
  lineA.cut();
  const blip = await checkedPast(a, atBlip + 600);
  check(`A: after a dropped connection, the server's copy goes on checking (${blip ?? "ok"})`, !blip);
  // ...and stores the saves made since
  // A quick save needs a Hero free to walk. Finish any fight the last walk started.
  const finish = Date.now();
  while (!(await game(a))?.free) {
    if (Date.now() - finish > 60_000) throw new Error("A never got back to the field after reconnecting");
    await a.keyboard.press("Enter");
    await sleep(400);
  }
  const keptBefore = await keptSave(a);
  const stored = await a.evaluate(async () => {
    const d = window.__dqix;
    if (!d?.saver) return "no saver";
    const m = d.module;
    const made = m._dqix_quick_saves();
    m._dqix_quick_save();
    for (let t = Date.now(); m._dqix_quick_saves() <= made; ) {
      if (Date.now() - t > 20_000) return "the game didn't save";
      await new Promise((r) => setTimeout(r, 100));
    }
    await new Promise((r) => setTimeout(r, 3000)); // (the page reads the card every 2 s: engine.ts)
    return d.saver.settled().then(
      () => null,
      (e: unknown) => String(e),
    );
  });
  const keptAfter = await keptSave(a);
  check(
    `A: a save made after them is stored (${stored ?? "ok"})`,
    !stored && keptAfter.some((b, i) => b !== keptBefore[i]),
  );

  // 3. The cheat, by A: the gold, written straight into the game's memory.
  // The gold in A's save on the server: the game's own can be more (a battle won since the
  // auto-save's one quick save), and only the save is what a caught game goes back to (issue #111)
  const before = goldOf(await keptSave(a));
  await cheat(a);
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
  const desktop = a.viewportSize();
  await a.setViewportSize({ width: 844, height: 390 }); // a phone on its side
  await a.screenshot({ path: "e2e/shadow-caught-phone.png" });
  if (desktop) await a.setViewportSize(desktop);
  const kept = await keptSave(a);
  check(
    `A: the server's save kept the gold from before the cheat (${goldOf(kept)}, it had ${before})`,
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
  // The stop asks "Restart now?": its Yes reloads the Hero into its last checked save, followed again
  await a.getByText("Restart now?").waitFor();
  await Promise.all([a.waitForEvent("load"), a.getByRole("button", { name: "Yes" }).click()]);
  await romIfAsked(a, rom);
  const t2 = Date.now();
  let restarted = await game(a).catch(() => null);
  while (
    !(restarted && restarted.frame > FIELD_AT + 150 && restarted.checked > 0) &&
    Date.now() - t2 < 300_000
  ) {
    await sleep(500);
    restarted = await game(a).catch(() => null);
  }
  check(
    `A: Restart now's Yes went back into the game at its last checked save (${restarted?.gold} gold), followed again (checked ${restarted?.checked})`,
    !!restarted && restarted.gold === before && restarted.stopped === null && restarted.checked > 0,
  );
  // Caught again, its No: the cover goes and the game plays on, with a line that it isn't saved
  // (a No that left the cover up, or hid that nothing is saved any more)
  await cheat(a);
  await a.getByText("Restart now?").waitFor();
  await a.getByRole("button", { name: "No" }).click();
  const f0 = (await game(a))?.frame ?? 0;
  await sleep(1000);
  check(
    "A: Restart now's No plays on, saying it isn't saved",
    (await a.getByText("Not saving").isVisible()) &&
      !(await a.getByText("Restart now?").isVisible()) &&
      ((await game(a))?.frame ?? 0) > f0,
  );
  await a.screenshot({ path: "e2e/shadow-not-saving.png" });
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
  lineA.stop();
}
console.log(failed ? "FAILED" : "ALL OK");
process.exit(failed ? 1 : 0);
