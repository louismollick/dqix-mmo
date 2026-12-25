import { expect, test } from "bun:test";
import { FlatPicture } from "./flat.ts";
import { Polygons } from "./geometry.ts";
import { Layout } from "./layout.ts";
import { portraitBox } from "./portrait.ts";
import { classic, stylus } from "./screens.ts";

function award(overlays: number[]) {
  const main = new FlatPicture();
  main.hasWorld = true;
  const second = new FlatPicture();
  for (let y = 20; y < 90; y++) second.front.fill(0x0c0c0c, 256 * y + 40, 256 * y + 216);
  return new Layout(43).update({
    main,
    second,
    isMainOnTop: true,
    polygons: new Polygons(),
    scene: { overlays, place: 1, map: "" },
    movie: null,
  });
}

test("a fresh display sees battle rewards without seeing a command first", () => {
  expect(award([0]).pieces.some((p) => p.solid === 0.7)).toBe(true);
  expect(award([3]).pieces.some((p) => p.solid === 0.7)).toBe(false);
});
test("Classic keeps a full lower screen with a separate non-interactive upper screen", () => {
  for (const mainOnTop of [true, false]) {
    const plan = classic(award([0]), 1280, 720, mainOnTop, false);
    expect(plan.pieces.map((p) => p.from)).toEqual(mainOnTop ? ["second", "main"] : ["main", "second"]);
    expect(stylus(plan, 1280, 720, mainOnTop, { x: 0.5, y: 0.5 })).toEqual({ x: 128, y: 96 });
    expect(stylus(plan, 1280, 720, mainOnTop, { x: 0.01, y: 0.5 })).toBeUndefined();
    expect(stylus(plan, 1280, 720, mainOnTop, { x: 0.8, y: 0.9 })).toBeUndefined();
  }
});
test("a click goes to the lower screen's original coordinates after scaling", () => {
  const plan = award([0]);
  const box = plan.pieces.find((p) => p.solid === 0.7)?.to;
  if (!box) throw new Error("no award");
  expect(stylus(plan, 684, 384, true, { x: 0.5, y: (box.y + box.h / 2) / 192 })).toEqual({ x: 128, y: 55 });
  expect(stylus(plan, 684, 384, true, { x: 0.5, y: 0.95 })).toBeUndefined();
});

test("a portrait stays centred on the Hero through letterboxing and Classic scaling", () => {
  const model = new Polygons();
  model.vertexCount = 2;
  model.positions.set([-10, 20, 0, 96, 10, -20, 0, 96]);
  const main = new FlatPicture();
  main.hasWorld = true;
  const plan = new Layout(43).update({
    main,
    second: new FlatPicture(),
    isMainOnTop: false,
    polygons: new Polygons(),
    scene: { overlays: [3], place: 1, map: "" },
    movie: null,
  });
  for (const screen of [plan, classic(plan, 1368, 768, false, false)]) {
    const box = portraitBox(model, screen, 1368, 768);
    if (!box) throw new Error("Missing portrait");
    expect(box.x + box.w / 2).toBeCloseTo(684);
    expect(box.y).toBeCloseTo((76 - 0.8) * 4);
    expect(box.w / box.h).toBeCloseTo(0.75);
  }
  model.positions[1] = 96;
  expect(portraitBox(model, plan, 1368, 768)).toBeUndefined();
  model.positions[1] = -19;
  expect(portraitBox(model, plan, 1368, 768)).toBeUndefined();
});
