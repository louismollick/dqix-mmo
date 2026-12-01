/**
 * Visits on the server's copy end to end (docs/adr/0006-server-shadow.md):
 * two players with verified Heroes in the real app, the Visit room relaying
 * their buttons to the shadow host, which runs every console of the Visit
 * too and stores each player's save once they are home.
 *
 *   1. The Host plays solo for a moment (into the field: the auto-save's
 *      quick save, stored by its shadow, is where the Visit meets).
 *   2. A Visit: everyone meets on the Host's field, the Guest walks and
 *      fights what it runs into (the Host picks its commands too) for a
 *      while, then the Host presses End
 *      Visit. Every PC's fingerprints agree with the server's copy's all the
 *      way, both are home, and each Hero's save on the server is what the
 *      server's copy stored: the Guest's with the gold it earned, both still
 *      verified (HeroRow.verified, source "shadow").
 *   3. A second Visit, where the Guest's page cheats (its gold written into
 *      its own console's memory, DQIX_POKE, as browser devtools would): the
 *      Visit room catches it at the next fingerprint, the Guest's page says
 *      so, the Host's PC plays the Guest home and ends the Visit, the Host is
 *      saved and stays verified, and the Guest's save on the server is the
 *      one from the first Visit: the cheat isn't saved.
 * Screenshots: e2e/visit-shadow-*.png (gitignored).
 *
 * Needs the server with a shadow, the shadow host and `vite` (apps/web), e.g.
 *   (apps/server) bunx wrangler dev --port 8887 --var SHADOW_URL:ws://localhost:8890 --var SHADOW_SECRET:e2e
 *   (apps/shadow) PORT=8890 SHADOW_API=http://localhost:8887 SHADOW_SECRET=e2e DQIX_ROM=rom.nds \
 *                 DQIX_SHADOW_BIN=../../engine/build/native/dqix DQIX_SHADOW_EXTRACT=../../engine/build/extract bun src/main.ts
 *   (apps/web)    DQIX_API=http://localhost:8887 bunx vite --port 5273
 * (engine/build/native: engine/tests/visit/run.sh builds it, with the game as a
 * library next to it, which a Visit's shadow needs), then
 *   APP=http://localhost:5273/ PREBUILT=1 bun e2e/visit-shadow.ts <rom.nds> <host.sav> <guest.sav> [--leave]
 * --leave: in 2., the Guest leaves the Visit alone instead (its save stored
 * by the server's copy while the Host plays on), then the Host ends it.
 * The saves: any past the point where Pavo opens the Rapportal, on the
 * Western Stornway field for the Host (scripts/make-test-save.ts --place
 * stornway-field --party 1). SHADOW_SECRET (default e2e) lets this script
 * give each player a verified Hero with that save, as if the shadow wrote it.
 */
import { parseArgs } from "node:util";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { hasQuickSave, meetable, quickSpot, resumeSlot } from "@dqix-mmo/protocol/save";
import type { Page } from "playwright-core";
import { BotPhase } from "../src/visit/bot";
import { APP, BOOT, DEV_PARAMS, keptSave, prepare, profiles, sleep } from "./player";

const { positionals, values } = parseArgs({
  allowPositionals: true,
  options: { minutes: { type: "string", default: "1.5" }, leave: { type: "boolean", default: false } },
});
const [rom, hostSave, guestSave] = positionals;
if (!rom || !hostSave || !guestSave)
  throw new Error("usage: bun e2e/visit-shadow.ts <rom.nds> <host.sav> <guest.sav> [--minutes N]");
const SHOTS = "e2e/visit-shadow";

/** The gold on hand: in a console's memory (GameState+0x3970), and in a save's slot. */
const GOLD_RAM = 0xf6d48;
const goldOf = (s: Uint8Array) =>
  new DataView(s.buffer, s.byteOffset).getUint32((resumeSlot(s) ?? 0) + 11448, true);

