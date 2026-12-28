import { readProgram } from "@dqix/rom/program";
import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Hero } from "../hero.ts";
import { regions } from "./entry.ts";

const range = (n: number) => Array.from({ length: n }, (_, i) => i);
export function rules(rom: Rom, code: WebAssembly.Module, slots: readonly number[]) {
  const modules = readProgram(rom);
  const files = (name: string) => unfold(rom.file(name)).map((m) => Buffer.from(m()[0]!));
  const item = files("data/prm/itemdt.gp2")[0]!,
    param = files("data/prm/itembtlprm.nat")[0]!,
    skills = files("data/prm/skilltable.bin")[0]!;
  const main = Buffer.from(modules[0]!.bytes);
  const byId = new Map<number, number>();
  const size = item.readUInt16LE(0) & 4095;
  for (let i = 0; i < size; i++) byId.set(item.readInt16LE(12 + i * 32 + 24), 12 + i * 32);
  const byBattleId = new Map<number, number>();
  for (let i = 4; i < param.length; i += 44) byBattleId.set(param.readInt16LE(i + 40), i);
  function commands(buf: Buffer) {
    const out: { op: number; args: number[] }[] = [];
    let pos = 16;
    for (let i = 0; i < buf.readUInt32LE(0); i++) {
      const op = buf.readUInt16LE(pos),
        count = buf[pos + 2]!;
      pos += 4 * Math.ceil((3 + Math.ceil(count / 4)) / 4);
      out.push({ op, args: range(count).map((j) => buf.readInt32LE(pos + 4 * j)) });
      pos += 4 * count;
    }
    return out;
  }
  const spellRows = commands(files("data/prm/spelltable.bin")[0]!);
  const spells = new Map(spellRows.filter((x) => x.op === 102).map(({ args }) => [args[0]!, args[1]!]));
  const skillCommands = commands(skills);
  const skillRows = skillCommands
    .filter((t) => t.op === 102 && t.args[5])
    .map((t) => ({ id: t.args[0]!, bonus: t.args[5]! }));
  function readMember(hero: Hero, i: number, id: number) {
    const m = hero.party(i),
      npc = m.npcKind,
      job = m.vocation,
      level = m.levels[job]!;
    const levels = commands(files(`data/prm/level${job}.bin`)[0]!);
    const resists = levels.find((t) => t.op === 103)!.args.map((v, j) => (j < 17 ? v : 100));

    const equipped = Array.from(m.equipment);

    const active = range(11).map(() => -1);
    if (!npc)
      for (let j = 0; j < 8; j++)
        active[main[0xe8b25 + 2 * j]!] = equipped[[7, 0, 8, 6, 4, 1, 5, 9][j]!] ?? -1;
    const equipment = active.map((active, j) => {
      const at = byId.get(active);
      const data = at === undefined ? undefined : 12 + size * 32 + item.readUInt32LE(at) * 32;
      return {
        item: equipped[j] ?? -1,
        active,
        type: at === undefined ? 0 : item.readUInt32LE(at + 8),
        data,
      };
    });
    const params = range(8).map((i) => byBattleId.get(active[main[0xe8b25 + i * 2]!]!) ?? -1);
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
      const at = byId.get(equipped[slot]!);
      return at === undefined
        ? slot === 7
          ? 14
          : -1
        : (item.readUInt32LE(12 + size * 32 + item.readUInt32LE(at) * 32) >>> 7) & 15;
    });
    const abilities = skillCommands
      .filter((x) => x.op === 102 && known.has(x.args[0]!) && x.args[3])
      .sort((a, b) => a.args[7]! - b.args[7]!)
      .map(({ args }) => ({
        id: args[3]!,
        usable: !job || schools.includes(args[1]!) || args[1]! > 14 || args[0] === 286,
      }));
    const spellIds = job
      ? spellRows
          .filter((x) => x.op === 103 && x.args[0] === job && x.args[2]! <= level)
          .map((x) => x.args[1]!)
      : range(66).filter((n) => m.spells.has(n));
    const magic = spellIds.map((n) => spells.get(n)!).filter(Boolean);
    return {
      held,
      status: m.status.bytes[0]!,
      abilities,
      magic,
      xp: m.xp[job]!,
      id,
      job,
      level,
      npc,
      tactic: npc ? 0 : m.tactic,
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
      resists: resists.map((x) => Math.max(0, x)),
      equipment,
      params,
    };
  }
  function party(heroes: readonly Hero[]) {
    const host = heroes[0]!;
    if (heroes.length < 1 || heroes.length > 4) throw Error("Battle roster");
    const members =
      heroes.length === 1
        ? Array.from(host.order, (id, i) => readMember(host, i, id))
        : heroes.map((h, i) => readMember(h, 0, i));
    return {
      members,
      wallets: heroes.map((h) => h.gold),
      quests: Array.from(host.questState),
      monsters: Array.from(host.monsters),
      inventory: [host.bag, host.importantBag, host.equipmentBag].flatMap((bag) =>
        Array.from(bag.ids, (id, i) => ({ id, count: bag.counts[i]! })).filter(
          (t) => t.id > 0 && t.count > 0,
        ),
      ),
      steals: [] as { member: number; item: number; held: boolean }[],
      local: heroes.length === 1 ? Array.from(host.order) : [0],
      zone: host.map,
      records: Array.from(host.records.subarray(60)),
    };
  }
  const actions = [
    ...files("data/prm/actdt_a.gp2").slice(0, 2),
    ...files("data/prm/actdt_b.gp2").slice(0, 2),
  ];
  const monsters = files("data/prm/mon_data.gp2")[1]!,
    battle = files("data/prm/mon_btldata.nat")[0]!;
  const data = regions.map(([name, base, end, at]) => {
    const m = modules.find((m) => m.name === name);
    if (!m || m.base + m.bytes.length !== end) throw Error(`Unexpected battle data region ${name}`);
    return { at, bytes: m.bytes.subarray(base - m.base) };
  });
  function itemRow(id: number) {
    const at = byId.get(id);
    return at === undefined ? undefined : item.subarray(at, at + 32);
  }
  const adjustments = files("data/bin/expadj.nat")[0]!;
  function adjustment(xp: number) {
    for (let i = 4; i < adjustments.length; i += 4) {
      const row = adjustments.readUInt32LE(i),
        limit = row & 0x3ffffff;
      if (!limit || xp <= limit) return row >>> 26;
    }
    return 4;
  }
  const rewards = modules.find((m) => m.name === "ov023")!;
  const rates = Buffer.from(rewards.bytes).subarray(0x21fd888 - rewards.base);
  function drops(monster: number) {
    for (let i = 4; i < battle.length; i += 132)
      if ((battle.readUInt16LE(i) & 32767) === monster) {
        return ([2, 1] as const).map((slot) => {
          const index = battle.readUInt8(i + 1 + slot);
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
  return {
    adjustment,
    drops,
    code,
    slots,
    data,
    item,
    param,
    party,
    actions,
    monsters,
    battle,
    skillRows,
    itemRow,
    levels: (job: number) =>
      commands(files(`data/prm/level${job}.bin`)[0]!)
        .filter((x) => x.op === 102)
        .map((x) => x.args),
  };
}
export type Rules = ReturnType<typeof rules>;
export type Party = ReturnType<Rules["party"]>;
