import { readFont } from "@dqix/rom/glyph";
import { type Module, readProgram } from "@dqix/rom/program";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { Member } from "./hero.ts";
import { type FieldRandom, next } from "./random.ts";
import { required } from "./records.ts";
import { type HeroRules, levelEntry, refreshStats } from "./stats.ts";
import { localized, rows } from "./tables.ts";

export function readStarters(rom: Rom, language = 1, modules = readProgram(rom)) {
  const main = modules.find((m) => m.name === "main");
  const table = localized(rom, "data/bin/presetdt", language);
  const names = localized(rom, "data/bin/menu/str_cm", language, "nat");
  if (!main) throw Error("Missing companion presets");
  const bytes = view(main.bytes),
    text = view(names);
  const presets = Array.from(rows(table)).filter((row) => row.op === 106);
  const saved = readFont(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin"));
  const glyphs = new Map<number, number[]>();
  const count = text.getUint32(0, true) & 4095;
  for (let i = 0; i < count; i++) {
    const id = text.getUint32(4 + 8 * i, true);
    if (id < 20000 || id > 21100) continue;
    const start = 4 + count * 8 + text.getUint32(8 + 8 * i, true);
    const name = latin1(names.subarray(start, names.indexOf(0, start)));
    glyphs.set(id, encode(saved, name));
  }
  const scale = Array.from({ length: 10 }, (_, i) => bytes.getUint32(0x020e6d98 - main.base + 4 * i, true));
  const creator = modules.find((m) => m.name === "ov009");
  if (!creator) throw Error("Missing creator");
  const weapon = view(creator.bytes).getInt16(0x0218ab78 - creator.base, true);
  return { presets, glyphs, scale, weapon };
}

// The inn starts with one fighter and two spellcasters. The last choice
// balances the sexes, so an already mixed pair consumes an extra draw.
export function startingCompanions(data: ReturnType<typeof readStarters>, rules: HeroRules, r: FieldRandom) {
  const roll = (n: number) => Math.min(n - 1, Math.trunc(next(r) * n));
  const first = roll(4),
    second = 4 + roll(2),
    women = (first % 2) + (second % 2);
  const third = women === 0 ? 7 : women === 2 ? 6 : 6 + roll(2);
  const used = new Set<number>();
  return [first, second, third].map((index, id) => {
    const preset = data.presets[index];
    if (!preset) throw Error("Missing companion");
    const { arg } = preset,
      m = new Member(new Uint8Array(572));
    m.record[0] = id;
    m.record[1] = arg(33);
    m.tactic = 5;
    m.vocationEquipment.fill(-1);
    const appearance = view(m.appearance),
      sex = arg(2);
    appearance.setInt16(22, arg(3), true);
    appearance.setUint8(20, sex + roll(8) * 2 + roll(8) * 16);
    appearance.setUint8(21, roll(10));
    const scale = data.scale[sex * 5 + roll(5)];
    if (scale === undefined) throw Error("Missing scale");
    appearance.setUint32(24, scale, true);
    const job = arg(32);
    m.vocation = job;
    m.takenVocations.set(job);
    let name: number;
    do {
      name = 20000 + sex * 1000 + roll(101);
    } while (used.has(name));
    used.add(name);
    const glyphs = data.glyphs.get(name);
    if (!glyphs || glyphs.some((g) => g < 0)) throw Error("Missing name glyphs");
    m.nameGlyphs.set(glyphs);
    for (let i = 0; i < 10; i++)
      m.equipment[i] = i === 2 ? 9020 + roll(10) : i === 3 ? 9000 + roll(10) : arg(9 + i);
    for (let i = 0; i < 13; i++) {
      const level = arg(19 + i);
      m.levels[i] = level;
      const entry = levelEntry(rules, i, level);
      m.xp[i] = entry.xp;
      m.remainingSkillPoints += entry.points;
    }
    for (const spell of rules.spells)
      if (spell.job === job && spell.level <= (m.levels[job] ?? 0)) m.spells.set(spell.id);
    refreshStats(m, rules);
    m.setStat("hp", m.stat("maxHp"));
    m.setStat("mp", m.stat("maxMp"));
    return m;
  });
}

// After character confirmation the opening scene assigns the Hero a job
// and weapon, then the inn roster is rolled. Map and scene state live
// outside this change, so the caller can install it with Hero.replaceRoster.
export function startingParty(
  data: ReturnType<typeof readStarters>,
  rules: HeroRules,
  r: FieldRandom,
  confirmed: Member,
) {
  const m = new Member(confirmed.record.slice());
  m.record[0] = 0;
  const job = 6;
  m.vocation = job;
  m.takenVocations.set(job);
  const start = levelEntry(rules, job, 1);
  m.xp[job] = start.xp;
  m.remainingSkillPoints = start.points;
  for (const spell of rules.spells) if (spell.job === job && spell.level === 1) m.spells.set(spell.id);
  m.equipment[7] = data.weapon;
  refreshStats(m, rules);
  m.setStat("hp", m.stat("maxHp"));
  m.setStat("mp", m.stat("maxMp"));
  return {
    waiting: startingCompanions(data, rules, r),
    active: [{ id: 0, member: m, held: new Int16Array(8).fill(-1) }],
  };
}

function encode(saved: ReturnType<typeof readFont>, name: string) {
  const encoded = [];
  for (let at = 0; at < name.length; ) {
    const index = saved.findIndex((x) => x.code.length > 0 && name.startsWith(x.code, at));
    const glyph = saved[index];
    if (!glyph) throw Error(`Invalid starter glyph ${name.charCodeAt(at)}`);
    encoded.push(glyph.code === " " ? 255 : index);
    at += glyph.code.length;
  }

  return encoded;
}

// The opening battle requests kind 1 directly (02166e5c). Trigger 205
// instead indexes the table, then uses the kind stored in that row.
export function readCompanions(rom: Rom, language: number, modules: ReturnType<typeof readProgram>) {
  const main = required(modules.find((m) => m.name === "main"));
  const at = 0x020f22e0 - main.base;
  const path = latin1(main.bytes.subarray(at, main.bytes.indexOf(0, at)));
  const bytes = localized(rom, path.slice(0, -4), language);
  const table = [...rows(bytes)].filter((row) => row.args.length === 19);
  const models = new Map<number, string>();
  for (const { arg } of table) {
    if (!arg(3)) models.set(arg(0), `s${String(arg(1)).padStart(3, "0")}n`);
  }
  return {
    models,
    opening: () =>
      temporaryMember(rom, main, bytes, required(table.find((row) => row.arg(0) === 1)).arg, true),
    lookup(index: number) {
      const row = table[index];
      if (!row) return;
      return row.arg(3) ? temporaryMember(rom, main, bytes, row.arg, false) : { follower: row.arg(0) };
    },
  };
}

function temporaryMember(
  rom: Rom,
  main: Module,
  bytes: Uint8Array,
  arg: (index: number) => number,
  opening: boolean,
) {
  const m = new Member(new Uint8Array(572));
  m.record[1] = 11;
  m.npcKind = arg(0);
  m.levels[0] = arg(5);
  m.equipment.fill(-1);
  m.vocationEquipment.fill(-1);
  if (arg(16) >= 0) m.spells.set(arg(16));
  const offset = view(bytes).getUint32(4, true) + arg(2);
  const name = latin1(bytes.subarray(offset, bytes.indexOf(0, offset)));
  const font = readFont(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin"));
  m.nameGlyphs.set(encode(font, name));
  const stats = [
    "strength",
    "resilience",
    "agility",
    "deftness",
    "charm",
    "magicalMending",
    "magicalMight",
    "maxHp",
    "maxMp",
  ] as const;
  for (const [i, key] of stats.entries()) m.setStat(key, arg(7 + i));
  m.setStat("hp", m.stat("maxHp"));
  m.setStat("mp", m.stat("maxMp"));
  m.setStat("attack", m.stat("strength"));
  m.setStat("defense", m.stat("resilience"));
  if (!opening) {
    // 02191508 applies the NPC stats to a fresh field member. The card
    // keeps the default appearance even though the NPC has its own model.
    m.levels.fill(1, 1);
    m.takenVocations.set(0);
    m.tactic = 5;
    m.setStat("style", m.stat("charm"));
    const start = 0x020e6d84 - main.base;
    m.appearance.set(main.bytes.subarray(start, start + 20));
    const appearance = view(m.appearance);
    appearance.setUint8(20, 4);
    appearance.setUint16(22, 0x36b7, true);
    appearance.setUint32(24, 0x10001000, true);
  }
  return m;
}
