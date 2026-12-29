import { view } from "@dqix/rom/rom";
import { SPRITE } from "@dqix/wire/commands";
import { PALETTES } from "@dqix/wire/ghost";
import type { Textures } from "@dqix/wire/textures";

// A 4-bit SPR splits its rectangle into pieces and shares one palette.
export function spriteParts(bytes: Uint8Array) {
  const v = view(bytes),
    pieces = [];
  let at = 12;
  for (let i = 0; i < v.getUint16(8, true); i++) {
    const x = v.getInt16(at, true),
      y = v.getInt16(at + 2, true);
    const w = 8 << v.getUint16(at + 4, true),
      h = 8 << v.getUint16(at + 6, true);
    pieces.push({ x, y, w, h, data: at + 8 });
    at += 8 + (w * h) / 2;
  }
  return {
    width: v.getUint16(4, true),
    height: v.getUint16(6, true),
    pieces,
    palette: bytes.subarray(at + 4, at + 36),
  };
}

export class Sprites {
  private entries: number[] = [];
  private images: Textures[number][] = [];
  private palettes: Textures[number][] = [];
  private next = 0;

  draw(name: string, file: Uint8Array, x: number, y: number, z: number, id = 0, alpha = 31, colour = 0x7fff) {
    const { pieces, height, palette } = spriteParts(file);
    const pal = this.palettes.length * 32;
    const start = PALETTES + pal;
    this.palettes.push({ start, end: start + 32, bytes: palette, name, offset: 0, size: 32, glyphs: [] });
    this.entries.push(0x11, 0x11, 0x31c, x << 12, (y + height) << 12, z << 12, 0x31b, 4096, -4096, 4096);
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
