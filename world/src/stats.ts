import type { Rom } from "@dqix/rom/rom";
import type { Member } from "./hero.ts";
import { type Item, type Items, readItems } from "./items.ts";
import { rows } from "./tables.ts";

function levels(rom: Rom, job: number) {
  const result = [];
  for (const { op, arg } of rows(rom.file(`data/prm/level${job}.bin`))) {
    if (op !== 102) continue;
    result.push({
      xp: arg(0),
      strength: arg(1),
      resilience: arg(2),
      agility: arg(3),
      deftness: arg(4),
      charm: arg(5),
      magicalMight: arg(6),
      magicalMending: arg(7),
      maxHp: arg(8),
      maxMp: arg(9),
      points: arg(10),
    });
  }
  if (result.length !== 99) throw Error("Missing level rows");
  return result;
}
export function readHeroRules(rom: Rom, items: Items = readItems(rom)) {
  const skills = [],
    spells = [];
  for (const { op, arg } of rows(rom.file("data/prm/skilltable.bin"))) {
    if (op !== 102) continue;
    skills.push({
      id: arg(0),
      tree: arg(1),
      points: arg(2),
      action: arg(3),
      effect: arg(4),
      bonus: arg(5) & 255,
      field: arg(6),
      order: arg(7),
    });
  }
  for (const { op, arg } of rows(rom.file("data/prm/spelltable.bin"))) {
    if (op !== 103) continue;
    spells.push({ job: arg(0), id: arg(1), level: arg(2) });
  }
  const wardrobe: Item[] = [],
    menuOrder: number[] = [];
  for (const item of items.values())
    if (item.gear) {
      wardrobe[item.category] = item;
      menuOrder[item.gear.position] = item.gear.slot;
    }
  return {
    items,
    wardrobe,
    menuOrder,
    skills,
    spells,
    levels: Array.from({ length: 13 }, (_, job) => levels(rom, job)),
  };
}
export type HeroRules = ReturnType<typeof readHeroRules>;
export function levelEntry(rules: HeroRules, job: number, level: number) {
  const row = rules.levels[job]?.[level - 1];
  if (!row) throw RangeError("Invalid vocation or level");
  return row;
}
const fields = [
  "strength",
  "agility",
  "resilience",
  "deftness",
  "charm",
  "magicalMending",
  "magicalMight",
  "maxHp",
  "maxMp",
] as const;
const cap = (n: number) => Math.max(0, Math.min(999, n));
export type Stats = Record<(typeof fields)[number] | "hp" | "mp" | "attack" | "defense" | "style", number>;

