/**
 * Input lag: how long from a key going down (its KeyboardEvent's timeStamp)
 * to the game's picture answering it, in the real app at the DS's pace, to
 * compare before and after a change. Each scenario gets to its state unpaced
 * (`?fast`), then plays paced (`window.__dqixPaced`, engine.ts) as a player
 * would:
 *
 *   menu   the X menu open in the field: DOWN, UP, ... (Playwright's real key
 *          events, a tap of 60 ms), one every 1.1-1.4 s; a press answers when
 *          both DS screens show a picture not seen since the press before
 *          it answered (the cursor's own animation cycles in about 800 ms)
 *   name   a new character's name's keyboard: NAME typed at a fast typist's
 *          pace (TYPE_GAP_MS a key); each letter answers when the name's box
 *          shows its k-th new picture. Then Backspace as often, the same.
 *
 * The picture is the engine's (dqix_screen), sampled every animation frame:
 * the canvas shows the same frame (web_gl.c draws it in the same task), so
 * each lag can read up to a display frame long, the same way every run.
 *
 * Needs your ROM and a save standing in the Western Stornway field (never
 * committed): bun scripts/make-test-save.ts base.sav field.sav --place stornway-field.
 * Through e2e/run.ts (a stack of its own):
 *
 *   bun e2e/run.ts latency <rom.nds> <field.sav> [options]
 *
 *   --runs N       pages per scenario (default 3), each a fresh page of one kept profile
 *   --only NAMES   menu, name (comma-separated; default both)
 *   --label L      in the result's file name (e.g. before, after)
 *   --params Q     more URL params for the page (dev: the engine's environment), as a query string
 *
 * Fails when a typed key takes longer than NAME_MAX_FRAMES to show, or the
 * CHECK name typed in a burst comes out differently between runs (see its
 * picture: e2e/bench/latency-name-<label>.png).
 *
 * Prints each scenario's lags (median, p90, max, in ms and engine frames)
 * over all runs, and writes them to e2e/bench/latency-<date>-<commit>[-label].json
 * (gitignored). PREBUILT=1 loads scripts/build-engine-web.sh's engine.
 */
import { execFileSync } from "node:child_process";
import { mkdirSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { parseArgs } from "node:util";
import type { BrowserContext, Page } from "playwright-core";
import { APP, BOOT, DEV_PARAMS, dsScreens, PINNED_CLOCK, prepare, profiles, sleep } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    runs: { type: "string", default: "3" },
    only: { type: "string", default: "menu,name" },
    label: { type: "string" },
    params: { type: "string", default: "" },
  },
});
const [rom, field] = positionals;
if (!rom || !field) throw new Error("usage: bun e2e/run.ts latency <rom.nds> <field.sav> [options]");
const RUNS = Number(opt.runs);
const OUT = join(import.meta.dirname, "bench");
mkdirSync(OUT, { recursive: true });
const ONLY = opt.only.split(",");

/** The name typed, and how long between keys (a fast typist: about 100 words a minute). */
const NAME = "Mira";
const TYPE_GAP_MS = 120;
/**
 * Every key typed shows in the name's box within this many engine frames: a
 * letter takes the game about 8 (its key pressed 2 frames, let go 2, then
 * drawn), a capital a Shift's press more. Keys queued behind slower presses
 * took up to 29.
 */
const NAME_MAX_FRAMES = 15;
/** Typed in a burst after: a letter, a capital, a digit, an accent and a sign (each of the keyboard's pages). */
const CHECK = ["A", "b", "1", "é", "C", "!", "z"];
/** The pictures of the name's box once CHECK was typed: one, if every run typed it the same. */
const checked = new Set<string>();
/** Presses in the menu, and the picture before each that doesn't count as its answer. */
const MENU_PRESSES = 12;
const IDLE_MS = 1100;

/**
 * Before the app: every key down (capture, ahead of the app's own listeners)
 * and, every animation frame, the engine's frame and a hash of the picture
 * (both screens, and the name's box), while window.__lag.on.
 */
