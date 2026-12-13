/**
 * Screenshots of the game in Enhanced (the engine's GPU renderer on WebGL2,
 * Dynamic Widescreen, engine/runtime/web_gl.c) in the real app, at desktop
 * and phone sizes, one per state, to compare by eye, and a check of what the
 * window shows in each (the engine's layout mode, engine/runtime/layout.h):
 * the second DS screen is never shown whole, except a two-page menu's pages
 * (side by side in one panel) and a movie over both screens. Fades keep the
 * layout before them (sampled through an inn's night), but a fade in from
 * black shows what comes next as it will stay (Attributes' pages, and the
 * field after them), and the black between two screens is black: no pages
 * left over it, nor the world behind them. A battle's command
 * window only shows once the game has drawn it (never its pink backdrop).
 *
 * Needs your ROM and three saves (never committed): one standing in the
 * Quester's Rest lobby (qr-adenine.sav), one in the field just outside a
 * town (field.sav: walking up and left meets a monster), and one in the
 * Quester's Rest before Pavo is met (visit-qr-party1-A.sav: his first scene).
 * The first is make-test-save.ts --place qr, the second --place
 * stornway-field, the third --place qr --party 1
 * (AGENTS.md "The ROM and saves").
 *
 * One kept browser profile for desktop sizes and one for phones
 * (E2E_PROFILES or ~/.cache/dqix-mmo-e2e/layout-*, as player.ts's;
 * PREBUILT=1 skips the in-tab build). The game runs unpaced (`?fast`) and
 * stops at each frame something happens (window.__dqixPause, engine.ts).
 * Through e2e/run.ts (a stack of its own):
 *
 *   bun e2e/run.ts layout <rom.nds> <qr.sav> <field.sav> <pavo.sav> [options]
 *
 *   --browser B       chrome (default) or webkit
 *   --only SIZES      some of: 1080p,phone,720p,phone-portrait (default: 1080p,phone,720p;
 *                     720p: the first run and the switches only)
 *   --runs NAMES      only these runs (comma-separated, by name)
 *   --classic-crc F   instead: the QR run in Classic, every frame's screen
 *                     checksum (DQIX_CRC) to F, to compare with a native
 *                     software build's (engine/docs/TECHNICAL.md)
 *
 * Screenshots: e2e/layout-<browser>-<size>-<state>.png. APP= for another site.
 */
import { spawn } from "node:child_process";
import { writeFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { parseArgs } from "node:util";
import { type BrowserContext, chromium, type Page, webkit } from "playwright-core";
import { CHROME } from "./chrome";
import {
  APP,
  DEV_PARAMS,
  dsScreens,
  failOnCatches,
  failOnWebGLErrors,
  PINNED_CLOCK,
  prepare,
  profileDir,
} from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    browser: { type: "string", default: "chrome" },
    only: { type: "string", default: "1080p,phone,720p" },
    runs: { type: "string" },
    "classic-crc": { type: "string" },
  },
});
const [rom, qrSave, fieldSave, pavoSave] = positionals;
if (!rom || !qrSave || !fieldSave || !pavoSave)
  throw new Error("usage: bun e2e/run.ts layout <rom.nds> <qr.sav> <field.sav> <pavo.sav> [options]");
const BROWSER = opt.browser === "webkit" ? "webkit" : "chrome";

const IPHONE =
  "Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.0 Mobile/15E148 Safari/604.1";
const SIZES = {
  "1080p": { viewport: { width: 1920, height: 1080 }, deviceScaleFactor: 1 },
  "720p": { viewport: { width: 1280, height: 720 }, deviceScaleFactor: 1 },
  // an iPhone: the page takes it for a phone (display.ts SMALL_DEVICE: Auto at most 4x)
  phone: { viewport: { width: 844, height: 390 }, deviceScaleFactor: 3, userAgent: IPHONE },
  "phone-portrait": { viewport: { width: 390, height: 844 }, deviceScaleFactor: 3, userAgent: IPHONE },
} as const;
type Size = keyof typeof SIZES;

/** What the window shows (engine/runtime/layout.h). */
type Mode = "world" | "pages" | "single" | "stacked";
const MODES: readonly Mode[] = ["world", "pages", "single", "stacked"];

/** Scripted presses from the title screen into the field (player.ts). */
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";
/** The same from power-on (touching the title), standing at Erinn's counter from about frame 3440. */
const QR = "1100:touch=128,160:5;1750:A:5;3100:A:5;3200:A:5;3300:A:5";
/** Out of town: walk up, then left, then keep stepping until a monster appears, then Fight with A. */
const FIGHT = [
  BOOT,
  "2600:UP:400;3000:LEFT:300",
  ...Array.from({ length: 41 }, (_, i) => {
    const f = 3600 + 40 * i;
    return `${f}:UP:4;${f + 10}:DOWN:4;${f + 20}:A:6`;
  }),
].join(";");
/** A press every `every` frames from `from` to `to` (A through dialogue). */
const presses = (key: string, from: number, to: number, every = 150) =>
  Array.from({ length: Math.floor((to - from) / every) + 1 }, (_, i) => `${from + every * i}:${key}:5`).join(
    ";",
  );