// The preview and committed calculation differ. The equip screen uses
// shield proficiency, the merchant and committed stats use wand MP.
export function outfitStyles(worn: (Item | undefined)[]) {
  const styles = new Int32Array(6);
  for (const item of worn) {
    const data = item?.gear?.data;
    if (!data) continue;
    for (let i = 0; i < 6; i++) {
      const field = data.getUint32(24 + 4 * Math.floor(i / 3), true);
      styles[i] = (styles[i] ?? 0) + ((field << (22 - 10 * (i % 3))) >> 22);
    }
  }
  return styles;
}
function calculate(m: Member, rules: HeroRules, candidate: Item | undefined, equip: boolean, bare = false) {
  const job = m.vocation;
  const { xp: _xp, points: _points, ...base } = levelEntry(rules, job, m.levels[job] ?? 0);
  const seed = new DataView(m.seedBonuses.buffer, m.seedBonuses.byteOffset + job * 12, 12);
  for (const [i, key] of fields.entries())
    base[key] += (seed.getUint32(4 * Math.floor(i / 3), true) >>> (10 * (i % 3))) & 1023;
  const worn = bare ? [] : Array.from(m.equipment, (id) => rules.items.get(id));
  if (candidate?.gear) worn[candidate.gear.slot] = candidate;
  const weapon = worn[7];
  const tree = weapon ? 1 + ((weapon.flags >>> 4) & 31) : 14;
  let attack = 0,
    defense = 0,
    wand = 0,
    shield = 0;
  for (const s of rules.skills) {
    if (!s.bonus || !m.skills.has(s.id)) continue;
    switch (s.effect) {
      case 2:
        if (s.tree === tree) attack += s.bonus;
        break;
      case 5:
        if (equip && worn[8]) shield += s.bonus;
        break;
      case 6:
        base.strength += s.bonus;
        break;
      case 7:
        base.resilience += s.bonus;
        break;
      case 8:
        base.agility += s.bonus;
        break;
      case 9:
        base.deftness += s.bonus;
        break;
      case 10:
        base.charm += s.bonus;
        break;
      case 11:
        base.maxHp += s.bonus;
        break;
      case 12:
        if (s.tree !== 4) base.maxMp += s.bonus;
        else if (!equip && tree === 4) wand += s.bonus;
        break;
      case 15:
        base.magicalMending += s.bonus;
        break;
      case 16:
        base.magicalMight += s.bonus;
        break;
    }
  }
  let mpAbsorption = 0,
    block = 0,
    evasion = 0,
    critical = 0;
  const rate = (v: number, add: number) => Math.fround(v + Math.fround(add / 10));
  const styles = outfitStyles(worn);
  for (const item of worn) {
    const data = item?.gear?.data;
    if (!data) continue;
    // Equipment modifiers are signed ten-bit fields. Rates are unsigned.
    const word = data.getUint32(8, true),
      chances = data.getUint32(12, true),
      a = data.getUint32(16, true),
      b = data.getUint32(20, true);
    attack += (word << 22) >> 22;
    defense += (word << 12) >> 22;
    base.deftness += (a << 22) >> 22;
    base.agility += (a << 12) >> 22;
    base.magicalMight += (a << 2) >> 22;
    base.magicalMending += (b << 22) >> 22;
    base.maxHp += (b << 12) >> 22;
    base.maxMp += (b << 2) >> 22;
    mpAbsorption = rate(mpAbsorption, (word >>> 20) & 1023);
    block = rate(block, chances & 1023);
    evasion = rate(evasion, (chances >>> 10) & 1023);
    critical = rate(critical, (chances >>> 20) & 1023);
  }
  for (const key of fields) base[key] = cap(base[key]);
  base.maxHp = Math.max(1, base.maxHp);
  base.maxMp = cap(base.maxMp + wand);
  const stats: Stats = {
    ...base,
    style: cap(base.charm + Math.max(...styles)),
    attack: cap(base.strength + attack),
    defense: cap(base.resilience + defense),
    hp: Math.min(m.stat("hp"), base.maxHp),
    mp: Math.min(m.stat("mp"), base.maxMp),
  };
  return { stats, mpAbsorption, block: Math.fround(block + shield), evasion, critical };
}
export function baseStats(member: Member, rules: HeroRules) {
  return calculate(member, rules, undefined, false, true).stats;
}
export function derivedStats(member: Member, rules: HeroRules) {
  return calculate(member, rules, undefined, false).stats;
}
export function refreshStats(member: Member, rules: HeroRules) {
  const stats = derivedStats(member, rules);
  for (const key of Object.keys(stats) as (keyof Stats)[]) member.setStat(key, stats[key]);
}
export function preview(member: Member, rules: HeroRules, candidate?: Item, equip = true) {
  const { stats, mpAbsorption, block, evasion, critical } = calculate(member, rules, candidate, equip);
  return {
    attack: stats.attack,
    defence: stats.defense,
    deftness: stats.deftness,
    agility: stats.agility,
    magicalMight: stats.magicalMight,
    magicalMending: stats.magicalMending,
    hp: stats.maxHp,
    mp: stats.maxMp,
    mpAbsorption,
    block,
    evasion,
    critical,
  };
}
