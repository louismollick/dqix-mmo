import { view } from "@dqix/rom/rom";
import { SPRITE } from "@dqix/wire/commands";
import { PALETTES } from "@dqix/wire/ghost";
import type { Textures } from "@dqix/wire/textures";

// A 4-bit SPR splits its images into pieces, with one palette after all images.
export function spriteParts(bytes: Uint8Array, index = 0) {
  const v = view(bytes);
  const pieces = [];
  let at = 4;
  let width = 0,
    height = 0;
  for (let image = 0; image < v.getUint16(0, true); image++) {
    if (image === index) {
      width = v.getUint16(at, true);
      height = v.getUint16(at + 2, true);
    }
    const count = v.getUint16(at + 4, true);
    at += 8;
    for (let i = 0; i < count; i++) {
      const w = 8 << v.getUint16(at + 4, true),
        h = 8 << v.getUint16(at + 6, true);
      if (image === index)
        pieces.push({ x: v.getInt16(at, true), y: v.getInt16(at + 2, true), w, h, data: at + 8 });
      at += 8 + (w * h) / 2;
    }
  }
  return { width, height, pieces, palette: bytes.subarray(at + 4, at + 36) };
}

export class Sprites {
  private entries: number[] = [];
  private images: Textures[number][] = [];
  private palettes: Textures[number][] = [];
  private next = 0;

  draw(
    name: string,
    file: Uint8Array,
    x: number,
    y: number,
    z: number,
    id = 0,
    alpha = 31,
    colour = 0x7fff,
    scale = 4096,
    image = 0,
  ) {
    const { pieces, height, palette } = spriteParts(file, image);
    const pal = this.palettes.length * 32;
    const start = PALETTES + pal;
    this.palettes.push({ start, end: start + 32, bytes: palette, name, offset: 0, size: 32, glyphs: [] });
    this.entries.push(
      0x11,
      0x11,
      0x31c,
      x * 4096,
      y * 4096 + height * scale,
      z * 4096,
      0x31b,
      scale,
      -scale,
      4096,
    );
    for (const part of pieces) {
      const { x, y, w, h, data } = part;
      const size = (w * h) / 2;
      // The texture matrix flips Y. Piece offsets use the opposite edge.
      const dimensions = Math.log2(w / 8) | (Math.log2(h / 8) << 4) | (x << 16) | ((height - y - h) << 24);
      this.images.push({
        start: this.next,
        end: this.next + size,
        bytes: file.subarray(data, data + size),
        name: `${name}/${data}`,
        offset: 0,
        size,
        glyphs: [],
      });
      this.entries.push(SPRITE, this.next, pal, dimensions, 0x10003, id, alpha, colour);
      this.next += size;
    }
    this.entries.push(0x112, 1, 0x112, 1);
  }

  finish() {
    return { textures: [...this.images, ...this.palettes], entries: this.entries };
  }
}
