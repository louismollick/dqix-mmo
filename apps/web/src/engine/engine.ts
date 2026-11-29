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
  callMain(args: string[]): void;
  _dqix_screen(): number;
  _dqix_keys(): number;
  _dqix_audio(): number;
  _dqix_audio_frames(): number;
  _dqix_set_touch(down: number, x: number, y: number): void;
  _dqix_ram(): number;
  _dqix_canvass_card(out: number, map: number): number;
  _dqix_canvass_inject(card: number): number;
  _dqix_in_questers_rest(): number;
  _dqix_player_id(): number;
  /** The Hero (a GhostHero, engine/runtime/ghost.h), or 0 when there is none. */
  _dqix_hero(): number;
  /** The Ghost table (GHOST_MAX Ghost slots) the page fills each frame. */
  _dqix_ghosts(): number;
  /** Enhanced mode: where each screen is on the GPU canvas (14 floats, engine/runtime/web_gl.c), or 0 when off. */
  _dqix_gl_layout(): number;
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
  touch: { x: number; y: number } | null;
}

export interface EngineOptions {
  /** URL of the engine's Emscripten JS glue (an ES module). */
  glueUrl: string;
  /** The engine's wasm, built for this glue. */
  wasm: Uint8Array<ArrayBuffer>;
  rom: Uint8Array;
  /** The game's code taken out of the ROM, as paths relative to the extract dir. */
  extract: ReadonlyMap<string, Uint8Array>;
  save: Uint8Array | null;
  /** Called every frame after the game drew it: read input, present, sync the MMO layer. */
  onFrame: (frame: FrameContext) => void;
  /** Extra engine environment variables (dev/e2e only, e.g. DQIX_INPUT scripted presses). */
  env?: Record<string, string>;
  /**
   * Enhanced mode (spike): the engine draws the game itself with WebGL2 into
   * the page's `<canvas id="dqix-gl">`, widescreen; falls back to the
   * software renderer (and `screen`) when WebGL2 isn't there.
   */
  gl?: boolean;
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
  /** Enhanced mode: where each screen is on the GPU canvas (see Screens.draw), or null when the page draws `screen`. */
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
    if (!mod) return;
    mod.HEAPU16[mod._dqix_keys() >> 1] = input.keys;
    mod._dqix_set_touch(input.touch ? 1 : 0, input.touch?.x ?? 0, input.touch?.y ?? 0);
  };

  mod = await create({
    rom: opts.rom,
    locateFile: (path) => (path.endsWith(".wasm") ? wasmUrl : path),
    preRun: [
      (m) => {
        m.ENV.DQIX_NO_SETTINGS = "1";
        if (opts.gl) m.ENV.DQIX_GL = "1";
        Object.assign(m.ENV, opts.env);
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
