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
export const LOADED_PALETTES = [
  ...UI,
  { offset: 0x109928, size: 296 }, // hair, three skin depths, eyes
  { offset: 0x109dcc, size: 512 }, // party panels
] as const;

// This one is generated in a scratch buffer. Its offset is a virtual
// position after all the loaded tables, never a program address.
export const SPRITE_TEXT = { offset: 0x110000, size: 7 * 32 };
export const PALETTES = [...LOADED_PALETTES, SPRITE_TEXT];

function spriteText(table: DataView) {
  const dst = new DataView(new ArrayBuffer(SPRITE_TEXT.size));
  for (let i = 0; i < 7; i++) {
    const row = i * 32;
    const edge = i === 6 ? 6 : 10;
    dst.setUint16(row + 2, edge * 0x421, true);
    for (let j = 0; j < 5; j++) {
      const level = table.getFloat32(16 + j * 4, true);
      let value = 0;
      for (let channel = 0; channel < 3; channel++) {
        const scale = table.getFloat32(36 + i * 12 + channel * 4, true);
        value |= (Math.fround(level * scale) >> 3) << (5 * channel);
      }
      dst.setUint16(row + 4 + j * 2, value, true);
    }
    dst.setUint16(row + 30, table.getUint16(i * 2, true), true);
  }
  return new Uint8Array(dst.buffer);
}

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
    spriteText(view(decoded.subarray(0xe78a0 - start))),
  ];
}
