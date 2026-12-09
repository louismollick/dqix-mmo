/**
 * Runs the game (the engine built from the player's ROM, see
 * game/build.ts) on this page and gives the rest of the client
 * a per-frame window into it.
 *
 * The engine is an Emscripten module whose game threads are JSPI coroutines,
 * so it runs on the main thread and suspends once per frame in
 * `Module.webFrame`, where we draw, feed input and run `onFrame`.
 */

import { logFrame, publishFrameLog } from "../dev";
import { batterySaver } from "../saver";
import { type RomReader, romFromFile } from "./rom-reader";

/** The parts of the Emscripten module we use (engine/runtime/web_export.c). */
export interface DqixModule {
  HEAPU8: Uint8Array;
  HEAPU16: Uint16Array;
  HEAPU32: Uint32Array;
  FS: {
    mkdirTree(path: string): void;
    /** canOwn: the file system keeps `data` as the file's bytes instead of a copy of them. */
    writeFile(path: string, data: Uint8Array, opts?: { canOwn?: boolean }): void;
    readFile(path: string): Uint8Array;
    analyzePath(path: string): { exists: boolean };
  };
  ENV: Record<string, string>;
  /** Canvases the engine finds by selector: a Worker's OffscreenCanvas ("#dqix-gl"). */
  specialHTMLTargets: Record<string, OffscreenCanvas>;
  callMain(args: string[]): void;
  _dqix_screen(): number;
  /** The engine's frame count (a u32 there). */
  _dqix_frame(): number;
  _dqix_keys(): number;
  _dqix_audio(): number;
  _dqix_audio_frames(): number;
  _dqix_set_touch(down: number, x: number, y: number): void;
  /** A character typed on a new character's name's keyboard: a code point, 8 back, 10 OK (engine/runtime/name_keys.c). */
  _dqix_type(c: number): void;
  /** Auto-save (engine/runtime/autosave.c): a quick save as soon as the player is free to walk, and how many were written. */
  _dqix_quick_save(): void;
  _dqix_quick_saves(): number;
  /** Asked-for quick saves that couldn't be made (refused, or the game's serializer failed). */
  _dqix_quick_saves_failed(): number;
  _dqix_set_sticks(lx: number, ly: number, rx: number): void;
  /** The journal (engine/runtime/journal.c, with DQIX_JOURNAL=1): what was recorded since the last take, its length; its bytes are at _dqix_journal_taken() until the next. */
  _dqix_journal_take(): number;
  _dqix_journal_taken(): number;
  /** Where the Hero is drawn: 4 int32s (on, x, above the head y, the feet y) in the 256x384 picture (ghost.h g_hero_box). */
  _dqix_hero_box(): number;
  /** A 64 KB save put in the running game as if on the card at power-on: 1, or 0 once START was pressed on the title (card.c backup_insert). */
  _dqix_set_save(ptr: number, size: number): number;
  _dqix_ram(): number;
  _dqix_canvass_card(out: number, map: number): number;
  _dqix_canvass_inject(card: number): number;
  _dqix_in_questers_rest(): number;
  _dqix_player_id(): number;
  /** The Hero (a GhostHero, engine/runtime/ghost.h), or 0 when there is none. */
  _dqix_hero(): number;
  /** The Ghost table (GHOST_MAX Ghost slots) the page fills each frame. */
  _dqix_ghosts(): number;
  /** The engine's struct offsets (game/structs.ts). */
  _dqix_structs(): number;
  /** Enhanced: where each screen is on the GPU canvas and what the window shows (LAYOUT floats, engine/runtime/web_gl.c), or 0 when the page draws them. */
  _dqix_gl_layout(): number;
  /** Enhanced: the mouse at canvas pixels, mapped to the touch screen by the engine's layout; 0 when the page maps it. */
  _dqix_set_pointer(down: number, x: number, y: number): number;
  /** Classic (0) or Enhanced (1); returns 1 if Enhanced is on after it (it needs WebGL2). */
  _dqix_set_enhanced(on: number): number;
  /** Enhanced: 1 if this frame drew the canvas, 0 if it still shows the last frame's picture, the same (engine/runtime/gl_same.h: nothing to read from it then); 1 in Classic. */
  _dqix_gl_presented(): number;
  /** With DQIX_GLSAME_CHECK=1 (e2e/same-picture.ts: every frame drawn): 1 if this frame's picture would have been skipped as the last one's. */
  _dqix_gl_would_skip(): number;
  /** At the page's turn: 1 when the next frame shows a new 3D frame, 0 when its 3D is this one's again (the battery saver leaves that picture out); always 0 in Classic. */
  _dqix_gl_new_3d(): number;
  /** Enhanced: the next frame draws the canvas whole (it may have lost its picture while the page was hidden). */
  _dqix_gl_redraw(): void;
  /** 1 while Enhanced draws the canvas (0: Classic, or software after a failure). */
  _dqix_gl_enhanced(): number;
  /** Enhanced: frames shown so far without the 3D they had (tests: never once a Hero plays; engine/runtime/web_gl.c). */
  _dqix_gl_missing_3d(): number;
  /** The page's own HUD on (1) or off: the engine leaves out the second DS screen (engine/runtime/web_gl.c). */
  _dqix_set_hud(on: number): void;
  /** What the HUD needs this frame (int32s, game/hud.ts readEngineHud). */
  _dqix_hud(): number;
  /** Enhanced: the 3D screen's per-pixel extras for the GPU renderer, 256x192 u32s 0xMMRRGGBB (MM: master brightness; engine/runtime/gpu2d.c g_comp_c2). */
  _dqix_comp_c2(): number;
  /** The top screen's BG0, 256x192 RGBA (the field's map), with the HUD on. */
  _dqix_hud_map(): number;
  /** 1 while boot skip (DQIX_BOOTSKIP=1, dev) runs power-on to the title's menu: no pacing, nothing shown. */
  _dqix_bootskip?(): number;
  /** A skipped scene: no sound, and one frame in `every` drawn (0: back to normal). */
  _dqix_set_unseen(every: number): void;
  /** Frame skip: the next frame makes no picture (nextFrameTime, when the page is behind the DS's pace): 1, or 0 when it can't be (a name's keyboard shows). */
  _dqix_skip_next(): number;
  _malloc(size: number): number;
  _free(ptr: number): void;
}

