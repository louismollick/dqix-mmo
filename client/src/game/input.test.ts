import { expect, test } from "bun:test";
import { DS_BIT, openingKeys, trackKeys } from "./input.ts";
import { touchPad } from "./touch.ts";

test("holding a skip shortcut through the jump does not open the field menu", () => {
  for (const key of [DS_BIT.x, DS_BIT.start]) {
    const skip = openingKeys(),
      button = 1 << key,
      walk = 1 << DS_BIT.down;
    expect(skip(button, true)).toEqual({ ask: true, buttons: 0 });
    expect(skip(button, true)).toEqual({ ask: false, buttons: 0 });
    expect(skip(button | walk, false)).toEqual({ ask: false, buttons: walk });
    expect(skip(0, false)).toEqual({ ask: false, buttons: 0 });
    expect(skip(button, false)).toEqual({ ask: false, buttons: button });
    expect(skip(button, true)).toEqual({ ask: false, buttons: 0 });
  }
});

test("rapid taps have separate releases even within one frame", () => {
  const keys = trackKeys();
  try {
    for (const bit of [DS_BIT.b, DS_BIT.b, DS_BIT.b, DS_BIT.x]) {
      touchPad.press(bit);
      expect(keys.read().keys).toBe(1 << bit);
      touchPad.release(bit);
      expect(keys.read().keys).toBe(0);
    }
  } finally {
    touchPad.clear();
    keys.dispose();
  }
});

test("returning to a held controller resumes walking without pressing A again", () => {
  let available = true;
  const confirm = { pressed: true };
  const buttons = Array.from({ length: 16 }, () => ({ pressed: false }));
  buttons[0] = confirm;
  buttons[14] = { pressed: true };
  const original = Object.getOwnPropertyDescriptor(navigator, "getGamepads");
  Object.defineProperty(navigator, "getGamepads", {
    configurable: true,
    value: () => (available ? [{ connected: true, mapping: "standard", buttons, axes: [-1, 0] }] : []),
  });
  const keys = trackKeys();
  try {
    expect(keys.read().keys).toBe(33);
    dispatchEvent(new Event("blur"));
    expect(keys.read()).toMatchObject({ keys: 32, sticks: { lx: -32767 } });
    // A missing sample while unfocused isn't a button release.
    available = false;
    expect(keys.read().keys).toBe(0);
    available = true;
    expect(keys.read().keys).toBe(32);
    confirm.pressed = false;
    expect(keys.read().keys).toBe(32);
    confirm.pressed = true;
    expect(keys.read().keys).toBe(33);
  } finally {
    keys.dispose();
    if (original) Object.defineProperty(navigator, "getGamepads", original);
    else Reflect.deleteProperty(navigator, "getGamepads");
  }
});