/**
 * A new game from power-on: the opening movie, the title, Create a new
 * adventure log, character creation (each tab's first choice), the name
 * (typed on the keyboard at frame 4950, see NEW_NAME), then through the
 * story with DOWN, UP, A every 40 frames (the audit of the game's screens).
 * After any touch, menus ignore A until a D-pad press: scripted presses go
 * DOWN, UP, A.
 */
const NEW_GAME = [
  "3000:START:10;3300:touch=80,22:6;3360:touch=80,22:6;3750:DOWN:8;3850:DOWN:8;3950:A:8",
  ...Array.from({ length: 6 }, (_, i) => {
    const f = 4050 + 120 * i;
    return `${f}:RIGHT:6;${f + 30}:LEFT:6;${f + 60}:A:8`;
  }),
  "5300:DOWN:6;5340:UP:6;5380:A:8",
  "5500:DOWN:4@40*450;5510:UP:4@40*450;5520:A:6@40*450", // (engine/runtime/input.c: every 40 frames, 450 times)
].join(";");
/** A capital, lower case, a digit, a sign (another page of the game's keyboard): name_keys.c's Shift and pages. */
const NEW_NAME = "Ab1C!z";

/**
 * A touch: on a window the engine moved right (`moved`: its DS point), on
 * the battle's command window, docked at the bottom (`command`: a point of
 * it, as fractions of its width and height), or on the touch screen's page
 * of a two-page panel (`page`: its DS point).
 */
type Tap =
  | { moved: [x: number, y: number] }
  | { command: [x: number, y: number] }
  | { page: [x: number, y: number] };
