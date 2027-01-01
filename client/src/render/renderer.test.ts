import { expect, test } from "bun:test";
import { meshModel } from "../../test/mesh-model.ts";
import { FlatPicture, HOW } from "./flat.ts";
import { Geometry, Polygons } from "./geometry.ts";
import { Layout, type Shown } from "./layout.ts";
import { fieldPlan, menuPlan } from "./renderer.ts";
import { stylus } from "./screens.ts";
import { backdropSide } from "./wide.ts";
import { meshClip } from "./world.ts";

test("the pot's room is clipped to its inset, but the field can fill widescreen", () => {
  const view = { side: 32, scale: 3 };
  expect(meshClip([20, 120, 60, 50], view)).toEqual([156, 66, 180, 150]);
  expect(meshClip([0, 0, 256, 192], view)).toBeUndefined();
});

function field(): Shown {
  const main = new FlatPicture();
  main.hasWorld = true;
  main.front.fill(1 << 24);
  const polygons = new Polygons();
  polygons.count = 1;
  polygons.vertexCount = 4;
  polygons.corners.set([0, 1, 2, 3]);
  polygons.positions.set([-96, 96, 0, 96, 96, 96, 0, 96, 96, -96, 0, 96, -96, -96, 0, 96]);
  return {
    main,
    second: new FlatPicture(),
    isMainOnTop: false,
    polygons,
    scene: { screen: "field", place: 1, map: "" },
  };
}

test("only exposed cinematic backdrops get black sides, without moving the field or stylus", () => {
  const layout = new Layout();
  const shown = field();
  const plan = (side: number) => fieldPlan(layout, shown, side);
  // A pair of overlapping sky layers. Each ends sooner on a different side.
  function layer(left: number, right: number) {
    const vertex = (x: number, y: number) => ((x / 2) & 1023) | (y << 10);
    const model = meshModel(
      Uint32Array.of(
        0x24242440,
        1,
        vertex(left, 80),
        vertex(right, 80),
        vertex(right, 0),
        0x4124,
        vertex(left, 0),
      ),
    );
    return new Geometry().run(model.picture(...model.part())).meshes[0];
  }
  const { meshes } = shown.polygons;
  meshes.push(layer(-160, 192), layer(-192, 160));
  shown.backdropSide = backdropSide(shown.polygons);
  expect(shown.backdropSide).toBe(32);
  expect(plan(32).isNarrow).toBeFalse();
  for (const side of [43, 80]) {
    const shot = plan(side);
    expect(shot.isNarrow).toBeTrue();
    expect(shot.width).toBe(256 + 2 * side);
    expect(stylus(shot, shot.width, 192, false, { x: 0.5, y: 0.5 })).toEqual({ x: 128, y: 96 });
  }
  delete shown.backdropSide;
  expect(plan(80).isNarrow).toBeFalse();
  meshes.push(layer(-64, 64));
  expect(backdropSide(shown.polygons)).toBe(Infinity);
});

test("X hides the wing in the held walk even if the server drew more actors", () => {
  function withWing(extra: number) {
    const shown = field();
    const p = shown.polygons;
    const w = 0x400000;
    const x = (screen: number) => ((screen - 128) * w) / 128;
    const y = (screen: number) => Math.round(((96 - screen) * w) / 96);
    p.positions.set([x(212), y(8), 0, w, x(244), y(8), 0, w, x(244), y(40), 0, w, x(212), y(40), 0, w], 16);
    p.corners.set([4, 5, 6, 7], 4 * (1 + extra));
    p.count = 2 + extra;
    p.vertexCount = 8;
    return shown;
  }
  const layout = new Layout();
  const server = withWing(4);
  const last = fieldPlan(layout, server, 43);
  expect(last.world.menuButton).toBe(5);
  expect(menuPlan(last, new FlatPicture(), withWing(0).polygons).world.menuButton).toBe(1);
  expect(last.world.menuButton).toBe(5);
  expect(fieldPlan(layout, server, 43, withWing(0).polygons).world.menuButton).toBe(1);
});

test("reconnecting at a shop never saves the greeting as scenery for Buy", () => {
  const shown = field();
  const layout = new Layout();
  shown.scene.dialogue = {
    shopGreeting: true,
    page: { revision: "shop", text: "", end: "script" },
    ahead: [],
    muted: false,
    layer: "world",
    frame: 1,
    position: 0,
    limit: 0,
    waiting: true,
  };
  for (let i = 0; i < 20; i++) expect(fieldPlan(layout, shown, 43).keepsWorld).toBeFalse();
  delete shown.scene.dialogue;
  expect(Array.from({ length: 10 }, () => fieldPlan(layout, shown, 43).keepsWorld)).toContain(true);
});

test("the native root returning from a page cannot become the backdrop of Equip", () => {
  const shown = field();
  shown.scene.fieldMenu = true;
  for (let y = 8; y < 56; y++) shown.main.front.fill(0, y * 256 + 8, y * 256 + 160);
  const plan = fieldPlan(new Layout(), shown, 43);
  expect(plan.flat.windows).toBeGreaterThan(0);
  expect(plan.keepsWorld).toBeFalse();
});

test("switching between pages and field follows the scene even if the pictures stay identical", () => {
  const shown = field();
  const layout = new Layout(43);
  for (const screen of ["field", "pages", "field"] as const) {
    shown.scene.screen = screen;
    const plan = layout.update(shown);
    expect(plan.pieces.some((p) => p.from === "second")).toBe(screen === "pages");
  }
});

test("the grotto banner and its text share one centre on desktop and phone", () => {
  const shown = field();
  const p = shown.polygons;
  // A wide, flat frame at window depth across the middle of the scene.
  const w = 0x4000;
  p.positions.set([-w, w / 4, 0, w, w, w / 4, 0, w, w, 0, 0, w, -w, 0, 0, w], 16);
  p.corners.set([4, 5, 6, 7], 4);
  p.count = 2;
  p.vertexCount = 8;
  for (const side of [43, 80]) {
    const plan = fieldPlan(new Layout(), shown, side);
    expect(stylus(plan, plan.width, 192, false, { x: 0.5, y: 84 / 192 })).toEqual({ x: 128, y: 84 });
  }
});

test("Tactics Colour keeps the grid aligned across the lower stats panel", () => {
  const shown = field();
  const { main } = shown;
  // The wide bottom rows used to be mistaken for a separate dialogue box.
  for (let y = 24; y < 144; y++) main.front.fill(0, 256 * y + 72, 256 * y + 168);
  for (let y = 144; y < 184; y++) main.front.fill(0, 256 * y + 8, 256 * y + 248);
  for (const side of [43, 80]) {
    const plan = fieldPlan(new Layout(), shown, side);
    for (const y of [136, 152]) {
      const point = { x: (side + 160.5) / plan.width, y: (y + 0.5) / 192 };
      expect(stylus(plan, plan.width, 192, false, point)).toEqual({ x: 160, y });
    }
  }
});

test("even one blended or shaded pixel needs the 2D pass", () => {
  const shown = field();
  const onlyWorld = () => fieldPlan(new Layout(), shown, 43).flat.worldOnly;
  expect(onlyWorld()).toBeTrue();
  for (const how of [HOW.FLAT, HOW.BLENDED, HOW.WORLD | HOW.SEE_THROUGH, HOW.WORLD | HOW.DARKER]) {
    shown.main.front[300] = how << 24;
    expect(onlyWorld()).toBeFalsy();
  }
});
