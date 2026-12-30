import { expect, test } from "bun:test";
import { cellPosition } from "./battle-placement.ts";
import { sidestep } from "./battle-walk.ts";

test("sidestepping follows the moving target and pauses before changing direction", () => {
  const actor = { id: 0, cell: 40 },
    origin = cellPosition(actor.cell);
  const clip = { frames: 6, speed: 0.25 };
  const delays = new DataView(new ArrayBuffer(12));
  delays.setInt32(0, 1000, true);
  const east = { ...origin, x: origin.x + 12000 };
  const south = { ...origin, z: origin.z + 12000 };
  function at(tick: number, moving = true) {
    return sidestep(actor, 192, clip, delays, 33, (i) => (moving && i ? south : east), tick);
  }
  expect(at(0).point).toEqual(origin);
  expect(at(1).point.x).toBeLessThan(origin.x);
  expect(at(1, false).point.z).toBeGreaterThan(origin.z);
  expect(at(1).moving).toBe(true);
  expect(at(20).moving).toBe(false);
  expect(at(20).point).toEqual(at(30).point);
  const pause = at(20).pause;
  if (!pause) throw Error("Expected an idle interval");
  // A snap changes the cell, but the next clip keeps its delay and direction.
  const resume = (ticks: number) => sidestep(actor, 192, clip, delays, 33, () => south, ticks, pause);
  expect(resume(pause.delay).point).toEqual(origin);
  expect(resume(pause.delay + 1).point.z).toBeGreaterThan(origin.z);
  expect(at(55).point).not.toEqual(at(30).point);
});
