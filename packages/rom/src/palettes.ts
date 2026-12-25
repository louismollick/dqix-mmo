import { backwards } from "./backwards.ts";
import { type Rom, view } from "./rom.ts";

// Only this fixed list, never an address from a packet, selects bytes from
// the compressed block. The two character tables are loaded separately.
export const PALETTE_ORIGIN = -256;
const UI = [
  { offset: 0xe7170, size: 512 }, // printed text
  { offset: 0xe7390, size: 32 }, // bitmap
  { offset: 0xe7af8, size: 32 }, // dialogue
] as const;
export const PALETTES = [
  ...UI,
  { offset: 0x109928, size: 296 }, // hair, three skin depths, eyes
  { offset: 0x109dcc, size: 512 }, // party panels
] as const;

// These tables store one 16-bit colour per 32-bit argument. Skip each
// record's header, argument types and (for the party) row number.
function colours(file: Uint8Array, rows: readonly [number, number][]) {
  const src = view(file);
  const bytes = new Uint8Array(rows.reduce((sum, [, count]) => sum + count * 2, 0));
  const dst = view(bytes);
  let at = 0;
  for (const [offset, count] of rows) {
    for (let i = 0; i < count; i++) {
      dst.setUint16(at, src.getUint16(offset + i * 4, true), true);
      at += 2;
    }
  }
  return bytes;
}

export function palettes(rom: Rom) {
  if (rom.gameCode !== "YDQE") return [];
  const start = UI[0].offset;
  const decoded = backwards(rom.read(rom.u32(0x20), rom.u32(0x2c)), start);
  const panels = Array.from({ length: 16 }, (_, i): [number, number] => [36 + 76 * i, 16]);
  return [
    ...UI.map(({ offset, size }) => decoded.slice(offset - start, offset - start + size)),
    colours(rom.file("data/chara/palette.bin"), [
      [24, 20],
      [112, 16],
      [188, 32],
      [336, 64],
      [600, 16],
    ]),
    colours(rom.file("data/bin/percol.bin"), panels),
  ];
}
