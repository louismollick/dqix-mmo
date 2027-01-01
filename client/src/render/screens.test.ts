import { expect, test } from "bun:test";
import { battleViewport } from "../game/battle/targets.ts";
import { readerLines, type TextBox } from "../game/reader-text";
import { skillTransition } from "./battle-skills.ts";
import { BRUSH, FlatPicture } from "./flat.ts";
import { Polygons } from "./geometry.ts";
import { commandWindows, Layout, type Shown } from "./layout.ts";
import { nameplate, portraitBox } from "./portrait.ts";
import { backgroundCrop, pageLayout, stylus } from "./screens.ts";
import { Sprites, spriteParts } from "./sprite.ts";
import { extraWidth } from "./viewport.ts";

function award(screen: "battle" | "field", panels = false) {
  const main = new FlatPicture();
  main.hasWorld = true;
  const second = new FlatPicture();
  for (let y = 17; y < 93; y++) {
    second.layers.fill(16 << 2, 256 * y + 37, 256 * y + 219);
    second.brushes.fill(BRUSH.BORDER, 256 * y + 37, 256 * y + 219);
  }
  if (panels) second.brushes[1] = BRUSH.SPRITE_TEXT;
  return new Layout(43).update({
    main,
    second,
    isMainOnTop: true,
    polygons: new Polygons(),
    scene: { screen, place: 1, map: "", vitals: { battle: true, active: -1, members: [] } },
  });
}

test("skill pages replace the battle HUD only while the two screens are visible", () => {
  const menu = { info: undefined, picture: undefined };
  const battle = { screen: "battle", showHud: true } as const;
  const session = { start: 10, selectionTicks: 0, ready: 40, end: 100 };
  const at = (tick: number) => pageLayout(battle, menu, !!skillTransition(session, tick)?.pages);
  const normal = { layout: "field", hud: true } as const;
  expect(pageLayout(battle, menu, false)).toEqual(normal);
  expect(at(40)).toEqual({ layout: "skills", hud: false });
  expect(at(109)).toEqual({ layout: "skills", hud: false });
  expect(at(110)).toEqual(normal);
  expect(pageLayout({ screen: "field", showHud: true }, menu, false)).toEqual(normal);
});

test("a fresh display sees battle rewards without seeing a command first", () => {
  expect(award("battle").pieces.some((p) => p.solid === 0.7)).toBe(true);
  expect(award("field").pieces.some((p) => p.solid === 0.7)).toBe(false);
});
test("party text keeps the last command window in place while the active member clears", () => {
  const plan = award("battle", true);
  expect(plan.pieces.find((p) => p.solid === 0.85)?.part).toMatchObject({ x: 37, y: 17, w: 182, h: 76 });
  expect(plan.pieces.some((p) => p.solid === 0.7)).toBe(false);
});
test("a click goes to the lower screen's original coordinates after scaling", () => {
  const plan = award("battle");
  const box = plan.pieces.find((p) => p.solid === 0.7)?.to;
  if (!box) throw new Error("no award");
  expect(stylus(plan, 684, 384, true, { x: 0.5, y: (box.y + box.h / 2) / 192 })).toEqual({ x: 128, y: 55 });
  expect(stylus(plan, 684, 384, true, { x: 0.5, y: 0.95 })).toBeUndefined();
});

test("a portrait stays centred on the Hero through letterboxing", () => {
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
    scene: { screen: "field", place: 1, map: "" },
  });
  const box = portraitBox(model, plan, 1368, 768);
  if (!box) throw new Error("Missing portrait");
  expect(box.x + box.w / 2).toBeCloseTo(684);
  expect(box.y).toBeCloseTo((76 - 0.8) * 4);
  expect(box.w / box.h).toBeCloseTo(0.75);
  model.positions[1] = 96;
  expect(portraitBox(model, plan, 1368, 768)).toBeUndefined();
  for (const [head, feet] of [
    [150, 191],
    [60, 75],
  ] as const) {
    model.positions.set([-10, 96 - head, 0, 96, 10, 96 - feet, 0, 96]);
    expect(portraitBox(model, plan, 1368, 768)).toBeUndefined();
    expect(nameplate(model, plan, 1368, 768)).toEqual({ x: 0.5, y: head / 192 });
  }
  model.positions[1] = 100;
  expect(nameplate(model, plan, 1368, 768)).toBeUndefined();
});

test("the layout follows phone rotation and keeps the lower screen touch target centred", () => {
  const layout = new Layout();
  const main = new FlatPicture();
  main.hasWorld = true;
  const shown: Shown = {
    main,
    second: new FlatPicture(),
    isMainOnTop: false,
    polygons: new Polygons(),
    scene: { screen: "field", place: 1, map: "" },
  };
  for (const [w, h, side] of [
    [1280, 720, 43],
    [844, 390, 80],
    [2532, 1170, 80],
    [390, 844, 0],
    [3440, 1200, 128],
  ] as const) {
    expect(extraWidth(w, h)).toBe(side);
    const plan = layout.update(shown, extraWidth(w, h));
    expect(plan.width).toBe(256 + side * 2);
    const point = stylus(plan, w, h, false, { x: 0.5, y: 0.5 });
    expect(point?.x).toBeCloseTo(128, 0);
    expect(point?.y).toBeCloseTo(96, 0);
    if (side > 0) expect(stylus(plan, w, h, false, { x: 0.02, y: 0.5 })).toBeUndefined();
  }
});

