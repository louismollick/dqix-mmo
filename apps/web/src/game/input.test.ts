import { afterEach, beforeEach, expect, test, vi } from "vitest";
import { trackKeys } from "./input";
import { touchPad } from "./touch";

// The bits of the engine's key word (engine/runtime/input.c).
const A = 1 << 0;
const UP = 1 << 6;
const L = 1 << 9;
const X = 1 << 10;

/** A page with no DOM: window's events, text fields, the controllers navigator reports, and the clock. */
let page: EventTarget;
let pads: unknown[];
let now: number;
beforeEach(() => {
  page = new EventTarget();
  pads = [];
  now = 1000;
  class HTMLInputElement {}
  vi.stubGlobal("addEventListener", page.addEventListener.bind(page));
  vi.stubGlobal("removeEventListener", page.removeEventListener.bind(page));
  vi.stubGlobal("HTMLInputElement", HTMLInputElement);
  vi.stubGlobal("HTMLTextAreaElement", class {});
  vi.stubGlobal("navigator", { getGamepads: () => pads });
  vi.spyOn(performance, "now").mockImplementation(() => now);
});
afterEach(() => {
  vi.unstubAllGlobals();
  vi.restoreAllMocks();
});

type Init = { key?: string; ctrlKey?: boolean; repeat?: boolean; target?: unknown };
function key(type: "keydown" | "keyup", code: string, init: Init = {}) {
  const e = Object.assign(new Event(type, { cancelable: true }), {
    code,
    key: init.key ?? code,
    ctrlKey: init.ctrlKey ?? false,
    repeat: init.repeat ?? false,
  });
  if (init.target) Object.defineProperty(e, "target", { value: init.target });
  page.dispatchEvent(e);
  return e;
}
/** A standard-mapping controller with these buttons pressed. */
const pad = (pressed: number[], axes = [0, 0, 0, 0], mapping = "standard") => ({
  connected: true,
  mapping,
  buttons: Array.from({ length: 17 }, (_, i) => ({ pressed: pressed.includes(i) })),
  axes,
});

test("WASD and the arrows walk, Space and Enter confirm, Tab is the menu", () => {
  const t = trackKeys();
  key("keydown", "KeyW");
  expect(t.read().keys).toBe(UP);
  key("keyup", "KeyW");
  now += 100;
  key("keydown", "ArrowUp");
  key("keydown", "Space");
  const tab = key("keydown", "Tab");
  expect(t.read().keys).toBe(UP | A | X);
  expect(tab.defaultPrevented).toBe(true); // focus stays put
  t.dispose();
});

test("W and ↑ held: letting go of one still walks", () => {
  const t = trackKeys();
  key("keydown", "KeyW");
  key("keydown", "ArrowUp");
  key("keyup", "ArrowUp");
  now += 100;
  expect(t.read().keys).toBe(UP);
  key("keyup", "KeyW");
  expect(t.read().keys).toBe(0);
  t.dispose();
});

test("a quick tap still presses for 50 ms", () => {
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
  t.dispose();
});

test("a key's repeats never start a press (Enter still held after sending a chat line)", () => {
  const t = trackKeys();
  key("keydown", "Enter", { repeat: true });
  expect(t.read().keys).toBe(0);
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

test("letting go of Cmd lets go of everything (macOS sends no keyup for keys released under it)", () => {
  const t = trackKeys();
  key("keydown", "KeyD");
  key("keyup", "MetaLeft", { key: "Meta" });
  now += 100;
  expect(t.read().keys).toBe(0);
  t.dispose();
});

test("a controller's buttons by position (bottom confirms) and its sticks", () => {
  const t = trackKeys();
  pads = [null, pad([0, 4], [1, -0.5, -1, 0])];
  expect(t.read()).toEqual({ keys: A | L, sticks: { lx: 32767, ly: -16383, rx: -32767 } });
  pads = [];
  now += 100;
  expect(t.read()).toEqual({ keys: 0, sticks: { lx: 0, ly: 0, rx: 0 } });
  t.dispose();
});

test("a controller button seen for one poll still presses for 50 ms", () => {
  const t = trackKeys();
  pads = [pad([3])];
  expect(t.read().keys).toBe(X);
  pads = [pad([])];
  now += 16;
  expect(t.read().keys).toBe(X);
  now += 34;
  expect(t.read().keys).toBe(0);
  t.dispose();
});

test("only a controller with the standard mapping counts", () => {
  const t = trackKeys();
  pads = [pad([0], [0, 0, -1, 0], ""), pad([3])];
  expect(t.read()).toEqual({ keys: X, sticks: { lx: 0, ly: 0, rx: 0 } });
  t.dispose();
});

test("the touch controls press with the keys: a tap between two frames still counts, the stick pushed further wins", () => {
  const t = trackKeys();
  touchPad.clear();
  touchPad.press(0);
  touchPad.release(0); // let go before the frame read it
  expect(t.read().keys).toBe(A);
  now += 30;
  expect(t.read().keys).toBe(A); // held MIN_PRESS_MS
  now += 30;
  expect(t.read().keys).toBe(0);
  touchPad.press(10);
  key("keydown", "KeyW");
  expect(t.read().keys).toBe(X | UP);
  touchPad.stick(-20000, 3000);
  pads = [pad([], [0.1, 0.5, 0, 0])];
  expect(t.read().sticks).toEqual({ lx: -20000, ly: Math.round(0.5 * 32767), rx: 0 });
  touchPad.clear();
  expect(t.read().sticks.lx).toBe(Math.round(0.1 * 32767));
  t.dispose();
});
