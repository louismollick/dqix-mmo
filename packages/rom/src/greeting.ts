import { readFont } from "./glyph.ts";
import { latin1, type Rom, view } from "./rom.ts";

// Greetings store up to three lines of 19 message-font indices. The menu
// keyboard refers to the same letters by their text codes, in a different font.
export function greetingKeys(rom: Rom) {
  const font = readFont(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin"));
  const bytes = rom.file("data/bin/keyboard_cm.bin"),
    table = view(bytes),
    pool = table.getUint32(4, true);
  const keys = new Map<number, string>();
  for (let i = 0; i < table.getUint32(20, true); i++) {
    const row = 24 + 40 * i;
    if (table.getInt32(row + 32, true)) continue;
    for (const offset of [20, 24]) {
      const index = table.getInt32(row + offset, true);
      if (index < 0) continue;
      const code = latin1(bytes.subarray(pool + index, bytes.indexOf(0, pool + index)));
      const id = font.findIndex((g) => g.code === code);
      if (id > 0 && id < 255) keys.set(id, code);
    }
  }
  keys.set(255, " ");
  return keys;
}
