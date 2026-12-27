import type { Console } from "../src/console.ts";

// The cartridge captures predate distribution. Keep comparing every byte,
// including progress in the low three bits of each quest's four-bit state.
export function extraIds(c: Console) {
  return c.memory.subarray(0x021094c4 + 121, 0x021094c4 + 185);
}

export function grantQuestBits(c: Console, flags: Uint8Array) {
  const view = new DataView(flags.buffer, flags.byteOffset, flags.length);
  const notice = 0x8c + (0x797 >> 3);
  for (const id of extraIds(c)) {
    const at = 0x2cc + (id >> 1);
    const bit = id & 1 ? 0x80 : 8;
    if (!(view.getUint8(at) & bit)) {
      flags[at] = view.getUint8(at) | bit;
      flags[notice] = view.getUint8(notice) | 0x80;
    }
  }
}

export function grantExtras(c: Console, slot: Uint8Array) {
  grantQuestBits(c, slot.subarray(0x2d40));
  const view = new DataView(slot.buffer, slot.byteOffset, slot.length);
  const arrivals = 0xfffffe & ~view.getUint32(0x2d08, true);
  if (!arrivals) return;
  for (const at of [0x2d08, 0x2d0c]) view.setUint32(at, view.getUint32(at, true) | arrivals, true);
  slot[0x5a86] = 1;
}
