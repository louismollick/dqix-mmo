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
 * list then shows it. The server's copy of the game (the shadow) follows
 * both games without a mismatch, though each was picked a while after the
 * game booted.
 * The title under the cover runs unpaced and mostly undrawn, and once the
 * cover lifts, at the DS's pace with every frame drawn again, in the layout
 * it lands in (character creation's two pages, the field): never the title's
 * layout while the next screen fades in. The power-on logos and credits never show: the
 * list's title screen starts on its opening movie.
 * The list's window shows at the size it keeps, only once the list has come.
 * Screenshots of the list at desktop and phone size (e2e/heroes-*.png,
 * gitignored); on a phone held upright, the list and the Controls panel turn
 * with the game.
 *
 *   bun e2e/run.ts heroes <rom.nds> <a.sav>
 */
import { readFileSync, writeFileSync } from "node:fs";
import { hasQuickSave, summarize } from "@dqix-mmo/protocol/save";
import type { Page, Route } from "playwright-core";
import { FIELD_PTR, PLACE, WALK_FLAG } from "../src/game/ram";
import { HOLD_AT, MOVIE_AT } from "../src/game/title";
import { APP, CLASSIC, DEV_PARAMS, keptSave, prepare, profiles, romIfAsked } from "./player";

const [rom, save] = process.argv.slice(2);
if (!rom || !save) throw new Error("usage: bun e2e/run.ts heroes <rom.nds> <a.sav>");
const hero = summarize(new Uint8Array(readFileSync(save)));
if (!hero) throw new Error(`${save} has no Hero`);
const PHONE = { width: 390, height: 844 };
const DESKTOP = { width: 1280, height: 720 };

const browser = profiles(["--mute-audio"]);
const DS_FPS = 59.8261;
/**
 * The slowest the game may run once back at the DS's pace (coveredFast): a desktop keeps it near 60.
 * CI's runner (4 cores, shared with the other script's browsers building their games) has measured
 * 39.7, so there it only has to not be stalled; still unpaced (over 66) fails everywhere.
 */
const MIN_FPS = process.env.CI ? 25 : 40;
/**
 * `frames` ran in `s` seconds faster than the DS's pace lets them: unpaced. Pacing (engine.ts
 * nextFrameTime) can't get ahead, only catch up the 4 frames it may fall behind, so faster than the DS
 * by more than those is unpaced however slow the PC. (Asking for 1.5x the DS's pace failed on CI's
 * runner, shared with the other script: Play's 252 covered frames once took 3.49 s, 72 a second.)
 */
const unpaced = (frames: number, s: number) => frames > 5 && s < (frames - 5) / DS_FPS;
const dqix = (page: Page) => page.evaluate(() => !!window.__dqix);
/** The engine's frame and the Map in its RAM (game/hero.ts PLACE: 0 on the title screen). */
const game = (page: Page) =>
  page.evaluate(
    ({ PLACE, WALK_FLAG, FIELD_PTR }) => {
      const d = window.__dqix;
      if (!d) return { frame: -1, map: 0, pages: false, title: false };
      const m = d.module;
      const r = d.ram();
      const l = m._dqix_gl_layout();
      return {
        frame: m.HEAPU32[m._dqix_frame() / 4] ?? 0,
        map: r.u16(PLACE),
        /** A two-page menu is up (engine/runtime/layout.h mode "pages"; web_gl.c dqix_gl_layout). */
        pages: !!l && new Float32Array(m.HEAPU8.buffer, l, 20)[14] === 1,
        /** The title takes presses (its walk flag 1, no save loaded: game/title.ts). */
        title: r.u8(WALK_FLAG) === 1 && !r.u32(FIELD_PTR),
      };
    },
    { PLACE, WALK_FLAG, FIELD_PTR },
  );
/** The server's copy of the game (a ShadowSaver: `checked` the frame it has checked to; null: the page has none). */
const following = (page: Page) =>
  page.evaluate(() => {
    const s = window.__dqix?.saver;
    const checked = s?.checked ?? null;
    return { stopped: s?.stopped ?? null, checked };
  });
/** The server's copy has checked to `frame`, or stopped (the check after says which). */
const caughtUp = async (page: Page, frame: number) => {
  const f = await following(page);
  return !!f.stopped || (f.checked ?? 0) >= frame;
};
/** Back at the DS's pace after `?fast`, and the URL without it: a reload is a player's again. */
const paced = (page: Page) =>
  page.evaluate(() => {
    Object.assign(window, { __dqixPaced: true });
    const u = new URL(location.href);
    u.searchParams.delete("fast");
    history.replaceState(history.state, "", u.href);
  });
/** The page hasn't loaded again since `mark` (a reload clears it). */
const mark = (page: Page) => page.evaluate(() => Object.assign(window, { __kept: true }));
const kept = (page: Page) => page.evaluate(() => (window as unknown as { __kept?: boolean }).__kept === true);
const heroesOnServer = (page: Page) =>
  page.evaluate(async () => {
    const r = await fetch(`/api/heroes?anon=${sessionStorage.getItem("dqix-anon")}`);
    return (await r.json()) as { id: string; summary: unknown; portrait: string | null }[];
  });
/**
 * What the title's cover did, in the page (an init script: a reload starts it again): when it showed and
 * lifted, and every dqix_set_unseen the page called, each at the engine's frame then (and the Enhanced
 * layout's mode, engine/runtime/layout.h: 0 the world, 1 two pages, 2 one screen; -1 Classic).
 */
interface CoverLog {
  /** missing: frames the engine had shown without their 3D by then (dqix_gl_missing_3d). */
  shown: { on: boolean; t: number; frame: number; mode: number; missing: number }[];
  unseen: { every: number; frame: number }[];
}
function watchCover() {
  const log: CoverLog = { shown: [], unseen: [] };
  Object.assign(window, { __cover: log });
  let handle: Window["__dqix"];
  const frame = () => {
    const m = handle?.module;
    return m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1;
  };
  // dqix_set_unseen wrapped as soon as the page publishes the engine (dev.ts), before it can first call it
  Object.defineProperty(window, "__dqix", {
    configurable: true,
    get: () => handle,
    set(next: Window["__dqix"]) {
      const m = next?.module;
      if (m && m !== handle?.module) {
        const set = m._dqix_set_unseen.bind(m);
        m._dqix_set_unseen = (every) => {
          log.unseen.push({ every, frame: frame() });
          set(every);
        };
      }
      handle = next;
    },
  });
  // A reload mounts the cover with the touch controls, before the engine can change it.
  new MutationObserver(() => {
    const cover = document.querySelector<HTMLElement>(".title-cover");
    if (!cover) return;
    const on = !cover.hidden;
    if (on === (log.shown.at(-1)?.on ?? false)) return;
    const m = handle?.module;
    const l = m?._dqix_gl_layout();
    const mode = m && l ? (new Float32Array(m.HEAPU8.buffer, l, 20)[14] ?? -1) : -1;
    log.shown.push({
      on,
      t: performance.now(),
      frame: frame(),
      mode,
      missing: m?._dqix_gl_missing_3d() ?? 0,
    });
  }).observe(document, { subtree: true, childList: true, attributeFilter: ["hidden"] });
}
const coverLog = (page: Page) => page.evaluate(() => (window as unknown as { __cover: CoverLog }).__cover);
/** Forgets what the cover did so far (the logos' and credits' on this load), before a Hero is picked. */
const forgetCover = (page: Page) =>
  page.evaluate(() => {
    const log = (window as unknown as { __cover: CoverLog }).__cover;
    log.shown.length = 0;
    log.unseen.length = 0;
  });
/** The title screen started on its opening movie: black from power-on until the logos and credits were over, unpaced, then lifted. */
async function noLogos(page: Page, what: string) {
  const [on, off, ...rest] = (await coverLog(page)).shown;
  const s = ((off?.t ?? 0) - (on?.t ?? 0)) / 1000;
  check(
    !!on?.on &&
      on.frame < 60 &&
      off?.on === false &&
      off.frame >= MOVIE_AT &&
      off.frame < MOVIE_AT + 30 &&
      unpaced(off.frame, s) &&
      !rest.length,
    `${what}: the logos and credits ran under black, unpaced (${s.toFixed(2)} s), the opening movie shown from frame ${off?.frame} (cover ${on?.frame}..${off?.frame})`,
  );
}
/**
 * The cover lifted onto the layout the game landed in (`mode`, as CoverLog's), not the title's while it
 * faded. Since it lifted (a second or more ago), every frame had its 3D: a new 3D resolution (Auto's
 * for the layout it landed in, half a second on) once left a frame without it, a white box in the
 * field and character creation without its Hero.
 */
async function landed(page: Page, mode: number, what: string) {
  const off = (await coverLog(page)).shown.at(-1);
  check(
    off?.on === false && off.mode === mode,
    `${what}: the cover lifted at frame ${off?.frame} onto layout ${off?.mode} (want ${mode})`,
  );
  // (60 frames on from the lift, whatever the page's pace: a second's wait once came 59 frames after it)
  await page.waitForFunction(
    (f) => {
      const m = window.__dqix?.module;
      return !!m && (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) >= f;
    },
    (off?.frame ?? 0) + 60,
    { polling: 100, timeout: 30_000 },
  );
  const g = await page.evaluate(() => {
    const m = window.__dqix?.module;
    return m ? { missing: m._dqix_gl_missing_3d(), frame: m.HEAPU32[m._dqix_frame() >> 2] ?? 0 } : null;
  });
  check(
    !!g && !!off && g.frame - off.frame >= 60 && g.missing === off.missing,
    `${what}: every frame since had its 3D (frames ${off?.frame}..${g?.frame}: ${(g?.missing ?? 0) - (off?.missing ?? 0)} without)`,
  );
}
/**
 * While the cover is up after a pick (the title pressed through): the window is black, nothing of the
 * Hero's HUD or chat over the cover (it once showed their Map and channel, and the chat). Screenshots
 * taken while it stays up, as many as fit (8 at most).
 */
async function blackWhileCovered(page: Page, what: string) {
  const cover = page.locator(".title-cover");
  let looks = 0;
  let lit = 0;
  while (looks < 8 && (await cover.isVisible())) {
    const png = await page.screenshot();
    if (!(await cover.isVisible())) break; // (lifted meanwhile: not a look at the cover)
    looks++;
    lit = Math.max(
      lit,
      await page.evaluate(async (b64) => {
        const img = await createImageBitmap(await (await fetch(`data:image/png;base64,${b64}`)).blob());
        const g = new OffscreenCanvas(img.width, img.height).getContext("2d");
        if (!g) return -1;
        g.drawImage(img, 0, 0);
        const d = g.getImageData(0, 0, img.width, img.height).data;
        let n = 0;
        for (let i = 0; i < d.length; i += 4) if ((d[i] ?? 0) + (d[i + 1] ?? 0) + (d[i + 2] ?? 0) > 48) n++;
        return n;
      }, png.toString("base64")),
    );
  }
  if (!looks) console.log(`     ${what}: the cover lifted before a look at it`);
  check(lit === 0, `${what}: the window black while covered (${looks} looks, at most ${lit} pixels lit)`);
}
/**
 * Once the cover has lifted: the title under it ran unpaced (faster than the DS's pace) and mostly
 * undrawn; every frame was drawn again before the cover lifted (the frame the skip ends ran undrawn: the
 * cover lifts on the next), and the game now runs at the DS's pace.
 */
async function coveredFast(page: Page, what: string) {
  await until(
    page,
    async () => (await coverLog(page)).shown.at(-1)?.on === false,
    `${what}: the cover never lifted`,
  );
  const { shown, unseen } = await coverLog(page);
  const [on, off] = [shown[0], shown.at(-1)];
  const s = ((off?.t ?? 0) - (on?.t ?? 0)) / 1000;
  const frames = (off?.frame ?? 0) - (on?.frame ?? 0);
  check(unpaced(frames, s), `${what}: the covered title ran unpaced (${frames} frames in ${s.toFixed(2)} s)`);
  const last = unseen.at(-1);
  check(
    unseen.length >= 2 &&
      unseen.slice(0, -1).every((u) => u.every > 1) &&
      last?.every === 0 &&
      last.frame < (off?.frame ?? 0),
    `${what}: undrawn under the cover, every frame drawn before it lifted at ${off?.frame} (dqix_set_unseen ${unseen.map((u) => `${u.every}@${u.frame}`).join(", ")})`,
  );
  const a = await game(page);
  const t = Date.now();
  await page.waitForTimeout(3000);
  const fps = (((await game(page)).frame - a.frame) / (Date.now() - t)) * 1000;
  check(fps > MIN_FPS && fps < 66, `${what}: then at the DS's pace (${fps.toFixed(1)} frames a second)`);
}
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
  await upright(page, ".heroes", "the Hero list", `${name}-upright`);
}
/**
 * A phone held upright (Chrome's touch emulation: a coarse pointer, styles.css): the game's page is
 * drawn turned, and `sel` (`what`) turns the same way, to read as the game is held, and a finger
 * across the screen can scroll it (touch-action's axes are the screen's: pan-y would block it).
 * Screenshot e2e/heroes-<shot>.png; then the desktop size again.
 */
