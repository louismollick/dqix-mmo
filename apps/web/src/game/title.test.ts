import { expect, test } from "vitest";
import { DS_BIT } from "./input";
import { WALK_FLAG } from "./ram";
import { type TitleStep, titleSkip } from "./title";

const A = 1 << DS_BIT.a;

/** The title's walk flag (0x02109DA4) frame by frame, as the native engine showed it. */
function game(walk: (frame: number) => number) {
  let frame = 0;
  return {
    at: (f: number) => {
      frame = f;
    },
    read: { u8: (a: number) => (a === WALK_FLAG ? walk(frame) : 0), u16: () => 0, u32: () => 0 },
  };
}

/** Runs the skip from `from` until it's over: each frame's step. */
function run(g: ReturnType<typeof game>, from: number, cover: boolean) {
  const skip = titleSkip(cover);
  const steps = new Map<number, TitleStep>();
  for (let f = from; f < from + 5000; f++) {
    g.at(f);
    const s = skip(g.read, f);
    if (!s) break;
    steps.set(f, s);
  }
  return steps;
}
const covered = (steps: Map<number, TitleStep>) => [...steps].filter(([, s]) => s.cover).map(([f]) => f);
const pressed = (steps: Map<number, TitleStep>) => [...steps].filter(([, s]) => s.keys === A).map(([f]) => f);

test("from power-on (?hero=): A from the start, the logos uncovered, over once the menu took A", () => {
  // the title took presses at 760, its menu the A at 882 (garbage before the game clears RAM)
  const steps = run(
    game((f) => (f < 60 || (f >= 760 && f < 882) ? 1 : 0)),
    0,
    false,
  );
  expect(pressed(steps)[0]).toBe(0);
  expect(Math.max(...pressed(steps))).toBeLessThan(882);
  expect(covered(steps)[0]).toBe(760);
  // covered while the title fades out, nothing pressed, then over
  expect(steps.get(897)).toEqual({ keys: 0, cover: true });
  expect(steps.has(898)).toBe(false);
});

test("a Hero picked over the held title: covered at once, over 16 frames after the menu took A", () => {
  const steps = run(
    game((f) => ((f >= 6867 && f < 6983) || f >= 6990 ? 1 : 0)),
    6780,
    true,
  );
  expect(covered(steps)[0]).toBe(6780);
  expect(pressed(steps)[0]).toBe(6780);
  expect(Math.max(...steps.keys())).toBe(6983 + 15);
  for (let f = 6983; f <= 6998; f++) expect(steps.get(f)?.keys).toBe(0);
});

test("a quick save: A through its messages and backup (the flag 1 all along), over when it loads", () => {
  const steps = run(
    game((f) => (f >= 759 && f < 1304 ? 1 : 0)),
    0,
    false,
  );
  expect(Math.max(...pressed(steps))).toBeGreaterThan(1280);
  expect(Math.max(...steps.keys())).toBe(1304 + 15);
});

test("gives the buttons back when the title never takes the A, or never takes presses", () => {
  expect(
    run(
      game((f) => (f >= 900 ? 1 : 0)),
      0,
      false,
    ).size,
  ).toBe(2100);
  expect(
    run(
      game(() => 0),
      0,
      false,
    ).size,
  ).toBe(1800);
});
