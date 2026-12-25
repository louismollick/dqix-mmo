import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtIndex, ArtReader } from "@dqix/wire/art";
import { Reader, Writer } from "@dqix/wire/bytes";
import { Origins } from "../src/origins.ts";

test("mixed copies, overwrites and overlapping moves retain the correct file offsets", () => {
  const marks = new Origins();
  marks.read(10, 12, 100);
  marks.read(15, 4, 0, 500);
  marks.copy(12, 30, 9);
  marks.copy(0, 34, 2);
  marks.copy(30, 31, 9);
  const bytes = Array.from({ length: 10 }, (_, i) => {
    const at = i + 30;
    const [o] = marks.overlapping(at, at + 1);
    return o ? [o.archive, o.offset + at - o.start] : null;
  });
  expect(bytes).toEqual([
    [0, 102],
    [0, 102],
    [0, 103],
    [0, 104],
    [500, 0],
    null,
    null,
    [500, 3],
    [0, 109],
    [0, 110],
  ]);
});

function fixture() {
  const bytes = new Uint8Array(1024);
  new DataView(bytes.buffer).setUint32(0x44, 8, true); // empty file name table
  const rom = new Rom((offset, length) => bytes.subarray(offset, offset + length));
  rom.paths.set("data/art", 0);
  rom.files.push({ id: 0, start: 512, end: 528 });
  bytes.set(
    Array.from({ length: 16 }, (_, i) => i + 30),
    512,
  );
  // A synthetic GPC archive with a single stored 16-byte member.
  rom.paths.set("data/packed", 1);
  rom.files.push({ id: 1, start: 600, end: 656 });
  const v = new DataView(bytes.buffer, 600);
  v.setUint32(0, 0x32435047, true);
  v.setUint16(4, 1, true);
  v.setUint16(8, 9, true);
  v.setUint16(10, 9, true);
  v.setUint32(20, 12 << 3, true);
  v.setUint32(32, 20, true);
  v.setUint32(36, 16 << 3, true);
  bytes.set(
    Array.from({ length: 16 }, (_, i) => i + 70),
    640,
  );
  return rom;
}

test("short, unaligned parts of a mixed upload reference the local ROM and exclude edited bytes", () => {
  const rom = fixture();
  const index = new ArtIndex(rom),
    reader = new ArtReader(rom);
  const marks = new Origins();
  marks.read(20, 16, 512);
  marks.read(50, 16, 0, 636);
  marks.copy(23, 100, 6);
  marks.copy(54, 106, 10);
  const pixels = Uint8Array.of(33, 34, 35, 36, 37, 38, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83);
  pixels[2] = 250; // direct edit with no bulk-copy notification
  const out = new Writer();
  index.upload(out, new Uint32Array(pixels.buffer), 100, marks.ranges);
  const packet = new Reader(out.bytes);
  const reference = (length: number, file: number, offset: number) => {
    expect([packet.number(), packet.number(), packet.number(), packet.number(), packet.number()]).toEqual([
      length * 2 + 1,
      file,
      0,
      0,
      offset,
    ]);
  };
  reference(2, 0, 3);
  expect(packet.number()).toBe(2);
  expect(packet.data(1)[0]).toBe(250);
  reference(3, 0, 6);
  reference(10, 1, 4);
  expect(packet.isDone).toBe(true);
  expect(reader.read(new Reader(out.bytes), 16)).toEqual(pixels);
});

test("reject empty pieces and references outside a file even by one byte", () => {
  const reader = new ArtReader(fixture());
  for (const packet of [[0], [1], [9, 0, 0, 0, 13], [10]])
    expect(() => reader.read(new Reader(Uint8Array.from(packet)), 4)).toThrow();
});
