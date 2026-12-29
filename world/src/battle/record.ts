import { type Arena, B, member } from "./arena.ts";
import { required } from "./types.ts";

// Only values survive a wait. The scratch layout and all links are private to a call.
// A negative width denotes a signed field.
type Layout = Record<string, [number, number]>;
type Values<T extends Layout> = Record<keyof T, number>;
function fields<T extends Layout>(layout: T) {
  function get(m: Buffer, at: number) {
    const values = {} as Values<T>;
    for (const name in layout) {
      const [offset, width] = required<[number, number]>(layout[name]);
      values[name] = width < 0 ? m.readIntLE(at + offset, -width) : m.readUIntLE(at + offset, width);
    }
    return values;
  }
  function put(m: Buffer, at: number, values: Values<T>) {
    for (const name in layout) {
      const [offset, width] = required<[number, number]>(layout[name]);
      if (width < 0) m.writeIntLE(values[name], at + offset, -width);
      else m.writeUIntLE(values[name], at + offset, width);
    }
  }
  return { get, put };
}

const actor = fields({
  hp: [0, 2],
  mp: [2, 2],
  maxHp: [4, 2],
  maxMp: [6, 2],
  attack: [8, 2],
  defense: [10, 2],
  agility: [12, 2],
  magicAndCharm: [16, 4],
  status: [20, 4],
  timedEffects: [24, 4],
  effectFlags: [28, 4],
  actions: [32, 1],
  stance: [33, 1],
  statusTypes: [34, 2],
  tension: [36, 1],
  letter: [37, 1],
  active: [38, 1],
  target: [40, -2],
  cover: [42, -2],
  coveredBy: [44, -2],
  rageTarget: [46, -2],
  action: [48, 2],
  focus: [50, -2],
  nextTarget: [52, -2],
  form: [54, 2],
  actionFlags: [56, 4],
  turnFlags: [60, 2],
  resistFlags: [84, 4],
  buffStages: [88, 4],
});
const enemy = fields({
  monster: [2, 2],
  group: [0x17c, 1],
  dead: [0x17d, 1],
  fled: [0x17e, 1],
  rage: [0x17f, 1],
  rageFlags: [0x180, 4],
  pending: [0x184, 1],
  nextMonster: [0x186, 2],
  nextHp: [0x188, 2],
  nextMp: [0x18a, 2],
  nextGroup: [0x18c, 1],
  nextLetter: [0x18d, 1],
});
// RecordEnemyDefeat_ov000_021554f4. The quest script can inspect both actors
// long after either has changed form, lost buffs or left the battle.
const kill = fields({
  enemyStatus: [0, 4],
  enemyTimers: [4, 4],
  attackerStatus: [8, 4],
  attackerTimers: [12, 4],
  monster: [16, 2],
  attacker: [18, -2],
  action: [20, 2],
  turn: [22, 2],
  enemyStatusTypes: [24, 2],
  attackerStatusTypes: [26, 2],
  enemyStanceAndTension: [28, 1],
  attackerStanceAndTension: [29, 1],
  flags: [30, 1],
  critical: [31, 1],
  weaponType: [36, 1],
  regularBoss: [37, 1],
  legacyBoss: [38, 1],
  enemyBuffs: [40, 4],
  attackerBuffs: [44, 4],
});
const counters = fields({
  enemyCount: [0x81b0, 1],
  leadMonster: [0x81b2, 2],
  turns: [0x8e20, 4],
  fleeAttempts: [0x8e1c, 4],
  experience: [0x8e28, 4],
  metalExperience: [0x8e34, 4],
  gold: [0x8e2c, 4],
  lastDefeated: [0x8e04, -2],
  lastKill: [0x8e06, -1],
  stealQuest: [0x8e4a, 2],
  stealMonster: [0x8e4c, 2],
  stolenItem: [0x8e4e, 2],
  groupCounts: [0x81b1, 1],
  outcome: [0x8e14, 1],
});
const group = fields({
  monster: [0, 2],
  sizeAndLiving: [10, 1],
  nextLetter: [12, 4],
  turns: [16, 4],
  actions: [20, 4],
});
const kind = fields({ nextLetter: [0, 1], count: [1, 1], monster: [2, 2], usedLetters: [4, 4] });
const tally = fields({
  monster: [2, 2],
  listEntry: [4, 2],
  flags: [6, 2],
  credited: [8, 1],
  unrewarded: [9, 1],
});
const list = (n: number, fn: (i: number) => number) => Array.from({ length: n }, (_, i) => fn(i));
export function snapshot(z: Arena, allies: number) {
  const m = z.mem;
  const seed = (a: number) => m.readBigUInt64LE(a).toString(16);
  const actors = z.stats.map((s, i) => ({
    ...actor.get(m, s),
    resists: Array.from(m.subarray(s + 62, s + 84)),
    durations: Array.from(m.subarray(s + 92, s + 127)),
    wear: Array.from(m.subarray(s + 127, s + 162)),
    // Replacing a formation can change only the visible monster. Merging a
    // group changes the monster data too, but keeps the original base stats.
    enemy:
      i >= allies
        ? {
            ...enemy.get(m, z.enemyAt(i)),
            dataMonster: m.readUInt16LE(m.readUInt32LE(z.enemyAt(i) + 0x144) + 8) & 0x7fff,
            baseMonster: m.readUInt16LE(m.readUInt32LE(z.enemyAt(i) + 0x134) - 0x2c) & 0x7fff,
          }
        : null,
    held: i < allies ? list(8, (j) => m.readInt16LE(member(i) + 0x454 + 2 * j)) : [],
  }));
  const kills = Array.from({ length: m.readUInt8(B + 0x8e07) }, (_, i) => {
    const at = B + 0x5c60 + 64 * i;
    return {
      ...kill.get(m, at),
      hpRatio: m.readFloatLE(at + 32),
      equipment: list(8, (j) => m.readInt16LE(at + 48 + 2 * j)),
    };
  });
  const defeated = Array.from({ length: m.readUInt32LE(B + 0x8e30) }, (_, i) => {
    const at = B + 0x8d66 + i * 10,
      bits = m.readUInt16LE(at);
    return {
      ...tally.get(m, at),
      category: bits & 7,
      count: (bits >>> 3) & 2047,
      rareGuaranteed: !!(bits & 16384),
      commonGuaranteed: !!(bits & 32768),
    };
  });
  const groups = Array.from({ length: (m.readUInt8(B + 0x81b1) >> 4) & 3 }, (_, i) => {
    const at = B + 0x81b4 + 24 * i;
    return { ...group.get(m, at), indices: Array.from(m.subarray(at + 2, at + 10)) };
  });
  const kinds = Array.from({ length: m.readUInt8(B + 0x81b1) >> 6 }, (_, i) =>
    kind.get(m, B + 0x81fc + 8 * i),
  );
  return {
    ...counters.get(m, B),
    experienceMultiplier: m.readFloatLE(B + 0x8e3c),
    goldMultiplier: m.readFloatLE(B + 0x8e40),
    questCounters: Array.from(m.subarray(B + 0x8d5c, B + 0x8d66)),
    actors,
    kills,
    defeated,
    groups,
    kinds,
    publicSeed: seed(z.pub),
    battleSeed: seed(B),
    records: Array.from(m.subarray(z.G + 0x7540, z.G + 0x75f0)),
  };
}
export type Round = ReturnType<typeof snapshot>;
export function restore(z: Arena, r: Round) {
  const m = z.mem;
  counters.put(m, B, r);
  m.writeFloatLE(r.experienceMultiplier, B + 0x8e3c);
  m.writeFloatLE(r.goldMultiplier, B + 0x8e40);
  m.set(r.questCounters, B + 0x8d5c);
  r.actors.forEach((v, i) => {
    if (v.enemy) z.enemy(i - z.allies, v.enemy.dataMonster, v.enemy.baseMonster);
    const s = required(z.stats[i]);
    actor.put(m, s, v);
    m.set(v.resists, s + 62);
    m.set(v.durations, s + 92);
    m.set(v.wear, s + 127);
    if (v.enemy) {
      enemy.put(m, z.enemyAt(i), v.enemy);
      if (v.form) z.form(i, v.form);
    }
  });
  m[B + 0x8e07] = r.kills.length;
  r.kills.forEach((k, i) => {
    const at = B + 0x5c60 + 64 * i;
    kill.put(m, at, k);
    m.writeFloatLE(k.hpRatio, at + 32);
    k.equipment.forEach((v, j) => {
      m.writeInt16LE(v, at + 48 + 2 * j);
    });
  });
  m.writeUInt32LE(r.defeated.length, B + 0x8e30);
  r.defeated.forEach((d, i) => {
    const at = B + 0x8d66 + 10 * i;
    tally.put(m, at, d);
    m.writeUInt16LE(
      d.category | (d.count << 3) | (+d.rareGuaranteed << 14) | (+d.commonGuaranteed << 15),
      at,
    );
  });
  r.groups.forEach((g, i) => {
    const at = B + 0x81b4 + i * 24;
    group.put(m, at, g);
    m.set(g.indices, at + 2);
  });
  r.kinds.forEach((v, i) => {
    kind.put(m, B + 0x81fc + 8 * i, v);
  });
}