const PROBE = () => {
  type Sample = { t: number; f: number; all: number; box: number };
  const lag = { on: false, keys: [] as { t: number; code: string }[], samples: [] as Sample[] };
  Object.assign(window, { __lag: lag });
  addEventListener("keydown", (e) => lag.on && !e.repeat && lag.keys.push({ t: e.timeStamp, code: e.code }), {
    capture: true,
  });
  const hash = (px: Uint32Array, x0: number, x1: number, y0: number, y1: number) => {
    let h = 0x811c9dc5;
    for (let y = y0; y < y1; y++)
      for (let x = x0; x < x1; x++) h = Math.imul(h ^ (px[y * 256 + x] ?? 0), 0x01000193);
    return h >>> 0;
  };
  const loop = () => {
    const m = window.__dqix?.module;
    if (m && lag.on) {
      const at = m._dqix_screen() >> 2;
      const px = m.HEAPU32.subarray(at, at + 256 * 384);
      lag.samples.push({
        t: performance.now(),
        f: m.HEAPU32[m._dqix_frame() >> 2] ?? 0,
        all: hash(px, 0, 256, 0, 384),
        // the name's box on the touch screen (the bottom half): "Mira****"
        box: hash(px, 72, 184, 192 + 30, 192 + 50),
      });
    }
    requestAnimationFrame(loop);
  };
  requestAnimationFrame(loop);
};
type Probe = {
  on: boolean;
  keys: { t: number; code: string }[];
  samples: { t: number; f: number; all: number; box: number }[];
};
declare global {
  interface Window {
    /** PROBE's keys and pictures (this script's own, not the app's). */
    __lag?: Probe;
  }
}
/** The probe's record so far. */
const probe = async (page: Page) => {
  const p = await page.evaluate(() => window.__lag);
  if (!p) throw new Error("no window.__lag: PROBE didn't run");
  return p;
};

/** Opens the app unpaced to engine frame `at`, holds there, then lets it run at the DS's pace. */
async function openAt(ctx: BrowserContext, save: string | null, input: string, at: number): Promise<Page> {
  const page = await ctx.newPage();
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  const q = new URLSearchParams({
    DQIX_INPUT: input,
    ...PINNED_CLOCK,
    fast: "1",
    ...DEV_PARAMS,
    ...Object.fromEntries(new URLSearchParams(opt.params)),
  });
  q.set("hero", await prepare(page, save));
  await page.addInitScript((f) => Object.assign(window, { __dqixPause: f }), at);
  await page.addInitScript(PROBE);
  await page.goto(`${APP}?${q}`);
  await page.locator('input[type="file"]').setInputFiles(rom as string);
  await page.waitForFunction(
    (f) => {
      const m = window.__dqix?.module;
      return !!m && (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) >= f;
    },
    at,
    { polling: 200, timeout: 900_000 },
  );
  await page.evaluate(() => Object.assign(window, { __dqixPaced: true, __dqixPause: undefined }));
  await sleep(1500); // (settled at the DS's pace)
  return page;
}

type Lag = { ms: number; frames: number };

/** The menu: DOWN, UP, ... and when the picture first answers each. */
async function menu(ctx: BrowserContext): Promise<Lag[]> {
  // the X menu opens at 3100 (as e2e/bench.ts's menu)
  const page = await openAt(ctx, field as string, `${BOOT};3100:X:5`, 3300);
  await page.evaluate(() => window.__lag && (window.__lag.on = true));
  await sleep(IDLE_MS);
  for (let i = 0; i < MENU_PRESSES; i++) {
    const key = i % 2 ? "ArrowUp" : "ArrowDown";
    await page.keyboard.down(key);
    await sleep(60);
    await page.keyboard.up(key);
    await sleep(IDLE_MS + ((i * 137) % 300)); // (lands at every phase of the display's frame)
  }
  const { keys, samples } = await probe(page);
  await page.close();
  // (the cursor's animation cycles through its pictures in about 800 ms: a press answers with one
  // not seen since the last press answered)
  let since = 0;
  return keys.map((k) => {
    const before = new Set(samples.filter((s) => s.t <= k.t && s.t >= since).map((s) => s.all));
    const at = samples.filter((s) => s.t <= k.t).at(-1);
    const answer = samples.find((s) => s.t > k.t && !before.has(s.all));
    if (!answer || !at) throw new Error(`menu: no answer to the ${k.code} at ${k.t.toFixed(0)} ms`);
    since = answer.t;
    return { ms: answer.t - k.t, frames: answer.f - at.f };
  });
}

/**
 * A new game from power-on to its name's keyboard (e2e/layout.ts's NEW_GAME,
 * up to the name): the title, Create a new adventure log, character creation
 * (each tab's first choice), then the name's keyboard shows by frame 4960.
 */
const NEW_GAME = [
  "3000:START:10;3300:touch=80,22:6;3360:touch=80,22:6;3750:DOWN:8;3850:DOWN:8;3950:A:8",
  ...Array.from({ length: 6 }, (_, i) => {
    const f = 4050 + 120 * i;
    return `${f}:RIGHT:6;${f + 30}:LEFT:6;${f + 60}:A:8`;
  }),
].join(";");

