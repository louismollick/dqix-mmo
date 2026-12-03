import { expect, test } from "vitest";
import { DS_BIT } from "./input";
import { DRAW_EVERY, inScene, type SceneFrame, sceneSkip } from "./scene";

const A = 1 << DS_BIT.a;
const none = { topBlank: false, scene: false, battle: false, nameKeys: false, menuPage: false };
const letterboxed: SceneFrame = { hud: { ...none, scene: true }, free: false };
const fade: SceneFrame = { hud: { ...none, topBlank: true }, free: false };
const field: SceneFrame = { hud: none, free: true };

/** Runs a skip over the game's frames (each frame's SceneFrame), the engine drawing one in DRAW_EVERY: its presses, and the frame it ended (-1: not). */
function run(frames: (f: number) => SceneFrame, upto = 20000) {
  const skip = sceneSkip();
  const presses: number[] = [];
  for (let f = 1000; f < 1000 + upto; f++) {
    const keys = skip(frames(f), f, f % DRAW_EVERY === 0);
    if (keys === null) return { presses, end: f };
    if (keys) presses.push(f);
    expect(keys === 0 || keys === A).toBe(true); // A alone, never another button
  }
  return { presses, end: -1 };
}

test("a scene: the Hero not free, the top screen letterboxed or black; not a talk, a menu or a battle", () => {
  expect(inScene(letterboxed)).toBe(true);
  expect(inScene(fade)).toBe(true);
  expect(inScene(field)).toBe(false);
  expect(inScene({ hud: none, free: false })).toBe(false); // a talk or a menu over the field
  expect(inScene({ hud: { ...none, topBlank: true, battle: true }, free: false })).toBe(false); // a battle fading in
  expect(inScene({ hud: { ...none, scene: true, menuPage: true }, free: false })).toBe(false);
});

test("A pressed through the scene, over once the Hero is free in view on two drawn frames", () => {
  const { presses, end } = run((f) => (f < 5000 ? letterboxed : field));
  expect(presses[0]).toBe(1000);
  expect(presses.every((f) => f < 5000)).toBe(true); // nothing pressed once free
  expect(end).toBe(5040); // the drawn frames 5010 and 5040, both in view
});

test("free in a fade between two scenes: the skip goes on", () => {
  // free for 170 frames in black, then the next scene, then the field
  const { end } = run((f) =>
    f < 3000
      ? letterboxed
      : f < 3170
        ? { hud: { ...none, topBlank: true }, free: true }
        : f < 6000
          ? letterboxed
          : field,
  );
  expect(end).toBeGreaterThan(6000);
});

test("a battle starting ends it (the player fights), its flag in the fades after one doesn't", () => {
  expect(
    run((f) => (f < 4000 ? letterboxed : { hud: { ...none, battle: true, topBlank: true }, free: false }))
      .end,
  ).toBe(4000);
  const after = run((f) =>
    f < 3000
      ? { hud: { ...none, battle: true, topBlank: true }, free: true }
      : f < 5000
        ? letterboxed
        : field,
  );
  expect(after.end).toBeGreaterThan(5000);
});

test("a scene that never hands control back stops after 15 minutes of the game's time", () => {
  expect(run(() => letterboxed, 60 * 60 * 20).end).toBe(1000 + 60 * 60 * 15);
});
