import { FRAME_MS } from "@dqix/wire/messages";
import { touchMode, touchPad } from "./touch";

/** Bit positions in the input message. Match BUTTONS in server/src/console.ts. */
export const DS_BIT = {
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
 * confirms. START and SELECT are gamepad shortcuts in name entry.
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
  select: { keys: ["KeyV"], pad: 8 },
};

const KEY_BIT = new Map(
  Object.entries(BINDINGS).flatMap(([b, { keys }]) => keys.map((k) => [k, DS_BIT[b as DsButton]] as const)),
);

export function controller() {
  return navigator.getGamepads?.().find((p) => p?.connected && p.mapping === "standard");
}

/** A stick axis (-1..1) in the engine's units (-32767..32767, SDL's). */
const axis = (v: number | undefined) => Math.round((v ?? 0) * 32767);

/** Zero points down. Keep a little overlap between sectors and across the dead zone.
 * A release or fresh press is immediate. Sample turns at the game's movement rate. */
export function stick() {
  let angle: number | undefined;
  let last = 0;
  return (x: number, y: number, now: number) => {
    if (Math.hypot(x, y) <= (angle === undefined ? 8000 : 6500)) {
      angle = undefined;
      return;
    }
    const direction = (Math.atan2(x, y) * 64) / Math.PI;
    const period = 2 * FRAME_MS;
    if (angle !== undefined) {
      const distance = Math.abs(((direction + 192 - angle) % 128) - 64);
      if (distance < 0.75 || now - last < period) return angle;
      last = now - ((now - last) % period);
    } else last = now;
    angle = (Math.round(direction) + 128) % 128;
    return angle;
  };
}

/**
 * Tracks the DS buttons held on the keyboard, the first controller with the
 * standard mapping (any other reports its buttons and axes in its own order)
 * and the touch controls (touch.ts), and the sticks of both. Keys typed into
 * a text field (chat) are ignored, and so are browser shortcuts (Ctrl, Alt
 * or Cmd held), so typing never moves the Hero. GameView reads every
 * keyboard and touch edge and polls the controller each frame. The server
 * already holds each edge through both sampling ticks. Extending it here
 * would merge fast taps before the browser menus can see them.
 */
export function trackKeys() {
  /** The bound keys down now, by KeyboardEvent.code (W and ↑ are both held, not just "up"). */
  const held = new Set<string>();
  let padBefore = 0;
  let blockedPad = 0;
  const ignored = (e: KeyboardEvent) =>
    e.ctrlKey ||
    e.altKey ||
    e.metaKey ||
    e.target instanceof HTMLInputElement ||
    e.target instanceof HTMLTextAreaElement;
  const down = (e: KeyboardEvent) => {
    const bit = KEY_BIT.get(e.code);
    if (bit === undefined) return;
    // A repeat never starts a press: Enter held after sending a chat line isn't Confirm.
    if (e.repeat || ignored(e)) {
      if (held.has(e.code)) e.preventDefault();
      return;
    }
    held.add(e.code);
    touchMode.set(false);
    e.preventDefault(); // Tab, Space, Backspace: the game's, not the page's
  };
  const up = (e: KeyboardEvent) => {
    if (e.key === "Meta")
      release(); // macOS sends no keyup for keys let go while Cmd is down
    else held.delete(e.code);
  };
  const release = () => {
    held.clear();
  };
  // GameView sends a release on focus loss. Resume the stick and D-pad,
  // but don't turn a held action into a second press.
  const blur = () => {
    release();
    blockedPad |= padBefore & ~240;
  };
  addEventListener("keydown", down);
  addEventListener("keyup", up);
  addEventListener("blur", blur);
  return {
    blur,
    read() {
      const pad = controller();
      let padKeys = 0;
      if (pad)
        for (const [b, { pad: i }] of Object.entries(BINDINGS))
          if (pad.buttons[i]?.pressed) padKeys |= 1 << DS_BIT[b as DsButton];
      if (padKeys & ~padBefore) touchMode.set(false);
      const touch = touchPad.read();
      const lx = axis(pad?.axes[0]),
        ly = axis(pad?.axes[1]);
      const useTouch = Math.hypot(touch.lx, touch.ly) > Math.hypot(lx, ly);
      padBefore = padKeys;
      if (pad) blockedPad &= padKeys;
      let keys = (padKeys & ~blockedPad) | touch.held | touch.pressed;
      for (const code of held) keys |= 1 << (KEY_BIT.get(code) ?? 0);
      return {
        keys,
        sticks: {
          lx: useTouch ? touch.lx : lx,
          ly: useTouch ? touch.ly : ly,
          rx: axis(pad?.axes[2]),
        },
      };
    },
    dispose() {
      removeEventListener("keydown", down);
      removeEventListener("keyup", up);
      removeEventListener("blur", blur);
    },
  };
}

/** The button that opened a skip prompt stays consumed until released,
 * even when a new field replaces the scene while it is still down. */
export function openingKeys() {
  const mask = (1 << DS_BIT.x) | (1 << DS_BIT.start);
  let held = false;
  let consumed = false;
  return (buttons: number, offered: boolean) => {
    const down = !!(buttons & mask);
    const ask = offered && down && !held;
    held = down;
    consumed = down && (offered || consumed);
    return { ask, buttons: consumed ? buttons & ~mask : buttons };
  };
}
