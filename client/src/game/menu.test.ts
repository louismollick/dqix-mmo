import { expect, test } from "bun:test";
import type { Scene } from "@dqix/wire/picture";
import { FlatPicture, ON_TOP, WIDTH } from "../render/flat.ts";
import { FieldMenu, panelTap } from "./menu.ts";

const field: Scene = { map: "test", place: 1, english: true, overlays: [3], hero: [1, 2] };
const menu: Scene = { map: "test", place: 1, english: true, overlays: [2] };
const windows = [
  { left: 8, top: 8, right: 159, bottom: 55 },
  { left: 168, top: 168, right: 247, bottom: 183 },
];
const first = 18 * WIDTH + 12;
const second = first + 14 * WIDTH;
const balance = 170 * WIDTH + 190;

function setup() {
  const view = new FieldMenu();
  const picture = new FlatPicture();
  picture.hasWorld = true;
  picture.layers.fill(ON_TOP.WORLD);
  function show(frame: number, input: number, scene: Scene, panels = scene === menu ? windows : []) {
    view.show({ frame, input, scene, movie: null }, picture, panels, !!scene.hero);
  }
  show(1, 0, field);
  function open() {
    expect(view.input(1024, 1, 0, false)).toBeUndefined();
    picture.layers[first] = ON_TOP.SPRITE;
    picture.front[first] = 33;
    picture.front[balance] = 777;
    show(10, 1, menu);
  }
  function close() {
    expect(view.input(2, 2, 200, false)?.front[first]).toBe(0);
    picture.layers[first] = ON_TOP.WORLD;
    picture.front.fill(0);
    show(21, 2, field);
  }
  return { view, picture, show, open, close };
}

test("repeat opening uses the same session's choices without the balance or any game writes", () => {
  const { view, picture, open, close, show } = setup();
  open();
  close();
  const preview = view.input(1024, 3, 300, false);
  expect(preview?.front[first]).toBe(33);
  expect(preview?.front[balance]).toBe(0);
  expect(picture.front[first]).toBe(0);
  show(25, 3, field);
  expect(view.preview(380)).toBe(preview);
  // A rejected input never opens a window on the server.
  show(36, 3, field);
  expect(view.preview(470)).toBeUndefined();
  expect(setup().view.input(1024, 1, 480, false)).toBeUndefined();
});

test("preview one cursor edge and restore authority on rejection, confirmation or timeout", () => {
  const { view, open, picture, show } = setup();
  open();
  const preview = view.input(128, 2, 200, false);
  expect(preview?.front[first]).toBe(0);
  expect(preview?.front[second]).toBe(33);
  expect(picture.front[first]).toBe(33);
  expect(view.input(128, 3, 230, false)).toBeUndefined();
  expect(view.preview(240)).toBe(preview);
  show(15, 2, menu);
  show(20, 3, menu);
  expect(view.preview(290)).toBeUndefined();
  expect(picture.front[first]).toBe(33);
  expect(view.input(16, 4, 300, false)?.front[first + 62]).toBe(33);
  view.input(1, 5, 310, false);
  expect(view.preview(311)).toBeUndefined();
  show(22, 5, menu);
  expect(view.input(2, 6, 320, false)).toBeUndefined();
  const stalled = setup();
  stalled.open();
  expect(stalled.view.input(2, 2, 500, false)).toBeDefined();
  expect(stalled.view.preview(901)).toBeUndefined();
});

test("the observed arrow replaces the prediction and drives the next wrapped move", () => {
  const { view, open, picture, show } = setup();
  open();
  const last = first + 28 * WIDTH;
  expect(view.input(64, 2, 200, false)?.front[last]).toBe(33);
  picture.layers[first] = ON_TOP.WORLD;
  picture.layers[last] = ON_TOP.SPRITE;
  picture.front[first] = 0;
  picture.front[last] = 44;
  show(18, 2, menu);
  expect(view.preview(310)).toBeUndefined();
  expect(view.input(128, 3, 380, false)?.front[first]).toBe(44);
});

