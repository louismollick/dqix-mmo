import { expect, test } from "bun:test";
import { FRAME_MS } from "@dqix/wire/messages";
import { Clock, DrawRate } from "./draw-rate.ts";

test("battery saver presents 30 times per second at different refresh rates and never catches up after a pause", () => {
  for (const hz of [60, 90, 120, 144, 240]) {
    const rate = new DrawRate();
    rate.saver = true;
    let draws = 0;
    for (let i = 0; i < 5 * hz; i++) if (rate.due((i * 1000) / hz)) draws++;
    expect(draws).toBe(150);
    expect(rate.due(12345)).toBe(true);
    expect(rate.due(12355)).toBe(false);
    rate.saver = false;
    expect(rate.due(12360)).toBe(true);
  }
});

test("a burst after a stall adds at most two frames of display delay", () => {
  const clock = new Clock();
  for (let frame = 1; frame <= 360; frame++) {
    const now = Math.max(frame * FRAME_MS, frame > 120 ? 155 * FRAME_MS : 0) + 60;
    clock.arrived(frame, now);
    expect(clock.due(frame)).toBeLessThanOrEqual(now + 2 * FRAME_MS + 0.001);
    if (frame === 155) expect(clock.due(153)).toBeLessThanOrEqual(now + 0.001);
  }
  expect(clock.wait).toBeCloseTo(0);
});

test("short network jitter still plays at an even cadence", () => {
  const clock = new Clock();
  for (let frame = 1; frame <= 150; frame++) {
    const now = frame * FRAME_MS + (frame % 2 ? 85 : 65);
    clock.arrived(frame, now);
    expect(clock.due(frame)).toBeCloseTo(frame * FRAME_MS + 85);
  }
});