/** One page: a save (null: none, a new game), scripted presses, and what happens at which frames. */
interface Run {
  name: string;
  save: string | null;
  input: string;
  /** A screenshot at these frames, and what the window must show then. */
  shots: Record<number, [name: string, mode: Mode | "classic"]>;
  taps?: Record<number, Tap>;
  /** Text typed on the PC's keyboard at these frames (a new character's name). */
  type?: Record<number, string>;
  /** From, to, the mode it must keep all along (sampled every frame over its first 8, then every 4): fades hold the layout. "top": the top screen alone. */
  steady?: [from: number, to: number, mode: Mode | "one" | "top"][];
  /** Frames the window must be black (the game's black between two screens). */
  black?: number[];
  /** From, to (every 4 frames): whenever the battle's command window shows, the game drew one (commandsDrawn). */
  commands?: [from: number, to: number];
  /** After the last event: a check of the game's RAM. */
  after?: (page: Page) => Promise<void>;
  env?: Record<string, string>;
  /** With each screenshot: log the HUD's party cards, and save both DS screens as the game drew them (-ds.png: its own panels). */
  cards?: boolean;
}
const RUNS: Run[] = [
  {
    // the X menu moves right; Equip is touched where it shows (DS (34, 33), moved), twice: picked, then opened
    name: "equip",
    save: qrSave,
    input: `${BOOT};2600:X:5;3050:A:5`,
    shots: {
      2500: ["field", "world"],
      2700: ["xmenu", "world"],
      3000: ["equip-who", "world"],
      3250: ["equip", "pages"],
    },
    taps: { 2800: { moved: [34, 33] }, 2880: { moved: [34, 33] } },
  },
  {
    name: "dialogue",
    save: qrSave,
    input: `${BOOT};2600:UP:40;2700:A:5;2900:A:5`,
    shots: { 2800: ["dialogue", "world"], 3000: ["dialogue2", "world"] },
  },
  {
    // "Fight" touched on the command window (docked at the bottom in the middle): its commands open
    name: "battle",
    save: fieldSave,
    input: FIGHT,
    shots: {
      3500: ["battle", "world"],
      3580: ["battle-touched", "world"],
      3800: ["battle-message", "world"],
      4400: ["battle-turn2", "world"],
      5000: ["battle-turn3", "world"],
      5600: ["battle-turn4", "world"],
    },
    taps: { 3505: { command: [0.35, 0.2] } },
    // the battle's first frames, before the game draws its commands
    commands: [3000, 3520],
    cards: true,
  },
  {
    // a submenu across the panels: Fight's list, then Spells and its list (the same battle)
    name: "battle-spells",
    save: fieldSave,
    input: `${BOOT};2600:UP:400;3000:LEFT:300;3620:A:6;3700:DOWN:4;3760:A:6`,
    shots: { 3680: ["battle-fight", "world"], 3880: ["battle-spells", "world"] },
  },
  {
    // Classic, a battle: Heal cast (2 MP), to compare the party cards (RAM) with the game's own panels
    name: "classic-battle",
    save: fieldSave,
    input: `${BOOT};2600:UP:400;3000:LEFT:300;3620:A:6;3700:DOWN:4;3760:A:6;3850:A:6;3950:A:6;4700:A:6;4800:A:6;4900:A:6`,
    shots: {
      3500: ["classic-battle", "classic"],
      4600: ["classic-heal", "classic"],
      5300: ["classic-heal2", "classic"],
      5700: ["classic-heal3", "classic"],
      6100: ["classic-heal4", "classic"],
    },
    env: { DQIX_GL: "0" },
    cards: true,
  },
  // Pavo's first scene: he comes over, the camera moves, he talks
  {
    // Pavo's first scene: he comes over, the camera moves, he talks
    name: "pavo",
    save: pavoSave,
    input: `${BOOT};2600:RIGHT:50;2700:UP:30;2800:A:5`,
    shots: { 3000: ["cutscene", "world"], 3400: ["cutscene2", "world"], 4000: ["cutscene3", "world"] },
  },
  // Two-page menus (the X menu's, from the Quester's Rest)
  {
    // Items > Everyday Items: the list on the touch screen, the item's card on the other; the item touched there
    name: "items",
    save: qrSave,
    input: `${QR};3450:X:5;3560:A:5;3700:A:5;3850:A:5`,
    shots: { 3950: ["items-card", "pages"], 4010: ["items-card-touched", "pages"] },
    taps: { 3960: { page: [146, 47] } }, // ("Thief's Theory", the third)
  },
  {
    // Attributes, then back (B) to the field: the game fades out to black and in again each way, Attributes'
    // pages in from 3979, the field from 4209 (black from 4115): each fades in as it will stay
    name: "attributes",
    save: qrSave,
    input: `${QR};3450:X:5;3560:DOWN:5;3600:DOWN:5;3660:A:5;3850:A:5;4100:B:5`,
    shots: { 4000: ["attributes", "pages"], 4400: ["attributes-closed", "world"] },
    steady: [
      [3979, 3985, "pages"],
      [4209, 4240, "world"],
    ],
    black: [4160],
  },
  {
    // Battle Records, then the Defeated Monster List
    name: "records",
    save: qrSave,
    input: `${QR};3450:X:5;3560:RIGHT:5;3600:DOWN:5;3660:A:5;3850:A:5`,
    shots: { 3800: ["records", "pages"], 4000: ["monsters", "pages"] },
  },
  {
    name: "quests",
    save: qrSave,
    input: `${QR};3450:X:5;3560:RIGHT:5;3600:DOWN:5;3660:A:5;3850:UP:5;3890:UP:5;3940:A:5;4100:A:5`,
    shots: { 4250: ["quests", "pages"] },
  },
  {
    name: "treasure-maps",
    save: qrSave,
    input: `${QR};3450:X:5;3560:A:5;3640:DOWN:5;3680:DOWN:5;3720:A:5;3900:A:5;4050:A:5`,
    shots: { 4100: ["treasure-maps", "pages"] },
  },
  {
    // Y: the story so far
    name: "story",
    save: qrSave,
    input: `${QR};3500:Y:5`,
    shots: { 3650: ["story-so-far", "pages"] },
  },
  {
    name: "skills",
    save: qrSave,
    input: `${QR};3450:X:5;3560:RIGHT:5;3600:DOWN:5;3640:DOWN:5;3700:A:5;3850:DOWN:5;3890:DOWN:5;3950:A:5;4100:A:5;4300:A:5`,
    shots: { 4500: ["skill-points", "pages"] },
  },
  // Erinn's counter: the inn's night (a fade: the layout holds), the guestbook, the canvass map pick
  {
    name: "inn",
    save: qrSave,
    input: `${QR};3450:UP:20;3510:A:5;${presses("A", 3650, 5000)}`,
    shots: { 4300: ["inn", "world"] },
    steady: [[4300, 4700, "world"]],
  },
  {
    name: "canvass",
    save: qrSave,
    input: `${QR};3450:UP:20;3510:A:5;3650:A:5;3800:DOWN:5;3860:A:5;${presses("A", 4000, 5500)}`,
    shots: { 5200: ["canvass-pick", "pages"] },
  },
  // A new game from power-on
  {
    name: "new-game",
    save: null,
    input: NEW_GAME,
    // the logos, then the opening movie's first frames (black, fading in): never both DS screens whole;
    // the movie's credits on the top screen alone, never START beside it, even while black between them
    steady: [
      [700, 900, "one"],
      [905, 1700, "top"],
    ],
    shots: {
      2010: ["movie", "single"],
      3300: ["title", "pages"],
      4320: ["character", "pages"],
      4960: ["name-keyboard", "pages"],
      5100: ["name-typed", "pages"],
      7680: ["starry-sky", "world"],
      11100: ["cutscene-black-top", "world"],
      17280: ["cutscene-angel-falls", "world"],
      21000: ["observatory-climb", "world"],
      23400: ["observatory", "world"],
    },
    type: { 4970: `${NEW_NAME}\n` },
    after: async (page) => {
      // the Hero's name as the engine reads it for Ghosts (engine/runtime/ghost.h GhostHero, src/game/hero.ts): what was typed
      const name = await page.evaluate(() => {
        return window.__dqix?.hero()?.name ?? "(no Hero)";
      });
      if (name !== NEW_NAME) throw new Error(`the typed name: "${name}", not ${NEW_NAME}`);
      console.log(`  the Hero's name, typed on the keyboard: ${name}`);
    },
  },
];