/** The name: NAME typed, then as many Backspaces; when the name's box shows each change. */
async function name(ctx: BrowserContext): Promise<Lag[]> {
  const page = await openAt(ctx, null, NEW_GAME, 5000);
  await page.evaluate(() => window.__lag && (window.__lag.on = true));
  await sleep(500);
  const typeAll = async (keys: string[]) => {
    for (const k of keys) {
      await page.keyboard.down(k);
      await sleep(40);
      await page.keyboard.up(k);
      await sleep(TYPE_GAP_MS - 40);
    }
    await sleep(2500); // (every key pressed on the game's keyboard)
  };
  await typeAll([...NAME]);
  await typeAll(Array.from(NAME, () => "Backspace"));
  const { keys, samples } = await probe(page);
  // then CHECK in a burst (every page of the game's keyboard, both cases): the name it came out as
  await page.evaluate(() => window.__lag && (window.__lag.on = false));
  for (const k of CHECK)
    if (k === "é")
      // (no such key on Playwright's US keyboard: as a French keyboard's comes)
      await page.evaluate(() => dispatchEvent(new KeyboardEvent("keydown", { key: "é", code: "Digit2" })));
    else await page.keyboard.press(k, { delay: 20 });
  await sleep(5000);
  await dsScreens(page, join(OUT, `latency-name-${opt.label ?? "last"}.png`));
  checked.add(
    await page.evaluate(() => {
      const m = window.__dqix?.module;
      if (!m) return "";
      const at = (m._dqix_screen() >> 2) + 192 * 256;
      return [...m.HEAPU32.subarray(at + 30 * 256, at + 50 * 256)].join(",");
    }),
  );
  await page.close();
  // each key's answer: the box's next new picture after the one before it answered
  const lags: Lag[] = [];
  let prev = samples.filter((s) => s.t <= (keys[0]?.t ?? 0)).at(-1);
  for (const k of keys) {
    const at = samples.filter((s) => s.t <= k.t).at(-1);
    const from = Math.max(k.t, prev?.t ?? 0);
    const answer = samples.find((s) => s.t > from && s.box !== prev?.box);
    if (!answer || !at) throw new Error(`name: no answer to key ${lags.length + 1} (${k.code})`);
    prev = answer;
    lags.push({ ms: answer.t - k.t, frames: answer.f - at.f });
  }
  return lags;
}

const pct = (xs: number[], p: number) => {
  const s = [...xs].sort((a, b) => a - b);
  return s[Math.min(s.length - 1, Math.floor(p * s.length))] ?? 0;
};
const summary = (lags: Lag[]) => ({
  n: lags.length,
  medianMs: pct(
    lags.map((l) => l.ms),
    0.5,
  ),
  p90Ms: pct(
    lags.map((l) => l.ms),
    0.9,
  ),
  maxMs: Math.max(...lags.map((l) => l.ms)),
  medianFrames: pct(
    lags.map((l) => l.frames),
    0.5,
  ),
  maxFrames: Math.max(...lags.map((l) => l.frames)),
});

const browser = profiles();
const ctx = await browser.context("latency", { width: 1920, height: 1080 });
const failures: string[] = [];
const result: Record<string, { summary: ReturnType<typeof summary>; runs: Lag[][] }> = {};
try {
  for (const [scenario, play] of [
    ["menu", menu],
    ["name", name],
  ] as const) {
    if (!ONLY.includes(scenario)) continue;
    const runs: Lag[][] = [];
    for (let r = 0; r < RUNS; r++) {
      const lags = await play(ctx);
      runs.push(lags);
      console.log(
        `${scenario} run ${r + 1}: ${lags.map((l) => `${l.ms.toFixed(0)}ms/${l.frames}f`).join(" ")}`,
      );
    }
    const s = summary(runs.flat());
    result[scenario] = { summary: s, runs };
    console.log(
      `${scenario}: median ${s.medianMs.toFixed(0)} ms (${s.medianFrames} frames), p90 ${s.p90Ms.toFixed(0)} ms, max ${s.maxMs.toFixed(0)} ms (${s.maxFrames} frames), ${s.n} presses`,
    );
    if (scenario === "name" && s.maxFrames > NAME_MAX_FRAMES)
      failures.push(
        `name: a key showed ${s.maxFrames} frames after it was typed (at most ${NAME_MAX_FRAMES})`,
      );
  }
} finally {
  await browser.close();
}
if (checked.size) {
  const { createHash } = await import("node:crypto");
  const ids = [...checked].map((c) => createHash("sha1").update(c).digest("hex").slice(0, 10));
  console.log(
    `name: ${CHECK.join("")} came out as ${ids.join(", ")} (one picture: every run typed it alike)`,
  );
  Object.assign(result, { checked: ids });
  if (checked.size > 1) failures.push(`name: ${CHECK.join("")} came out differently in different runs`);
}
const commit = execFileSync("git", ["rev-parse", "--short", "HEAD"]).toString().trim();
const file = join(
  OUT,
  `latency-${new Date().toISOString().slice(0, 16).replace(/[:T]/g, "-")}-${commit}${opt.label ? `-${opt.label}` : ""}.json`,
);
writeFileSync(file, JSON.stringify(result, null, 2));
console.log(`-> ${file}`);
if (failures.length) throw new Error(failures.join("; "));
