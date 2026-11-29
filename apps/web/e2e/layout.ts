/**
 * Screenshots of the game in Enhanced (the engine's GPU renderer on WebGL2,
 * Dynamic Widescreen, engine/runtime/web_gl.c) in the real app, at desktop
 * and phone sizes, to compare by eye: the field, the X menu, Equip (opened by
 * touching it where the moved menu shows it), dialogue, a battle's commands
 * and its messages, and a cutscene. Then, at 1280x720: the Classic switch,
 * and the WebGL context lost (the game goes on in software).
 *
 * Needs your ROM and three saves (never committed): one standing in the
 * Quester's Rest lobby (qr-adenine.sav), one in the field just outside a
 * town (field.sav: walking up and left meets a monster), and one in the
 * Quester's Rest before Pavo is met (visit-qr-party1-A.sav: his first scene).
 * One kept browser profile for desktop sizes and one for phones
 * (~/.cache/dqix-mmo-e2e/layout-*, as player.ts's; PREBUILT=1 skips the
 * in-tab build). With `bun run dev`:
 *
 *   bun e2e/layout.ts <rom.nds> <qr.sav> <field.sav> <pavo.sav> [options]
 *
 *   --browser B       chrome (default) or webkit
 *   --only SIZES      some of: 1080p,720p,phone,phone-portrait (default: all)
 *   --classic-crc F   instead: the QR run in Classic, every frame's screen
 *                     checksum (DQIX_CRC) to F, to compare with a native
 *                     software build's (engine/docs/TECHNICAL.md)
 *
 * Screenshots: e2e/layout-<browser>-<size>-<state>.png. APP= for another site.
 */
import { writeFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { parseArgs } from "node:util";
import { type BrowserContext, chromium, type Page, webkit } from "playwright-core";
import { APP, DEV_PARAMS, prepare } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    browser: { type: "string", default: "chrome" },
    only: { type: "string", default: "1080p,720p,phone,phone-portrait" },
    "classic-crc": { type: "string" },
  },
});
const [rom, qrSave, fieldSave, pavoSave] = positionals;
if (!rom || !qrSave || !fieldSave || !pavoSave)
  throw new Error("usage: bun e2e/layout.ts <rom.nds> <qr.sav> <field.sav> <pavo.sav> [options]");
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

/** Scripted presses from the title screen into the field (player.ts). */
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";
/** Out of town: walk up, then left, then keep stepping until a monster appears, then Fight with A. */
const FIGHT = [
  BOOT,
  "2600:UP:400;3000:LEFT:300",
  ...Array.from({ length: 41 }, (_, i) => {
    const f = 3600 + 40 * i;
    return `${f}:UP:4;${f + 10}:DOWN:4;${f + 20}:A:6`;
  }),
].join(";");

/**
 * A touch: on a window the engine moved right (`moved`: its DS point), at
 * a point of the wide 3D picture (`wide`: its canvas units, DS pixels from
 * its left edge), or on the battle's command window, docked at the bottom
 * (`command`: a point of it, as fractions of its width and height).
 */
type Tap =
  | { moved: [x: number, y: number] }
  | { wide: [x: number, y: number] }
  | { command: [x: number, y: number] };
