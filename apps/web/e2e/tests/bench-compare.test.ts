import { expect, test } from "vitest";
import { type BenchResult, compare } from "../bench-compare";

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
