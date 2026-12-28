import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtIndex, ArtReader } from "./art.ts";
import { Reader, Writer } from "./bytes.ts";
import { MODEL_CONFIG, validateDrawing } from "./commands.ts";
import { PALETTES } from "./ghost.ts";
import { Decoder, DRAWING_COUNT_OFFSET, Encoder, type ModelDeltas, type Shown } from "./stream.ts";

const blank = (): Shown => ({
  frame: 1,
  memory: new Uint8Array(0x07000800),
  drawing: new Uint32Array(),
  drawingNumber: 0,
  scene: { screen: "field" as const, place: 1, map: "" },
  movie: null,
});

function decode(...numbers: number[]) {
  const out = new Writer();
  for (const n of [1, 0, ...numbers]) out.number(n);
  return new Decoder(new ArtReader(new Rom(() => new Uint8Array(512)))).decode(out.bytes);
}

test("drawing deltas keep signed limits, repeated commands and fresh pictures exact", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const art = new ArtIndex(rom);
  const view = blank();
  const encoder = new Encoder(art);
  const decoder = new Decoder(new ArtReader(rom));
  for (const x of [0, 0x80000000, 0xffffffff, 0x7fffffff, 1, 0]) {
    view.drawing = Uint32Array.of(0x110, x, 0x110, 0x80000000, 0x31c, -x, 0, x);
    view.drawingNumber++;
    const packet = encoder.encode(view, [], 0);
    expect(decoder.decode(packet).drawing).toEqual(view.drawing);
  }
});

test("reject oversized, truncated and invalid drawing changes", () => {
  const changes = (count: number, ...words: number[]) => decode(0, count + DRAWING_COUNT_OFFSET, ...words);
  expect(() => changes(0x40003)).toThrow("Oversized drawing changes");
  expect(() => changes(2, 1)).toThrow("ends too early");
  expect(() => changes(1, 1)).toThrow("drawing run");
  expect(() => changes(1, 0x220)).toThrow("Truncated drawing command");
  expect(() => decode(0, 1, 0)).toThrow("Missing pose baseline");
});

function model(camera: number, x: number) {
  const drawing = new Uint32Array(51);
  drawing[0] = MODEL_CONFIG;
  drawing.fill(camera, 1, 29);
  drawing[38] = 0xc19;
  drawing[48] = x;
  return drawing;
}

test("a lighting change falls back to drawing changes and the next pose uses the new drawing", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const encoder = new Encoder(new ArtIndex(rom));
  const decoder = new Decoder(new ArtReader(rom));
  const view = blank();
  view.drawing = model(1, 100);
  const send = () => {
    view.drawingNumber++;
    const packet = encoder.encode(view, [], 0);
    expect(decoder.decode(packet).drawing).toEqual(view.drawing);
    const input = new Reader(packet);
    input.number(); // frame
    input.number(); // input
    expect(input.number()).toBe(0); // end of display regions
    return input.number();
  };
  expect(send()).toBeGreaterThan(1);
  view.drawing[26] = 10;
  expect(send()).toBe(1);
  view.drawing[26] = 20;
  view.drawing[29] = 1;
  expect(send()).toBeGreaterThan(1);
  view.drawing[48] = 101;
  expect(send()).toBe(1);
});

test("only other Heroes borrow the local camera, even with the same model in the inn", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const encoder = new Encoder(new ArtIndex(rom));
  const decoder = new Decoder(new ArtReader(rom));
  const view = blank();
  view.drawing = model(1, 0);
  view.scene.hero = [0, view.drawing.length];
  for (const camera of [2, 3, 4]) {
    const actor = { drawing: model(camera, camera * 10), textures: [] };
    view.guests = [actor];
    const deltas: ModelDeltas = new Map();
    const packet = encoder.encode(view, [], 0, [actor], deltas);
    const update = decoder.decode(packet);
    expect(update.ghosts[0]?.drawing).toEqual(model(1, camera * 10));
    expect(update.guests[0]?.drawing).toEqual(actor.drawing);
    if (camera > 2) {
      // The shared Hero delta needs only the new position. If the
      // projection got through it would require all 37 config words.
      const [delta] = deltas.get(actor)?.values() ?? [];
      expect(delta?.length).toBeLessThan(8);
    }
  }
});

test("opening and closing a menu keeps a large drawing and its pose offsets", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const encoder = new Encoder(new ArtIndex(rom));
  const decoder = new Decoder(new ArtReader(rom));
  const view = blank();
  view.scene.hero = [0, 51];
  view.drawing = new Uint32Array(51 * 50);
  for (let i = 0; i < 50; i++) view.drawing.set(model(1, i), i * 51);
  const first = encoder.encode(view, [], 0);
  expect(first.length).toBeGreaterThan(2000);
  const initial = decoder.decode(first);
  view.hold = true;
  view.drawingNumber++;
  view.drawing[48] = 9;
  const open = encoder.encode(view, [], 0);
  expect(open).toHaveLength(3);
  expect(decoder.tick(open)).toEqual({ hold: true, frame: view.frame, input: 0, sound: [] });
  expect(initial.drawing[48]).toBe(0);
  view.hold = false;
  const close = encoder.encode(view, [], 0);
  expect(close.length).toBeLessThan(16);
  expect(decoder.decode(close).drawing).toEqual(view.drawing);

  // Native pages without a hold still receive drawing updates.
  for (const screen of ["pages", "field"] as const) {
    view.scene.screen = screen;
    view.drawingNumber++;
    view.drawing[48] = view.drawingNumber;
    const packet = encoder.encode(view, [], 0);
    expect(packet.length).toBeLessThan(128);
    const update = decoder.decode(packet);
    expect(update.scene).toEqual(view.scene);
    expect(update.drawing).toEqual(view.drawing);
  }
});

