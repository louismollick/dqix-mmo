import { expect, test } from "vitest";
import { dqvcRestock, dqvcWeek } from "./dqvc";

test("DQVC's weeks start on Fridays at 08:00 UTC, the original service's restock", () => {
  expect(dqvcWeek(Date.UTC(2010, 6, 16, 8))).toBe(0);
  expect(dqvcWeek(Date.UTC(2026, 10, 27, 7, 59))).toBe(853);
  expect(dqvcWeek(Date.UTC(2026, 10, 27, 8))).toBe(854); // a Friday
  expect(new Date(dqvcRestock(854)).toISOString()).toBe("2026-12-04T08:00:00.000Z");
  expect(new Date(dqvcRestock(854)).getUTCDay()).toBe(5);
});