const profileOf = (size: Size) => `layout-${BROWSER}-${size.startsWith("phone") ? "phone" : "desktop"}`;
/** A profile per browser, desktop or phone, kept between runs (the game is built once per profile). */
async function open(size: Size): Promise<BrowserContext> {
  const dir = profileDir(profileOf(size));
  const s = SIZES[size];
  const ctx =
    BROWSER === "webkit"
      ? await webkit.launchPersistentContext(dir, { headless: true, ...s })
      : await chromium.launchPersistentContext(dir, { channel: CHROME, headless: true, ...s });
  failOnWebGLErrors(ctx, `layout ${size}`);
  await failOnCatches(ctx, `layout ${size}`);
  const cores = Number(process.env.E2E_CORES);
  if (cores)
    await ctx.addInitScript(
      (n) => Object.defineProperty(navigator, "hardwareConcurrency", { get: () => n }),
      cores,
    );
  return ctx;
}

const frameOf = (page: Page) =>
  page.evaluate(() => {
    const m = window.__dqix?.module;
    return m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1;
  });
/** Lets the game run to frame f and holds it there (engine.ts devFast). */
async function untilFrame(page: Page, f: number) {
  await page.evaluate((n) => Object.assign(window, { __dqixPause: n }), f);
  for (const t0 = Date.now(); (await frameOf(page)) < f; await page.waitForTimeout(20))
    if (Date.now() - t0 > 900_000) throw new Error(`frame ${f} never came`);
}

/** The engine's layout this frame (web_gl.c dqix_gl_layout, 20 floats), or null in Classic. */
const layout = (page: Page) =>
  page.evaluate(() => {
    const m = window.__dqix?.module;
    const at = m?._dqix_gl_layout();
    return m && at ? [...new Float32Array(m.HEAPU8.buffer, at, 20)] : null;
  });

/**
 * What the window shows, and the rule: in "world" and "single" one DS
 * screen at most has a rect (the other is never shown whole); "pages" and
 * "stacked" show both, and only where the run expects them. "one": any
 * mode, but never both DS screens whole (a movie's first frames: fades).
 */
function check(l: number[] | null, want: Mode | "classic" | "one" | "top", what: string): Mode | "classic" {
  if (!l || want === "classic") {
    if (l || want !== "classic") throw new Error(`${what}: ${l ? "Enhanced" : "Classic"}, not ${want}`);
    return want;
  }
  const mode = MODES[l[14] ?? -1];
  if (!mode) throw new Error(`${what}: no layout mode (${l[14]})`);
  const shown = [l[2] ?? 0, l[8] ?? 0].filter((w) => w > 0).length;
  if ((mode === "world" || mode === "single") && shown > 1)
    throw new Error(`${what}: ${mode}, but both DS screens are shown (${l.slice(0, 12).join(",")})`);
  if (mode === "pages" && !(l[18] ?? 0)) throw new Error(`${what}: pages, but no panel`);
  if (want === "top") {
    if (mode !== "single" || l[15] !== 0)
      throw new Error(`${what}: ${mode} (screen ${l[15]}), not the top screen alone`);
    return mode;
  }
  if (want === "one") {
    if (shown > 1)
      throw new Error(`${what}: ${mode}, but both DS screens are shown (${l.slice(0, 12).join(",")})`);
    return mode;
  }
  if (mode !== want) throw new Error(`${what}: the window shows ${mode}, not ${want}`);
  return mode;
}

