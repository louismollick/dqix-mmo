import { expect, test } from "bun:test";
import { ColourSelection } from "./colour.ts";

test("the colour preview wraps within the grid and waits for the outline", () => {
  const preview = new ColourSelection();
  const first = { language: 1, colour: 0, frame: 0 };
  expect(preview.press({ ...first, opening: true }, 32, 1)).toBeUndefined();
  expect(preview.press(first, 32, 1)?.colour).toBe(3);
  expect(preview.show(first, 0, 1)?.frame).toBe(3);
  expect(preview.show({ ...first, colour: 3 }, 1, 2)?.frame).toBe(3);
  expect(preview.show({ ...first, colour: 3, frame: 3 }, 1, 4)?.frame).toBe(3);
  expect(preview.press(first, 64, 2)?.colour).toBe(12);
  expect(preview.show(first, 2, 5)?.colour).toBe(12);
  expect(preview.show(first, 2, 9)).toBe(first);
  expect(preview.press(first, 16, 3)?.colour).toBe(1);
  expect(preview.show(undefined, 3, 10)).toBeUndefined();
  expect(preview.show(first, 3, 11)).toBe(first);
});
