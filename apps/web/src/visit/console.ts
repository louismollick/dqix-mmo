/**
 * What the page and a Visit console's Worker (console-worker.ts) share: the
 * messages between them and the layout of the buffers they share. No side
 * effects: importing the worker module itself would install its onmessage
 * on whatever imports it.
 */
import type { SharedRom } from "../engine/rom-reader";
import type { BotPhase } from "./bot";

export interface ConsoleStart {
  k: number;
  n: number;
  /** This PC's player's console. */
  mine: number;
  glueUrl: string;
  module: WebAssembly.Module;
  air: SharedArrayBuffer;
  /** The ROM, shared by every console (engine/rom-reader.ts, engine/runtime/main.c rom_read). */
  rom: SharedRom;
  extract: ReadonlyMap<string, Uint8Array>;
  /** HD text's fonts (GameBuild.fonts). */
  fonts: ReadonlyMap<string, Uint8Array>;
  /** Own console only: more files by absolute path, a language file (language.ts). */
  files: ReadonlyMap<string, Uint8Array>;
  save: Uint8Array;
  /** DQIX_* environment: the session, clock, delay; scripted presses in dev. */
  env: Record<string, string>;
  /** Own console only: its picture for the page (Screen), and the page's keys (Control). */
  screen: SharedArrayBuffer | null;
  control: SharedArrayBuffer | null;
  /** Own console only: a copy of its main RAM, refreshed every RAM_EVERY frames (the HUD, tests). */
  ram: SharedArrayBuffer | null;
  /** Own console only: what the engine tells the page's HUD, each frame (hud-mirror.ts). */
  hud: SharedArrayBuffer | null;
  /** Own console only: frames per second to pace at (0: as fast as it goes). */
  fps: number;
  /** Own console only: the page's canvas, to draw Enhanced into with WebGL2 (engine/runtime/web_gl.c). */
  canvas: OffscreenCanvas | null;
}

export type ConsoleOut =
  | { t: "layout"; layout: number[] }
  | { t: "frame"; frame: number }
  | { t: "log"; line: string }
  | { t: "bot"; phase: BotPhase; party: number; tries: number; frame: number }
  | { t: "exit"; frame: number; heap: number };

/**
 * Words of the control buffer (Int32Array) between the page and the own
 * console. The page writes the keys, the controller's sticks (`lx` `ly` `rx`,
 * EngineInput.sticks) and the mouse: `pointer` 1 while pressed at `px`, `py`
 * canvas pixels (Enhanced: the engine maps it), `touch` at `x`, `y` on the
 * touch screen as the page drew it (Classic); `w`, `h` the canvas's size in
 * pixels; `paced` 1 to keep the DS's pace (once the Visit has started);
 * `goHome` 1 once End Visit was asked (the console goes back to the
 * Quester's Rest 1F when its player is free to walk); `leave` 1 to end the
 * Visit, 2 to leave it alone (a Guest; 1 still wins after it). The console writes
 * `enhanced`: 1 while it draws the canvas itself (else the page draws the
 * screen buffer).
 */
export const CONTROL = {
  keys: 0,
  touch: 1,
  x: 2,
  y: 3,
  sleep: 4,
  paced: 5,
  leave: 6,
  lx: 7,
  ly: 8,
  rx: 9,
  pointer: 10,
  px: 11,
  py: 12,
  w: 13,
  h: 14,
  enhanced: 15,
  goHome: 16,
  words: 17,
} as const;
/** The screen buffer: a frame counter (u32), then 256x384 pixels, 0x00RRGGBB. */
export const SCREEN_BYTES = 4 + 256 * 384 * 4;

export const RAM_EVERY = 10; // frames (the HUD's party cards and dots: 6 times a second)
export const RAM_BYTES = 4 << 20;
