/**
 * Runs the game (the engine built from the player's ROM, see
 * game/build.ts) on this page and gives the rest of the client
 * a per-frame window into it.
 *
 * The engine is an Emscripten module whose game threads are JSPI coroutines,
 * so it runs on the main thread and suspends once per frame in
 * `Module.webFrame`, where we draw, feed input and run `onFrame`.
 */

/** The parts of the Emscripten module we use (engine/runtime/web_export.c). */
export interface DqixModule {
  HEAPU8: Uint8Array;
  HEAPU16: Uint16Array;
  HEAPU32: Uint32Array;
  FS: {
    mkdirTree(path: string): void;
    writeFile(path: string, data: Uint8Array): void;
    readFile(path: string): Uint8Array;
    analyzePath(path: string): { exists: boolean };
  };
  ENV: Record<string, string>;
  /** Canvases the engine finds by selector: a Worker's OffscreenCanvas ("#dqix-gl"). */
  specialHTMLTargets: Record<string, OffscreenCanvas>;
  callMain(args: string[]): void;
  _dqix_screen(): number;
  _dqix_keys(): number;
  _dqix_audio(): number;
  _dqix_audio_frames(): number;
  _dqix_set_touch(down: number, x: number, y: number): void;
  _dqix_set_sticks(lx: number, ly: number, rx: number): void;
  _dqix_ram(): number;
  _dqix_canvass_card(out: number, map: number): number;
  _dqix_canvass_inject(card: number): number;
  _dqix_in_questers_rest(): number;
  _dqix_player_id(): number;
  /** The Hero (a GhostHero, engine/runtime/ghost.h), or 0 when there is none. */
  _dqix_hero(): number;
  /** The Ghost table (GHOST_MAX Ghost slots) the page fills each frame. */
  _dqix_ghosts(): number;
  /** Enhanced: where each screen is on the GPU canvas (14 floats, engine/runtime/web_gl.c), or 0 when the page draws them. */
  _dqix_gl_layout(): number;
  /** Enhanced: the mouse at canvas pixels, mapped to the touch screen by the engine's layout; 0 when the page maps it. */
  _dqix_set_pointer(down: number, x: number, y: number): number;
  /** Classic (0) or Enhanced (1); returns 1 if Enhanced is on after it (it needs WebGL2). */
  _dqix_set_enhanced(on: number): number;
  /** 1 while Enhanced draws the canvas (0: Classic, or software after a failure). */
  _dqix_gl_enhanced(): number;
  /** The page's own HUD on (1) or off: the engine leaves out the second DS screen (engine/runtime/web_gl.c). */
  _dqix_set_hud(on: number): void;
  /** What the HUD needs this frame (int32s, game/hud.ts readEngineHud). */
  _dqix_hud(): number;
  /** The top screen's BG0, 256x192 RGBA (the field's map), with the HUD on. */
  _dqix_hud_map(): number;
  /** 1 while boot skip (DQIX_BOOTSKIP=1, dev) runs power-on to the title's menu: no pacing, nothing shown. */
  _dqix_bootskip?(): number;
  _malloc(size: number): number;
  _free(ptr: number): void;
}

type ModuleOptions = {
  /** The ROM, read in place (engine/runtime/main.c rom_read): never copied into wasm memory. */
  rom: Uint8Array;
  locateFile: (path: string) => string;
  webFrame: () => Promise<void>;
  preRun: Array<(m: DqixModule) => void>;
  print: (s: string) => void;
  printErr: (s: string) => void;
};
type CreateModule = (opts: ModuleOptions) => Promise<DqixModule>;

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
  m.FS.mkdirTree("/fonts");
  for (const [name, data] of fonts) m.FS.writeFile(`/fonts/${name}`, data);
}