test("resizing an open menu crops its old view evenly within the available scenery", () => {
  for (const [side, held] of [
    [80, 0],
    [0, 80],
    [43, 43],
    [128, 43],
  ] as const) {
    const { x, y, w, h } = backgroundCrop(side, held);
    expect(x + w / 2).toBeCloseTo(128);
    expect(y + h / 2).toBeCloseTo(96);
    expect(x).toBeGreaterThanOrEqual(-held);
    expect(y).toBeGreaterThanOrEqual(0);
    expect(w / h).toBeCloseTo((256 + 2 * side) / 192);
  }
});

test("the guestbook fading in over the inn cannot replace its own backdrop", () => {
  const main = new FlatPicture();
  main.hasWorld = true;
  const polygons = new Polygons();
  polygons.count = 1;
  polygons.vertexCount = 4;
  polygons.corners.set([0, 1, 2, 3]);
  polygons.positions.set([-96, 96, 0, 96, 96, 96, 0, 96, 96, -96, 0, 96, -96, -96, 0, 96]);
  const shown: Shown = {
    main,
    second: new FlatPicture(),
    isMainOnTop: false,
    polygons,
    scene: { screen: "field", place: 50101, map: "" },
  };
  const layout = new Layout(43);
  main.front.fill(1 << 24);
  expect(layout.update(shown).keepsWorld).toBe(true);
  main.front.fill(2 << 24);
  main.worldWeight = 8;
  for (let i = 0; i < 20; i++) expect(layout.update(shown).keepsWorld).toBe(false);
});

test("reader text follows centred windows, wrapped sentences, cropped pages and letterboxing", () => {
  const plan = award("battle");
  plan.pieces = [
    {
      from: "main",
      part: { x: -43, y: 0, w: 342, h: 192 },
      to: { x: 0, y: 0, w: 342, h: 192 },
      solid: 1,
      only: 0,
      light: 1,
    },
    {
      from: "second",
      part: { x: 16, y: 20, w: 80, h: 64 },
      to: { x: 120, y: 20, w: 40, h: 32 },
      solid: 1,
      only: 0,
      light: 1,
    },
  ];
  const box: TextBox = { x: 0, y: 0, w: 12, h: 12, text: "本" };
  const lines = readerLines(
    plan,
    684,
    400,
    [box, { ...box, y: 20, text: "rune", continued: true }, { ...box, text: "次" }],
    [box, { ...box, x: 20, y: 20, text: "戻る" }],
  );
  expect(
    lines.map((l) => [l.group, Math.round(l.x * 684), Math.round(l.y * 400), Math.round(l.width * 684)]),
  ).toEqual([
    [0, 86, 8, 24],
    [0, 86, 48, 24],
    [2, 86, 8, 24],
    [3, 244, 48, 12],
  ]);
});

test("command windows crop the panels but keep target arrows at world scale", () => {
  const view = { width: 342, side: 43 };
  const bounds = { x: 72, y: 8, w: 136, h: 56 };
  const pieces = commandWindows(
    view,
    {
      picture: new FlatPicture(),
      mode: "command",
      bounds,
      arrows: [
        { x: 112, y: 40, tile: 2, active: false },
        { x: 112, y: 40, tile: 4, active: true },
      ],
    },
    0,
  );
  expect(pieces[0]?.to).toEqual({ x: 147, y: 32, w: 16, h: 16 });
  expect(pieces[1]?.to).toEqual({ x: 151, y: 37, w: 16, h: 16 });
  expect(pieces[2]?.to).toEqual({ x: 120, y: 148, w: 102, h: 42 });
});

test("battle taps follow the displayed command crop across rotation and letterboxing", () => {
  const bounds = { x: 72, y: 8, w: 136, h: 56 };
  for (const [width, height] of [
    [1366, 768],
    [390, 844],
    [844, 390],
  ] as const) {
    const { columns, side, zoom, x, y } = battleViewport(width, height);
    const pieces = commandWindows(
      { width: columns, side },
      { picture: new FlatPicture(), mode: "command", bounds, arrows: [] },
      0,
    );
    const plan = { width: columns, height: 192, pieces };
    const rect = pieces[0]?.to;
    if (!rect) throw Error("Missing command");
    const touch = (u: number, v: number) =>
      stylus(plan, width, height, true, {
        x: (x + (rect.x + u * rect.w) * zoom) / width,
        y: (y + (rect.y + v * rect.h) * zoom) / height,
      });
    expect(touch(0.502, 0.502)).toEqual({ x: 140, y: 36 });
    expect(touch(-0.02, 0.5)).toBeUndefined();
  }
});

test("number sprites select one image, share a palette and scale around fractional offsets", () => {
  // Two independent 8 by 8 images. Each has an eight-byte header and one piece.
  const bytes = new Uint8Array(4 + 2 * 48 + 4 + 32);
  bytes.set([2, 0, 3, 0]);
  for (const at of [4, 52]) bytes.set([8, 0, 8, 0, 1, 0], at);
  bytes[20] = 4;
  bytes[68] = 9;
  bytes[100] = 16;
  bytes[104] = 23;
  expect(spriteParts(bytes).palette[0]).toBe(23);
  const sprites = new Sprites();
  sprites.draw("digit", bytes, 1.5, 2, 0.5, 62, 31, 0x7fff, 6144, 1);
  const { textures, entries } = sprites.finish();
  expect(textures.map((t) => t.bytes[0])).toEqual([9, 23]);
  expect(entries.slice(3, 10)).toEqual([6144, 14 * 4096, 2048, 0x31b, 6144, -6144, 4096]);
});
