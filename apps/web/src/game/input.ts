/** Keyboard layout, same as the desktop game's defaults (DS button -> key). */
const KEYS: Record<string, number> = {
  KeyX: 0, // A
  KeyZ: 1, // B
  ShiftRight: 2, // SELECT
  Enter: 3, // START
  ArrowRight: 4,
  ArrowLeft: 5,
  ArrowUp: 6,
  ArrowDown: 7,
  KeyW: 8, // R
  KeyQ: 9, // L
  KeyS: 10, // X
  KeyA: 11, // Y
};

/**
 * Tracks which DS buttons are held. Keys typed into a text field (chat) are
 * ignored, so typing never moves the Hero.
 */
export function trackKeys(): { keys: () => number; dispose: () => void } {
  let held = 0;
  const typing = (e: KeyboardEvent) =>
    e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement;
  const down = (e: KeyboardEvent) => {
    const bit = KEYS[e.code];
    if (bit === undefined || typing(e)) return;
    held |= 1 << bit;
    e.preventDefault();
  };
  const up = (e: KeyboardEvent) => {
    const bit = KEYS[e.code];
    if (bit !== undefined) held &= ~(1 << bit);
  };
  const blur = () => {
    held = 0;
  };
  addEventListener("keydown", down);
  addEventListener("keyup", up);
  addEventListener("blur", blur);
  return {
    keys: () => held,
    dispose() {
      removeEventListener("keydown", down);
      removeEventListener("keyup", up);
      removeEventListener("blur", blur);
    },
  };
}