export interface EngineOptions {
  /** URL of the engine's Emscripten JS glue (an ES module). */
  glueUrl: string;
  /** The engine's wasm, built for this glue. */
  wasm: Uint8Array<ArrayBuffer>;
  rom: Uint8Array;
  /** The game's code taken out of the ROM, as paths relative to the extract dir. */
  extract: ReadonlyMap<string, Uint8Array>;
  fonts: ReadonlyMap<string, Uint8Array>;
  save: Uint8Array | null;
  /** Called every frame after the game drew it: read input, present, sync the MMO layer. */
  onFrame: (frame: FrameContext) => void;
  /**
   * Engine environment variables: the display (display.ts displayEnv; in
   * Enhanced the engine draws into the page's `<canvas id="dqix-gl">`), and in
   * dev/e2e scripted presses (DQIX_INPUT) and the like.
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
  setInput(input: EngineInput): void;
}

const SAVE_PATH = "/dqix.sav";
const DS_FRAME_MS = 1000 / 59.8261;
const SAVE_CHECK_EVERY = 120; // frames

export async function startEngine(opts: EngineOptions): Promise<void> {
  const { default: create } = (await import(/* @vite-ignore */ opts.glueUrl)) as { default: CreateModule };
  const wasmUrl = URL.createObjectURL(new Blob([opts.wasm], { type: "application/wasm" }));
  let frame = 0;
  let lastSave: Uint8Array<ArrayBuffer> | null = opts.save ? new Uint8Array(opts.save) : null;
  let mod: DqixModule | null = null;

  const setInput = (input: EngineInput) => {
    if (mod) writeInput(mod, input);
  };

  mod = await create({
    rom: opts.rom,
    locateFile: (path) => (path.endsWith(".wasm") ? wasmUrl : path),
    preRun: [
      (m) => {
        m.ENV.DQIX_NO_SETTINGS = "1";
        Object.assign(m.ENV, opts.env);
        writeFonts(m, opts.fonts);
        for (const [path, data] of opts.extract) {
          m.FS.mkdirTree(`/extract/${path.split("/").slice(0, -1).join("/")}`);
          m.FS.writeFile(`/extract/${path}`, data);
        }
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
      const screen = m.HEAPU32.subarray(m._dqix_screen() >> 2, (m._dqix_screen() >> 2) + 256 * 384);
      const audio = new Int16Array(m.HEAPU8.buffer, m._dqix_audio(), m._dqix_audio_frames() * 2);
      const at = m._dqix_gl_layout();
      const layout = at ? new Float32Array(m.HEAPU8.buffer, at, 14) : null;
      opts.onFrame({ module: m, frame, screen, audio, layout, setInput });
      if (frame % SAVE_CHECK_EVERY === 0) {
        const save = m.FS.analyzePath(SAVE_PATH).exists ? m.FS.readFile(SAVE_PATH) : null;
        if (save && !sameBytes(save, lastSave)) {
          lastSave = new Uint8Array(save);
          opts.onSave(lastSave);
        }
      }
      await nextFrameTime();
      const c = opts.canvas;
      const w = Math.round(c.clientWidth * devicePixelRatio);
      const h = Math.round(c.clientHeight * devicePixelRatio);
      if (c.width !== w || c.height !== h) {
        c.width = w;
        c.height = h;
      }
    },
    print: (s) => console.log(s),
    printErr: (s) => console.warn(s),
  });
  URL.revokeObjectURL(wasmUrl);
  // The ROM path is unused (Module.rom). frames=0 means run forever; log level 1 = errors only.
  mod.callMain(["/rom.nds", "/extract", "0", "1", SAVE_PATH]);
}

/** Waits for the display, but never runs faster than the DS (120 Hz screens skip every other refresh). */
let nextDue = 0;
async function nextFrameTime() {
  for (;;) {
    const t = await new Promise<number>((r) => requestAnimationFrame(r));
    if (t >= nextDue - 2) {
      nextDue = Math.max(nextDue + DS_FRAME_MS, t);
      return;
    }
  }
}

function sameBytes(a: Uint8Array, b: Uint8Array | null) {
  if (!b || a.length !== b.length) return false;
  for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) return false;
  return true;
}
