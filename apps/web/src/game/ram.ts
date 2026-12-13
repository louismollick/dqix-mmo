import type { DqixModule } from "../engine/engine";

const MAIN_RAM = 0x02000000;
export const MAIN_RAM_SIZE = 4 << 20;

/*
 * The game's main-RAM addresses (USA ROM) that more than one file reads, named
 * once (the engine's: engine/runtime/dqix_ram.h). Writing one of these numbers
 * anywhere else fails `bun run check` (scripts/check-rules.ts).
 */
/** GameState: its objects at +8 (0xE9 of them), the Hero's index at +0x3AC. */
export const GAMESTATE = 0x020f33d8;
/** The field's interface parts: 0 until a save is loaded. */
export const FIELD_PTR = 0x020f33e0;
/** The Map the Hero is on (u16; 0 before a game is loaded). */
export const PLACE = 0x020fb3f0;
/** 1 free to walk (and while the title takes presses, and while an ordinary person talks: MSG_WINDOW), 2 in menus and some talks. */
export const WALK_FLAG = 0x02109da4;
/** The message window; its +0x9a0 state, 0 closed. */
export const MSG_WINDOW = 0x0210781c;
/** u8: 1 on the field and in towns, 0 from an encounter to the battle's end (e2e/bench.ts). */
export const NOT_BATTLE = 0x02116cc5;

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
