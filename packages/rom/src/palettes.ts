import { backwards } from "./backwards.ts";
import type { Rom } from "./rom.ts";

// These three palettes live outside the file tree. Only this fixed list,
// never an address from a packet, selects bytes from the compressed block.
export const PALETTE_ORIGIN = -256;
export const PALETTES = [
  { offset: 0xe7170, size: 512 }, // printed text
  { offset: 0xe7390, size: 32 }, // bitmap
  { offset: 0xe7af8, size: 32 }, // dialogue
] as const;

export function palettes(rom: Rom) {
  if (rom.gameCode !== "YDQE") return [];
  const start = PALETTES[0].offset;
  const decoded = backwards(rom.read(rom.u32(0x20), rom.u32(0x2c)), start);
  return PALETTES.map(({ offset, size }) => decoded.slice(offset - start, offset - start + size));
}
