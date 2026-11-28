import type { DqixModule } from "../engine/engine";

const MAIN_RAM = 0x02000000;
const MAIN_RAM_SIZE = 4 << 20;

/**
 * Reads the DS's main RAM by its DS address (0x02000000-0x023FFFFF).
 * Make a new one per frame: wasm memory can move when it grows.
 */
export function ram(m: DqixModule) {
  const base = m._dqix_ram();
  const view = new DataView(m.HEAPU8.buffer, base, MAIN_RAM_SIZE);
  const at = (addr: number) => addr - MAIN_RAM;
  return {
    u8: (addr: number) => view.getUint8(at(addr)),
    u16: (addr: number) => view.getUint16(at(addr), true),
    u32: (addr: number) => view.getUint32(at(addr), true),
  };
}
