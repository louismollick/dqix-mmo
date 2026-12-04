/**
 * The treasure-map registry end to end, in the real web app with the local
 * server: a Hero's rare map is on the registry page with its
 * discoverer, Canvassing hands it to another player without moving the
 * credit, and a forged map in a guest card is dropped by the server.
 *
 *   1. A (the sharer): a new Hero whose saves the shadow then
 *      stores. This script stands in for the shadow host (the server only
 *      needs SHADOW_SECRET for it): copies of <a.sav> whose first map is a
 *      Lv 99 grotto, first nameless (a boss's drop), then found and cleared
 *      by A. The registry
 *      credits A; A's own Hero card (A's name in the party window) opens
 *      A's Progress and the registry page.
 *   2. A plays in the Quester's Rest lobby, sharing that map on A's card.
 *      B (the receiver, with <b.sav>) arrives, walks into lounge 1 and
 *      talks to A's guest record, who hands over the map (the presses of
 *      engine/tests/canvass/run.sh); then B's game quick-saves. B's stored
 *      save holds the map, still "found by" A, and the registry still
 *      credits A's Hero.
 *   3. M, a third player in the lobby (a raw socket with a Hero of their
 *      own), sends a card carrying a Lv 99 legacy map M's save doesn't
 *      hold: A's page gets the card without it, while A's card kept its
 *      map. A then opens the registry over the game from M's Hero card.
 *
 * Needs the ROM and two saves standing in the Quester's Rest lobby (the
 * canvass test's qr-bobbo.sav as A and qr-adenine.sav as B: B's presses are
 * timed for Adenine). Run the server with the shadow's secret only (pages
 * store their own saves) and the site against it:
 *
 *   (apps/server) bunx wrangler dev --var SHADOW_SECRET:e2e
 *   (apps/web)    bunx vite
 *   (apps/web)    bun e2e/registry.ts <rom.nds> <a.sav> <b.sav>
 *
 * API=http://... is the server itself (default: through the site's proxy).
 * Screenshots: e2e/registry-*.png (gitignored).
 */
import { readFileSync } from "node:fs";
import { mapRecords, readCollection } from "@dqix-mmo/protocol/collection";
import type { RegistryEntry } from "@dqix-mmo/protocol/registry";
import { eachSlot, summarize } from "@dqix-mmo/protocol/save";
import { signTicket } from "@dqix-mmo/protocol/shadow";
import type { Page } from "playwright-core";
import { APP, BOOT, DEV_PARAMS, keptSave, prepare, profiles, SHADOW_SECRET, sleep } from "./player";

const [rom, saveA, saveB] = process.argv.slice(2);
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/registry.ts <rom.nds> <a.sav> <b.sav>");
const API = process.env.API ?? APP;
const PHONE = { width: 390, height: 844 };
const DESKTOP = { width: 1280, height: 800 };
/** The Quester's Rest lobby's Map (engine/runtime/canvass.c LOBBY). */
const LOBBY = 50101;
/** The Hero's map list in main RAM: count, then 28-byte entries (canvass.c MAP_COUNT, MAPS). */
const MAP_COUNT = 0xf98cc;
const MAPS = 0xf98ce;
/** B walks into lounge 1 and talks to the guest there (engine/tests/canvass/run.sh). */
const TALK = `${BOOT};2400:LEFT:300;2720:UP:40;2780:UP:12;2850:A:5;3050:A:5;3250:A:5;3450:A:5;3650:A:5`;

function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) process.exitCode = 1;
}
const charset = (s: string) =>
  [...s].map((c) => (c >= "a" ? c.charCodeAt(0) - 97 + 44 : c.charCodeAt(0) - 65 + 18));
const b64 = (b: Uint8Array) => btoa(String.fromCharCode(...b));
const unb64 = (s: string) => Uint8Array.from(atob(s), (c) => c.charCodeAt(0));
/** A player's public id, as the server makes it from an anonymous account (server index.ts playerId). */
async function playerId(anon: string): Promise<string> {
  const hash = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(`anon-${anon}`));
  return [...new Uint8Array(hash, 0, 8)].map((b) => b.toString(16).padStart(2, "0")).join("");
}
/** A Map room's socket URL on the server, for a raw client. */
const roomSocket = (map: number, anon: string) => {
  const u = new URL(`api/maps/${map}/ws?channel=1&anon=${anon}`, API);
  u.protocol = u.protocol === "https:" ? "wss:" : "ws:";
  return u.href;
};
const anonOf = (page: Page) => page.evaluate(() => sessionStorage.getItem("dqix-anon") ?? "");

