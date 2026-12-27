import { expect, test } from "bun:test";
import { MODEL_CONFIG, NPC_PIECE } from "@dqix/wire/commands";
import type { Update } from "@dqix/wire/stream";
import { fieldPicture } from "./field.ts";

function body(x: number) {
  const d = new Uint32Array(51);
  d[0] = MODEL_CONFIG;
  d[17] = d[21] = d[25] = 4096;
  d[38] = 0xc19;
  d[48] = x;
  return d;
}

function picture(x: number, name: string): Update {
  const models = new Map<number, never>();
  return {
    frame: 1,
    input: 0,
    models,
    textures: [],
    ghosts: [{ drawing: body(x), models, textures: [] }],
    guests: [],
    memory: [],
    drawing: Uint32Array.of(...body(0), ...body(x), NPC_PIECE, 1, 0, 0, 0, 0, 0, 0),
    scene: { screen: "field" as const, place: 1, map: "", hero: [0, 51], ghosts: [name] },
    movie: null,
    sound: [],
  };
}

test("only matching moving actors blend, in the same camera as the predicted Hero", () => {
  const current = picture(4000, "visitor");
  const point = { x: 0, y: 0, z: 0 };
  const draw = (previous?: Update) => fieldPicture(current, previous, 0, point, { ...point, x: 300 }, 0, []);
  const middle = draw(picture(3600, "visitor"));
  expect(middle.drawing[48]).toBe(300);
  expect(middle.drawing[51 + 48]).toBe(3800);
  expect(middle.ghostOffsets[0]?.x).toBe(-500);
  expect(
    fieldPicture(current, picture(3600, "visitor"), 0, point, point, 0, [], 0.25).ghostOffsets[0]?.x,
  ).toBe(-100);
  expect(draw().drawing[51 + 48]).toBe(4000);
  expect(draw(picture(3600, "new")).ghostOffsets[0]?.x).toBe(-300);
  expect(draw(picture(0, "visitor")).drawing[51 + 48]).toBe(4000);
  expect(current.drawing[48]).toBe(0);
  expect(current.ghosts[0]?.drawing[48]).toBe(4000);
});

test("overlapping party members each move once, in either drawing order", () => {
  const u = picture(0, "visitor");
  u.scene.hero = [51, 102];
  u.drawing = Uint32Array.of(...body(-800), ...body(0), ...body(-400), ...body(-1200));
  u.walk = {
    camera: 0,
    pieces: [],
    blockers: [],
    companions: [102, 0, 153],
    pose: [0, 0, 0, 0, 0, 0, 0, 0, 0],
    scale: 0,
  };
  const point = { x: 0, y: 0, z: 0 };
  const { drawing } = fieldPicture(u, undefined, 51, point, { ...point, x: 300 }, 0, []);
  expect([0, 51, 102, 153].map((at) => (drawing[at + 48] ?? 0) | 0)).toEqual([-500, 300, -100, -900]);
});

test("the minimap catches up one tick after the Hero crosses a pixel boundary", () => {
  const update = picture(0, "visitor");
  const camera = { x: 4000, y: 0, z: 0 };
  const shown = { ...camera, x: 4500 };
  update.drawing[48] = shown.x;
  const offset = (phase: number) => {
    update.walk = {
      camera: 0,
      pieces: [],
      blockers: [],
      companions: [],
      pose: [shown.x, 0, 0, 0, 0, 0, 0, phase, 0],
      scale: 4096,
    };
    return fieldPicture(update, undefined, 0, camera, shown, 0, []).map.x;
  };
  expect(offset(0)).toBe(1);
  expect(offset(1)).toBe(0);
});

test("a field icon follows the blended head through a camera pan without moving the X button", () => {
  const update = picture(4000, "visitor");
  const button = update.drawing.length;
  const sprite = button + 4;
  update.drawing = Uint32Array.of(...update.drawing, 0x31c, 123, 456, 0, 0x31c, 0, 0, 0);
  update.drawing[1] = update.drawing[6] = 4096;
  update.drawing[28] = -8192;
  update.walk = {
    camera: 0,
    pieces: [],
    blockers: [],
    companions: [],
    scale: 0,
    pose: [0, 0, 0, 0, 0, 0, 0, 0, 0],
    prompt: { body: 51, height: 1024, sprite },
  };
  const origin = { x: 0, y: 0, z: 0 };
  const { drawing } = fieldPicture(
    update,
    picture(3600, "visitor"),
    0,
    origin,
    { x: 300, y: 0, z: 0 },
    0,
    [],
  );
  expect(drawing[button + 1]).toBe(123);
  expect(drawing[button + 2]).toBe(456);
  expect(drawing[sprite + 1]).toBe((128 - 12) * 4096 + (3800 - 300) * 64);
  expect(drawing[sprite + 2]).toBe((96 - 12) * 4096);
  expect(update.drawing[sprite + 1]).toBe(0);
});