type ModuleOptions = {
  /** The ROM (engine/runtime/main.c rom_read): never copied whole into wasm memory. */
  rom: RomReader;
  locateFile: (path: string) => string;
  webFrame: () => Promise<void>;
  preRun: Array<(m: DqixModule) => void>;
  print: (s: string) => void;
  printErr: (s: string) => void;
};
type CreateModule = (opts: ModuleOptions) => Promise<DqixModule>;

/** dqix_gl_layout's floats (engine/runtime/web_gl.c says what each is): see `Shown` in ui/screens.ts. */
export const LAYOUT_FLOATS = 20;

export interface EngineInput {
  /** DS buttons, bits: A B SELECT START RIGHT LEFT UP DOWN R L X Y. */
  keys: number;
  /** Where the mouse is pressed: on the canvas (Enhanced: the engine maps it), and on the touch screen as the page drew it. */
  pointer: { x: number; y: number } | null;
  touch: { x: number; y: number } | null;
  /** A controller's sticks, -32767..32767 (y down): the left walks, the right turns the camera. */
  sticks: { lx: number; ly: number; rx: number };
}

/** Sends a frame's input to the engine (the page's own console or a Visit's Worker). */
export function writeInput(m: DqixModule, input: EngineInput) {
  m.HEAPU16[m._dqix_keys() >> 1] = input.keys;
  m._dqix_set_sticks(input.sticks.lx, input.sticks.ly, input.sticks.rx);
  const p = input.pointer;
  if (m._dqix_set_pointer(p ? 1 : 0, p?.x ?? 0, p?.y ?? 0)) return;
  m._dqix_set_touch(input.touch ? 1 : 0, input.touch?.x ?? 0, input.touch?.y ?? 0);
}

/** Puts HD text's fonts where the engine reads them (/fonts, web_gl.c). In preRun. */
export function writeFonts(m: DqixModule, fonts: ReadonlyMap<string, Uint8Array>) {
  writeFiles(m, fonts, "/fonts/");
}

/** Puts the game's code taken out of the ROM where the engine reads it (/extract). In preRun. */
export function writeExtract(m: DqixModule, extract: ReadonlyMap<string, Uint8Array>) {
  writeFiles(m, extract, "/extract/");
}

/**
 * Puts files the game only reads in the engine's file system, at `prefix` +
 * their paths (absolute paths without one: a language file, language.ts).
 * It keeps these very bytes, no copy: they must not change. In preRun.
 */
