/**
 * The battery saver, the player's setting kept in this browser: the game
 * shows 30 pictures a second instead of 60, at full speed (engine.ts
 * nextFrameTime leaves out every other frame's picture: the one that would
 * repeat the last 3D, which the game draws 30 times a second anyway). For a
 * phone on its battery, or one getting warm. The Controls panel switches it.
 */
const KEY = "dqix.saver";

function load(): boolean {
  try {
    return localStorage.getItem(KEY) === "on" || new URLSearchParams(location.search).has("saver");
  } catch {
    return false;
  }
}

let on = load();
const listeners = new Set<() => void>();
/** On or off, now (read every frame), and the Controls panel's switch (useSyncExternalStore). */
export const batterySaver = {
  get: () => on,
  set(next: boolean) {
    if (next === on) return;
    on = next;
    try {
      localStorage.setItem(KEY, next ? "on" : "off");
    } catch {
      // (private windows: it holds for this page only)
    }
    for (const fn of listeners) fn();
  },
  subscribe(fn: () => void) {
    listeners.add(fn);
    return () => {
      listeners.delete(fn);
    };
  },
};
