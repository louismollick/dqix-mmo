import { faces, ROWS, readFont } from "@dqix/rom/glyph";
import type { Rom } from "@dqix/rom/rom";

export type LetterTile = { fill: number; stamps: number[] };
export const MAX_STAMPS = 12;

/** A letter can cross several tile boundaries. Its origin is relative
 * to the 8x8 destination, and may be up to 15 dots outside the tile. */
export function stamp(font: number, index: number, x: number, y: number, colour: number) {
  return index | (font << 8) | ((colour & 15) << 9) | ((x + 16) << 13) | ((y + 16) << 18);
}

export class Letters {
  readonly #fonts: ReturnType<typeof readFont>[] = [];
  constructor(private readonly rom: Rom) {}

  draw({ fill, stamps }: LetterTile) {
    const tile = new Uint8Array(32).fill(fill);
    for (const mark of stamps) {
      const font = (mark >> 8) & 1,
        face = faces[font];
      if (!face || mark >>> 23) throw new Error("Invalid letter");
      this.#fonts[font] ??= readFont(
        this.rom.file(`data/pack_lv5/fi_${face}.bin`),
        this.rom.file(`data/pack_lv5/fd_${face}.bin`),
      );
      const glyph = this.#fonts[font][mark & 255];
      if (!glyph) throw new Error("Missing letter");
      const colour = (mark >> 9) & 15;
      const left = ((mark >> 13) & 31) - 16 + glyph.left,
        top = ((mark >> 18) & 31) - 16;
      for (let x = Math.max(0, left); x < Math.min(8, left + glyph.columns.length); x++) {
        const bits = glyph.columns[x - left] ?? 0;
        for (let y = Math.max(0, top); y < Math.min(8, top + ROWS); y++) {
          if (!(bits & (1 << (y - top)))) continue;
          const i = y * 4 + (x >> 1),
            shift = (x & 1) * 4;
          tile[i] = ((tile[i] ?? 0) & ~(15 << shift)) | (colour << shift);
        }
      }
    }
    return tile;
  }
}
