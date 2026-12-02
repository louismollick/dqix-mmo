/*
 * Playing on a touch screen: the on-screen stick and buttons
 * (ui/TouchControls.tsx) press the DS buttons here, and trackKeys
 * (input.ts) reads them with the keyboard's and the controller's, so the
 * Home World and a Visit both get them. A touch never touches the DS's
 * screen (ui/screens.ts): on a phone the buttons do everything.
 */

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
 * from the first touch on any other; gone on a key or controller press
 * (input.ts), back on the next touch.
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
globalThis.addEventListener?.("pointerdown", (e) => e.pointerType === "touch" && touchMode.set(true), true);
globalThis.addEventListener?.(
  "keydown",
  (e) => {
    const typing = e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement;
    if (!typing && !e.ctrlKey && !e.metaKey && !e.altKey) touchMode.set(false);
  },
  true,
);
for (const lost of ["blur", "visibilitychange", "orientationchange"])
  globalThis.addEventListener?.(lost, () => touchPad.clear());
