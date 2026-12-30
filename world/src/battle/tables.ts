import { battlePaths } from "@dqix/rom/battle-walk";
import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { readAccolades } from "../collection.ts";
import type { Hero } from "../hero.ts";
import { readItems } from "../items.ts";
import { availableSpells, readVocations } from "../progression.ts";
import { readSelection } from "../selection.ts";
import { readHeroRules } from "../stats.ts";
import { rows } from "../tables.ts";
import { battleDirectory, guestDirectory } from "./directory.ts";
import { regions } from "./entry.ts";
import { grottoTables } from "./grotto.ts";
import type { ZoneMonster } from "./monster.ts";
import { battleStrikes } from "./placement.ts";
import { required } from "./types.ts";

const range = (n: number) => Array.from({ length: n }, (_, i) => i);
export function rules(rom: Rom, code: WebAssembly.Module, slots: readonly number[]) {
  const modules = readProgram(rom);
  const files = (name: string) => unfold(rom.file(name)).map((m) => Buffer.from(required(m()[0])));
  const item = required(files("data/prm/itemdt.gp2")[0]),
    param = required(files("data/prm/itembtlprm.nat")[0]),
    heroRules = readHeroRules(rom, readItems(rom, modules));
  const main = Buffer.from(required(modules[0]).bytes);
  const byId = new Map<number, number>();
  const size = item.readUInt16LE(0) & 4095;
  for (let i = 0; i < size; i++) byId.set(item.readInt16LE(12 + i * 32 + 24), 12 + i * 32);
  const byBattleId = new Map<number, number>();
  for (let i = 4; i < param.length; i += 44) byBattleId.set(param.readInt16LE(i + 40), i);
  const spells = new Map<number, number>();
  for (const { op, arg } of rows(rom.file("data/prm/spelltable.bin")))
    if (op === 102) spells.set(arg(0), arg(1));
  const resistances = heroRules.levels.map((_, job) => {
    const table = [...rows(rom.file(`data/prm/level${job}.bin`))];
    return required(table.find((t) => t.op === 103)).args.map((v, j) => (j < 17 ? Math.max(0, v) : 100));
  });
  const field = required(modules.find((m) => m.name === "ov017"));
  const exempt = 0x21d6438 - field.base;
  const noSurprise = new Set(field.bytes.subarray(exempt, exempt + 3));
  const combat = required(modules.find((m) => m.name === "ov000"));
  const coups = Buffer.from(combat.bytes);
  function readMember(hero: Hero, i: number, id: number, seat = 0) {
    const m = hero.party(i),
      npc = m.npcKind,
      job = m.vocation,
      level = required(m.levels[job]);
    const equipped = Array.from(m.equipment);

    const active = range(11).map(() => -1);
    if (!npc)
      for (let j = 0; j < 8; j++)
        active[main.readUInt8(0xe8b25 + 2 * j)] = equipped[required([7, 0, 8, 6, 4, 1, 5, 9][j])] ?? -1;
    const equipment = active.map((active, j) => ({ item: equipped[j] ?? -1, active }));
    const params = range(8).map(
      (i) => byBattleId.get(required(active[main.readUInt8(0xe8b25 + i * 2)])) ?? -1,
    );
    // The tactics code consumes the same ordered lists as the command selector.
    const held = Array.from(hero.held(i));
    const known = new Set(range(287).filter((n) => m.skills.has(n)));
    for (let itemId = 0x56f9; itemId <= 0x5712; itemId++) {
      const at = byId.get(itemId);
      if (at === undefined || ((item.readUInt32LE(at + 8) >>> 4) & 31) !== 31) continue;
      const skill = item.readUInt16LE(at + 20);
      if (held.includes(itemId)) known.add(skill);
      else known.delete(skill);
    }
    const schools = [7, 8].map((slot) => {
      const gear = heroRules.items.get(required(equipped[slot]))?.gear;
      return gear ? (gear.data.getUint32(0, true) >>> 7) & 15 : slot === 7 ? 14 : -1;
    });
    const abilities = heroRules.skills
      .filter((s) => known.has(s.id) && s.action)
      .sort((a, b) => a.order - b.order)
      .map((s) => ({
        id: s.action,
        usable: !job || schools.includes(s.tree) || s.tree > 14 || s.id === 286,
      }));
    const spellIds = job ? availableSpells(m, heroRules) : range(66).filter((n) => m.spells.has(n));
    const magic = spellIds.flatMap((n) => spells.get(n) ?? []);
    return {
      seat,
      held,
      status: required(m.status.bytes[0]),
      abilities,
      magic,
      // Enemy targeting checks spells learned in any vocation (02083be8).
      learnedSpells: Array.from(m.spells.bytes),
      coup: coups.readUInt16LE(0x2183658 - combat.base + job * 2),
      joint: coups.readUInt16LE(0x218342a - combat.base + job * 2),
      xp: required(m.xp[job]),
      remainingSkillPoints: m.remainingSkillPoints,
      id,
      job,
      level,
      npc,
      gender: m.sex,
      tactic: npc ? 0 : m.tactic,
      backRow: m.backRow,
      hp: m.stat("hp"),
      mp: m.stat("mp"),
      maxHp: m.stat("maxHp"),
      maxMp: m.stat("maxMp"),
      attack: m.stat("attack"),
      defense: m.stat("defense"),
      agility: m.stat("agility"),
      magicAndCharm: m.stat("charm") | (m.stat("magicalMight") << 10) | (m.stat("magicalMending") << 20),
      seed: Array.from(m.seedBonuses.subarray(job * 12, job * 12 + 12)),
      strength: m.stat("strength"),
      deftness: m.stat("deftness"),
      learned: [...known],
      resists: required(resistances[job]).slice(),
      equipment,
      weaponPanel: null as number[] | null,
      params,
    };
  }
  function party(heroes: readonly Hero[], guestSlots?: readonly number[], firstSlot = 0) {
    const host = required(heroes[0]);
    if (heroes.length < 1 || heroes.length > 4) throw Error("Battle roster");
    // Visits put the host Hero before their companions. A guest owns only
    // their Hero, whose battle ID uses a free slot in the host's group.
    const local = heroes.length === 1 ? Array.from(host.order) : [0, ...host.order.filter((id) => id !== 0)];
    const members = local.map((id) => readMember(host, host.order.indexOf(id), firstSlot || id));
    const free = [1, 2, 3].filter((id) => !host.order.includes(id));
    for (const [i, guest] of heroes.slice(1).entries()) {
      const id = required((guestSlots ?? free)[i]);
      if (!free.includes(id) || members.some((m) => m.id === id)) throw Error("Invalid guest slot");
      members.push(readMember(guest, guest.order.indexOf(0), id, i + 1));
    }
    return {
      members,
      // Opening Items reads active equipment records in the overlay's menu order.
      itemOrder: range(8).map((i) => coups.readUInt8(0x2183380 - combat.base + i)),
      wallets: heroes.map((h) => h.gold),
      quests: Array.from(host.questState),
      monsters: Array.from(host.monsters),
      inventory: [host.bag, host.importantBag, host.equipmentBag].flatMap((bag) =>
        Array.from(bag.ids, (id, i) => ({ id, count: required(bag.counts[i]) })).filter(
          (t) => t.id > 0 && t.count > 0,
        ),
      ),
      steals: [] as { member: number; item: number; held: boolean }[],
      local: firstSlot ? [firstSlot] : local,
      zone: host.map,
      records: Array.from(host.records.subarray(60)),
    };
  }
  const actions = [
    ...files("data/prm/actdt_a.gp2").slice(0, 2),
    ...files("data/prm/actdt_b.gp2").slice(0, 2),
  ];
  const moves = new Map<number, Buffer>();
  for (const index of [1, 3]) {
    const data = required(actions[index]);
    const count = data.readUInt32LE() & 4095;
    for (let i = 0; i < count; i++) {
      const row = data.subarray(4 + i * 60, 4 + (i + 1) * 60);
      moves.set(row.readUInt16LE(4) & 4095, row);
    }
  }
  const monsters = required(files("data/prm/mon_data.gp2")[1]),
    battle = required(files("data/prm/mon_btldata.nat")[0]);
  const extents = new Map<number, { width: number; height: number; extraRings: number }>();
  for (let i = 4; i < 4 + 28 * (monsters.readUInt16LE(0) & 4095); i += 28)
    extents.set(monsters.readUInt16LE(i + 8), {
      width: 4 * monsters.readInt16LE(i + 12),
      height: monsters.readInt16LE(i + 14),
      extraRings: 0,
    });
  for (let i = 4; i + 132 <= battle.length; i += 132) {
    const size = extents.get(battle.readUInt16LE(i) & 32767);
    if (size) size.extraRings = (battle.readUInt32LE(i + 16) >>> 29) & 3;
  }
  const monsterRank = new Map<number, number>();
  for (let at = 4, end = 4 + 28 * (monsters.readUInt16LE() & 4095); at < end; at += 28)
    monsterRank.set(monsters.readUInt16LE(at + 8), monsters.readUInt8(at + 10) & 127);
  const data = regions.map(([name, base, end, at]) => {
    const m = modules.find((m) => m.name === name);
    if (!m || m.base + m.bytes.length !== end) throw Error(`Unexpected battle data region ${name}`);
    return { at, bytes: m.bytes.subarray(base - m.base) };
  });
  function itemRow(id: number) {
    const at = byId.get(id);
    return at === undefined ? undefined : item.subarray(at, at + 32);
  }
  const adjustments = required(files("data/bin/expadj.nat")[0]);
  function adjustment(xp: number) {
    for (let i = 4; i < adjustments.length; i += 4) {
      const row = adjustments.readUInt32LE(i),
        limit = row & 0x3ffffff;
      if (!limit || xp <= limit) return row >>> 26;
    }
    return 4;
  }
  const rewards = required(modules.find((m) => m.name === "ov023"));
  const rates = Buffer.from(rewards.bytes).subarray(0x21fd888 - rewards.base);
  function drops(monster: number, overrides?: ZoneMonster[]) {
    for (let i = 4; i < battle.length; i += 132)
      if ((battle.readUInt16LE(i) & 32767) === monster) {
        return ([2, 1] as const).map((slot) => {
          const row = overrides?.findLast((v) => v.monster === monster);
          const index = row ? (slot === 1 ? row.common : row.rare) : battle.readUInt8(i + 1 + slot);
          return {
            slot,
            index,
            rate: rates.readInt32LE(index * 4),
            item: battle.readUInt16LE(i + 2 + slot * 2),
          };
        });
      }
    throw Error("Missing drop data");
  }
  // PlacePartyInFormation and its monster counterpart index by group size.
  const cells = combat.bytes.subarray(0x02183108 - combat.base, 0x02183158 - combat.base);

  const action = required(modules.find((m) => m.name === "ov025"));
  const walk = battlePaths(view(action.bytes.subarray(0x021ef080 - action.base)));
  const delays = view(main.subarray(0x020e7b54 - required(modules[0]).base));
  const guests = guestDirectory(rom, required(modules.find((m) => m.name === "main")));
  const enemies = battleDirectory(rom);
  const titles = readSelection(rom);
  return {
    guests,
    enemies,
    cells,
    extents,
    walk,
    delays,
    strikes: battleStrikes(rom),
    boss: grottoTables(rom),
    noSurprise,
    adjustment,
    drops,
    code,
    slots,
    data,
    param,
    party,
    actions,
    moves,
    monsters,
    monsterRank,
    battle,
    hero: heroRules,
    vocations: readVocations(rom, modules),
    accolades: readAccolades(rom),
    skillTitles: titles.skills,
    battleTitles: titles.battle,
    itemRow,
  };
}
export type Rules = ReturnType<typeof rules>;
export type Party = ReturnType<Rules["party"]>;