/** One page: a save, scripted presses, and screenshots and taps at frames. */
interface Run {
  save: string;
  input: string;
  shots: Record<number, string>;
  taps?: Record<number, Tap>;
  env?: Record<string, string>;
  /** With each screenshot: log the HUD's party cards, and save both DS screens as the game drew them (-ds.png: its own panels). */
  cards?: boolean;
}
const RUNS: Run[] = [
  {
    // the X menu moves right; Equip is touched where it shows (DS (34, 33), moved), twice: picked, then opened
    save: qrSave,
    input: `${BOOT};2600:X:5;3050:A:5`,
    shots: { 2500: "field", 2700: "xmenu", 3000: "equip-who", 3250: "equip" },
    taps: { 2800: { moved: [34, 33] }, 2880: { moved: [34, 33] } },
  },
  {
    save: qrSave,
    input: `${BOOT};2600:UP:40;2700:A:5;2900:A:5`,
    shots: { 2800: "dialogue", 3000: "dialogue2" },
  },
  {
    // "Fight" touched on the command window (docked at the bottom in the middle): its commands open
    save: fieldSave,
    input: FIGHT,
    shots: {
      3500: "battle",
      3580: "battle-touched",
      3800: "battle-message",
      4400: "battle-turn2",
      5000: "battle-turn3",
      5600: "battle-turn4",
    },
    taps: { 3505: { command: [0.35, 0.2] } },
    cards: true,
  },
  {
    // a submenu across the panels: Fight's list, then Spells and its list (the same battle)
    save: fieldSave,
    input: `${BOOT};2600:UP:400;3000:LEFT:300;3620:A:6;3700:DOWN:4;3760:A:6`,
    shots: { 3680: "battle-fight", 3880: "battle-spells" },
  },
  {
    // Classic, a battle: Heal cast (2 MP), to compare the party cards (RAM) with the game's own panels
    save: fieldSave,
    input: `${BOOT};2600:UP:400;3000:LEFT:300;3620:A:6;3700:DOWN:4;3760:A:6;3850:A:6;3950:A:6;4700:A:6;4800:A:6;4900:A:6`,
    shots: {
      3500: "classic-battle",
      4600: "classic-heal",
      5300: "classic-heal2",
      5700: "classic-heal3",
      6100: "classic-heal4",
    },
    env: { DQIX_GL: "0" },
    cards: true,
  },
  // Pavo's first scene: he comes over, the camera moves, he talks
  {
    save: pavoSave,
    input: `${BOOT};2600:RIGHT:50;2700:UP:30;2800:A:5`,
    shots: { 3000: "cutscene", 3400: "cutscene2", 4000: "cutscene3" },
  },
];

/** A profile per browser, desktop or phone, kept between runs (the game is built once per profile). */
async function open(size: Size): Promise<BrowserContext> {
  const profiles = process.env.E2E_PROFILES ?? join(homedir(), ".cache", "dqix-mmo-e2e");
  const dir = join(profiles, `layout-${BROWSER}-${size.startsWith("phone") ? "phone" : "desktop"}`);
  const s = SIZES[size];
  if (BROWSER === "webkit") return webkit.launchPersistentContext(dir, { headless: true, ...s });
  return chromium.launchPersistentContext(dir, { channel: "chrome", headless: true, ...s });
}

const frameOf = (page: Page) =>
  page.evaluate(() => {
    const m = (window as unknown as { __dqix?: { module: { HEAPU32: Uint32Array; _dqix_frame(): number } } })
      .__dqix?.module;
    return m ? (m.HEAPU32[m._dqix_frame() >> 2] ?? 0) : -1;
  });
async function untilFrame(page: Page, f: number) {
  for (const t0 = Date.now(); (await frameOf(page)) < f; await page.waitForTimeout(50))
    if (Date.now() - t0 > 900_000) throw new Error(`frame ${f} never came`);
}

/** The engine's layout this frame (web_gl.c dqix_gl_layout): the bottom screen's rect and `side`, or null in Classic. */
const layout = (page: Page) =>
  page.evaluate(() => {
    const m = (
      window as unknown as {
        __dqix?: { module: { HEAPU8: Uint8Array; _dqix_gl_layout(): number } };
      }
    ).__dqix?.module;
    const at = m?._dqix_gl_layout();
    return m && at ? [...new Float32Array(m.HEAPU8.buffer, at, 14)] : null;
  });