/** Touches where `t` shows (page pixels, from the layout), as a mouse press held 5 frames. */
async function tap(page: Page, f: number, t: Tap) {
  const l = await layout(page);
  if (!l) throw new Error("tap: not Enhanced");
  const side = l[13] ?? 0;
  const dpr = await page.evaluate(() => devicePixelRatio);
  let px: number;
  let py: number;
  if ("command" in t) {
    // the first of the engine's keep-clear rects in a battle is the command window (web_gl.c dqix_hud)
    const r = await page.evaluate(() => {
      const m = window.__dqix?.module;
      if (!m) throw new Error("no window.__dqix");
      const v = new Int32Array(m.HEAPU8.buffer, m._dqix_hud(), 9);
      return v[4] ? [v[5] ?? 0, v[6] ?? 0, v[7] ?? 0, v[8] ?? 0] : null;
    });
    if (!r) throw new Error("tap: no command window");
    const [x = 0, y = 0, w = 0, h = 0] = r;
    px = x + t.command[0] * w;
    py = y + t.command[1] * h;
  } else if ("page" in t) {
    // the panel's right half (its gap is 4 of the pages' 516 DS pixels across)
    const [x = 0, y = 0, w = 0, h = 0] = l.slice(16, 20);
    const k = w / 516;
    px = x + (260 + t.page[0]) * k;
    py = y + t.page[1] * (h / 192);
  } else {
    // the bottom screen; the window is `side` DS pixels right of where the game has it
    const [bx = 0, by = 0, bw = 0, bh = 0, off = 0, cols = 256] = l.slice(6, 12);
    px = bx + (t.moved[0] + 2 * side - off) * (bw / cols);
    py = by + t.moved[1] * (bh / 192);
  }
  await page.mouse.move(px / dpr, py / dpr);
  await page.mouse.down();
  await untilFrame(page, f + 5);
  await page.mouse.up();
}

/** Opens the game with the run's save and presses (player.ts prepare), held at its first event's frame. */
async function start(ctx: BrowserContext, run: Run, first: number): Promise<Page> {
  const page = await ctx.newPage();
  const logs = new Set<string>();
  page.on("console", (m) => {
    if (/WebGL|GL renderer|3D at|HD text|context/i.test(m.text())) logs.add(m.text());
  });
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  const q = new URLSearchParams({
    DQIX_INPUT: run.input,
    ...PINNED_CLOCK,
    fast: "1",
    ...DEV_PARAMS,
    ...run.env,
  });
  const t0 = Date.now();
  q.set("hero", await prepare(page, run.save));
  await page.addInitScript((f) => Object.assign(window, { __dqixPause: f }), first);
  await page.goto(`${APP}?${q}`);
  await page.locator('input[type="file"]').setInputFiles(rom as string);
  while ((await frameOf(page)) < 0) {
    await page.waitForTimeout(500);
    if (Date.now() - t0 > 900_000) throw new Error("the game never started");
  }
  if (Date.now() - t0 > 10_000)
    console.log(`  built and started in ${((Date.now() - t0) / 1000).toFixed(0)} s`);
  Object.assign(page, { logs });
  return page;
}

const shotPath = (size: string, name: string) => `e2e/layout-${BROWSER}-${size}-${name}.png`;

type Event =
  | { f: number; shot: [string, Mode | "classic"] }
  | { f: number; tap: Tap }
  | { f: number; type: string }
  | { f: number; steady: Mode | "one" | "top" }
  | { f: number; black: true }
  | { f: number; commands: true };