/** The Hero's row on the server (verified, source). */
const rowOf = (page: Page, hero: string) =>
  page.evaluate(async (hero) => {
    const r = await fetch(`/api/heroes?anon=${sessionStorage.getItem("dqix-anon")}`);
    return ((await r.json()) as HeroRow[]).find((h) => h.id === hero) ?? null;
  }, hero);

/** The page's Visit: its room's status, its own console's frame and gold, whether every bot is done, its loading screen. */
const probe = (page: Page) =>
  page
    .evaluate((gold) => {
      const v = (
        window as unknown as {
          __visit?: {
            runner: {
              ram: Uint8Array;
              stats: {
                frame: number;
                readyAt: number | null;
                fingerprints: string[];
                bots: { phase: number }[];
              };
            };
            room: { current: { status: string; reason: string | null; saved: true | string | null } };
          };
        }
      ).__visit;
      if (!v) return null;
      return {
        status: v.room.current.status,
        reason: v.room.current.reason,
        saved: v.room.current.saved,
        frame: v.runner.stats.frame,
        ready: v.runner.stats.readyAt !== null,
        fingerprints: v.runner.stats.fingerprints.length,
        phases: v.runner.stats.bots.map((b) => b.phase).join(""),
        loading: document.querySelector(".loading")?.textContent ?? null,
        gold: new DataView(v.runner.ram.buffer).getUint32(gold, true),
        // free to walk (game/hero.ts heroSpotIn): the walk flag, and no message window
        free: (() => {
          const d = new DataView(v.runner.ram.buffer);
          const win = d.getUint32(0x10781c, true);
          const talking =
            win >= 0x02000000 && win < 0x023ff000 && d.getUint32(win - 0x02000000 + 0x9a0, true) !== 0;
          return d.getUint8(0x109da4) === 1 && !talking;
        })(),
        lost: document.querySelector(".center .error")?.textContent ?? null,
      };
    }, GOLD_RAM)
    .catch(() => null); // (navigating)

const inVisit = (page: Page) => new URL(page.url()).searchParams.has("visit");

/** Opens a Visit on both pages: the Host's (it starts once both are in), then the Guest's. */
async function visit(pages: [Page, Page], heroes: [string, string], code: string, guestEnv = {}) {
  const [host, guest] = pages;
  const q = (name: string, hero: string, extra: Record<string, string>) =>
    `${APP}?${new URLSearchParams({ visit: code, name, hero, ...DEV_PARAMS, ...extra })}`;
  await host.goto(q("Ann", heroes[0], { host: "1", players: "2" }));
  await guest.goto(q("Bobbo", heroes[1], guestEnv));
  const t0 = Date.now();
  for (;;) {
    const ps = await Promise.all(pages.map(probe));
    if (ps.every((p) => p?.ready)) return ps;
    for (const p of ps) if (p?.status === "ended") throw new Error(`the Visit ended: ${p.reason}`);
    if (Date.now() - t0 > 600_000) throw new Error("the Visit never started");
    await sleep(2000);
  }
}

/**
 * Waits until both pages are back home (or one shows why it wasn't saved),
 * pressing A for a player whose console hasn't started home: a battle or a
 * line is theirs to finish first.
 */
async function home(pages: Page[], ms = 240_000) {
  const t0 = Date.now();
  for (let i = 0; pages.some((p) => inVisit(p)); i++) {
    const ps = await Promise.all(pages.map((p) => (inVisit(p) ? probe(p) : null)));
    if (ps.some((s) => s?.lost)) return;
    await Promise.all(
      pages.map((p, k) => (ps[k]?.phases[k] === String(BotPhase.done) ? p.keyboard.press("Enter") : null)),
    );
    if (i % 5 === 0)
      console.log(
        `ending: ${ps.map((s) => (s ? `f${s.frame} [${s.phases}] ${s.loading ?? ""}` : "home")).join(" | ")}`,
      );
    if (Date.now() - t0 > ms) {
      for (const [k, p] of pages.entries())
        if (inVisit(p)) await p.screenshot({ path: `${SHOTS}-end-${k}.png` });
      throw new Error("the Visit never ended");
    }
    await sleep(2000);
  }
}

