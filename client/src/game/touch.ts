/*
 * Playing on a touch screen: the on-screen stick and buttons
 * (ui/TouchControls.tsx) press the DS buttons here, and trackKeys
 * (input.ts) reads them with the keyboard's and the controller's, so the
 * Home World and a Visit both get them.
 */

import type { ToPage } from "./worker.ts";

type Display = Pick<Extract<ToPage, { type: "layout" }>, "layout" | "creating" | "skip" | "dialogue">;

// A single message fills the middle 4:3 of the field. The button group
// needs 162px beside it. Two-page menus use both margins themselves.
export function controlsBelow(hud: Display | undefined, width: number, height: number) {
  if (hud?.layout === "skills") return true;
  if (hud?.layout === "pages") return !hud.creating && !hud.skip;
  return !!hud?.dialogue && width < (height * 4) / 3 + 2 * 162;
}

const state = { held: 0, pressed: 0, lx: 0, ly: 0 };

/** The touch controls' DS buttons (bits of the engine's key word, input.ts) and stick (-32767..32767). */
export const touchPad = {
  press(bit: number) {
    state.held |= 1 << bit;
    state.pressed |= 1 << bit;
  },
  release(bit: number) {
    state.held &= ~(1 << bit);
  },
  stick(lx: number, ly: number) {
    state.lx = lx;
    state.ly = ly;
  },
  /** Lets go of everything (the controls hid, the page lost focus). */
  clear() {
    state.held = 0;
    state.pressed = 0;
    state.lx = 0;
    state.ly = 0;
  },
  /** Once a frame: what's held, and what was pressed since the last read (a tap quicker than a frame still counts). */
  read() {
    const { held, pressed, lx, ly } = state;
    state.pressed = 0;
    return { held, pressed, lx, ly };
  },
};

/**
 * Whether the touch controls show: from the start on a touch-first device,
 * from the first touch on any other; gone when a key or controller button
 * presses a DS button (input.ts), back on the next touch.
 */
let on = globalThis.matchMedia?.("(pointer: coarse)").matches ?? false;
const listeners = new Set<() => void>();
export const touchMode = {
  get: () => on,
  set(next: boolean) {
    if (next === on) return;
    on = next;
    if (!on) touchPad.clear();
    for (const fn of listeners) fn();
  },
  subscribe(fn: () => void) {
    listeners.add(fn);
    return () => {
      listeners.delete(fn);
    };
  },
};
globalThis.addEventListener?.(
  "pointerdown",
  (e) => e instanceof PointerEvent && e.pointerType === "touch" && touchMode.set(true),
  true,
);
