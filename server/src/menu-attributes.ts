import type { Console } from "./console.ts";

// Read the lists built by field_actions. The status menu normally writes
// manual-granted skills back to the character. Apply them only to the list.
export function attributes(c: Console, at: number, vocation: number, held: { item: number }[]) {
  const v = c.view,
    half = (a: number) => v.getUint16(a, true),
    word = (a: number) => v.getUint32(a, true);
  const root = c.game.field_root();
  const tables = root > 0 ? root + 0x243c : c.fieldTables;
  const levels = Array.from({ length: 12 }, (_, i) => half(at + 0x16e + i * 2));
  const spells: number[] = [],
    abilities: number[][] = [],
    traits: number[][] = [];
  if (!tables) return { levels, spells, abilities, traits };
  const magic = word(tables + 8);
  const count = word(magic + 0x51c + vocation * 4);
  for (let i = 0; i < Math.min(count, 20); i++) {
    const entry = magic + 0x10c + 80 * vocation + 4 * i;
    const level = half(entry + 2);
    if (level && level <= half(at + 0x16c + vocation * 2)) spells.push(half(entry));
  }
  const skills = word(tables);
  for (let i = 0; i < Math.min(word(tables + 4), 287); i++) {
    const entry = skills + i * 12,
      id = half(entry) & 2047,
      job = half(entry + 4) & 31;
    if (!job) continue;
    const manual = c.manuals.get(id);
    if (
      manual ? !held.some((h) => h.item === manual) : !(v.getUint8(at + 0x8ec + (id >> 3)) & (1 << (id & 7)))
    )
      continue;
    const passive = !half(entry + 2);
    if (passive && v.getUint8(at + 0x464 + job) < ((half(entry + 4) >>> 5) & 127)) continue;
    const sets = passive ? traits : abilities;
    sets[job] ??= [];
    sets[job].push(id);
  }
  return { levels, spells, abilities, traits };
}
