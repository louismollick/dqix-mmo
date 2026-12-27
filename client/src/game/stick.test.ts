import { expect, test } from "bun:test";
import { FRAME_MS, stickButtons } from "@dqix/wire/messages";
import { HeldButtons } from "./dialogue.ts";
import { stick } from "./input.ts";

test("the stick samples the latest heading at movement speed, including across zero", () => {
  const turn = stick();
  const read = (a: number, t: number, r = 32767) =>
    turn(r * Math.sin((a * Math.PI) / 64), r * Math.cos((a * Math.PI) / 64), t * FRAME_MS);
  expect(read(127, 0)).toBe(127);
  expect(read(0, 1)).toBe(127);
  expect(read(1, 2)).toBe(1);
  expect(read(1.6, 5)).toBe(1);
  expect(read(1.8, 6)).toBe(2);
  expect(read(2, 7, 7000)).toBe(2);
  expect(read(2, 7, 6000)).toBeUndefined();
  expect(read(2, 7, 7000)).toBeUndefined();
  expect(read(2, 7, 9000)).toBe(2);
  const steps = new Set<number>();
  for (let i = 0; i < 128; i++) {
    const a = read(i, 10 + i * 3);
    expect(a).toBe(i);
    steps.add(stickButtons(i));
  }
  expect(steps.size).toBe(8);
});

test("a stick held across a menu resumes at its latest heading without extra cursor presses", () => {
  const keys = new HeldButtons();
  keys.change(16, undefined, 30);
  expect(keys.submit(16).angle).toBe(30);
  keys.beginMenu();
  expect(keys.held).toBe(0);
  expect(keys.submit(0)).toEqual({ type: "input", buttons: 0, number: 2 });
  expect(keys.change(16, undefined, 33).buttons).toBe(0);
  expect(keys.change(64, undefined, 62).buttons).toBe(64);
  expect(keys.change(64, undefined, 63).buttons).toBe(0);
  expect(keys.capture(false)).toBe(64);
  expect(keys.submit(64)).toEqual({ type: "input", buttons: 64, angle: 63, number: 3 });
  keys.change(64);
  expect(keys.submit(64).angle).toBeUndefined();
});

test("a queued native menu direction cannot borrow a later stick heading", () => {
  const keys = new HeldButtons();
  keys.beginMenu();
  keys.change(16, undefined, 32);
  const queued = keys.edges;
  keys.change(64, undefined, 64);
  keys.capture(false);
  expect(keys.submit(queued)).toEqual({ type: "input", buttons: 16, number: 1 });
  expect(keys.submit(64).angle).toBe(64);
});
