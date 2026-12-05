import { expect, test } from "vitest";
import { DS_BIT } from "./input";
import { WALK_FLAG } from "./ram";
import { titleSkip } from "./title";

const A = 1 << DS_BIT.a;
/** The Enhanced layout's modes (engine/runtime/layout.h). */
const WORLD = 0;
const PAGES = 1;
const SINGLE = 2;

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

/** Runs the skip from `from` until it's over: each frame's buttons (`mode`: the layout's, by frame; Classic: none). */
function run(
  g: ReturnType<typeof game>,
  from: number,
  mode: (frame: number) => number | null = () => null,
  newHero = false,
) {
  const skip = titleSkip(newHero);
  const steps = new Map<number, number>();
  for (let f = from; f < from + 5000; f++) {
    g.at(f);
    const s = skip(g.read, f, mode(f));
    if (s === null) break;
    steps.set(f, s);
  }
  return steps;
}
const pressed = (steps: Map<number, number>) => [...steps].filter(([, s]) => s === A).map(([f]) => f);

test("from power-on (?hero=): A from the start, over once the menu took A and the title faded", () => {
  // the title took presses at 760, its menu the A at 882 (garbage before the game clears RAM)
  const steps = run(
    game((f) => (f < 60 || (f >= 760 && f < 882) ? 1 : 0)),
    0,
  );
  expect(pressed(steps)[0]).toBe(0);
  expect(Math.max(...pressed(steps))).toBeLessThan(882);
  // nothing pressed while the title fades out, then over
  expect(steps.get(897)).toBe(0);
  expect(steps.has(898)).toBe(false);
});

test("a Hero picked over the held title: over 16 frames after the menu took A", () => {
  const steps = run(
    game((f) => ((f >= 6867 && f < 6983) || f >= 6990 ? 1 : 0)),
    6780,
  );
  expect(pressed(steps)[0]).toBe(6780);
  expect(Math.max(...steps.keys())).toBe(6983 + 15);
  for (let f = 6983; f <= 6998; f++) expect(steps.get(f)).toBe(0);
});

test("Enhanced: on until character creation shows both its pages, not its top page alone as it fades in", () => {
  // measured in the browser: the A at 1840, the movie's layout (its top screen alone) until 1909
  const steps = run(
    game((f) => (f >= 760 && f < 1840 ? 1 : 0)),
    1600,
    (f) => (f < 1909 ? SINGLE : PAGES),
    true,
  );
  expect(Math.max(...steps.keys())).toBe(1908);
});

test("Enhanced: on until the field fills the window, not the logos' two pages left over; at most SETTLE frames", () => {
  const field = run(
    game((f) => (f >= 760 && f < 882 ? 1 : 0)),
    0,
    (f) => (f < 950 ? PAGES : WORLD),
  );
  expect(Math.max(...field.keys())).toBe(949);
  const never = run(
    game((f) => (f >= 760 && f < 882 ? 1 : 0)),
    0,
    () => SINGLE,
  );
  expect(Math.max(...never.keys())).toBe(882 + 599);
});

test("a quick save: A through its messages and backup (the flag 1 all along), over when it loads", () => {
  const steps = run(
    game((f) => (f >= 759 && f < 1304 ? 1 : 0)),
    0,
  );
  expect(Math.max(...pressed(steps))).toBeGreaterThan(1280);
  expect(Math.max(...steps.keys())).toBe(1304 + 15);
});

test("gives the buttons back when the title never takes the A, or never takes presses", () => {
  expect(
    run(
      game((f) => (f >= 900 ? 1 : 0)),
      0,
    ).size,
  ).toBe(2100);
  expect(
    run(
      game(() => 0),
      0,
    ).size,
  ).toBe(1800);
});