export function writeFiles(m: DqixModule, files: ReadonlyMap<string, Uint8Array>, prefix = "") {
  for (const [name, data] of files) {
    const path = prefix + name;
    m.FS.mkdirTree(path.slice(0, path.lastIndexOf("/")) || "/");
    m.FS.writeFile(path, data, { canOwn: true });
  }
}

export interface EngineOptions {
  /** URL of the engine's Emscripten JS glue (an ES module). */
  glueUrl: string;
  /** The engine's wasm, built for this glue. */
  wasm: Blob;
  /** The ROM's file: the game reads the parts it needs (rom-reader.ts). */
  rom: Blob;
  /** The game's code taken out of the ROM, as paths relative to the extract dir. */
  extract: ReadonlyMap<string, Uint8Array>;
  fonts: ReadonlyMap<string, Uint8Array>;
  /** More files for its file system, by absolute path: a language file (language.ts LanguageSetup). */
  files: ReadonlyMap<string, Uint8Array>;
  save: Uint8Array | null;
  /** Called every frame after the game drew it: read input, present, sync the MMO layer. */
  onFrame: (frame: FrameContext) => void;
  /**
   * Called once the next frame is due, just before the game runs it (not
   * after a hold): the player's input read as late as it can be (a key
   * pressed while the page waited for the display counts this frame, not the
   * next), or null to keep what onFrame set.
   */
  lateInput?: () => EngineInput | null;
  /**
   * Engine environment variables: the display (display.ts displayEnv; in
   * Enhanced the engine draws into the page's `<canvas id="dqix-gl">`), the
   * language (language.ts), and in dev/e2e scripted presses (DQIX_INPUT) and
   * the like.
   */
  env: Record<string, string>;
  /** The canvas Enhanced draws in (#dqix-gl): sized to the page here, before each frame is drawn (resizing clears it). */
  canvas: HTMLCanvasElement;
  /** Called when the game wrote its save. */
  onSave: (save: Uint8Array<ArrayBuffer>) => void;
}

export interface FrameContext {
  module: DqixModule;
  frame: number;
  /** Both screens, 256x384, 0x00RRGGBB per pixel, a view into wasm memory (valid during the call only). */
  screen: Uint32Array;
  /** This frame's sound: interleaved stereo int16 at the DS rate, a view into wasm memory (valid during the call only). */
  audio: Int16Array;
  /** Enhanced: where each screen is on the GPU canvas (see Screens.draw), or null when the page draws `screen`. */
  layout: Float32Array | null;
  /** False on a frame skipped to catch up (nextFrameTime): `screen` and the picture are the last frame's, so draw nothing. */
  drawn: boolean;
  setInput(input: EngineInput): void;
}

/** The running game, for the page: what it can change from outside once started. */
export interface Engine {
  /**
   * Puts a Hero's save in the game as if it had been on the card at power-on
   * (the title screen's game picks a Hero this way): true, or false once
   * START was pressed on the title (the game has read its card). Not a save
   * the game wrote: onSave doesn't report it.
   */
  insertSave(save: Uint8Array): boolean;
  /** Holds the game between two frames (its picture stays, its sound stops), or lets it go on. */
  hold(on: boolean): void;
  /** Runs the game unpaced, as fast as this PC goes (a skipped scene), or back at the DS's pace. */
  fast(on: boolean): void;
}

const SAVE_PATH = "/dqix.sav";
const DS_FRAME_MS = 1000 / 59.8261;
const SAVE_CHECK_EVERY = 120; // frames