async function upright(page: Page, sel: string, what: string, shot: string) {
  const cdp = await page.context().newCDPSession(page);
  await cdp.send("Emulation.setTouchEmulationEnabled", { enabled: true, maxTouchPoints: 5 });
  await page.setViewportSize(PHONE);
  await page.waitForTimeout(300);
  await page.screenshot({ path: `e2e/heroes-${shot}.png` });
  const turn = await page.evaluate((sel) => {
    /** The transform drawing `e` (its own or the nearest ancestor's), and that element's touch-action. */
    const of = (e: Element | null) => {
      for (; e; e = e.parentElement) {
        const style = getComputedStyle(e);
        if (style.transform !== "none") return { t: style.transform, touch: style.touchAction };
      }
      return { t: "none", touch: "" };
    };
    return { game: of(document.querySelector(".game")).t, it: of(document.querySelector(sel)) };
  }, sel);
  check(
    turn.game !== "none" && turn.it.t === turn.game,
    `held upright, ${what} turns with the game (${turn.it.t}; the game: ${turn.game})`,
  );
  check(
    /auto|manipulation|pan-x/.test(turn.it.touch),
    `and a finger across the screen scrolls it (touch-action: ${turn.it.touch})`,
  );
  await cdp.send("Emulation.setTouchEmulationEnabled", { enabled: false });
  await cdp.detach();
  await page.setViewportSize(DESKTOP);
}
/**
 * `open` shows the Hero list, whose request is held until the page has had a moment with it pending: a
 * window drawn meanwhile is already the size it keeps (it once was an empty bar until the list came, then
 * grew: on a phone the whole window jumped).
 */