const browser = profiles();
let failed = false;
const check = (what: string, ok: boolean) => {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  failed ||= !ok;
};
try {
  const contexts = await Promise.all(["VShadowHost", "VShadowGuest"].map((n) => browser.context(n)));
  const pages = contexts.map((c) => c.pages()[0] as Page) as [Page, Page];
  const [host, guest] = pages;
  for (const [i, p] of pages.entries()) {
    p.on("pageerror", (e) => console.log(`${"HG"[i]} pageerror:`, e.message));
    // what the shadow host tells the page, but its progress
    p.on("websocket", (ws) => {
      if (!ws.url().includes("/session")) return;
      ws.on("framereceived", (f) => {
        if (!String(f.payload).includes('"progress"')) console.log(`${"HG"[i]} shadow:`, String(f.payload));
      });
    });
  }
  const heroes: [string, string] = [await prepare(host, hostSave), await prepare(guest, guestSave)];
  // Both verified, their saves stored by the shadow (prepare falls back to the page's write without one).
  for (const [page, hero] of [
    [host, heroes[0]],
    [guest, heroes[1]],
  ] as const)
    if ((await rowOf(page, hero))?.source !== "shadow") throw new Error("the server has no shadow");

  // 1. The Host into the field, solo: its auto-save's quick save is where the Visit meets.
  await host.goto(`${APP}?${new URLSearchParams({ hero: heroes[0], DQIX_INPUT: BOOT, ...DEV_PARAMS })}`);
  await host.locator('input[type="file"]').setInputFiles(rom);
  await guest.goto(`${APP}?hero=${heroes[1]}`); // (the Guest's tab gets the ROM once)
  await guest.locator('input[type="file"]').setInputFiles(rom);
  const t0 = Date.now();
  let spot = null;
  while (!spot) {
    const s = await keptSave(host);
    spot = hasQuickSave(s) ? quickSpot(s) : null;
    if (Date.now() - t0 > 600_000) throw new Error("the Host's game never quick-saved in the field");
    await sleep(3000);
  }
  check(`the Host's quick save is on a field the Visit can meet on (map ${spot.map})`, meetable(spot.map));

  // 2. A Visit on the server's copy: the Guest fights on the Host's field, then End Visit.
  const before = await Promise.all(pages.map(keptSave));
  const started = await visit(pages, heroes, `VS${Date.now().toString(36).toUpperCase()}`);
  const readyFrame = Math.max(...started.map((p) => p?.frame ?? 0));
  console.log(`both arrived (frame ${readyFrame}); the Guest plays for ${values.minutes} min`);
  const until = Date.now() + Number(values.minutes) * 60_000;
  for (let round = 0; Date.now() < until; round++) {
    // walk only while free: in a battle the arrows would move its command cursor (onto Tactics, say)
    const walk = ["ArrowLeft", "ArrowUp", "ArrowRight", "ArrowDown"][round % 4] as string;
    if ((await probe(guest))?.free) {
      await guest.keyboard.down(walk);
      await sleep(1200);
      await guest.keyboard.up(walk);
    }
    for (let i = 0; i < 5; i++) {
      // a battle's Fight, and on through its lines: the Host too (a battle with both waits for each one's command)
      await Promise.all(pages.map((p) => p.keyboard.press("Enter")));
      await sleep(400);
    }
    const ps = await Promise.all(pages.map(probe));
    console.log(ps.map((p, i) => `${"HG"[i]} f${p?.frame} gold ${p?.gold} ${p?.status}`).join(" | "));
    for (const p of ps) if (p?.status === "ended") throw new Error(`the Visit ended: ${p.reason}`);
  }
  const playing = await Promise.all(pages.map(probe));
  await guest.screenshot({ path: `${SHOTS}-playing.png` });
  check(
    `the Guest earned gold on the Visit (${before[1] && goldOf(before[1])} -> ${playing[1]?.gold})`,
    (playing[1]?.gold ?? 0) > goldOf(before[1] as Uint8Array),
  );
  if (values.leave) {
    // The Guest leaves alone: home and stored while the Host plays on, then the Host ends its Visit.
    await guest.locator("button", { hasText: "Leave the Visit" }).dispatchEvent("click");
    const left = Date.now();
    let hostFrame = (await probe(host))?.frame ?? 0;
    for (let i = 0; inVisit(guest); i++) {
      await sleep(2000);
      const h = await probe(host);
      if (h?.status === "ended" || h?.lost)
        throw new Error(`the Host's Visit ended: ${h?.reason ?? h?.lost}`);
      if ((h?.frame ?? 0) <= hostFrame) throw new Error(`the Host's game stopped at frame ${h?.frame}`);
      hostFrame = h?.frame ?? 0;
      if (i % 5 === 0)
        console.log(`leaving: the Host at f${hostFrame}, the Guest ${(await probe(guest))?.loading ?? ""}`);
      if (Date.now() - left > 240_000) throw new Error("the Guest never got home");
    }
    console.log(`the Guest home ${((Date.now() - left) / 1000).toFixed(0)} s after Leave; the Host plays on`);
    await sleep(10_000);
    const h = await probe(host);
    check("the Host plays on after the Guest left", h?.status === "playing" && (h?.frame ?? 0) > hostFrame);
  }
  // (the HUD hides it while one of the game's windows is under it; each player goes home once free)
  await host.locator("button", { hasText: "End the party's Visit" }).dispatchEvent("click");
  const ended = Date.now();
  await home(values.leave ? [host] : pages);
  console.log(`home ${((Date.now() - ended) / 1000).toFixed(0)} s after End Visit`);
  const after = await Promise.all(pages.map(keptSave));
  for (const [i, p] of pages.entries()) {
    const who = ["Host", "Guest"][i];
    check(`${who}: home (not on the "Not saved" screen)`, !inVisit(p));
    const row = await rowOf(p, heroes[i] as string);
    check(
      `${who}: the save on the server is the server's copy's, still verified`,
      row?.source === "shadow" && !!row.verified,
    );
    check(`${who}: it changed`, !after[i]?.every((b, j) => b === before[i]?.[j]));
  }
  check(
    `Guest: what it earned is in its save (gold ${goldOf(after[1] as Uint8Array)}, was ${goldOf(before[1] as Uint8Array)})`,
    goldOf(after[1] as Uint8Array) > goldOf(before[1] as Uint8Array),
  );

  // 3. A second Visit, where the Guest's page writes its gold into its own console's memory.
  const pokeAt = readyFrame + 1500;
  await visit(pages, heroes, `VC${Date.now().toString(36).toUpperCase()}`, {
    DQIX_POKE: `1,${pokeAt},020f6d48,99999`,
  });
  console.log(`both arrived again; the Guest's page cheats at frame ${pokeAt}`);
  const t1 = Date.now();
  let g = await probe(guest);
  while (!g?.lost && Date.now() - t1 < 180_000) {
    await sleep(1000);
    g = await probe(guest);
  }
  console.log(`the Guest's page: ${g?.lost} (${g?.reason})`);
  check("the Guest's page is caught", /stopped matching the server's copy/.test(`${g?.lost} ${g?.reason}`));
  await guest.screenshot({ path: `${SHOTS}-caught.png` });
  await home([host]);
  check("the Host's PC plays on: home, its Visit saved", !inVisit(host));
  const hostRow = await rowOf(host, heroes[0]);
  check("Host: still verified", hostRow?.source === "shadow" && !!hostRow.verified);
  const kept = await keptSave(guest);
  check(
    `Guest: the cheat isn't saved (gold ${goldOf(kept)}; the save is the one from the first Visit)`,
    goldOf(kept) !== 99_999 && kept.every((b, j) => b === after[1]?.[j]),
  );
} catch (e) {
  console.log("FAIL", e);
  failed = true;
} finally {
  await browser.close();
}
console.log(failed ? "FAILED" : "ALL OK");
process.exit(failed ? 1 : 0);