// A's saves: the first map (the one Canvassing shares, the first cleared) a Lv 99 grotto, quality
// 248 seed 165, the Platinum Maze of Dread (rollGrotto): first as a grotto boss hands it out
// (undiscovered, nameless), then found and cleared by A.
const original = new Uint8Array(readFileSync(saveA));
const heroName = summarize(original)?.name;
if (!heroName) throw new Error(`${saveA} has no Hero`);
const firstMap = (state: number, by: string) =>
  eachSlot(original, (s, o) => {
    const m = new Uint8Array(28);
    m[0] = state | (1 << 3); // regular
    if (by) m.set(charset(by), 1); // discovered by
    if (state === 4) m.set(charset(by), 11); // cleared by
    m[21] = 5; // where it is buried
    m[23] = 248;
    m[26] = 165;
    s.set(m, o + 24206);
  });
const dropped = firstMap(1, "");
const withMap = firstMap(4, heroName);
const rare = readCollection(withMap)?.maps[0];
console.log(`A's save: ${heroName}, first map ${rare?.name} Lv ${rare?.level} (${rare?.state})`);
const KEY = "g248-165";

const registry = (page: Page) =>
  page.evaluate(async () => {
    const r = await fetch(`/api/registry?anon=${sessionStorage.getItem("dqix-anon")}`);
    return (await r.json()) as RegistryEntry[];
  });
/** Desktop and phone screenshots of the page now. */
async function shots(page: Page, name: string) {
  await page.setViewportSize(DESKTOP);
  await sleep(300);
  await page.screenshot({ path: `e2e/registry-${name}-desktop.png`, fullPage: true });
  await page.setViewportSize(PHONE);
  await sleep(300);
  await page.screenshot({ path: `e2e/registry-${name}-phone.png`, fullPage: true });
  const width = await page.evaluate(() => document.documentElement.scrollWidth);
  check(width <= PHONE.width, `no sideways scroll at phone width (${width}px)`);
  await page.setViewportSize(DESKTOP);
}