/** Touches where `t` shows (page pixels, from the layout), as a mouse press. */
async function tap(page: Page, t: Tap) {
  const l = await layout(page);
  if (!l) throw new Error("tap: not Enhanced");
  const side = l[13] ?? 0;
  const dpr = await page.evaluate(() => devicePixelRatio);
  let px: number;
  let py: number;
  if ("command" in t) {
    // the first of the engine's keep-clear rects in a battle is the command window (web_gl.c dqix_hud)
    const r = await page.evaluate(() => {
      const m = (window as unknown as { __dqix: { module: { HEAPU8: Uint8Array; _dqix_hud(): number } } })
        .__dqix.module;
      const v = new Int32Array(m.HEAPU8.buffer, m._dqix_hud(), 9);
      return v[4] ? [v[5] ?? 0, v[6] ?? 0, v[7] ?? 0, v[8] ?? 0] : null;
    });
    if (!r) throw new Error("tap: no command window");
    const [x = 0, y = 0, w = 0, h = 0] = r;
    px = x + t.command[0] * w;
    py = y + t.command[1] * h;
  } else if ("moved" in t) {
    // the bottom screen; the window is `side` DS pixels right of where the game has it
    const [bx = 0, by = 0, bw = 0, bh = 0, off = 0, cols = 256] = l.slice(6, 12);
    px = bx + (t.moved[0] + 2 * side - off) * (bw / cols);
    py = by + t.moved[1] * (bh / 192);
  } else {
    // the wider of the two screens: the 3D picture, `cols` canvas units across
    const big = (l[2] ?? 0) >= (l[8] ?? 0) ? 0 : 6;
    const [x = 0, y = 0, w = 0, h = 0, , cols = 256] = l.slice(big, big + 6);
    px = x + t.wide[0] * (w / cols);
    py = y + t.wide[1] * (h / 192);
  }
  await page.mouse.move(px / dpr, py / dpr);
  await page.mouse.down();
  await page.waitForTimeout(120);
  await page.mouse.up();
}

