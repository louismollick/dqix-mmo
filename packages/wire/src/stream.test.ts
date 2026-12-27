import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtIndex, ArtReader } from "./art.ts";
import { Writer } from "./bytes.ts";
import { MODEL_CONFIG, validateDrawing } from "./commands.ts";
import { type Ghost, PALETTES } from "./ghost.ts";
import { Decoder, Encoder, type ModelDeltas, type Shown } from "./stream.ts";

const blank = (): Shown => ({
  frame: 1,
  memory: new Uint8Array(0x07000800),
  drawing: new Uint32Array(),
  drawingNumber: 0,
  scene: { place: 1, map: "", overlays: [] },
  movie: null,
});

function decode(...numbers: number[]) {
  const out = new Writer();
  for (const n of [1, 0, 2, ...numbers]) out.number(n);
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
  expect(() => decode(0, 0xffffffff, 0)).toThrow("Oversized drawing changes");
  expect(() => decode(0, 3, 1)).toThrow("ends too early");
  expect(() => decode(0, 2, 1)).toThrow("drawing run");
  expect(() => decode(0, 2, 0x220)).toThrow("Truncated drawing command");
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
  shown.walk = {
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
  shown.walk.blockers = [];
  const next = decoder.decode(encoder.encode(shown, [], 1));
  expect(next.walk?.pieces).toBe(first.walk?.pieces);
  expect(next.walk?.blockers).toEqual([]);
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

function field() {
  const shown = blank();
  shown.scene = {
    map: "inside",
    place: 17,
    overlays: [3, 11, 17],
    hero: [0, 51],
    vitals: { battle: false, members: [], active: -1 },
  };
  shown.drawing = new Uint32Array(51);
  shown.drawing[0] = MODEL_CONFIG;
  shown.drawing[38] = 0xc19;
  const walk: NonNullable<Shown["walk"]> = {
    scale: 4096,
    companions: [],
    camera: 0,
    pieces: [[1, 0, 0, 0, 0, 0, 0]],
    pose: [0, 0, 0, 0, 0, 0, 0, 1, 1],
    blockers: [],
  };
  shown.walk = walk;
  return { shown, walk };
}

test("only scene changes need fresh pictures, even when field control flickers", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const encoder = new Encoder(new ArtIndex(rom)),
    art = new ArtReader(rom),
    decoder = new Decoder(art);
  const { shown, walk } = field();
  const send = (flag: number) => {
    shown.frame++;
    shown.drawingNumber++;
    const bytes = encoder.encode(shown, [], 0);
    expect(bytes[2]).toBe(flag);
    const update = decoder.decode(bytes);
    expect(!!update.cut).toBe(!!(flag & 2));
    if (update.cut) {
      const cold = new Decoder(art).decode(bytes);
      expect(cold.drawing).toEqual(shown.drawing);
      expect(cold.scene).toEqual(update.scene);
      expect(cold.walk).toEqual(update.walk);
    } else expect(() => new Decoder(art).decode(bytes)).toThrow("Missing scene baseline");
    expect(update.drawing).toEqual(shown.drawing);
    return update;
  };
  shown.walk = undefined;
  send(2);
  shown.walk = walk;
  const start = send(3);
  shown.drawing[48] = 0xfffffc00;
  shown.drawing[27] = 123;
  send(1);
  expect(start.drawing[48]).toBe(0);
  shown.drawing[29] = 500;
  send(1);
  for (let i = 0; i < 10; i++) {
    shown.walk = undefined;
    delete shown.scene.hero;
    expect(send(1).walk).toBeUndefined();
    shown.walk = { ...walk, paused: true };
    shown.scene.hero = [0, 51];
    expect(send(1).walk?.paused).toBeTrue();
    shown.walk = walk;
    expect(send(1).walk?.pieces).toBe(start.walk?.pieces);
  }
  shown.scene.place++;
  send(3);
  shown.scene.map = "outside";
  shown.scene.overlays = [0, 11, 17];
  send(3);
  shown.scene.mapHero = 2;
  send(3);
  shown.walk = { ...walk, camera: 4096 };
  send(3);
  send(1);
  encoder.invalidateDrawing();
  send(3);
  shown.scene.vitals = { battle: true, members: [], active: 0 };
  send(2);
  send(0);
  shown.scene.vitals.battle = false;
  shown.scene.overlays = [1, 11, 17];
  send(0);
  shown.scene.overlays = [3, 11, 17];
  send(3);
  shown.scene.dialogueGlyphs = [7];
  send(2);
  delete shown.scene.dialogueGlyphs;
  send(3);
  shown.guests = [{ drawing: shown.drawing.slice(), textures: [] }];
  send(2);
});

test("a menu cut sends the held scenery even to a fresh decoder", () => {
  const rom = new Rom(() => new Uint8Array(512)),
    art = new ArtReader(rom);
  const encoder = new Encoder(new ArtIndex(rom));
  const { shown } = field();
  const extended = new Uint32Array(53);
  extended.set(shown.drawing);
  extended[51] = 0x110;
  shown.drawing = extended;
  encoder.encode(shown, [], 0);
  shown.frame++;
  shown.walk = undefined;
  shown.scene.overlays[0] = 2;
  shown.drawing = extended.slice(0, 51);
  expect(new Decoder(art).decode(encoder.encode(shown, [], 0)).drawing).toEqual(extended);
});

test("a shared Ghost delta honours the viewer's camera and scene kind", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const art = new ArtIndex(rom),
    reader = new ArtReader(rom);
  const { shown } = field();
  const viewer = (field: boolean) => {
    const encoder = new Encoder(art),
      decoder = new Decoder(reader);
    return (ghost: Ghost, deltas: ModelDeltas) => {
      const view = field ? shown : { ...shown, walk: undefined };
      const packet = encoder.encode(view, [], 0, [ghost], deltas);
      const update = decoder.decode(packet);
      const expected = ghost.drawing.slice();
      expected.set(shown.drawing.subarray(1, 29), 1);
      expect(update.ghosts[0]?.drawing).toEqual(expected);
      return packet.length;
    };
  };
  const clients = [viewer(true), viewer(false), viewer(true), viewer(false)];
  for (let i = 0; i < 8; i++) {
    shown.frame++;
    shown.drawingNumber++;
    shown.drawing[27] = i + 10;
    const drawing = shown.drawing.slice();
    drawing.fill(i * 2000, 1, 29);
    drawing[48] = i * 100;
    drawing[29] = i < 4 ? 0 : 1;
    const ghost = { drawing, textures: [] };
    const deltas: ModelDeltas = new Map();
    const [a, b, c, d] = clients.map((send) => send(ghost, deltas));
    expect(a).toBe(c);
    expect(b).toBe(d);
    if (i === 2) expect(a).toBeLessThan(b ?? 0);
  }
});

test("a field delta cannot start, switch modes or address unknown pose words", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const decoder = new Decoder(new ArtReader(rom));
  const read = (...bytes: number[]) => decoder.decode(Uint8Array.of(1, 0, ...bytes));
  expect(() => read(4)).toThrow("Invalid scene kind");
  expect(() => read(1)).toThrow("Missing scene baseline");
  expect(() => read(3, 0, 1, 0)).toThrow("No field appearance");
  const { shown } = field();
  const baseline = new Encoder(new ArtIndex(rom)).encode(shown, [], 0);
  decoder.decode(baseline);
  expect(() => read(0)).toThrow("Missing scene baseline");
  expect(() => read(1, 0, 1, 16, 1, 0)).toThrow("Invalid pose");
});
