import { expect, test } from "bun:test";
import { DS_BIT, openingKeys } from "./input.ts";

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
