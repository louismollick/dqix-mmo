import { expect, test } from "bun:test";
import { attackView, lunge } from "./battle-motion.ts";

test("closing before a swing waits for the braking step only when outside reach", () => {
  const start = { x: 0, y: 0, z: 0 };
  const attack = (x: number, close = true) =>
    lunge(start, { ...start, x }, 1024, [
      ...(close ? [{ op: 77, args: [0.75] }] : []),
      { op: 3, args: [7, "near"] },
      { op: 26, args: [7, 380] },
      { op: 7, args: [] },
    ]);
  const near = attack(4095),
    far = attack(5120);
  expect(near.steps).toEqual([]);
  expect(near.goal).toEqual(start);
  expect(far.steps.map((p) => p.x)).toEqual([256, 448]);
  expect(far.goal.x).toBe(448);
  expect(far.script.delay).toBe(near.script.delay + 1);
  expect(attack(5120, false).script.delay).toBe(near.script.delay);
});

test("a continuous shot keeps the orbit at first and eventually chooses another side", () => {
  const shot = (seed: number, streak: number) => attackView(seed, streak, false, 0, 192, 42);
  expect(shot(1, 0).side).toBeUndefined();
  expect(shot(1, 0).streak).toBe(1);
  expect(shot(1, 5).side).toBeDefined();
  const views = Array.from({ length: 64 }, (_, i) => shot(i, 2));
  expect(views.some((x) => x.side !== undefined)).toBeTrue();
  expect(views.some((x) => x.side === undefined)).toBeTrue();
  expect(views).toEqual(views.map((_, i) => shot(i, 2)));
});
