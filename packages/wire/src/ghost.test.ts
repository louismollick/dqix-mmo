import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtIndex, ArtReader } from "./art.ts";
import { type Ghost, PALETTES } from "./ghost.ts";
import { DRAW_FROM_MEMORY, type Picture, REGIONS } from "./picture.ts";
import { Decoder, Encoder } from "./stream.ts";

test("Ghost deltas keep queued frames intact as Heroes move, swap slots and leave", () => {
  const rom = new Rom(() => new Uint8Array(512));
  const encode = new Encoder(new ArtIndex(rom));
  const decode = new Decoder(new ArtReader(rom));
  const view: Picture & { frame: 0; drawingNumber: -2 } = {
    frame: 0,
    drawingNumber: -2,
    memory: REGIONS.map(([, size]) => new Uint8Array(size)),
    drawing: new Uint32Array(),
    lists: new Map<number, Uint8Array>(),
    scene: { place: 1, map: "", overlays: [] },
    movie: null,
  };
  const show = (ghosts: Ghost[]) => decode.decode(encode.encode(view, [], 0, ghosts));
  const hero = (pose: number, colour: number): Ghost => ({
    drawing: Uint32Array.of(0x110, pose, 0x200 | DRAW_FROM_MEMORY, 1, 4),
    lists: new Map([[1, Uint8Array.of(0, 0, 0, colour)]]),
    textures: new Map([
      [0, new Uint8Array(32).fill(1)],
      [PALETTES, new Uint8Array(32).fill(colour)],
    ]),
  });
  const a = hero(10, 1);
  const b = hero(20, 2);
  const first = show([a, b]);
  const next = show([hero(11, 1), b]);
  expect(next.drawing).toBe(first.drawing);
  expect(next.ghosts[0]?.drawing).toEqual(hero(11, 1).drawing);
  expect(next.ghosts[0]?.textures).toBe(first.ghosts[0]?.textures);
  expect(next.ghosts[1]).toBe(first.ghosts[1]);
  expect(show([b, a]).ghosts).toEqual([b, a]);
  const bare = { ...b, textures: new Map([[0, new Uint8Array(16)]]) };
  expect(show([bare]).ghosts).toEqual([bare]);
  expect(show([]).ghosts).toEqual([]);
  expect(show([a]).ghosts).toEqual([a]);
  expect(first.ghosts).toEqual([a, b]);
});