test("validate region spans before expanding a fill", () => {
  const last = [6, 511, 1, 0, 4, 77];
  expect(decode(...last, 0, 0, 0, 0).memory).toEqual([
    { address: 0x050007fc, data: Uint8Array.of(77, 77, 77, 77) },
  ]);
  for (const [offset, words] of [
    [0, 1024],
    [511, 2],
    [512, 1],
    [0, 0],
    [0xffffffff, 1],
    [0, 0xffffffff],
  ] as const)
    expect(() => decode(6, offset, words, 0, 4096, 1, 0, 0, 0)).toThrow("Invalid display span");
  expect(() => decode(...last, ...last, 0, 0, 0)).toThrow("Invalid display span");
  expect(() => decode(13, 0, 1)).toThrow("Invalid display region");
});

test("oversized crowds fail before decoding actors", () => {
  for (const header of [100, 101, 0xffffffff])
    for (const before of [[], [0]])
      expect(() => decode(0, 0, ...before, header)).toThrow("Too many field actors");
});

test("Ghost uploads stay in their texture or palette area", () => {
  for (const end of [PALETTES, PALETTES + 6 * 0x4000]) {
    const header = [0, 0, 1, 0, end - 4 + 1];
    expect(decode(...header, 4, 6, 0, 4, 0, 0, 0).ghosts[0]?.textures[0]?.bytes).toEqual(new Uint8Array(4));
    expect(() => decode(...header, 8)).toThrow("Invalid texture span");
    expect(() => decode(...header, 0xffffffff)).toThrow("Invalid texture span");
  }
});

test("misaligned texture slices fail in the decoder before rendering", () => {
  const read = (start: number, length: number, offset: number, size: number) =>
    decode(0, 0, 1, 0, PALETTES + start + 1, length, 7, offset, size, 0, size, 0, 0, 0);
  expect(read(2, 4, 2, 8).ghosts[0]?.textures[0]?.offset).toBe(2);
  expect(() => read(1, 4, 0, 8)).toThrow("Invalid texture range");
  expect(() => read(0, 3, 0, 8)).toThrow("Invalid texture range");
  expect(() => read(0, 4, 1, 8)).toThrow("Invalid texture range");
  expect(() => read(0, 4, 0, 7)).toThrow("Invalid texture range");
});

test("literal pixels cannot enter through a texture, a tile, or a Ghost", () => {
  for (const region of [6, 7, 8, 9, 10, 11]) {
    expect(() => decode(region, 0, 1, 8, 1, 2, 3, 4, 0, 0, 0)).toThrow("Literal art");
  }
  expect(() => decode(0, 0, 1, 0, 1, 4, 10, 8, 1, 2, 3, 4, 0)).toThrow("Literal art");
});

test("deltas preserve repeated matrices, bit 31 and earlier pictures", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const art = new ArtIndex(rom);
  const view = blank();
  const encoder = new Encoder(art);
  const decoder = new Decoder(new ArtReader(rom));
  const send = () => {
    view.drawingNumber++;
    const packet = encoder.encode(view, [], 0);
    const { drawing } = decoder.decode(packet);
    expect(drawing).toEqual(view.drawing);
    return drawing;
  };
  const matrix = [0xc19, ...new Uint32Array(12)];
  view.drawing = Uint32Array.of(...matrix, ...matrix, ...matrix, 0x25f4, ...new Uint32Array(37));
  const first = send();
  for (const i of [1, 14, 27, 38, 71]) view.drawing[i] = 0x80000000;
  send();
  expect(first[1]).toBe(0);
  view.drawing[0] = 0xc17;
  send();
  view.drawing = view.drawing.slice(13);
  send();
  // A new empty drawing is different from retaining the previous drawing.
  view.drawing = new Uint32Array();
  const empty = send();
  expect(decoder.decode(encoder.encode(view, [], 0)).drawing).toBe(empty);
});

test("the scene accepts complete entries only", () => {
  for (const header of [0x2f0, 0x7fa, 0x9f8, 0x120, 0x129, 0x12a, 0x223, 0x140, 0x41, 0xfe, 0xf7]) {
    const raw = new Uint32Array((header >>> 8) + 1);
    raw[0] = header;
    expect(() => validateDrawing(raw)).toThrow("Invalid drawing command");
  }
  expect(() => validateDrawing(Uint32Array.of(0x7f5, 0))).toThrow("Invalid drawing command");
  expect(() => validateDrawing(Uint32Array.of(0x3f6, 3, 0, 31))).toThrow("Invalid fade");
  expect(() => validateDrawing(new Uint32Array(0x20001))).toThrow("Oversized drawing");
});

