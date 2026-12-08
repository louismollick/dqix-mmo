/**
 * Enhanced skips drawing a frame whose picture is the last one's, and a
 * frame where only the 3D changed leaves the 2D's textures as they were
 * (engine/runtime/gl_same.c): the canvas keeps showing it. Catches the bug
 * that skip can have and no picture comparison of single frames would: an
 * input of the picture it doesn't watch, so a frame that should change keeps
 * the old picture or an old layer of it (a menu opening a frame late, a
 * stale window). With DQIX_GLSAME_CHECK=1 the engine draws every frame
 * whole, uploads and all, but says which it would have skipped (and so would
 * have left its 2D as it was); this script steps the game a frame at a time
 * (`?fast`, `__dqixPause`) through bench.ts's script (the field, the X menu
 * opening and closing, walking, a battle starting) and checks each of those
 * frames looks exactly as the one before it on the canvas (the GPU canvas
 * alone, the page's own HUD hidden). Fails on any difference, or if no frame
 * would have been skipped.
 *
 * Needs your ROM and a save standing in the Western Stornway field (never
 * committed): bun scripts/make-test-save.ts base.sav field.sav --place stornway-field.
 *
 *   bun e2e/run.ts same-picture <rom.nds> <field.sav> [--size phone|1080p]
 *
 * PREBUILT=1 loads scripts/build-engine-web.sh's engine.
 */
import { createHash } from "node:crypto";
import { parseArgs } from "node:util";
import { APP, BOOT, DEV_PARAMS, PINNED_CLOCK, prepare, profiles } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: { size: { type: "string", default: "phone" } },
});
const [rom, field] = positionals;
if (!rom || !field)
  throw new Error("usage: bun e2e/run.ts same-picture <rom.nds> <field.sav> [--size phone|1080p]");
const SIZES = {
  phone: {
    viewport: { width: 844, height: 390 },
    more: {
      deviceScaleFactor: 3,
      userAgent:
        "Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.0 Mobile/15E148 Safari/604.1",
    },
  },
  "1080p": { viewport: { width: 1920, height: 1080 }, more: { deviceScaleFactor: 1 } },
} as const;
if (opt.size !== "phone" && opt.size !== "1080p") throw new Error("--size phone or 1080p");
const size = SIZES[opt.size];

/** bench.ts's script: into the field, the X menu opened and closed, right and left, then up into a battle. */
const INPUT = [BOOT, "3100:X:5;3900:B:5", "4000:RIGHT:60@120*6;4060:LEFT:60@120*6", "4800:UP:400"].join(";");
/** The engine frames stepped through, a frame at a time. */
const SPANS: [string, number, number][] = [
  ["field", 2400, 2460],
  ["menu opens", 3095, 3200],
  ["menu closes", 3895, 3960],
  ["walk", 4000, 4080],
  ["battle starts", 5200, 5330],
];

const browser = profiles(["--mute-audio"]);
const ctx = await browser.context("same-picture", size.viewport, size.more);
let failed = 0;
let checked = 0;
try {
  await ctx.addInitScript(() => localStorage.setItem("dqix.display", "enhanced"));
  const page = ctx.pages()[0] ?? (await ctx.newPage());
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  const first = SPANS[0]?.[1] ?? 0;
  await page.addInitScript((f) => Object.assign(window, { __dqixPause: f }), first);
  const q = new URLSearchParams({
    DQIX_INPUT: INPUT,
    ...PINNED_CLOCK,
    ...DEV_PARAMS,
    fast: "1",
    DQIX_BOOTSKIP: "1",
    DQIX_GLSAME_CHECK: "1",
  });
  q.set("hero", await prepare(page, field as string));
  await page.goto(`${APP}?${q}`);
  await page.locator('input[type="file"]').setInputFiles(rom as string);
  const frame = () =>
    page.evaluate(() => {
      const m = window.__dqix?.module;
      return m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1;
    });
  /** Runs the game to engine frame f and holds it there (devFast in engine.ts). */
  const to = async (f: number) => {
    await page.evaluate((f) => Object.assign(window, { __dqixPause: f }), f);
    await page.waitForFunction(
      (f) => {
        const m = window.__dqix?.module;
        return !!m && (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) >= f;
      },
      f,
      { polling: 16, timeout: 900_000 },
    );
  };
  await to(first);
  // the GPU canvas alone: the page's HUD and nameplates hidden
  await page.addStyleTag({
    content: "body * { visibility: hidden !important } #dqix-gl { visibility: visible !important }",
  });
  const gl = page.locator("#dqix-gl");
  const shot = async () =>
    createHash("sha256")
      .update(await gl.screenshot())
      .digest("hex");
  for (const [name, from, until] of SPANS) {
    await to(from);
    let last = await shot();
    let would = 0;
    let bad = 0;
    for (let f = from + 1; f <= until; f++) {
      await to(f);
      if ((await frame()) !== f)
        throw new Error(`${name}: wanted frame ${f}, the game is at ${await frame()}`);
      const skip = await page.evaluate(() => window.__dqix?.module?._dqix_gl_would_skip() ?? 0);
      const now = await shot();
      if (skip) {
        would++;
        if (now !== last) {
          bad++;
          console.log(`  ${name}: frame ${f} would have kept frame ${f - 1}'s picture, but it differs`);
        }
      }
      last = now;
    }
    console.log(
      `${name} (frames ${from}-${until}): ${would} would have been skipped, ${bad} of them wrongly`,
    );
    checked += would;
    failed += bad;
  }
} finally {
  await browser.close();
}
if (!checked) throw new Error("no frame would have been skipped: is gl_same.c on?");
if (failed) {
  console.log(`FAIL: ${failed} of ${checked} skipped frames would have shown a stale picture`);
  process.exit(1);
}
console.log(`OK: ${checked} frames would have been skipped, each the same picture as the one before`);
