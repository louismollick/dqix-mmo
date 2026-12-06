/**
 * How the game is shown, the player's one display setting, kept in this
 * browser: Enhanced (the engine's GPU renderer on WebGL2, sharp 3D and
 * Dynamic Widescreen, engine/runtime/web_gl.c) or Classic (the DS's own
 * picture, as the software renderer draws it).
 */
export type DisplayMode = "enhanced" | "classic";
const KEY = "dqix.display";

/** Phones and tablets: a tab gets far less memory (and GPU memory) there than on a desktop. `?lowmem` forces it (tests). */
export const SMALL_DEVICE =
  /iPhone|iPad|Android/.test(navigator.userAgent) ||
  (navigator.maxTouchPoints > 1 && /Macintosh/.test(navigator.userAgent)) ||
  new URLSearchParams(location.search).has("lowmem");

/** Phones (not tablets): their GPU is what lags first. */
const PHONE = /iPhone|Android.+Mobile/.test(navigator.userAgent);

/**
 * The 3D's resolution on phones and tablets at most (times the DS's): 4x
 * (1368x768 at 16:9) is about 40 MB of GPU memory and sharper than the
 * screen shows; Auto would pick 10x (250 MB) on an iPhone in landscape.
 * Phones 3x (1026x576): nearly as sharp on their screen, and a fifth less
 * work per frame for their GPU.
 */
const SMALL_DEVICE_SCALE = PHONE ? 3 : 4;

export function loadDisplay(): DisplayMode {
  try {
    return localStorage.getItem(KEY) === "classic" ? "classic" : "enhanced";
  } catch {
    return "enhanced";
  }
}

export function saveDisplay(mode: DisplayMode) {
  try {
    localStorage.setItem(KEY, mode);
  } catch {
    // (private windows: it holds for this page only)
  }
}

/** The engine's environment for a mode (web_gl.c); the canvas is "#dqix-gl". */
export function displayEnv(mode: DisplayMode): Record<string, string> {
  return {
    ...(mode === "classic" && { DQIX_GL: "0" }),
    ...(SMALL_DEVICE && { DQIX_SCALE_MAX: String(SMALL_DEVICE_SCALE) }),
  };
}
