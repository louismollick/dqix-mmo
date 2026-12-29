import { expect, test } from "bun:test";
import { VolumeSelection } from "./volume.ts";

const volume = {
  language: 1,
  music: 3,
  effects: 2,
  input: { revision: "test", cursor: 0 },
  arrow: { row: 0, phase: 2 },
};
test("preview one volume step until the game samples the press", () => {
  const levels = new VolumeSelection();
  expect(levels.press(volume, 16, 5)?.music).toBe(4);
  expect(volume.music).toBe(3);
  expect(levels.show(volume, 4, 50)?.music).toBe(4);
  expect(levels.show(volume, 5, 51)?.music).toBe(4);
  expect(levels.show({ ...volume, music: 4 }, 5, 52)?.music).toBe(4);
  expect(levels.press({ ...volume, music: 4 }, 32, 6)?.music).toBe(3);
  expect(levels.show(volume, 6, 53)).toBe(volume);
});
test("a missed level change expires, and closing or changing rows never predicts a new press", () => {
  const levels = new VolumeSelection();
  expect(levels.press({ ...volume, music: 5 }, 16, 1)).toBeUndefined();
  expect(levels.press({ ...volume, input: { revision: "test", cursor: 1 } }, 32, 1)).toBeUndefined();
  const effects = { ...volume, input: { revision: "test", cursor: 1 }, arrow: { row: 1, phase: 4 } };
  expect(levels.press(effects, 32, 1)?.effects).toBe(1);
  expect(levels.show(effects, 1, 7)?.effects).toBe(1);
  expect(levels.show(effects, 1, 9)).toBe(effects);
  expect(levels.press(effects, 32, 2)?.effects).toBe(1);
  expect(levels.show(undefined, 1, 10)).toBeUndefined();
  expect(levels.show(effects, 2, 11)).toBe(effects);
});