async function play(ctx: BrowserContext, size: Size, run: Run) {
  const t0 = Date.now();
  const events: Event[] = [
    ...Object.entries(run.shots).map(([f, shot]) => ({ f: +f, shot })),
    ...Object.entries(run.taps ?? {}).map(([f, tap]) => ({ f: +f, tap })),
    ...Object.entries(run.type ?? {}).map(([f, type]) => ({ f: +f, type })),
    ...(run.steady ?? []).flatMap(([from, to, steady]) =>
      Array.from({ length: to - from + 1 }, (_, i) => from + i)
        .filter((f) => f - from < 8 || (f - from) % 4 === 0)
        .map((f) => ({ f, steady })),
    ),
    ...(run.black ?? []).map((f) => ({ f, black: true as const })),
    ...(run.commands
      ? Array.from({ length: Math.floor((run.commands[1] - run.commands[0]) / 4) + 1 }, (_, i) => ({
          f: (run.commands?.[0] ?? 0) + 4 * i,
          commands: true as const,
        }))
      : []),
  ].sort((a, b) => a.f - b.f);
  const page = await start(ctx, run, events[0]?.f ?? 0);
  let commands = 0; // frames the command window showed (and was checked)
  for (const e of events) {
    await untilFrame(page, e.f);
    if ("tap" in e) await tap(page, e.f, e.tap);
    else if ("type" in e) {
      for (const ch of e.type) await page.keyboard.press(ch === "\n" ? "Enter" : ch);
    } else if ("commands" in e) commands += +(await commandsDrawn(page, `${run.name} frame ${e.f}`));
    else if ("black" in e) await blackWindow(page, `${run.name} frame ${e.f}`);
    else {
      const l = await layout(page);
      if ("steady" in e) check(l, e.steady, `${run.name} frame ${e.f}`);
      else {
        // (the page's HUD placed for this frame: a moment for the DOM)
        await page.waitForTimeout(150);
        await page.screenshot({ path: shotPath(size, e.shot[0]) });
        check(l, e.shot[1], `${run.name}: ${e.shot[0]} (frame ${e.f})`);
        if (l) await clearOfWindows(page, `${run.name}: ${e.shot[0]} (frame ${e.f})`);
        if (l) await brightnessOfThisFrame(page, `${run.name}: ${e.shot[0]} (frame ${e.f})`);
        console.log(`  ${shotPath(size, e.shot[0])}: ${e.shot[1]}`);
        if (run.cards) {
          await dsScreens(page, shotPath(size, `${e.shot[0]}-ds`));
          console.log(
            `    cards: ${(await page.locator(".pc").allInnerTexts()).map((t) => t.replace(/\s+/g, " ")).join(" | ")}`,
          );
        }
      }
    }
  }
  if (run.steady)
    console.log(`  ${run.name}: the layout held through ${run.steady.map(([a, b]) => `${a}-${b}`)}`);
  if (run.black) console.log(`  ${run.name}: black at ${run.black.join(", ")}`);
  if (run.commands) {
    // (none: the battle no longer comes in those frames, and nothing was checked)
    if (!commands) throw new Error(`${run.name}: no command window in frames ${run.commands.join("-")}`);
    console.log(`  ${run.name}: the command window showed only once drawn (${commands} frames checked)`);
  }
  await run.after?.(page);
  const l = await layout(page);
  console.log(
    `  ${run.name}: ${((Date.now() - t0) / 1000).toFixed(0)} s; 3D at ${l?.[12] ?? "-"}x, side ${l?.[13] ?? "-"}, ${await memory(page)}; ${[...(page as unknown as { logs: Set<string> }).logs].join(" | ")}`,
  );
  return page;
}

/**
 * Enhanced: every pixel of the 3D screen has its line's master brightness in
 * what the GPU renderer reads with the 2D (gpu2d.c g_comp_c2), never one an
 * older frame left there: HD text's letters over the 3D take theirs from it,
 * and a fade's leftover once drew character creation's "Male" black.
 */
async function brightnessOfThisFrame(page: Page, what: string) {
  const bad = await page.evaluate(() => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    const c2 = new Uint32Array(m.HEAPU8.buffer, m._dqix_comp_c2(), 256 * 192);
    for (let y = 0; y < 192; y++)
      for (let x = 1; x < 256; x++)
        if ((c2[y * 256 + x] ?? 0) >>> 24 !== (c2[y * 256] ?? 0) >>> 24) return [x, y];
    return null;
  });
  if (bad) throw new Error(`${what}: the 3D screen's pixel ${bad.join(",")} has an older frame's brightness`);
}

/**
 * While the page shows the battle's command window (the first of dqix_hud's
 * rects in a battle), it isn't the bottom screen's pink backdrop: before the
 * game draws its commands there is nothing else there (layout.c hud_update).
 */
async function commandsDrawn(page: Page, what: string): Promise<boolean> {
  const rect = await page.evaluate(() => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    const hud = new Int32Array(m.HEAPU8.buffer, m._dqix_hud(), 9);
    return (hud[3] ?? -1) >= 0 && hud[4] ? [hud[5] ?? 0, hud[6] ?? 0, hud[7] ?? 0, hud[8] ?? 0] : null;
  });
  if (!rect) return false; // no battle, or no command window shown
  const dpr = await page.evaluate(() => devicePixelRatio);
  const [x = 0, y = 0, width = 0, height = 0] = rect.map((v) => v / dpr);
  const png = await page.screenshot({ clip: { x, y, width, height } });
  const pink = await page.evaluate(async (b64) => {
    const img = await createImageBitmap(await (await fetch(`data:image/png;base64,${b64}`)).blob());
    const g = new OffscreenCanvas(img.width, img.height).getContext("2d");
    if (!g) return 0;
    g.drawImage(img, 0, 0);
    const d = g.getImageData(0, 0, img.width, img.height).data;
    let n = 0;
    for (let i = 0; i < d.length; i += 4) {
      const [r = 0, gr = 0, b = 0] = [d[i], d[i + 1], d[i + 2]];
      if (r > gr + 60 && b > gr + 30) n++;
    }
    return n / (d.length / 4);
  }, png.toString("base64"));
  if (pink > 0.2)
    throw new Error(
      `${what}: the command window shows the pink backdrop (${(pink * 100).toFixed(0)}% of it)`,
    );
  return true;
}

