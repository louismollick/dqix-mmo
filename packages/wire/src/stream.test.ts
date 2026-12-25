import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtReader } from "./art.ts";
import { Writer } from "./bytes.ts";
import { PALETTES } from "./ghost.ts";
import { Decoder } from "./stream.ts";

function decode(...numbers: number[]) {
  const out = new Writer();
  for (const n of [1, 0, ...numbers]) out.number(n);
  return new Decoder(new ArtReader(new Rom(() => new Uint8Array(512)))).decode(out.bytes);
}

test("validate region spans before expanding a fill", () => {
  const last = [6, 511, 1, 0, 4, 77];
  expect(decode(...last, 0, 0, 0).memory).toEqual([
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

test("Ghost uploads stay in their texture or palette area", () => {
  for (const end of [PALETTES, PALETTES + 6 * 0x4000]) {
    const header = [0, 0, 1, 0, 0, end - 4 + 1];
    expect(decode(...header, 1, 0, 4, 0, 0).ghosts[0]?.textures.get(end - 4)).toEqual(new Uint8Array(4));
    expect(() => decode(...header, 2)).toThrow("Invalid Ghost texture span");
    expect(() => decode(...header, 0xffffffff)).toThrow("Invalid Ghost texture span");
  }
});

test("literal pixels cannot enter through a texture, a tile, or a Ghost", () => {
  for (const region of [6, 7, 8, 9, 10, 11]) {
    expect(() => decode(region, 0, 1, 8, 1, 2, 3, 4, 0, 0, 0)).toThrow("Literal art");
  }
  expect(() => decode(0, 0, 1, 0, 0, 1, 1, 8, 1, 2, 3, 4, 0)).toThrow("Literal art");
});