test("an unknown tile holds only that tile through repeated frames and catches up when named", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const picture = blank();
  const address = 0x06000000;
  const tiles = picture.memory.subarray(address);
  let missed = 0;
  const encoder = new Encoder(new ArtIndex(rom), () => missed++);
  const decoder = new Decoder(new ArtReader(rom));
  const shown = new Uint8Array(96);
  const draw = () => {
    for (const change of decoder.decode(encoder.encode(picture, [], 0)).memory)
      shown.set(change.data, change.address - address);
  };
  tiles.fill(1, 0, 96);
  draw();
  tiles[35] = 77;
  for (let i = 2; i < 7; i++) {
    tiles.fill(i, 0, 32);
    tiles.fill(i + 1, 64, 96);
    draw();
    expect([shown[0], shown[35], shown[64]]).toEqual([i, 1, i + 1]);
  }
  expect(missed).toBe(5);
  tiles.fill(9, 32, 64);
  draw();
  expect(shown).toEqual(tiles.slice(0, 96));
  expect(missed).toBe(5);
});

test("field receipts keep their phase, signed pose and local blockers until a cut", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const encoder = new Encoder(new ArtIndex(rom)),
    decoder = new Decoder(new ArtReader(rom));
  const shown = blank();
  shown.drawing = new Uint32Array(51);
  shown.drawing[0] = MODEL_CONFIG;
  shown.drawing[38] = 0xc19;
  shown.drawing = Uint32Array.of(...shown.drawing, 0x31c, 0, 0, 0);
  shown.walk = {
    prompt: { body: 0, height: -300, sprite: 51 },
    scale: 4096,
    companions: [0],
    camera: -6434,
    pieces: [[1, 0, 0, -12, 50, 6434, 4]],
    pose: [-300000, 12, 123456, 19302, 0, -7, 0, 1, 1],
    blockers: [
      { x: -299777, y: 14, z: 123456, radius: 4096 },
      { x: -299800, y: 14, z: 123000, boss: 6144 },
      { x: 12, y: 0, z: 0, pot: true },
      { x: 70, y: 1, z: 0, chest: -1, closed: false },
      { x: 71, y: 2, z: 3, chest: 0, closed: true },
    ],
  };
  const first = decoder.decode(encoder.encode(shown, [], 1));
  expect(first.walk).toEqual(shown.walk);
  shown.frame++;
  delete shown.walk.prompt;
  shown.walk.blockers = [];
  const next = decoder.decode(encoder.encode(shown, [], 1));
  expect(next.walk?.pieces).toBe(first.walk?.pieces);
  expect(next.walk?.blockers).toEqual([]);
  expect(next.walk?.prompt).toBeUndefined();
  expect(first.walk?.blockers.length).toBe(5);
  // A door can open in place without replacing its mesh list.
  const door = shown.walk.pieces[0];
  if (!door) throw Error("No door");
  door[6] |= 1;
  const open = decoder.decode(encoder.encode(shown, [], 1));
  expect(open.walk?.pieces[0]?.[6]).toBe(5);
  expect(first.walk?.pieces[0]?.[6]).toBe(4);
  const invalid = { ...shown, walk: { ...shown.walk, companions: [51] } };
  expect(() => decoder.decode(encoder.encode(invalid, [], 1))).toThrow("Invalid companion drawing");
  shown.walk = undefined;
  expect(decoder.decode(encoder.encode(shown, [], 1)).walk).toBeUndefined();
});

test("a local panel hides its own tiles and sprites, then restores even unchanged video pages", () => {
  const view = blank();
  const rom = new Rom(() => new Uint8Array(512));
  const encoder = new Encoder(new ArtIndex(rom)),
    decoder = new Decoder(new ArtReader(rom));
  const map = 0x0600f000,
    list = 0x07000200;
  view.memory.fill(17, map, map + 64);
  view.memory.set([70, 0, 20, 0, 4, 0, 23, 1], list);
  view.video = { pages: new Uint8Array(0x800) };
  const observed = new Uint8Array(64);
  const object = new Uint8Array(8);
  const send = () => {
    for (const { address, data } of decoder.decode(encoder.encode(view, [], 0)).memory) {
      if (address === map) observed.set(data);
      if (address === list) object.set(data.subarray(0, 8));
    }
  };
  send();
  expect(observed).toEqual(view.memory.slice(map, map + 64));
  view.covers = [
    { at: map, size: 32 },
    { at: list, size: 8, objects: true },
  ];
  send();
  expect(observed.slice(0, 32)).toEqual(new Uint8Array(32));
  expect(observed.slice(32)).toEqual(new Uint8Array(32).fill(17));
  expect([...object]).toEqual([0, 2, 0, 0, 0, 0, 23, 1]);
  view.covers = [];
  send();
  expect([...object]).toEqual([70, 0, 20, 0, 4, 0, 23, 1]);
  expect(observed).toEqual(new Uint8Array(64).fill(17));
});
