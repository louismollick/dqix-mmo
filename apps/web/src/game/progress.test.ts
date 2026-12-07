import { expect, test } from "vitest";
import { LEAD, progressBar } from "./progress";

/** A bar over two phases of 2 s and 8 s, on a clock the test moves. */
function setup() {
  let now = 0;
  const bar = progressBar(
    [
      { name: "a", secs: 2 },
      { name: "b", secs: 8 },
    ],
    () => now,
  );
  const wait = (s: number) => {
    now += s;
  };
  return { bar, wait };
}

test("moves with time through a phase, by its share of the whole", () => {
  const { bar, wait } = setup();
  expect(bar.at()).toBe(0);
  wait(1);
  expect(bar.at()).toBeCloseTo(0.1); // half of a's 20%
});

test("slows near a phase's end and only reaches it when the phase ends", () => {
  const { bar, wait } = setup();
  wait(10);
  const late = bar.at();
  expect(late).toBeGreaterThan(0.19);
  expect(late).toBeLessThan(0.2);
  bar.enter("b");
  expect(bar.at()).toBeCloseTo(0.2);
});

test("goes by the work done when it's further than the time says", () => {
  const { bar, wait } = setup();
  bar.enter("b");
  wait(0.1);
  expect(bar.at(0.5)).toBeCloseTo(0.6);
});

test("time leads the work done by LEAD at most, when the phase can tell it", () => {
  const { bar, wait } = setup();
  bar.enter("b");
  wait(100); // far past the phase's usual time: the bar would be at its end
  expect(bar.at()).toBeCloseTo(0.2 + 0.8 * 0.998, 2);
  const slow = setup();
  slow.bar.enter("b");
  slow.wait(100);
  // a slow device compiling: a tenth done shows a fifth of the phase, not its end
  expect(slow.bar.at(0.1)).toBeCloseTo(0.2 + 0.8 * (0.1 + LEAD));
});

test("never moves back", () => {
  const { bar, wait } = setup();
  bar.enter("b");
  const at = bar.at(0.5);
  wait(0.1);
  expect(bar.at(0)).toBe(at);
  bar.enter("a"); // an earlier phase changes nothing
  expect(bar.phase).toBe("b");
});

test("a slow device's later phases stretch as much", () => {
  const { bar, wait } = setup();
  wait(4); // a took twice its usual time
  bar.enter("b");
  wait(4); // a quarter of b's stretched 16 s
  expect(bar.at()).toBeCloseTo(0.2 + 0.8 * 0.25);
});

test("a slow download doesn't stretch the phases after it", () => {
  let now = 0;
  const bar = progressBar(
    [
      { name: "get", secs: 2, download: true },
      { name: "b", secs: 8 },
    ],
    () => now,
  );
  now = 20; // a slow connection
  bar.enter("b");
  now += 4;
  expect(bar.at()).toBeCloseTo(0.2 + 0.8 * 0.5);
});

test("a phase of 0 s holds the bar where it is", () => {
  let now = 0;
  const bar = progressBar(
    [
      { name: "a", secs: 2 },
      { name: "wait", secs: 0, download: true },
      { name: "b", secs: 8 },
    ],
    () => now,
  );
  now = 2;
  bar.enter("wait");
  expect(bar.at()).toBeCloseTo(0.2);
  now = 30;
  expect(bar.at()).toBeCloseTo(0.2);
  bar.enter("b");
  now += 4;
  expect(bar.at()).toBeCloseTo(0.2 + 0.8 * 0.5); // the wait doesn't stretch b
});