test("map changes, other actions, dialogue and unfamiliar windows invalidate the menu", () => {
  for (const scene of [
    { ...field, map: "next" },
    { ...field, place: 2 },
    { ...menu, overlays: [3] },
  ]) {
    const { view, open, close, show } = setup();
    open();
    close();
    show(22, 2, scene);
    show(23, 2, field);
    expect(view.input(1024, 3, 300, false)).toBeUndefined();
  }
  const { view, open, show } = setup();
  open();
  show(12, 1, menu, windows.slice(0, 1));
  expect(view.input(128, 2, 200, false)).toBeUndefined();
  const pen = setup();
  pen.open();
  pen.close();
  pen.view.input(0, 3, 300, true);
  pen.show(30, 3, field);
  expect(pen.view.input(1024, 4, 400, false)).toBeUndefined();
  const hidden = setup();
  hidden.open();
  hidden.close();
  hidden.view.show({ frame: 22, input: 2, scene: field, movie: null }, hidden.picture, [], false);
  expect(hidden.view.input(1024, 3, 300, false)).toBeUndefined();
});

test("one early confirmation waits for the server to display the selected row", () => {
  for (const pressed of [false, true]) {
    const { view, open, picture, show } = setup();
    open();
    view.input(128, 2, 200, false);
    expect(view.defer(1, undefined)).toBe(true);
    view.input(0, 3, 210, false);
    if (!pressed) expect(view.defer(0, undefined)).toBe(false);
    show(15, 2, menu);
    expect(view.take(250)).toBeUndefined();
    picture.layers[first] = ON_TOP.WORLD;
    picture.layers[second] = ON_TOP.SPRITE;
    show(17, 2, menu);
    expect(view.take(270)).toBeUndefined();
    show(18, 3, menu);
    expect(view.take(280)).toBeUndefined();
    show(22, 3, menu);
    expect(view.take(300)).toMatchObject({ buttons: 1, released: !pressed });
    expect(view.take(301)).toBeUndefined();
    expect(view.defer(0, undefined)).toBe(false);
  }
});

test("a late direction release cannot replay Confirm on the next row", () => {
  for (const repeat of [21, 23]) {
    const { view, open, picture, show } = setup();
    open();
    view.input(128, 2, 200, false);
    view.input(0, 3, 220, false);
    expect(view.defer(1, undefined)).toBe(true);
    picture.layers[first] = ON_TOP.WORLD;
    picture.layers[second] = ON_TOP.SPRITE;
    for (let frame = 14; frame <= 29; frame++) {
      if (frame === repeat) {
        picture.layers[second] = ON_TOP.WORLD;
        picture.layers[second + 14 * WIDTH] = ON_TOP.SPRITE;
      }
      show(frame, frame < 22 ? 2 : 3, menu);
      expect(view.take(260 + (frame - 14) * 16)).toBeUndefined();
    }
  }
});

test("rejection, an overlay or timeout discards the press through release", () => {
  for (const scenario of ["rejected", "overlay", "reset", "timeout"]) {
    const { view, open, picture, show } = setup();
    open();
    view.input(128, 2, 200, false);
    expect(view.defer(1, undefined)).toBe(true);
    show(15, 2, menu);
    if (scenario === "overlay") show(16, 2, menu, windows.slice(0, 1));
    if (scenario === "reset") view.reset();
    if (scenario === "rejected") show(21, 2, menu);
    picture.layers[first] = ON_TOP.WORLD;
    picture.layers[second] = ON_TOP.SPRITE;
    show(22, 2, menu);
    expect(view.take(scenario === "timeout" ? 601 : 300)).toBeUndefined();
    expect(view.defer(3, undefined)).toBe(true);
    expect(view.defer(0, undefined)).toBe(false);
    expect(view.defer(1, undefined)).toBe(false);
  }
});