/** Opens the game with the run's save and presses (player.ts prepare), until its first frame. */
async function start(ctx: BrowserContext, run: Run): Promise<Page> {
  const page = await ctx.newPage();
  const logs = new Set<string>();
  page.on("console", (m) => {
    if (/WebGL|GL renderer|3D at|HD text|context/i.test(m.text())) logs.add(m.text());
  });
  page.on("pageerror", (e) => console.log("pageerror:", e.message));
  const q = new URLSearchParams({ DQIX_INPUT: run.input, DQIX_RTC: "1760000000", ...DEV_PARAMS, ...run.env });
  const t0 = Date.now();
  await prepare(page, run.save);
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

/** Both DS screens as the game drew them this frame (dqix_screen, 256x384), to a PNG. */
async function dsScreens(page: Page, path: string) {
  const url = await page.evaluate(() => {
    const m = (window as unknown as { __dqix: { module: { HEAPU32: Uint32Array; _dqix_screen(): number } } })
      .__dqix.module;
    const px = m.HEAPU32.subarray(m._dqix_screen() >> 2, (m._dqix_screen() >> 2) + 256 * 384);
    const img = new ImageData(256, 384);
    const out = new Uint32Array(img.data.buffer);
    for (let i = 0; i < px.length; i++) {
      const p = px[i] ?? 0;
      out[i] = 0xff000000 | ((p & 0xff) << 16) | (p & 0xff00) | ((p >> 16) & 0xff);
    }
    const c = document.createElement("canvas");
    c.width = 256;
    c.height = 384;
    c.getContext("2d")?.putImageData(img, 0, 0);
    return c.toDataURL("image/png");
  });
  writeFileSync(path, Buffer.from(url.split(",")[1] ?? "", "base64"));
}

const shotPath = (size: string, name: string) => `e2e/layout-${BROWSER}-${size}-${name}.png`;

async function play(ctx: BrowserContext, size: Size, run: Run) {
  const page = await start(ctx, run);
  const events = [
    ...Object.entries(run.shots).map(([f, name]) => ({ f: +f, name, tap: null })),
    ...Object.entries(run.taps ?? {}).map(([f, tap]) => ({ f: +f, name: "", tap })),
  ].sort((a, b) => a.f - b.f);
  for (const e of events) {
    await untilFrame(page, e.f);
    if (e.tap) await tap(page, e.tap);
    else {
      await page.screenshot({ path: shotPath(size, e.name) });
      console.log(`  ${shotPath(size, e.name)}`);
      if (run.cards) {
        await dsScreens(page, shotPath(size, `${e.name}-ds`));
      }
      console.log(
        `    cards: ${(await page.locator(".pc").allInnerTexts()).map((t) => t.replace(/\s+/g, " ")).join(" | ")}`,
      );
    }
  }
  const l = await layout(page);
  console.log(
    `  3D at ${l?.[12] ?? "-"}x, side ${l?.[13] ?? "-"}, ${await memory(page)}; ${[...(page as unknown as { logs: Set<string> }).logs].join(" | ")}`,
  );
  return page;
}

/** The game's wasm memory, and (Chrome) the whole page's JS and wasm memory. */
async function memory(page: Page) {
  return page.evaluate(async () => {
    const heap = (window as unknown as { __dqix: { module: { HEAPU8: Uint8Array } } }).__dqix.module.HEAPU8
      .length;
    const p = performance as Performance & {
      measureUserAgentSpecificMemory?: () => Promise<{ bytes: number }>;
    };
    const all = p.measureUserAgentSpecificMemory ? (await p.measureUserAgentSpecificMemory()).bytes : 0;
    const mb = (n: number) => `${(n / 2 ** 20).toFixed(0)} MB`;
    return `wasm memory ${mb(heap)}${all ? `, page ${mb(all)}` : ""}`;
  });
}

/** At 720p: the Classic switch (the DS's own picture) and back, then the WebGL context lost: software from then on. */
async function switches(page: Page) {
  // back from Equip to the field (B): over the game's windows the HUD's switch makes way
  for (let i = 0; i < 4; i++) {
    await page.keyboard.press("Escape");
    await page.waitForTimeout(700);
  }
  const button = page.getByRole("button", { name: "Enhanced" });
  await button.click();
  /** Waits n more frames. */
  const later = async (n: number) => untilFrame(page, (await frameOf(page)) + n);
  await later(30);
  if (await layout(page)) throw new Error("Classic: the engine still draws the canvas");
  await page.screenshot({ path: shotPath("720p", "classic") });
  await page.getByRole("button", { name: "Classic" }).click();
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
  const page = await start(ctx, { ...run, env: { DQIX_GL: "0", DQIX_CRC: "/crc.txt" } });
  await untilFrame(page, 3300);
  const text = await page.evaluate(() => {
    const m = (window as unknown as { __dqix: { module: { FS: { readFile(p: string): Uint8Array } } } })
      .__dqix.module;
    return new TextDecoder().decode(m.FS.readFile("/crc.txt"));
  });
  writeFileSync(out, text);
  console.log(`${text.split("\n").length - 1} frames' checksums to ${out}; Classic: ${await memory(page)}`);
  // Classic made no WebGL context: the first switch to Enhanced makes it (web_gl.c gl_start)
  await page.getByRole("button", { name: "Classic" }).click();
  await untilFrame(page, (await frameOf(page)) + 60);
  if (!(await layout(page)))
    throw new Error("Enhanced after starting in Classic: the engine doesn't draw the canvas");
  await page.getByRole("button", { name: "Enhanced" }).waitFor({ timeout: 5000 });
  console.log(`started in Classic, then Enhanced on the first switch: ${await memory(page)}`);
  await ctx.close();
}

if (opt["classic-crc"]) {
  await classicCrc(opt["classic-crc"]);
} else if (opt.only.includes(",")) {
  // One process per size: a second browser started from the same process after a game
  // session has twice never come up (Bun + Playwright), and this sidesteps it.
  const rest = process.argv.slice(2).filter((a, i, all) => a !== "--only" && all[i - 1] !== "--only");
  for (const size of opt.only.split(",")) {
    const run = Bun.spawnSync(["bun", import.meta.path, ...rest, "--only", size], {
      stdio: ["inherit", "inherit", "inherit"],
    });
    if (run.exitCode) process.exit(run.exitCode);
  }
} else {
  const size = opt.only as Size;
  if (!(size in SIZES)) throw new Error(`unknown size ${size}`);
  console.log(`${BROWSER} ${size}`);
  const ctx = await open(size);
  try {
    for (const run of RUNS) {
      const page = await play(ctx, size, run);
      if (size === "720p" && run === RUNS[0]) await switches(page);
      await page.close();
    }
  } finally {
    await ctx.close();
  }
}