/**
 * The window is black where the game is (the middle of it: the HUD's corners and the chat aside): the
 * game's black between two screens, not two black pages over the world they were opened from.
 */
async function blackWindow(page: Page, what: string) {
  await page.waitForTimeout(150); // (the page's HUD placed for this frame)
  const v = page.viewportSize() ?? { width: 0, height: 0 };
  const png = await page.screenshot({
    clip: { x: v.width * 0.2, y: v.height * 0.15, width: v.width * 0.6, height: v.height * 0.7 },
  });
  const lit = await page.evaluate(async (b64) => {
    const img = await createImageBitmap(await (await fetch(`data:image/png;base64,${b64}`)).blob());
    const g = new OffscreenCanvas(img.width, img.height).getContext("2d");
    if (!g) return 1;
    g.drawImage(img, 0, 0);
    const d = g.getImageData(0, 0, img.width, img.height).data;
    let n = 0;
    for (let i = 0; i < d.length; i += 4) if ((d[i] ?? 0) + (d[i + 1] ?? 0) + (d[i + 2] ?? 0) > 48) n++;
    return n / (d.length / 4);
  }, png.toString("base64"));
  if (lit > 0.01) throw new Error(`${what}: not black (${(lit * 100).toFixed(0)}% of the window lit)`);
}

/** The game's wasm memory, and (Chrome) the whole page's JS and wasm memory. */
async function memory(page: Page) {
  return page.evaluate(async () => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    const heap = m.HEAPU8.length;
    const p = performance as Performance & {
      measureUserAgentSpecificMemory?: () => Promise<{ bytes: number }>;
    };
    const all = p.measureUserAgentSpecificMemory ? (await p.measureUserAgentSpecificMemory()).bytes : 0;
    const mb = (n: number) => `${(n / 2 ** 20).toFixed(0)} MB`;
    return `wasm memory ${mb(heap)}${all ? `, page ${mb(all)}` : ""}`;
  });
}

/**
 * The display setting in the Controls panel (Controls.tsx): opened with the
 * chat box's ? button or the ? key, the mode picked, closed with Esc; then
 * it shows as the one on.
 */
async function setDisplay(page: Page, mode: "Classic" | "Enhanced", open: "button" | "key") {
  if (open === "button") await page.locator(".chat .help").click();
  else await page.keyboard.press("?");
  await page.locator(".controls").getByRole("button", { name: mode }).click();
  await page.waitForTimeout(500);
  const on = await page.locator(".controls button.on").first().innerText(); // (Display's: the Language row's comes after)
  await page.keyboard.press("Escape");
  if (on !== mode) throw new Error(`the display setting shows ${on}, not ${mode}`);
}

/**
 * Nothing of ours over the game's windows: every HUD part shown (not .off)
 * is clear of the rects the engine says the game's windows are at (web_gl.c
 * dqix_hud), but for one holding a question (hud-frame.ts). Not the chat: it
 * is always shown.
 */
async function clearOfWindows(page: Page, what: string) {
  const over = await page.evaluate(() => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    const v = new Int32Array(m.HEAPU8.buffer, m._dqix_hud(), 5 + 4 * 64);
    const rects = Array.from({ length: v[4] ?? 0 }, (_, i) => v.slice(5 + 4 * i, 9 + 4 * i));
    const dpr = devicePixelRatio;
    const parts = [...document.querySelectorAll<HTMLElement>(".hud-tl, .hud-tr > *")];
    return parts.flatMap((el) => {
      if (el.closest(".off") || el.hidden || el.querySelector("[data-urgent]") || !el.offsetWidth) return [];
      const b = el.getBoundingClientRect();
      const [x, y, w, h] = [b.x * dpr, b.y * dpr, b.width * dpr, b.height * dpr];
      const hit = rects.find(
        ([rx = 0, ry = 0, rw = 0, rh = 0]) => x < rx + rw && rx < x + w && y < ry + rh && ry < y + h,
      );
      return hit ? [`${el.className} over a window at ${[...hit].join(",")}`] : [];
    });
  });
  if (over.length) throw new Error(`${what}: ${over.join("; ")}`);
}

/**
 * At 720p: the Classic switch (the DS's own picture) and back, then the WebGL
 * context lost: software from then on. Taken while the game runs (not at a
 * set frame): pictures.ts leaves these two shots out.
 */
