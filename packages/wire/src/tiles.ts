import { faces, ROWS, readFont } from "@dqix/rom/glyph";
import type { Rom } from "@dqix/rom/rom";

export type Tile = { fill: number; stamps: number[] };
export const MAX_STAMPS = 12;
export const WINDOW_TILES = "data/ani/windata3.bncg";
const BORDER = 1 << 23;
const RECT = 1 << 24;

// A solid fill clipped to one tile. End coordinates are exclusive.
export function rectangle(colour: number, x: number, y: number, width: number, height: number) {
  const left = Math.max(0, x),
    top = Math.max(0, y);
  const right = Math.min(8, x + width),
    bottom = Math.min(8, y + height);
  return RECT | (colour & 15) | (left << 4) | (top << 7) | ((right - 1) << 10) | ((bottom - 1) << 13);
}

export function letter(font: number, index: number, colour: number) {
  return index | (font << 8) | ((colour & 15) << 9);
}

export function border(index: number) {
  return BORDER | index;
}

/** A stamp can cross several tile boundaries. Its origin is relative
 * to the 8x8 destination, and may be up to 15 dots outside the tile. */
export function stamp(brush: number, x: number, y: number) {
  return brush | ((x + 16) << 13) | ((y + 16) << 18);
}

export class Tiles {
  readonly #fonts: ReturnType<typeof readFont>[] = [];
  #borders?: Uint8Array;
  constructor(private readonly rom: Rom) {}

  draw({ fill, stamps }: Tile, base?: Uint8Array) {
    const tile = new Uint8Array(32);
    if (base) tile.set(base);
    else tile.fill(fill);
    for (const mark of stamps) {
      if (mark >>> 16 === RECT >>> 16) {
        const left = (mark >> 4) & 7,
          top = (mark >> 7) & 7;
        const right = ((mark >> 10) & 7) + 1,
          bottom = ((mark >> 13) & 7) + 1;
        if (left >= right || top >= bottom) throw new Error("Invalid tile rectangle");
        for (let y = top; y < bottom; y++) for (let x = left; x < right; x++) dot(tile, x, y, mark & 15);
        continue;
      }
      if (mark >>> 24) throw new Error("Invalid tile stamp");
      const index = mark & 255;
      const left = ((mark >> 13) & 31) - 16,
        top = ((mark >> 18) & 31) - 16;
      if (left >= 8 || top >= 8) throw new Error("Stamp outside tile");
      if (mark & BORDER) {
        if (mark & 0x1f00 || left <= -8 || top <= -8) throw new Error("Invalid border stamp");
        this.#borders ??= this.rom.file(WINDOW_TILES).subarray(16);
        if ((index + 1) * 32 > this.#borders.length) throw new Error("Missing border tile");
        for (let y = Math.max(0, top); y < Math.min(8, top + 8); y++)
          for (let x = Math.max(0, left); x < Math.min(8, left + 8); x++) {
            const src = index * 32 + (y - top) * 4 + ((x - left) >> 1);
            const colour = ((this.#borders[src] ?? 0) >>> (((x - left) & 1) * 4)) & 15;
            if (colour) dot(tile, x, y, colour);
          }
        continue;
      }
      const font = (mark >> 8) & 1,
        face = faces[font];
      if (!face) throw new Error("Invalid letter");
      this.#fonts[font] ??= readFont(
        this.rom.file(`data/pack_lv5/fi_${face}.bin`),
        this.rom.file(`data/pack_lv5/fd_${face}.bin`),
      );
      const glyph = this.#fonts[font][index];
      if (!glyph) throw new Error("Missing letter");
      if (left <= -glyph.width || top <= -ROWS) throw new Error("Letter outside tile");
      const colour = (mark >> 9) & 15;
      const x0 = left + glyph.left;
      for (let x = Math.max(0, x0); x < Math.min(8, x0 + glyph.columns.length); x++) {
        const bits = glyph.columns[x - x0] ?? 0;
        for (let y = Math.max(0, top); y < Math.min(8, top + ROWS); y++)
          if (bits & (1 << (y - top))) dot(tile, x, y, colour);
      }
    }
    return tile;
  }
}

function dot(tile: Uint8Array, x: number, y: number, colour: number) {
  const i = y * 4 + (x >> 1),
    shift = (x & 1) * 4;
  tile[i] = ((tile[i] ?? 0) & ~(15 << shift)) | (colour << shift);
}