async function steadyList(page: Page, what: string, open: () => Promise<unknown>) {
  let asked = false;
  let release = () => {};
  const released = new Promise<void>((r) => (release = r));
  const hold = async (r: Route) => {
    if (r.request().method() === "GET") {
      asked = true;
      await released;
    }
    await r.fallback();
  };
  await page.route(/\/api\/heroes\?/, hold);
  await open();
  await until(page, async () => asked, `${what}: the list was never asked for`, 900_000);
  await page.waitForTimeout(500);
  const win = page.locator(".heroes .win");
  const loading = (await win.isVisible()) ? ((await win.boundingBox())?.height ?? 0) : null;
  release();
  await page.locator(".heroes .new-hero").waitFor();
  const loaded = (await win.boundingBox())?.height ?? 0;
  await page.unroute(/\/api\/heroes\?/, hold);
  check(
    loading === null || Math.abs(loading - loaded) < 1,
    `${what}: the list's window the size it keeps (loading: ${loading === null ? "none" : `${loading.toFixed(1)} px`}, then ${loaded.toFixed(1)} px)`,
  );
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
  await context.addInitScript(watchCover);
  // Enhanced, whatever the profile kept (display.ts): its layout is what the cover waits for
  // (E2E_CLASSIC: Classic, which has no layout: the cover lifts as the title fades, mode -1)
  await context.addInitScript(
    (mode) => localStorage.setItem("dqix.display", mode),
    CLASSIC ? "classic" : "enhanced",
  );
  const page = context.pages()[0] as Page;
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  // A new anonymous player (a fresh id in this tab), no ROM stored: the app asks for it.
  await page.goto(new URL("@dev-engine/blank", APP).href);
  await page.evaluate(async () => {
    sessionStorage.setItem("dqix-anon", crypto.randomUUID());
    await (await navigator.storage.getDirectory()).removeEntry("rom.nds").catch(() => {});
  });
  await steadyList(page, "a new player", async () => {
    await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
    await page.locator('input[type="file"]').setInputFiles(rom);
  });

  // 1. No Heroes: the title screen runs under the list, whose one row is New Hero.
  const newHero = page.locator(".heroes .new-hero");
  await newHero.waitFor({ timeout: 900_000 });
  // (its first frame publishes __dqix: on a busy machine the list can show a moment before it)
  const runs = await until(page, () => dqix(page), "", 60_000).then(
    () => true,
    () => false,
  );
  check(runs, "the game runs under the Hero list");
  // the title screen up behind it, as a player would find it: its opening movie
  await until(
    page,
    async () => (await coverLog(page)).shown.at(-1)?.on === false,
    "the opening movie never showed",
  );
  await noLogos(page, "the Hero list");
  await shots(page, "empty");
  await mark(page);
  await newHero.click();
  await page.locator(".heroes").waitFor({ state: "detached" });
  await blackWhileCovered(page, "New Hero");
  const first = new URL(page.url()).searchParams.get("hero");
  check(!!first && (await kept(page)), "New Hero plays in the running game (no reload), its id in the URL");
  await until(
    page,
    // character creation: a two-page menu (the title's are not; its walk flag is 1 there too, no save
    // loaded). Classic has no layouts: the cover lifted after the pick, and the walk flag back at 1
    // (it drops at the pick, and character creation takes presses 7 frames later: game/title.ts).
    async () => {
      const g = await game(page);
      // (the cover's 3rd and 4th changes: the opening movie's lift was the 2nd)
      const { shown } = await coverLog(page);
      return CLASSIC ? g.title && shown.length >= 4 && shown.at(-1)?.on === false : g.pages;
    },
    "New Hero never got to character creation",
  );
  check(
    true,
    `the title pressed through for New Hero: ${CLASSIC ? "taking presses again after the pick (Classic)" : "character creation"}`,
  );
  await page.waitForTimeout(1000);
  await landed(page, CLASSIC ? -1 : 1, "New Hero");
  await page.screenshot({ path: "e2e/heroes-new-character.png" });
  await page.keyboard.press("?");
  await page.locator(".controls-backdrop").waitFor();
  await upright(page, ".controls-backdrop", "the Controls panel", "controls-upright");
  await page.keyboard.press("?");
  await page.locator(".controls-backdrop").waitFor({ state: "detached" });
  const list = await heroesOnServer(page);
  check(list.length === 1 && list[0]?.id === first && list[0]?.summary === null, "one Hero, not saved yet");
  const again = await page.evaluate(async () => {
    const r = await fetch(`/api/heroes?anon=${sessionStorage.getItem("dqix-anon")}`, { method: "POST" });
    return ((await r.json()) as { id: string }).id;
  });
  check(again === first, "asking for another New Hero gives back that one");
  // With the server's copy of the game: it follows the new game from the title screen on.
  const creation = (await game(page)).frame;
  await until(page, () => caughtUp(page, creation), "the server's copy never got to character creation");
  const fresh = await following(page);
  check(
    fresh.checked !== null && fresh.stopped === null && fresh.checked >= creation,
    `the server's copy follows the new game (checked to frame ${fresh.checked}${fresh.stopped ? `, stopped: ${fresh.stopped}` : ""})`,
  );

  // 2. A Hero with this save (into the slot that never saved), and the ROM again.
  await prepare(page, save);
  await steadyList(page, "a Hero and New Hero", async () => {
    // (unpaced to the title's hold: `?fast`, engine.ts)
    await page.goto(`${APP}?${new URLSearchParams({ ...DEV_PARAMS, fast: "1" })}`);
    await page.locator('input[type="file"]').setInputFiles(rom);
  });
  const row = page.locator(".heroes .hero-row.on");
  await row.getByText(/Lv \d+/).waitFor({ timeout: 120_000 });
  console.log(`listed: ${(await page.locator(".heroes").textContent())?.replace(/\s+/g, " ")}`);
  check((await row.textContent())?.includes(hero.name) ?? false, `the list shows ${hero.name}, picked`);
  check(await newHero.isVisible(), "and New Hero under it");
  // The list left until the title holds (two minutes at the DS's pace): the server's copy then gets
  // all its frames at once, and the save goes in at the last frame it can.
  await until(page, async () => (await game(page)).frame >= HOLD_AT, "the title never got to its hold");
  await paced(page);
  await noLogos(page, "the Hero list again"); // (its pace: step 1's checks it, this page ran all unpaced)
  await shots(page, "list");
  await mark(page);
  await forgetCover(page);
  const at = await game(page);
  check(at.frame === HOLD_AT, `the title held at frame ${at.frame} (want ${HOLD_AT})`);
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
  await blackWhileCovered(page, "Play");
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
  await coveredFast(page, "Play");
  await landed(page, CLASSIC ? -1 : 0, "Play");
  await page.screenshot({ path: "e2e/heroes-field.png" });
  // The player has the buttons: their keys close the innkeeper's lines, so the Hero is free to walk (and auto-saves).
  for (const key of ["Enter", "Enter", "Enter", "Enter", "Escape", "Escape"]) {
    await page.keyboard.press(key, { delay: 80 });
    await page.waitForTimeout(1500);
  }

  // The auto-save reaches the server (the page stores the card when it changes).
  await until(page, async () => hasQuickSave(await keptSave(page)), "no quick save on the server");
  check(true, "the game auto-saved, and the server has the quick save");
  await until(page, () => caughtUp(page, at.frame + 1), "the server's copy never got past the hold");
  const followed = await following(page);
  check(
    followed.checked !== null && followed.stopped === null && followed.checked > at.frame,
    `the server's copy follows it (checked to frame ${followed.checked}${followed.stopped ? `, stopped: ${followed.stopped}` : ""})`,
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

  // On a phone the buttons once flashed between mounting and the engine's first frame.
  const cdp = await context.newCDPSession(page);
  await cdp.send("Emulation.setTouchEmulationEnabled", { enabled: true, maxTouchPoints: 5 });
  await page.setViewportSize(PHONE);
  await page.reload();
  await romIfAsked(page, rom);
  await until(
    page,
    async () => (await game(page)).map === hero.map,
    "the reload never got back into the game",
  );
  check(
    !(await page.locator(".heroes").isVisible()),
    "a reload went back into the Hero's game, title pressed through",
  );
  await coveredFast(page, "the reload");
  const reload = (await coverLog(page)).shown[0];
  check(
    !!reload?.on && reload.frame === -1,
    `the reload: covered before the first frame (cover at ${reload?.frame})`,
  );
  await landed(page, CLASSIC ? -1 : 0, "the reload");
  await page.locator("[data-button=a]").click({ trial: true });
  await page.screenshot({ path: "e2e/heroes-reload-phone.png" });
  await cdp.send("Emulation.setTouchEmulationEnabled", { enabled: false });
  await cdp.detach();
  await page.setViewportSize(DESKTOP);

  // The list again: the Hero in their portrait.
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  await romIfAsked(page, rom);
  const img = page.locator(".heroes .hero-row img.portrait");
  await img.waitFor({ timeout: 120_000 });
  const size = await img.evaluate(async (i: HTMLImageElement) => {
    await i.decode();
    return `${i.naturalWidth}x${i.naturalHeight}`;
  });
  check(size === "96x128", `the list shows the Hero's portrait (${size})`);
  await until(
    page,
    async () => (await coverLog(page)).shown.at(-1)?.on === false,
    "the opening movie never showed",
  );
  await shots(page, "portrait");

  console.log(failed ? "FAILED" : "OK");
  if (failed) process.exitCode = 1;
} finally {
  await browser.close();
}