async function switches(page: Page) {
  // back from Equip to the field (B), the game running again: over the game's windows the HUD's switch makes way
  await page.evaluate(() => Object.assign(window, { __dqixPause: undefined }));
  for (let i = 0; i < 4; i++) {
    await page.keyboard.press("Escape");
    await page.waitForTimeout(700);
  }
  await setDisplay(page, "Classic", "button");
  /** Waits n more frames. */
  const later = async (n: number) => {
    const f = (await frameOf(page)) + n;
    while ((await frameOf(page)) < f) await page.waitForTimeout(20);
  };
  await later(30);
  if (await layout(page)) throw new Error("Classic: the engine still draws the canvas");
  await page.screenshot({ path: shotPath("720p", "classic") });
  await setDisplay(page, "Enhanced", "key");
  await later(30);
  if (!(await layout(page))) throw new Error("Enhanced again: the engine doesn't draw the canvas");
  await page.evaluate(() => {
    const gl = (document.getElementById("dqix-gl") as HTMLCanvasElement).getContext("webgl2");
    gl?.getExtension("WEBGL_lose_context")?.loseContext();
  });
  await later(60);
  if (await layout(page)) throw new Error("context lost: the engine still draws the canvas");
  await page.screenshot({ path: shotPath("720p", "context-lost") });
  console.log(`  Classic and back, and context loss: the game went on (frame ${await frameOf(page)})`);
}

/** Classic from the start with DQIX_CRC: every frame's screen checksum, for comparing with a native software build. */
async function classicCrc(out: string) {
  const ctx = await open("720p");
  const run = RUNS[0] as Run;
  const page = await start(ctx, { ...run, env: { DQIX_GL: "0", DQIX_CRC: "/crc.txt" } }, 3300);
  await untilFrame(page, 3300);
  const text = await page.evaluate(() => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    return new TextDecoder().decode(m.FS.readFile("/crc.txt"));
  });
  writeFileSync(out, text);
  console.log(`${text.split("\n").length - 1} frames' checksums to ${out}; Classic: ${await memory(page)}`);
  // Classic made no WebGL context: the first switch to Enhanced makes it (web_gl.c gl_start)
  await page.evaluate(() => Object.assign(window, { __dqixPause: undefined }));
  await setDisplay(page, "Enhanced", "key");
  await page.waitForTimeout(2000);
  if (!(await layout(page)))
    throw new Error("Enhanced after starting in Classic: the engine doesn't draw the canvas");
  console.log(`started in Classic, then Enhanced on the first switch: ${await memory(page)}`);
  await ctx.close();
}

if (opt["classic-crc"]) {
  await classicCrc(opt["classic-crc"]);
} else if (opt.only.includes(",")) {
  // One process per size: a second browser started from the same process after a game
  // session has twice never come up (Bun + Playwright), and this sidesteps it.
  const rest = process.argv.slice(2).filter((a, i, all) => a !== "--only" && all[i - 1] !== "--only");
  // A profile can only be open in one Chrome at a time. Run desktop and
  // phone together, each with its own player and its own screenshots.
  const sizes = opt.only.split(",");
  for (const size of sizes) profileDir(profileOf(size as Size));
  const group = (size: string) => (Number(process.env.E2E_JOBS) === 1 ? "" : profileOf(size as Size));
  await Promise.all(
    [...new Set(sizes.map(group))].map(async (key) => {
      for (const size of sizes.filter((s) => group(s) === key)) {
        const run = spawn("bun", [fileURLToPath(import.meta.url), ...rest, "--only", size], {
          stdio: "inherit",
          env: process.env,
        });
        const code = await new Promise<number>((done) => run.once("close", (c) => done(c ?? 1)));
        if (code) {
          console.log(`FAIL ${size}: exited ${code}`);
          process.exitCode = code;
          return;
        }
      }
    }),
  );
} else {
  const size = opt.only as Size;
  if (!(size in SIZES)) throw new Error(`unknown size ${size}`);
  console.log(`${BROWSER} ${size}`);
  const only = opt.runs?.split(",");
  const unknown = only?.filter((n) => !RUNS.some((r) => r.name === n));
  if (unknown?.length) throw new Error(`--runs: no run named ${unknown.join(", ")}`);
  const runs = size === "720p" ? RUNS.slice(0, 1) : RUNS.filter((r) => !only || only.includes(r.name));
  const ctx = await open(size);
  try {
    for (const run of runs) {
      const page = await play(ctx, size, run);
      if (size === "720p" && run === RUNS[0]) await switches(page);
      await page.close();
    }
  } finally {
    await ctx.close();
  }
}
