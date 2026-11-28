import { expect, test } from "vitest";
import { RateLimit } from "./rate";

test("allows a burst, then refills at the rate", () => {
  const r = new RateLimit(10, 3, 0);
  expect([r.take(0), r.take(0), r.take(0), r.take(0)]).toEqual([true, true, true, false]);
  expect(r.take(100)).toBe(true); // 100 ms = one token at 10/s
  expect(r.take(100)).toBe(false);
});