export async function startEngine(opts: EngineOptions): Promise<Engine> {
  /** Dev: each frame's times, for e2e/bench.ts (dev.ts FrameLog). */
  const frameLog = import.meta.env.DEV ? publishFrameLog() : null;
  const { default: create } = (await import(/* @vite-ignore */ opts.glueUrl)) as { default: CreateModule };
  // (compiled as it streams from the Blob: the page never holds its bytes)
  const wasmUrl = URL.createObjectURL(wasmBlob(opts.wasm));
  let frame = 0;
  let lastSave: Uint8Array<ArrayBuffer> | null = opts.save ? new Uint8Array(opts.save) : null;
  let mod: DqixModule | null = null;
  /** Set while the game is held (Engine.hold): what lets it go on. */
  let held: Promise<void> | null = null;
  let release = () => {};
  /** Engine.fast: frames run unpaced. */
  let fast = false;

  const setInput = (input: EngineInput) => {
    noteInput(input);
    if (mod) writeInput(mod, input);
  };

  mod = await create({
    rom: romFromFile(opts.rom),
    locateFile: (path) => (path.endsWith(".wasm") ? wasmUrl : path),
    preRun: [
      (m) => {
        m.ENV.DQIX_NO_SETTINGS = "1";
        Object.assign(m.ENV, opts.env);
        writeFonts(m, opts.fonts);
        writeFiles(m, opts.files);
        writeExtract(m, opts.extract);
        if (opts.save) m.FS.writeFile(SAVE_PATH, opts.save);
      },
    ],
    async webFrame() {
      const m = mod;
      if (!m) return;
      frame++;
      if (m._dqix_bootskip?.()) {
        // Boot skip: as fast as it goes, letting the page breathe now and then.
        if (frame % 60 === 0) await new Promise((r) => setTimeout(r, 0));
        return;
      }
      const entered = frameLog ? performance.now() : 0;
      const screen = m.HEAPU32.subarray(m._dqix_screen() >> 2, (m._dqix_screen() >> 2) + 256 * 384);
      const audio = new Int16Array(m.HEAPU8.buffer, m._dqix_audio(), m._dqix_audio_frames() * 2);
      const at = m._dqix_gl_layout();
      const layout = at ? new Float32Array(m.HEAPU8.buffer, at, LAYOUT_FLOATS) : null;
      opts.onFrame({ module: m, frame, screen, audio, layout, drawn: !skipped, setInput });
      if (frame % SAVE_CHECK_EVERY === 0) {
        const save = m.FS.analyzePath(SAVE_PATH).exists ? m.FS.readFile(SAVE_PATH) : null;
        if (save && !sameBytes(save, lastSave)) {
          lastSave = new Uint8Array(save);
          opts.onSave(lastSave);
        }
      }
      const paged = frameLog ? performance.now() : 0;
      const wasSkipped = skipped;
      await (fast ? breathe() : DEV_FAST ? devFast(m) : nextFrameTime(m));
      const wasHeld = !!held;
      while (held) await held;
      // (not after a hold: what answered the page's question while the game was held isn't the game's)
      const late = wasHeld ? null : opts.lateInput?.();
      if (late) {
        noteInput(late);
        writeInput(m, late);
      }
      // The battery saver (saver.ts): the next frame runs on time without its picture when its 3D is this one's again
      // (the game draws its 3D every other frame), never twice in a row, and none for a moment after a press (input read last)
      if (
        !fast &&
        (!DEV_FAST || devPaced()) &&
        !wasSkipped &&
        !skipped &&
        batterySaver.get() &&
        !m._dqix_gl_new_3d() &&
        performance.now() - pressedAt > AFTER_PRESS_MS &&
        m._dqix_skip_next()
      )
        skipped = true;
      const due = frameLog ? performance.now() : 0;
      const c = opts.canvas;
      const w = Math.round(c.clientWidth * devicePixelRatio);
      const h = Math.round(c.clientHeight * devicePixelRatio);
      // (not before a skipped frame: resizing clears the picture just drawn, and the skipped one draws none)
      if (!skipped && (c.width !== w || c.height !== h)) {
        c.width = w;
        c.height = h;
      }
      if (frameLog) logFrame(frameLog, entered, paged, due, skipped);
    },
    print: (s) => console.log(s),
    printErr: (s) => console.warn(s),
  });
  URL.revokeObjectURL(wasmUrl);
  // (a frame whose picture is the last one's draws nothing, engine/runtime/gl_same.h: after the page was hidden, draw it whole once)
  document.addEventListener(
    "visibilitychange",
    () => document.visibilityState === "visible" && mod?._dqix_gl_redraw(),
  );
  // The ROM path is unused (Module.rom). frames=0 means run forever; log level 1 = errors only.
  mod.callMain(["/rom.nds", "/extract", "0", "1", SAVE_PATH]);
  const m = mod;
  return {
    insertSave(save) {
      const at = m._malloc(save.length);
      m.HEAPU8.set(save, at);
      const ok = m._dqix_set_save(at, save.length) === 1;
      m._free(at);
      if (ok) lastSave = new Uint8Array(m.FS.readFile(SAVE_PATH));
      return ok;
    },
    hold(on) {
      if (on && !held) held = new Promise((r) => (release = r));
      if (!on && held) {
        held = null;
        release();
      }
    },
    fast(on) {
      if (on === fast) return;
      fast = on;
      nextDue = 0; // (back at the DS's pace from now, not catching up)
      skipped = false;
    },
  };
}