test("a pen tap waits for the actual panel and cannot become a field drag or a double tap", () => {
  for (const scenario of ["tap", "drag", "double", "map", "mismatch"]) {
    const { view, open, close, picture, show } = setup();
    open();
    close();
    view.input(1024, 3, 300, false);
    const point = { x: 0.3, y: 0.2 };
    expect(view.defer(0, point)).toBe(true);
    if (scenario === "double") view.defer(0, undefined);
    if (scenario === "double" || scenario === "drag") expect(view.defer(0, { x: 0.5, y: 0.1 })).toBe(true);
    if (scenario === "map") show(23, 3, { ...field, map: "elsewhere" });
    picture.layers[first] = ON_TOP.SPRITE;
    show(25, 3, menu);
    if (scenario === "mismatch") {
      picture.layers[first] = ON_TOP.WORLD;
      picture.layers[second] = ON_TOP.SPRITE;
      show(26, 3, menu);
    }
    expect(view.take(450)?.point).toEqual(scenario === "tap" ? point : undefined);
    expect(view.defer(0, undefined)).toBe(false);
  }
});

test("moving the arrow leaves each pixel's background flags in place", () => {
  const { view, open, picture } = setup();
  open();
  picture.layers[first] = 0x50 | ON_TOP.SPRITE;
  picture.layers[second] = 0x70 | 2;
  picture.layers[first + 62] = 0x30 | 2;
  const preview = view.input(16, 2, 100, false);
  expect(preview?.layers[first]).toBe(0x52);
  expect(preview?.layers[first + 62]).toBe(0x30 | ON_TOP.SPRITE);
  expect(picture.layers[first]).toBe(0x50 | ON_TOP.SPRITE);
});

test("two apparent cursors cannot confirm a queued selection", () => {
  const { view, open, picture, show } = setup();
  open();
  view.input(128, 2, 100, false);
  expect(view.defer(1, undefined)).toBe(true);
  picture.layers[second] = ON_TOP.SPRITE;
  picture.layers[second + 62] = ON_TOP.SPRITE;
  picture.layers[first] = ON_TOP.WORLD;
  show(14, 2, menu);
  expect(view.take(180)).toBeUndefined();
  expect(view.pending).toBe(false);
});

test("only replay a tap where the confirmed panel actually appears", () => {
  for (const side of [43, 80]) {
    const plan = { side, width: 256 + side * 2, height: 192, movesWindows: true };
    const screen = { width: plan.width * 2, height: 400 };
    const hit = { x: 36, y: 32 };
    const tap = (offset: number) => ({
      x: (hit.x + offset + 0.5) / plan.width,
      y: (8 + 2 * hit.y + 1) / screen.height,
    });
    // The stylus reports the same DS location for both the empty
    // field left of the window and the moved window itself.
    expect(panelTap(tap(side), hit, plan, screen)).toBe(false);
    expect(panelTap(tap(side * 2), hit, plan, screen)).toBe(true);
    expect(panelTap(tap(side), hit, { ...plan, movesWindows: false }, screen)).toBe(true);
    expect(panelTap(tap(side * 2), undefined, plan, screen)).toBe(false);
  }
});

test("a stale cursor cannot confirm a later press in a batch of pictures", () => {
  for (const scenario of ["before receipt", "changed twice", "late"]) {
    const { view, open, picture, show } = setup();
    open();
    view.input(128, 2, 100, false);
    expect(view.defer(1, undefined)).toBe(true);
    function row(frame: number, input: number, selected: number) {
      picture.layers[first] = selected === first ? ON_TOP.SPRITE : ON_TOP.WORLD;
      picture.layers[second] = selected === second ? ON_TOP.SPRITE : ON_TOP.WORLD;
      show(frame, input, menu);
    }
    if (scenario === "before receipt") row(11, 1, second);
    if (scenario === "late") row(11, 2, first);
    if (scenario === "changed twice") {
      row(14, 2, second);
      row(15, 2, first);
    }
    row(17, 2, second);
    expect(view.take(240)).toBeUndefined();
    expect(view.defer(3, undefined)).toBe(true);
  }
});
