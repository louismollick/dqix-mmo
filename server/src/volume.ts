import type { Volume } from "@dqix/wire/facts";
import type { Cover } from "@dqix/wire/stream";
import type { Console } from "./console.ts";

export function volumeWindow(c: Console, covers: Cover[]): Volume | undefined {
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getUint16(at, true);
  if (c.game.field_root() !== -2 || word(0x0400000c) !== 0x1f081e01) return;
  const menu = word(0x021d83ac);
  const page = word(menu + 0x1bb8);
  if (page !== 35 && page !== 21) return;
  // Back pops this window two ticks before its display map changes.
  // Read the released slot too, so reconnecting on either tick works.
  const manager = menu + 0xec8;
  const count = view.getUint8(manager + 0xb4);
  const closing = page === 21;
  const win = word(manager + 0x9c) + (closing ? count : count - 1) * 0xe0;
  if (!count || memory[win + 0xc4] !== (closing ? 255 : 35) || word(win + 0xa4) !== 270 * 32) return;
  const offset = word(win + 0xa0);
  const map = 0x0600f000 + 14 * 64 + 2;
  const visible = (half(map) & 1023) === offset / 32;
  if (!visible && closing) return;
  covers.push({ at: 0x06000000 + offset, size: 270 * 32 });
  if (!visible) return;
  for (let i = 0; i < 9; i++) covers.push({ at: map + i * 64, size: 60 });
  covers.push({ at: 0x07000000, size: 8 * 8, objects: true });
  const result: Volume = {
    language: word(c.game.gInput.value + 28),
    music: view.getUint8(menu + 0x1c2c),
    effects: view.getUint8(menu + 0x1c2d),
  };
  // The animated arrow trails a movement by two frames.
  for (let i = 0; i < 8; i++) {
    const at = 0x07000000 + i * 8;
    const row = [132, 145, 165].indexOf(half(at));
    if (row >= 0 && half(at + 2) === 0x4004) result.arrow = { row, phase: i };
  }
  return result;
}
