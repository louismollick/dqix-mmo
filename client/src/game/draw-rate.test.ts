import { expect, test } from "bun:test";
import { DrawRate } from "./draw-rate.ts";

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