const browser = profiles(["--mute-audio"]);
try {
  // 1. A: with the shadow's saves.
  const ctxA = await browser.context("RegistryA", DESKTOP);
  const a = ctxA.pages()[0] as Page;
  a.on("pageerror", (e) => console.log("A pageerror:", e.message));
  const heroA = await prepare(a, null);
  const anonA = await anonOf(a);
  const lease = await a.evaluate(
    async ([hero, anon]) =>
      (await fetch(`/api/heroes/${hero}/open?anon=${anon}`, { method: "POST" })).headers.get("X-Lease") ?? "",
    [heroA, anonA],
  );
  const ticket = await signTicket(SHADOW_SECRET, {
    player: await playerId(anonA),
    hero: heroA,
    lease,
    exp: Date.now() + 60_000,
  });
  for (const body of [dropped, withMap]) {
    const put = await fetch(new URL(`api/shadow/save?ticket=${encodeURIComponent(ticket)}`, API), {
      method: "PUT",
      body,
      headers: { "X-Shadow-Secret": SHADOW_SECRET },
    });
    check(put.status === 204, `the shadow stored A's save (${put.status})`);
  }

  await a.goto(`${APP}?${new URLSearchParams({ DQIX_INPUT: BOOT, DQIX_RTC: "1760000000", ...DEV_PARAMS })}`);
  await a.locator('input[type="file"]').setInputFiles(rom);
  const row = a.locator(".hero-log"); // the picked Hero's log (the first)
  await row.getByText(/Lv \d+/).waitFor({ timeout: 900_000 });
  const listed = await a.evaluate(async () => {
    const r = await fetch(`/api/heroes?anon=${sessionStorage.getItem("dqix-anon")}`);
    return (await r.json()) as { id: string; source: string }[];
  });
  check(listed[0]?.source === "shadow", "A's Hero's saves are the shadow's");

  // A's Progress, over the game: A's own name in the party window opens A's Hero card.
  await row.getByRole("button", { name: "Play" }).click();
  const t0 = Date.now();
  await a.locator(".hero-name").click({ timeout: 900_000 });
  await a.locator(".card").getByRole("button", { name: "Progress" }).click();
  await a.locator(".collection .tallies").waitFor();
  await a.getByRole("button", { name: "Registry" }).click();
  const top = a.locator(".registry .maps tbody tr").first();
  await top.waitFor();
  const topText = (await top.textContent()) ?? "";
  console.log(`registry, first row: ${topText}`);
  check(
    topText.includes("Platinum Maze of Dread") && topText.includes("Legendary") && topText.includes(heroName),
    "the registry page lists A's Lv 99 first, Legendary, discovered by A",
  );
  await shots(a, "page");
  const credited = (await registry(a)).find((e) => e.key === KEY)?.discoverer;
  check(credited?.hero === heroA, `the registry credits A's Hero (${credited?.name})`);
  await a.locator(".registry .tiers").getByRole("button", { name: "Rare" }).click();
  await sleep(800);
  await shots(a, "rare");
  await a.locator(".registry .tiers").getByRole("button", { name: "All" }).click();
  await a.locator(".registry input[type=search]").fill("platinum");
  await sleep(800);
  check(
    (await a.locator(".registry .maps tbody tr").count()) >= 1 &&
      (await a.locator(".registry .maps tbody tr td.wide").allTextContents()).every((t) =>
        t.toLowerCase().includes("platinum"),
      ),
    "searching by name narrows the list",
  );
  await a.keyboard.press("Escape");
  check((await a.locator(".registry").count()) === 0, "Escape goes back to the collection's lists");
  await a.keyboard.press("Escape");

  // 2. A plays in the lobby, sharing the map; B comes, takes it from A's guest record, and saves.
  const cardOf = (page: Page, name: string) =>
    page.evaluate((name) => {
      type Room = {
        current: { players: Map<string, { look: { name: string } | null; card: string | null }> };
      };
      const room = (window as unknown as { __dqix?: { room: Room } }).__dqix?.room;
      for (const p of room?.current.players.values() ?? []) if (p.look?.name === name) return p.card;
      return null;
    }, name);
  // A's card, as the room holds it: B's page gets it on arriving (A's page doesn't list itself).
  const ctxB = await browser.context("RegistryB", DESKTOP);
  const b = ctxB.pages()[0] as Page;
  b.on("pageerror", (e) => console.log("B pageerror:", e.message));
  // A is in the lobby and sending its card before B starts (B's presses expect A's guest at once).
  const watcherAnon = `watcher-${crypto.randomUUID()}`;
  const watch = new WebSocket(roomSocket(LOBBY, watcherAnon));
  let aCard: string | null = null;
  watch.onmessage = (e) => {
    const m = JSON.parse(String(e.data)) as { t: string; card?: string; players?: { card: string | null }[] };
    if (m.t === "card" && m.card) aCard = m.card;
    if (m.t === "welcome") aCard = m.players?.find((p) => p.card)?.card ?? aCard;
  };
  while (!aCard) {
    if (Date.now() - t0 > 900_000) throw new Error("A never sent a card");
    await sleep(2000);
  }
  const sent = unb64(aCard);
  check((sent[11] ?? 0) >= 0x80, "A's card carries a map, and the server kept it (A holds it)");
  check(
    readCollection(withMap) !== null &&
      sent.subarray(81, 108).every((x, i) => x === (mapRecords(withMap)[0]?.[i + 1] ?? -1)),
    "the map on A's card is A's Lv 99",
  );
  watch.close();

  const heroB = await prepare(b, saveB);
  const q = new URLSearchParams({ hero: heroB, DQIX_INPUT: TALK, DQIX_RTC: "1760000000", ...DEV_PARAMS });
  await b.goto(`${APP}?${q}`);
  await b.locator('input[type="file"]').setInputFiles(rom);
  const maps = (page: Page) =>
    page.evaluate(
      ([count, list]: [number, number]) => {
        type M = { HEAPU8: Uint8Array; _dqix_ram(): number; _dqix_frame(): number; HEAPU32: Uint32Array };
        const m = (window as unknown as { __dqix?: { module: M } }).__dqix?.module;
        if (!m) return null;
        const ram = m._dqix_ram();
        const n = m.HEAPU8[ram + count] ?? 0;
        return {
          frame: m.HEAPU32[m._dqix_frame() / 4] ?? 0,
          n,
          guests: m.HEAPU8[ram + 0xfd764] ?? 0, // guests canvassed (canvass e2e's GUEST_COUNT)
          last: [...m.HEAPU8.subarray(ram + list + 28 * (n - 1), ram + list + 28 * n)],
        };
      },
      [MAP_COUNT, MAPS] as [number, number],
    );
  // B's save holds this many maps: one more once A's is handed over.
  const held = mapRecords(new Uint8Array(readFileSync(saveB))).length;
  for (let i = 0; ; i++) {
    const s = await maps(b);
    if (i % 5 === 0) console.log(`B: frame ${s?.frame}, ${s?.n} maps, ${s?.guests} guests canvassed`);
    if (s && s.n === held + 1) break;
    if (s && s.frame > 4200) throw new Error(`B never got the map (frame ${s.frame}, ${s.n} maps)`);
    if (Date.now() - t0 > 1_200_000) throw new Error("timed out waiting for B");
    await sleep(2000);
  }
  const got = (await maps(b))?.last ?? [];
  check(
    got.slice(1).every((x, i) => x === sent[81 + i]) && ((got[0] ?? 0) & 7) === 1,
    "B's game took A's map from A's guest record (undiscovered)",
  );
  await b.screenshot({ path: "e2e/registry-handover.png" });

  // B's game quick-saves (as before a Visit), and its page stores the save.
  await sleep(3000);
  await b.evaluate(() => {
    (
      window as unknown as { __dqix: { module: { _dqix_quick_save(): void } } }
    ).__dqix.module._dqix_quick_save();
  });
  let kept = null;
  for (let i = 0; i < 60 && !kept; i++) {
    await sleep(2000);
    const s = await keptSave(b);
    kept = readCollection(s)?.maps.find((m) => m.quality === 248 && m.seed === 165) ?? null;
  }
  check(
    kept?.discoveredBy === heroName && kept.state === "undiscovered",
    `B's stored save holds the map, found by ${kept?.discoveredBy}`,
  );
  await sleep(1000);
  const entry = (await registry(b)).find((e) => e.key === KEY);
  check(
    entry?.discoverer?.hero === heroA && entry.discoverer.name === heroName,
    `the registry still credits A's Hero (${entry?.discoverer?.name})`,
  );

  // 3. M's forged map, in the lobby where A is (B is in the lounge: another Map, another room).
  const anonM = `mallory-${crypto.randomUUID()}`;
  // M's Hero with B's save, stored by its page as a played game's would be (this server has no shadow).
  const asM = (path: string, init?: RequestInit) => fetch(new URL(`${path}?anon=${anonM}`, API), init);
  const heroM = ((await (await asM("api/heroes", { method: "POST" })).json()) as { id: string }).id;
  const leaseM = (await asM(`api/heroes/${heroM}/open`, { method: "POST" })).headers.get("X-Lease") ?? "";
  const storedM = await asM(`api/heroes/${heroM}/save`, {
    method: "PUT",
    body: readFileSync(saveB),
    headers: { "X-Lease": leaseM },
  });
  check(storedM.status === 204, `M's save stored (${storedM.status})`);
  const m = new WebSocket(roomSocket(LOBBY, anonM));
  let aForM: string | null = null;
  m.onmessage = (e) => {
    const msg = JSON.parse(String(e.data)) as { t: string; players?: { card: string | null }[] };
    if (msg.t === "welcome") aForM = msg.players?.find((p) => p.card)?.card ?? null;
  };
  await new Promise((r) => (m.onopen = r));
  const appearance = Array.from(sent.subarray(26, 54));
  m.send(
    JSON.stringify({ t: "look", l: { name: "Mallory", vocation: 1, level: 50, appearance, hero: heroM } }),
  );
  const forged = new Uint8Array(sent);
  forged.set(charset("Mallory"), 0);
  forged[20] = (forged[20] ?? 0) ^ 0xff; // another player ID
  forged.fill(0, 80, 108);
  forged[80] = 1 | (2 << 3); // a legacy map, undiscovered as shared
  forged.set(charset("Mallory"), 81);
  forged[80 + 21] = 139;
  forged[80 + 23] = 13; // Rhapthorne
  forged[80 + 24] = 99;
  forged[11] = (forged[11] ?? 0) | 0x80;
  m.send(JSON.stringify({ t: "card", card: b64(forged) }));
  let seen: string | null = null;
  for (let i = 0; i < 20 && !seen; i++) {
    await sleep(1000);
    seen = await cardOf(a, "Mallory");
  }
  const relayed = seen ? unb64(seen) : null;
  check(
    !!relayed && ((relayed[11] ?? 0) & 0x80) === 0 && relayed.subarray(80, 108).every((x) => x === 0),
    "M's card reaches A without the forged map",
  );
  check(!!relayed && relayed[0] === forged[0], "the rest of M's card arrives");
  check(
    !!aForM && ((unb64(aForM)[11] ?? 0) & 0x80) !== 0,
    "A's card, as M gets it on arriving, still carries A's map",
  );
  check(!(await registry(b)).some((e) => e.key === "l13-99"), "the forged map isn't in the registry");

  // The registry over the game, on A's page: M's Hero card, its Progress, then the registry.
  await a.setViewportSize(DESKTOP);
  await a.locator(".who button.link", { hasText: "Mallory" }).first().click();
  await a.locator(".card").getByRole("button", { name: "Progress" }).click();
  await a.locator(".collection .tallies").waitFor();
  await a.getByRole("button", { name: "Registry" }).click();
  await a.locator(".registry .maps tbody tr").first().waitFor();
  await shots(a, "over-game");
  m.close();
} finally {
  await browser.close();
}
