import { expect, test, vi } from "vitest";
import { type BenchResult, compare, refreshRate } from "../bench-compare";

function result(frames: [number, number]): BenchResult {
  return {
    meta: {
      commit: "test",
      dirty: false,
      date: "",
      machine: "",
      os: "",
      chrome: "",
      rafHz: 60,
      gl: "",
      load: [],
      save: "",
      display: "enhanced",
      size: "1080p",
      headless: true,
      prebuilt: false,
    },
    scenarios: { field: { frames, runs: [1, 2, 3].map(() => ({ engineMs: 4 })) } },
  };
}

// A saved 10-second result and a new 5-second one used to look comparable.
test("different frame windows can't produce a clean verdict", () => {
  const names = { before: "before", after: "after" };
  const short = result([2400, 2700]);
  expect(compare(short, short, names)).toBe(0);
  expect(() => compare(result([2400, 3000]), short, names)).toThrow("different engine frames");
});

// Counting the first callback as a full frame made the same display read 60 or 61 Hz.
test("refresh rate is independent of when the first callback arrives", async () => {
  vi.spyOn(performance, "now").mockReturnValue(0);
  try {
    for (const offset of [0, 8, 16]) {
      let n = 0;
      vi.stubGlobal("requestAnimationFrame", (tick: FrameRequestCallback) =>
        tick(offset + (n++ * 1000) / 60),
      );
      expect(await refreshRate()).toBeCloseTo(60);
    }
  } finally {
    vi.unstubAllGlobals();
    vi.restoreAllMocks();
  }
});
