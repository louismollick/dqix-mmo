import { afterEach, beforeEach, expect, test, vi } from "vitest";
import { trackKeys } from "./input";

// The bits of the engine's key word (engine/runtime/input.c).
const A = 1 << 0;
const UP = 1 << 6;
const L = 1 << 9;
const X = 1 << 10;

/** A page with no DOM: window's events, text fields, and the controllers navigator reports. */
let page: EventTarget;
let pads: unknown[];
beforeEach(() => {
  page = new EventTarget();
  pads = [];
  class HTMLInputElement {}
  vi.stubGlobal("addEventListener", page.addEventListener.bind(page));
  vi.stubGlobal("removeEventListener", page.removeEventListener.bind(page));
  vi.stubGlobal("HTMLInputElement", HTMLInputElement);
  vi.stubGlobal("HTMLTextAreaElement", class {});
  vi.stubGlobal("navigator", { getGamepads: () => pads });
});
afterEach(() => vi.unstubAllGlobals());

function key(type: "keydown" | "keyup", code: string, init: { ctrlKey?: boolean; target?: unknown } = {}) {
  const e = Object.assign(new Event(type, { cancelable: true }), { code, ctrlKey: init.ctrlKey ?? false });
  if (init.target) Object.defineProperty(e, "target", { value: init.target });
  page.dispatchEvent(e);
  return e;
}

test("WASD and the arrows walk, Space and Enter confirm, Tab is the menu", () => {
  const t = trackKeys();
  key("keydown", "KeyW");
  expect(t.read().keys).toBe(UP);
  key("keyup", "KeyW");
  key("keydown", "ArrowUp");
  key("keydown", "Space");
  const tab = key("keydown", "Tab");
  expect(t.read().keys).toBe(UP | A | X);
  expect(tab.defaultPrevented).toBe(true); // focus stays put
  t.dispose();
});

test("a quick tap still presses for 50 ms", () => {
  let now = 1000;
  vi.spyOn(performance, "now").mockImplementation(() => now);
  const t = trackKeys();
  key("keydown", "Tab");
  key("keyup", "Tab");
  expect(t.read().keys).toBe(X);
  now += 49;
  expect(t.read().keys).toBe(X);
  now += 1;
  expect(t.read().keys).toBe(0);
  key("keydown", "Tab"); // held: pressed as long as it's down
  now += 500;
  expect(t.read().keys).toBe(X);
  key("keyup", "Tab");
  expect(t.read().keys).toBe(0);
  vi.restoreAllMocks();
  t.dispose();
});

test("browser shortcuts and typing in a text field never press a button", () => {
  const t = trackKeys();
  const save = key("keydown", "KeyS", { ctrlKey: true });
  key("keydown", "KeyW", { target: new HTMLInputElement() });
  expect(t.read().keys).toBe(0);
  expect(save.defaultPrevented).toBe(false);
  t.dispose();
});

test("a controller's buttons by position (bottom confirms) and its sticks", () => {
  const t = trackKeys();
  const buttons = Array.from({ length: 17 }, (_, i) => ({ pressed: i === 0 || i === 4 }));
  pads = [null, { connected: true, buttons, axes: [1, -0.5, -1, 0] }];
  expect(t.read()).toEqual({ keys: A | L, sticks: { lx: 32767, ly: -16383, rx: -32767 } });
  pads = [];
  expect(t.read()).toEqual({ keys: 0, sticks: { lx: 0, ly: 0, rx: 0 } });
  t.dispose();
});
