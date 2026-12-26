import { expect, test } from "bun:test";
import { TickWindows } from "./load-probe.ts";

test("the slowest player and whole seconds without commits count even if polling stalls", () => {
  const windows = new TickWindows([10, 20]);
  const tick = (ms: number, ...values: number[]) =>
    windows.committed(
      ms,
      values.map((frame) => ({ peer: { data: { game: { frame } } } })),
    );
  tick(999, 13, 22);
  tick(1000, 14, 23);
  tick(1999, 15, 25);
  tick(4020, 16, 26);
  expect(windows.rates).toEqual([2, 2, 0, 0]);
});
