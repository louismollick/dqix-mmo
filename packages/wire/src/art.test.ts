import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtIndex, ArtReader, UnclassifiedArt } from "./art.ts";
import { Reader, Writer } from "./bytes.ts";

test("a stale source cannot split a known texture or admit an unknown one", () => {
  const bytes = new Uint8Array(576);
  new DataView(bytes.buffer).setUint32(0x44, 8, true);
  const rom = new Rom((start, length) => bytes.subarray(start, start + length));
  for (const id of [0, 1]) {
    const start = 512 + 32 * id;
    rom.paths.set(`data/tile${id}`, id);
    rom.files.push({ id, start, end: start + 32 });
    for (let i = 0; i < 32; i++) bytes[start + i] = 50 + i;
  }
  // The old buffer contents match on either side of one changed word.
  bytes.fill(0, 524, 528);
  const index = new ArtIndex(rom);
  const texture = bytes.slice(544);
  const words = new Uint32Array(texture.buffer);
  const origin = { start: 0, end: 32, archive: 0, offset: 512 };
  const writer = new Writer();
  writer.number(7);
  index.upload(writer, words, 0, [origin]);
  const reader = new Reader(writer.bytes);
  expect(reader.number()).toBe(7);
  expect(new ArtReader(rom).read(reader, 32)).toEqual(texture);
  expect(reader.isDone).toBe(true);
  texture[12] = 255;
  expect(() => index.upload(new Writer(), words, 0, [origin])).toThrow(UnclassifiedArt);
});