/**
 * Unpaced: the page still breathes now and then (input, the picture, the
 * socket to the server's copy), every BREATHE_MS, through a message (a
 * setTimeout is held back at least 4 ms each time).
 */
const BREATHE_MS = 16;
let breathed = 0;
const tick = new MessageChannel();
async function breathe() {
  const now = performance.now();
  if (now - breathed < BREATHE_MS) return;
  await new Promise<void>((r) => {
    tick.port1.onmessage = () => r();
    tick.port2.postMessage(0);
  });
  breathed = performance.now();
}

/**
 * Dev and e2e only (`?fast`): the game unpaced, as fast as this PC goes, and
 * `window.__dqixPause = frame` holds it at that engine frame (DQIX's own
 * count, dqix_frame) until the script sets a later one, for screenshots of
 * exact frames. `window.__dqixPaced = true` puts it back at the DS's pace
 * (e2e/latency.ts: fast to a state, then measured as a player plays it).
 */
const DEV_FAST = import.meta.env.DEV && new URLSearchParams(location.search).has("fast");
let fastFrames = 0;
const devPaced = () => (window as { __dqixPaced?: boolean }).__dqixPaced === true;
async function devFast(m: DqixModule) {
  const w = window as { __dqixPause?: number; __dqixPaced?: boolean };
  if (devPaced()) return nextFrameTime(m);
  skipped = false; // (unpaced: every frame makes its picture)
  const at = () => m.HEAPU32[m._dqix_frame() >> 2] ?? 0;
  while (w.__dqixPause !== undefined && at() >= w.__dqixPause) await new Promise((r) => setTimeout(r, 16));
  if (++fastFrames % 4 === 0) await new Promise((r) => setTimeout(r, 0));
}

/**
 * Waits for the display, but never runs faster than the DS (120 Hz screens skip every other refresh).
 * A device too slow for the DS's pace (a phone) falls behind; a whole frame behind, the next frame runs
 * at once and makes no picture (frame skip: its 2D and the page's drawing; never two in a row), so the
 * game and its sound keep their speed and the picture comes every other frame instead. Further behind
 * than MAX_BEHIND_MS (a held or background tab, a device far too slow), the time is let go.
 */
let nextDue = 0;
/** The frame running now was skipped (nextFrameTime, or the battery saver in webFrame). */
let skipped = false;
const MAX_BEHIND_MS = 4 * DS_FRAME_MS;
/** When a button, the stylus or a stick last went down or up: the battery saver shows every picture for a moment after (a press answers as fast as without it). */
let pressedAt = 0;
let pressed = "";
const AFTER_PRESS_MS = 250;
function noteInput(input: EngineInput) {
  const on = (v: number) => (Math.abs(v) > 8000 ? Math.sign(v) : 0);
  const now = `${input.keys},${!!input.pointer},${!!input.touch},${on(input.sticks.lx)},${on(input.sticks.ly)},${on(input.sticks.rx)}`;
  if (now !== pressed) {
    pressed = now;
    pressedAt = performance.now();
  }
}
async function nextFrameTime(m: DqixModule) {
  const behind = nextDue ? performance.now() - nextDue : 0;
  if (!skipped && behind >= DS_FRAME_MS && behind <= MAX_BEHIND_MS && m._dqix_skip_next()) {
    skipped = true;
    nextDue += DS_FRAME_MS;
    return;
  }
  skipped = false;
  for (;;) {
    const t = await new Promise<number>((r) => requestAnimationFrame(r));
    if (t >= nextDue - 2) {
      nextDue = t - nextDue > MAX_BEHIND_MS ? t + DS_FRAME_MS : nextDue + DS_FRAME_MS; // (behind: the debt kept for frame skip)
      return;
    }
  }
}

/** The engine's wasm as WebAssembly's streaming compile takes it (a stored file has no type). No copy. */
export const wasmBlob = (wasm: Blob) => new Blob([wasm], { type: "application/wasm" });

/** Compiles the engine's wasm from its Blob as it streams (a Visit's consoles share the module). */
export const compileWasm = (wasm: Blob) => WebAssembly.compileStreaming(new Response(wasmBlob(wasm)));

function sameBytes(a: Uint8Array, b: Uint8Array | null) {
  if (!b || a.length !== b.length) return false;
  for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) return false;
  return true;
}
