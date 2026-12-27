import type { Console } from "./console.ts";

// Read the lists built by field_actions. The status menu normally writes
// manual-granted skills back to the character. Apply them only to the list.
export function attributes(
  c: Console,
  at: number,
  vocation: number,
  held: { item: number }[],
  bonus: number,
) {
  const v = c.view,
    half = (a: number) => v.getUint16(a, true),
    word = (a: number) => v.getUint32(a, true);
  const root = c.game.field_root();
  const tables = root > 0 ? root + 0x243c : c.fieldTables;
  const abilities: number[][] = [],
    traits: number[][] = [];
  if (!tables) return { vocations: [], abilities, traits };
  const magic = word(tables + 8);
  const unlocked = half(at + 0x954);
  // Same order as the status pages, with the current vocation shown first.
  const order = [1, 2, 3, 4, 5, 6, 7, 9, 8, 12, 10, 11];
  const vocations = [vocation, ...order.filter((id) => id !== vocation && unlocked & (1 << id))].map((id) => {
    const level = half(at + 0x16c + 2 * id);
    const spells: number[] = [];
    const count = word(magic + 0x51c + id * 4);
    for (let i = 0; i < Math.min(count, 20); i++) {
      const entry = magic + 0x10c + 80 * id + 4 * i;
      if (half(entry + 2) && half(entry + 2) <= level) spells.push(half(entry));
    }
    const skills = Array.from({ length: 5 }, (_, i) => {
      const skill = v.getUint8(0x020ee748 + 5 * id + i);
      return { id: skill, points: v.getUint8(at + 0x464 + skill) };
    }).filter((s) => s.id !== 0);
    // Each level script contains 99 fixed-size level records. Only the
    // current vocation includes equipment. Other pages add seeds and skills.
    function totals() {
      const bytes = c.models.program.rom.file(`data/prm/level${id}.bin`);
      const levels = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
      const stat = (i: number, column = i) => {
        const base = levels.getUint32(44 + 52 * (level - 1) + 4 * column, true);
        const seeds = (word(at + 0x850 + 12 * id + 4 * Math.floor(i / 3)) >>> (10 * (i % 3))) & 1023;
        return Math.min(999, base + seeds + half(bonus + 2 * i));
      };
      return {
        strength: stat(0),
        agility: stat(1, 2),
        resilience: stat(2, 1),
        deftness: stat(3),
        charm: stat(4),
        magicalMending: stat(5, 6),
        magicalMight: stat(6, 5),
        hp: stat(7),
        mp: stat(8),
      };
    }
    return {
      id,
      level,
      spells,
      skills,
      revocations: v.getUint8(at + 0x186 + id),
      experience: word(at + 0x138 + 4 * id),
      stats: id === vocation || level < 1 || level > 99 ? null : totals(),
    };
  });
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
  return { vocations, abilities, traits };
}

// Equip calls GetEquipStatValues with shield skill enabled. The merchant
// uses the other mode, which includes wand skill MP instead.
export function preview(c: Console, member: number, item: number, equip = false) {
  const at = c.game.field_preview(member, item, Number(equip));
  if (!at) return null;
  const half = (offset: number) => c.view.getInt16(at + offset, true);
  const rate = (offset: number) => c.view.getFloat32(at + offset, true);
  return {
    attack: half(0),
    defence: half(2),
    deftness: half(4),
    agility: half(6),
    magicalMight: half(8),
    magicalMending: half(10),
    hp: half(12),
    mp: half(14),
    mpAbsorption: rate(16),
    block: rate(20),
    evasion: rate(24),
    critical: rate(28),
  };
}
