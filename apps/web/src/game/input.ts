import type { EngineInput } from "../engine/engine";

/** The DS's buttons, by their bit in the engine's key word (engine/runtime/input.c). */
const DS_BIT = {
  a: 0,
  b: 1,
  select: 2,
  start: 3,
  right: 4,
  left: 5,
  up: 6,
  down: 7,
  r: 8,
  l: 9,
  x: 10,
  y: 11,
} as const;
export type DsButton = keyof typeof DS_BIT;

/**
 * Which keys (KeyboardEvent.code, so by position on any layout) and which
 * controller button (the Gamepad API's standard mapping: 0 bottom, 1 right,
 * 2 left, 3 top, 4/5 shoulders, 8 View, 9 Menu, 12-15 D-pad) press each DS
 * button. Like PC games rather than the DS: WASD walks, the bottom button
 * confirms. START and SELECT do nothing in DQIX, so no key has them.
 */
export const BINDINGS: Record<DsButton, { keys: string[]; pad: number }> = {
  up: { keys: ["KeyW", "ArrowUp"], pad: 12 },
  left: { keys: ["KeyA", "ArrowLeft"], pad: 14 },
  down: { keys: ["KeyS", "ArrowDown"], pad: 13 },
  right: { keys: ["KeyD", "ArrowRight"], pad: 15 },
  a: { keys: ["Enter", "Space", "KeyF"], pad: 0 },
  b: { keys: ["Backspace", "Escape"], pad: 1 },
  x: { keys: ["Tab"], pad: 3 },
  y: { keys: ["KeyM"], pad: 2 },
  l: { keys: ["KeyQ"], pad: 4 },
  r: { keys: ["KeyE"], pad: 5 },
  start: { keys: [], pad: 9 },
  select: { keys: [], pad: 8 },
};

const KEY_BIT = new Map(
  Object.entries(BINDINGS).flatMap(([b, { keys }]) => keys.map((k) => [k, DS_BIT[b as DsButton]] as const)),
);

/**
 * A key tapped faster than this still counts as held this long (3 DS frames):
 * a tap can fall between two frames, and the game's menus look at the
 * buttons only every other frame.
 */
const MIN_PRESS_MS = 50;

/** A stick axis (-1..1) in the engine's units (-32767..32767, SDL's). */
const axis = (v: number | undefined) => Math.round((v ?? 0) * 32767);

/**
 * Tracks the DS buttons held on the keyboard and the first controller, and
 * the controller's sticks. Keys typed into a text field (chat) are ignored,
 * and so are browser shortcuts (Ctrl, Alt or Cmd held), so typing never moves
 * the Hero. Call `read` once per frame: it polls the controller.
 */
export function trackKeys(): { read: () => Pick<EngineInput, "keys" | "sticks">; dispose: () => void } {
  let held = 0;
  /** When each held key went down (by DS bit), so a quick tap still presses for MIN_PRESS_MS. */
  const downAt = new Map<number, number>();
  const ignored = (e: KeyboardEvent) =>
    e.ctrlKey ||
    e.altKey ||
    e.metaKey ||
    e.target instanceof HTMLInputElement ||
    e.target instanceof HTMLTextAreaElement;
  const down = (e: KeyboardEvent) => {
    const bit = KEY_BIT.get(e.code);
    if (bit === undefined || ignored(e)) return;
    if (!(held & (1 << bit))) downAt.set(bit, performance.now()); // not the key's own repeats
    held |= 1 << bit;
    e.preventDefault(); // Tab, Space, Backspace: the game's, not the page's
  };
  const up = (e: KeyboardEvent) => {
    const bit = KEY_BIT.get(e.code);
    if (bit !== undefined) held &= ~(1 << bit);
  };
  const blur = () => {
    held = 0;
    downAt.clear();
  };
  addEventListener("keydown", down);
  addEventListener("keyup", up);
  addEventListener("blur", blur);
  return {
    read() {
      const pad = navigator.getGamepads?.().find((p) => p?.connected) ?? null;
      let keys = held;
      const now = performance.now();
      for (const [bit, at] of downAt)
        if (now - at < MIN_PRESS_MS) keys |= 1 << bit;
        else if (!(held & (1 << bit))) downAt.delete(bit);
      if (pad)
        for (const [b, { pad: i }] of Object.entries(BINDINGS))
          if (pad.buttons[i]?.pressed) keys |= 1 << DS_BIT[b as DsButton];
      return { keys, sticks: { lx: axis(pad?.axes[0]), ly: axis(pad?.axes[1]), rx: axis(pad?.axes[2]) } };
    },
    dispose() {
      removeEventListener("keydown", down);
      removeEventListener("keyup", up);
      removeEventListener("blur", blur);
    },
  };
}
