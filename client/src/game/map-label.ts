import { kerning, ROWS, readFont } from "@dqix/rom/glyph";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { PLATE_HEIGHT } from "../render/map-image.ts";
import { pac } from "../render/panel.ts";

// The location strip uses three 8x16 sprites. Repeat the centre tile
// under the small font, then crop the transparent left edge of the cap.
export function mapLabel(rom: Rom) {
  const file = unfold(rom.file("data/ani/obj_mm.pac"))[0]?.()[0];
  const [, tiles, inks] = file ? pac(file) : [];
  if (!tiles || !inks) throw Error("Missing map label sprites");
  const table = rom.file("data/pack_lv5/fi_s7.bin");
  const font = readFont(table, rom.file("data/pack_lv5/fd_s7.bin"));
  const ids = new Map(font.map((g, i) => [g.code, i] as const).reverse());
  const kern = kerning(table);
  const palette = view(inks);
  const rgba = (index: number) => {
    const p = palette.getUint16(40 + 8 * 32 + index * 2, true);
    const rgb = ((p & 31) << 3) | ((p & 992) << 6) | ((p & 31744) << 9);
    return 0xff000000 | rgb | ((rgb >>> 6) & 0x030303);
  };
  return (name: string) => {
    let width = 0,
      previous = 255;
    const run = (name.match(/<[^>]+>|./g) ?? []).map((code) => {
      const id = ids.get(code) ?? 255;
      const glyph = font[id];
      width += kern.get(previous + 256 * id) ?? 0;
      const x = width;
      width += (glyph?.width ?? 2) + 1;
      previous = id;
      return { x, glyph };
    });
    const text = Math.max(0, width - 1);
    const middle = Math.min(144, (text + 7) & ~7);
    const stride = middle + 15;
    const plate = new Uint32Array(PLATE_HEIGHT * stride);
    for (let y = 0; y < PLATE_HEIGHT; y++) {
      for (let x = 1; x <= stride; x++) {
        const tile = x < 8 ? 351 : x >= middle + 8 ? 389 : 353;
        const pair = tiles[48 + 32 * tile + y * 4 + ((x & 7) >> 1)] ?? 0;
        const index = (pair >> (4 * (x & 1))) & 15;
        if (index) plate[y * stride + x - 1] = rgba(index);
      }
    }
    const left = 7 + Math.max(0, (middle - text) >> 1);
    for (const { x, glyph } of run) {
      if (!glyph) continue;
      for (const [i, bits] of glyph.columns.entries()) {
        const col = left + x + glyph.left + i;
        if (col >= middle + 7) break;
        for (let y = 0; y < ROWS; y++) if (bits & (1 << y)) plate[(3 + y) * stride + col] = rgba(15);
      }
    }
    return plate;
  };
}
