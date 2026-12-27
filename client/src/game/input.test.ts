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
