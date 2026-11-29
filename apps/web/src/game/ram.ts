import type { DqixModule } from "../engine/engine";

const MAIN_RAM = 0x02000000;
export const MAIN_RAM_SIZE = 4 << 20;

/** Reads the DS's main RAM by its DS address (0x02000000-0x023FFFFF). */
export type Ram = ReturnType<typeof ramOf>;

/**
 * Reads the DS's main RAM of this module by its DS address.
 * Make a new one per frame: wasm memory can move when it grows.
 */
export function ram(m: DqixModule): Ram {
  return ramOf(new Uint8Array(m.HEAPU8.buffer, m._dqix_ram(), MAIN_RAM_SIZE));
}

/** The same over a copy of main RAM (a Visit's own console's, visit/runner.ts). */
export function ramOf(bytes: Uint8Array): {
  u8(addr: number): number;
  u16(addr: number): number;
  u32(addr: number): number;
} {
  const view = new DataView(bytes.buffer, bytes.byteOffset, MAIN_RAM_SIZE);
  const at = (addr: number) => addr - MAIN_RAM;
  return {
    u8: (addr) => view.getUint8(at(addr)),
    u16: (addr) => view.getUint16(at(addr), true),
    u32: (addr) => view.getUint32(at(addr), true),
  };
}
