import { levelEntry } from "../stats.ts";
import type { entry } from "./entry.ts";
import { adjustMonster } from "./monster.ts";
import type { Party, Rules } from "./tables.ts";
import type { Choice, Encounter } from "./types.ts";
import { required } from "./types.ts";
export const B = 0x100000,
  S = 0x109000,
  A = 0x10a000,
  U = 0x117000;
export const object = (i: number) => A + i * 4096;
export const member = (i: number) => object(i) + 0x400;
type Exports = Record<(typeof entry)[number], (...args: number[]) => number> & {
  memory: WebAssembly.Memory;
  ds_functions: WebAssembly.Global;
  observer?: WebAssembly.Table;
  trace?: WebAssembly.Global;
};
export type Observe = (g: Exports, mem: Buffer) => (at: number, n: number) => void;

export function instance(rules: Rules, env: Record<string, (...args: number[]) => unknown> = {}) {
  const imports = Object.fromEntries(
    WebAssembly.Module.imports(rules.code).map(({ name }) => [
      name,
      env[name] ??
        (() => {
          throw Error(`Unsupported battle dependency ${name}`);
        }),
    ]),
  );
  return new WebAssembly.Instance(rules.code, { env: imports }).exports as Exports;
}

// Tactics use FillPartyMemberPanel's seven save slots. Opening Items
// replaces that page with eight active records, including the accessory.
export function panelItems(m: Party["members"][number], order?: readonly number[]) {
  const items = m.held.filter((id) => id > 0);
  while (items.length % 4) items.push(-1);
  if (order) return items.concat(order.map((j) => required(m.equipment[j]).active).filter((id) => id > 0));
  for (const j of [7, 8, 0, 1, 6, 4, 5]) {
    const id = required(m.equipment[j]).item;
    if (id > 0 && m.equipment.some((row) => row.active === id)) items.push(id);
  }
  return items;
}

// The manual command window and the tactics panel both filter out
// field-only moves, preserving the order of the member's learned skills.
export function panelSkills(rules: Rules, m: Party["members"][number]) {
  return [...m.abilities, ...m.magic.map((id) => ({ id, usable: true }))].flatMap(({ id, usable }) => {
    const row = rules.moves.get(id);
    return row && row.readUInt8(9) & 8 ? [{ id, usable, kind: row.readUInt8(25) >> 4 }] : [];
  });
}

export function arena(rules: Rules, p: Party, e: Encounter, observe?: Observe, restoring = false) {
  const { slots, monsters: data, battle, actions } = rules;
  if (
    e.groups.some(
      ({ count, monster }) =>
        !Number.isInteger(count) ||
        count <= 0 ||
        count > 8 ||
        !Number.isInteger(monster) ||
        monster <= 0 ||
        monster > 32767,
    )
  )
    throw Error("Invalid enemy");
  const enemyCount = e.groups.reduce((n, row) => n + row.count, 0);
  if (!enemyCount || enemyCount > 8 || e.groups.length > 3) throw Error("Enemy groups");
  const scene = 0x11a000;
  let heap = 0x122000;
  let mem: Buffer;
  const r = (a: number) => mem.readUInt32LE(a);
  const stats = p.members.map((_, i) => object(i) + 0x200);
  const panel = (id: number) => U + 0x958 + id * 0x448;
  const count = (at: number, n: number) =>
    Array.from({ length: n }, (_, i) => r(at + 4 * i)).filter(Boolean).length;
  const steals: Party["steals"] = [];
  function takeItem(id: number, item: number) {
    const row = rules.itemRow(item);
    const i = p.members.findIndex((m) => m.id === id);
    if (!row || i < 0) throw Error("Unsupported battle item transfer");
    if ((row.readUInt8(8) & 15) === 8) {
      for (let slot = 0; slot < 8; slot++) {
        const at = member(i) + 0x454 + slot * 2;
        if (mem.readInt16LE(at) > 0) continue;
        h(at, item);
        steals.push({ member: id, item, held: true });
        return 0;
      }
    }
    steals.push({ member: id, item, held: false });
    return 1;
  }
  const env: Record<string, (...args: number[]) => unknown> = {
    _ZN13SafeAllocator8AllocateEj: (_, n) => {
      const a = heap;
      heap += (n + 3) & ~3;
      if (n < 0 || heap > mem.length) throw Error("Turn scratch exhausted");
      return a;
    },
    _ZN13SafeAllocator4FreeEPv: () => {},
    _ZN13SafeAllocator21ResetAllocatorPointerEv: (at) => w(at, 0),
    // Only the steal effect uses this context. It ignores the UI result,
    // but a stolen consumable can be used as early as the following round.
    ResetItemContext_0207cbe8: (at) => init(at + 0x14, 0x24),
    CountOwnedItem_02086aec: (_, item) => {
      let n = p.inventory.reduce((sum, row) => sum + (row.id === item ? row.count : 0), 0);
      for (const m of p.members)
        if (p.local.includes(m.id)) {
          n +=
            m.held.filter((id) => id === item).length +
            Number(m.equipment.some((row) => row.active === item));
        }
      return n + [...p.steals.filter((s) => !s.held), ...steals].filter((s) => s.item === item).length;
    },
    AddItemToPartyMember_0207ccf0: (_, item, count, id, bag, overflow, bagFirst) => {
      if (count !== 1 || !bag || overflow || bagFirst) throw Error("Unsupported battle item transfer");
      return takeItem(id, item);
    },
    // The shared battle record carries equipment changes instead of DS packets.
    SendPartyMemberEquippedItems_ov017_021c3fb4: () => {},
    SetMotion_02033b88: () => {},
    // Summons use the scene's free enemy slots and check the available
    // species. Object motion, names and drawing never enter the rule record.
    GetBattleScene_ov000_02160130: () => scene,
    _ZN8Object3D10InitializeEv: (obj) => init(obj, 0x190),
    _ZN8Object3D10EnableFlagEi: () => {},
    _ZNK8Object3D9GetRadiusEv: (obj) => mem.readInt16LE(r(obj + 0x144) + 12) * 4,
    _ZNK8Object3D9GetHeightEv: (obj) => mem.readInt16LE(r(obj + 0x144) + 14),
    _ZN8Object3D9SetRadiusEi: () => {},
    _ZN8Object3D9SetHeightEi: () => {},
    _ZN8Object3D10SetField06Et: (obj, zone) => h(obj + 6, zone),
    _ZN8Object3D10MakeHiddenEv: () => {},
    _ZN10AlphaTween5ResetEv: () => {},
    BuildEnemyName_020488ec: () => {},
    GetBattleUI_ov000_02160f08: () => U,
    FindPartyMemberPanel_ov024_021f69b4: (_, id) => panel(id),
    CountPanelAbilities_ov000_021719c0: (t) => count(t + 0x1a4, 147),
    CountPanelItems_ov000_02171bc0: (t) => count(t + 0x3f0, 16),
    CountPanelSpells_ov000_02171698: (t) => count(t + 0x9c, 66),
    GetPanelItem_ov000_02171b9c: (t, i) => r(t + 0x3f0 + 4 * i),
    GetPanelAbility_ov000_0217199c: (t, i) => r(t + 0x1a4 + 4 * i),
    GetPanelSpell_ov000_02171674: (t, i) => r(t + 0x9c + 4 * i),
    UpdatePanelUsableAbilities_ov000_0217c32c: () => {}, // Already filtered at setup.
    func_ov000_0217c4e8: (t, i) => (mem.readUInt8(t + 0x88 + (i >> 3)) >> (i & 7)) & 1,
    SetPartyMemberPanelMP_ov000_02176150: (t, mp) => h(t + 14, mp),
  };
  const g = instance(rules, env);
  mem = Buffer.from(g.memory.buffer);
  const mark = observe?.(g, mem);
  function setBit(a: number, bit: number) {
    const at = a + (bit >> 3);
    bytes(at, [mem.readUInt8(at) | (1 << (bit & 7))]);
  }
  function w(a: number, v: number) {
    mark?.(a, 4);
    mem.writeUInt32LE(v >>> 0, a);
  }
  function h(a: number, v: number) {
    mark?.(a, 2);
    mem.writeUInt16LE(v & 65535, a);
  }
  function bytes(a: number, v: Uint8Array | number[]) {
    mark?.(a, v.length);
    mem.set(v, a);
  }
  function init(a: number, n: number, value = 0) {
    mark?.(a, n);
    mem.fill(value, a, a + n);
  }
  const G = g._ZN9GameState11GetInstanceEv();
  for (const { at, bytes: segment } of rules.data) bytes(at, segment);
  for (let i = 0; i < slots.length; i += 2)
    w(required(slots[i]), r(Number(g.ds_functions.value) + 4 * required(slots[i + 1])));
  let dest = 0xc1000;
  function table(at: number, file: Buffer, len: number) {
    const n = file.readUInt32LE() & 4095,
      base = dest;
    w(at, n);
    w(at + 4, base);
    bytes(base, file.subarray(4, 4 + len * n));
    dest += len * n;
    return base;
  }
  const actionTable = g.GetActionTables_020797dc();
  const moves = new Map<number, number>();
  for (const [i, index] of ([1, 3, 0, 2] as const).entries()) {
    const file = required(actions[index]),
      n = file.readUInt32LE() & 4095;
    const ptr = table(actionTable + i * 12, file, i < 2 ? 60 : 8);
    if (i < 2) for (let j = 0; j < n; j++) moves.set(r(ptr + j * 60 + 4) & 4095, ptr + j * 60);
  }
  table(S + 0x678, data, 28);
  table(S + 0x684, battle, 132);
  for (const entry of e.overrides ?? []) {
    const at = g.FindMonsterBattleData_02070fd0(S + 0x684, entry.monster);
    if (at) adjustMonster(mem.subarray(at, at + 132), entry);
  }
  if (dest >= B) throw Error("Battle tables overflow");
  const skills = 0x118c00;
  init(skills, 287 * 12);
  w(G + 0x572c, skills);
  w(G + 0x5730, 287);
  for (const { id, bonus } of rules.hero.skills) {
    if (!bonus) continue;
    h(skills + id * 12, id);
    w(skills + 4 + id * 12, bonus << 12);
  }
  init(0xb0140, 0x1c);
  w(0xb0200, 0);
  bytes(G + 0x7540, p.records);
  bytes(G + 0x75f0, p.monsters);
  bytes(0x49418, p.quests);
  w(0x3efec, 0);
  h(G + 0x8018, p.zone);
  for (const [at, list] of [
    [G + 0x571d, p.members.map((x) => x.id)],
    [G + 0x2a04 + 0xf78, p.local],
  ] as const) {
    init(at, 5);
    bytes(at, list);
    bytes(at + 4, [list.length]);
  }
  init(G + 8, 4 * 200);
  const protagonist = p.local.includes(0) ? 0 : required(p.local[0]);
  w(G + 0x3ac, protagonist);
  w(G + 0x2a04 + 0xf6c, required(p.wallets[0]));
  init(B, 0x8eb4);
  init(S, 0x678);
  init(S + 0x700, 16);
  if (e.boss) {
    const { monster, stats } = rules.boss(e.boss);
    if (!e.groups.some((group) => group.monster === monster)) throw Error("Incorrect map boss");
    const info = G + 0x8018 + 0x23ec;
    init(info, 0x4c + 112);
    mem[info + 1] = stats ? 2 : 1;
    mem[S + (stats ? 0x25 : 0x24)] = 1;
    if (stats) {
      const legacy = info + 0x4c;
      stats.forms.forEach((v, i) => {
        h(legacy + 4 + i * 2, v);
      });
      mem[legacy + 10] = stats.level;
      w(legacy + 40 + 16, stats.version);
      mem[legacy + 40 + 30] = stats.moves.length / 4;
      bytes(legacy + 40 + 32, stats.moves);
      const row = g.FindMonsterBattleData_02070fd0(S + 0x684, monster);
      if (!row) throw Error("Missing legacy battle row");
      w(row + 8, stats.xp);
      h(row + 12, stats.gold);
      [stats.hp, stats.mp, stats.attack, stats.defense, stats.agility].forEach((value, i) => {
        h(row + 92 + 2 * i, value);
      });
    } else h(info + 0x4c + 8, monster);
  }
  w(B + 0x8e18, S);
  init(U + 0x958, 0x448 * 4);
  for (let id = 0; id < 4; id++) w(panel(id) + 0x4c, -1);
  p.members.forEach((m, i) => {
    const obj = object(i),
      s = required(stats[i]),
      t = member(i);
    init(s, 0xa4);
    init(obj + 0x300, 12);
    setBit(S + 0x34, m.id);
    w(G + 8 + m.id * 4, obj);
    // Leader groups use the party bit (0x800) as well as the combatant bit.
    h(obj, !m.seat && m.id !== protagonist ? 0x1980 : 0x980);
    if (m.seat) w(B + 0x8e84 + m.id * 4, required(p.wallets[m.seat]));
    bytes(obj + 0x2d0, [0]);
    h(obj + 4, m.id);
    w(obj + 0x134, t + 0x3c);
    w(obj + 0x138, s);
    w(obj + 0x150, t);
    w(obj + 0x19c, obj + 0x300);
    w(obj + 0x130, t + 0x18);
    init(t + 0x18, 0x24);
    bytes(t + 0x21, m.resists);
    w(t + 0x18, m.status);
    bytes(t + 0x20, [m.status]);
    bytes(obj + 0xc1, [0]);
    w(t + 8, 0);
    w(t, m.strength);
    w(t + 4, m.deftness);
    w(t + 0x950, m.job);
    h(t + 0x564, m.remainingSkillPoints);
    h(t + 0x16c + 2 * m.job, m.level);
    bytes(t + 0x56b, [m.npc]);
    bytes(t + 0x94c, [m.tactic]);
    g.InitModifiableCombatStats_020891cc(s);
    [m.hp, m.mp, m.maxHp, m.maxMp, m.attack, m.defense, m.agility].forEach((v, j) => {
      h(s + j * 2, v);
    });
    w(s + 16, m.magicAndCharm);
    bytes(t + 0x68, mem.subarray(s, s + 20));
    bytes(s + 0x3e, m.resists);
    mem[s + 0x26] = 1;
    w(s + 20, m.status);
    h(s + 34, m.status & 2 ? 1 : 0);
    init(t + 0x8ec, 36);
    bytes(t + 0x910, m.learnedSpells);
    for (const n of m.learned) setBit(t + 0x8ec, n);
    m.equipment.forEach(({ item, active }, j) => {
      const row = rules.hero.items.get(active),
        data = row?.gear?.data;
      h(t + 0x488 + 2 * j, item);
      init(t + 0x194 + 32 * j, 32);
      h(t + 0x1ac + 32 * j, active);
      w(t + 0x19c + 32 * j, row?.flags ?? 0);
      // UnequipCategory clears the accessory's name on break.
      if (j === 10) w(t + 0x198 + 32 * j, t + 0x6c0);
      const d = t + 0x6f0 + 32 * j;
      w(t + 0x194 + 32 * j, data === undefined ? 0 : d);
      if (data !== undefined) bytes(d, new Uint8Array(data.buffer, data.byteOffset, data.byteLength));
    });
    m.params.forEach((at, j) => {
      const d = t + 0x2f4 + j * 44;
      if (at === -1) init(d, 44);
      else bytes(d, rules.param.subarray(at, at + 44));
    });
    w(t + 0xc, m.magicAndCharm & 1023);
    if (m.job) {
      const l = levelEntry(rules.hero, m.job, m.level);
      const row = [
        l.strength,
        l.agility,
        l.resilience,
        l.deftness,
        l.charm,
        l.magicalMending,
        l.magicalMight,
        l.maxHp,
        l.maxMp,
      ];
      for (let j = 0; j < 9; j += 3)
        w(
          t + 0x91c + (j / 3) * 4,
          required(row[j]) | (required(row[j + 1]) << 10) | (required(row[j + 2]) << 20),
        );
      bytes(t + 0x850 + 12 * m.job, m.seed);
      bytes(t + 0x934, m.resists);
      h(t + 0x1c, m.hp);
      h(t + 0x1e, m.mp);
      init(t + 0xc, 12);
      g.CalculatePartyMemberStats_02083e28(t, 0);
      bytes(s + 4, mem.subarray(t + 0x6c, t + 0x7c));
      bytes(s + 0x3e, mem.subarray(t + 0x7c, t + 0x92));
    }
    // Enemy targeting reads position from base stats, never the current buffed copy.
    if (m.backRow) setBit(t + 0x78, 30);
    const q = panel(m.id);
    w(q + 0x4c, m.id);
    let ability = 0,
      spell = 0;
    for (const { id, usable, kind } of panelSkills(rules, m)) {
      const a = required(moves.get(id));
      if (kind === 1) {
        if (usable) setBit(q + 0x88, ability);
        w(q + 0x1a4 + 4 * ability++, a);
      }
      if (kind === 2) w(q + 0x9c + 4 * spell++, a);
    }
    for (const [j, id] of m.held.entries()) h(t + 0x454 + 2 * j, id);
    fillItems(i, m.weaponPanel ?? panelItems(m));
  });
  function fillItems(i: number, items: number[]) {
    const obj = object(i),
      q = panel(required(p.members[i]).id);
    init(q + 0x3f0, 16 * 4);
    items.forEach((id, slot) => {
      const row = rules.itemRow(id);
      if (!row) return;
      const ptr = obj + 0xe00 + 32 * slot;
      bytes(ptr, row);
      w(q + 0x3f0 + 4 * slot, ptr);
    });
  }
  const pub = g._Z11GetBTRandomv();
  const setSeed = (ptr: number, n: string) => {
    const v = BigInt(`0x${n}`);
    g._Z12SeedRandom32P6Randomjj(ptr, Number(v >> 32n), Number(v & 0xffffffffn));
  };
  setSeed(pub, e.seeds.public);
  setSeed(B, e.seeds.battle);
  h(S, p.zone);
  w(S + 12, e.script ?? -1);
  mem[S + 0x35] = e.surprise;
  const formation = S + 0x700;
  w(formation, S);
  h(formation + 10, e.script === null ? e.lead : 0);
  e.groups.forEach(({ monster, count }, i) => {
    h(formation + 4 + 2 * i, monster);
    mem[formation + 12 + i] = count;
  });
  g.func_ov000_0215d414(B, formation);
  // LoadBattleMonsters swaps whole groups before assigning enemy slots,
  // leaving the per-species name counters in the original picker order.
  const lead = e.script === null ? e.groups.findIndex((g) => g.monster === e.lead) : -1;
  if (lead > 0) {
    const first = B + 0x81b4,
      other = first + 24 * lead;
    const saved = Buffer.from(mem.subarray(first, first + 24));
    mem.copyWithin(first, other, other + 24);
    mem.set(saved, other);
  }
  if (!restoring) {
    if (e.fixedStats) w(S + 12, 0);
    g.func_ov000_0215ed8c(B);
    if (e.fixedStats) w(S + 12, e.script ?? -1);
  }
  mem.fill(255, B + 0x8de0, B + 0x8e07);
  mem.fill(0, B + 0x8e00, B + 0x8e04);
  mem.writeFloatLE(1, B + 0x8e3c);
  mem.writeFloatLE(1, B + 0x8e40);
  mem[B + 0x8e48] = 255;
  function enemy(j: number, id: number) {
    const i = p.members.length + j,
      obj = object(i),
      s = S + 0x158 + j * 0xa4;
    stats[i] = s;
    init(obj + 0x17c, 18);
    const md = g.FindMonsterData_0206f4f0(S + 0x678, id),
      mb = g.FindMonsterBattleData_02070fd0(S + 0x684, id);
    if (!md || !mb) throw Error(`Missing monster ${id}`);
    w(G + 8 + (192 + j) * 4, obj);
    h(obj, 0x480);
    bytes(obj + 0xc1, [0]);
    const state = scene + 0x6aa4 + j * 0x70;
    w(obj + 0x13c, state);
    init(state, 0x70);
    mem[state + 0x56] = 1;
    h(obj + 2, id);
    h(obj + 4, 192 + j);
    w(obj + 0x134, mb + 0x2c);
    w(obj + 0x138, s);
    w(obj + 0x144, md);
    w(obj + 0x148, mb);
    w(B + 0x8de0 + j * 4, 192 + j);
  }
  let slot = 0;
  for (let group = 0; group < e.groups.length; group++) {
    const at = B + 0x81b4 + 24 * group;
    const count = mem.readUInt8(at + 10) & 15;
    for (let j = 0; j < count; j++, slot++) {
      enemy(slot, mem.readUInt16LE(at));
      mem[object(p.members.length + slot) + 0x17c] = group;
    }
  }
  w(scene + 0x29c, B);
  w(scene + 0x2a0, S);
  h(scene + 0xec8, p.zone);
  init(scene + 0xeb8, 16);
  // LoadBattleMonsters resolves call-for-help moves, then adds explicit
  // transformation partners. The original keeps four available species.
  const species = new Set(e.groups.map((group) => group.monster));
  for (const id of [...species]) {
    const row = g.FindMonsterBattleData_02070fd0(S + 0x684, id);
    for (let i = 0; i < 6; i++) {
      const move = mem.readUInt16LE(row + 24 + 2 * i);
      const action = moves.get(move);
      if (!action || ((r(action + 24) >>> 5) & 127) !== 12) continue;
      const at = S + 0x750;
      const n = g.func_ov000_0215fb54(B, move, at);
      for (let j = 0; j < n; j++) {
        const next = mem.readInt32LE(at + 4 * j);
        if (next > 0) species.add(next);
      }
    }
  }
  for (const id of species) {
    for (let at = 0x93070; at < 0x930b0; at += 16) {
      if (r(at) !== id) continue;
      for (let j = 0; j < r(at + 4); j++) species.add(r(at + 8 + 4 * j));
    }
  }
  const models = [...species].slice(0, 4);
  if (lead > 0) {
    models[models.indexOf(e.lead)] = required(models[0]);
    models[0] = e.lead;
  }
  models.forEach((id, i) => {
    const at = scene + 0xf00 + i * 4;
    w(scene + 0xeb8 + i * 4, at);
    h(at + 2, id);
  });
  const enemyAt = (i: number) => r(G + 8 + 4 * (192 + i - p.members.length));
  // Slots have stable target IDs. Removing a displaced group leaves holes
  // which a later summon can claim before extending the roster.
  function vacate(j: number) {
    stats[p.members.length + j] = S + 0x158 + j * 0xa4;
    w(G + 8 + (192 + j) * 4, 0);
  }
  function installReplacements() {
    // The summon animation installs a fresh enemy object before round-end
    // recovery. Reused slots need the new letter so their next replacement
    // releases the right one (RebuildEnemyAsNextMonster, 02161c0c).
    let replaced = 0;
    for (let j = 0; j < 8; j++) {
      const i = p.members.length + j,
        old = enemyAt(i);
      if (!old || !mem[old + 0x184]) continue;
      const id = mem.readUInt16LE(old + 0x186),
        group = mem.readUInt8(old + 0x18c),
        letter = mem.readUInt8(old + 0x18d);
      replaced |= 1 << j;
      enemy(j, id);
      const record = B + 0x81b4 + 24 * group;
      for (let k = 0; k < mem.readUInt8(record + 21); k++) vacate(mem.readUInt8(record + 13 + k));
      init(record + 13, 9);
      const obj = enemyAt(i),
        s = required(stats[i]),
        row = r(obj + 0x148);
      mem[obj + 0x17c] = group;
      mem[obj + 0x18d] = letter;
      mem[s + 37] = letter;
      bytes(s + 62, mem.subarray(row + 108, row + 132));
      if (letter === 2) {
        for (let k = 0; k < 8; k++) {
          const other = enemyAt(p.members.length + k);
          if (!other || other === obj || r(other + 0x144) !== r(obj + 0x144)) continue;
          const at = r(other + 0x138) + 37;
          if (!mem[at] && !mem[other + 0x18d]) {
            mem[at] = mem[other + 0x18d] = 1;
            break;
          }
        }
      }
    }
    if (!replaced) return;
    // The full reload keeps the new lineup. A merge keeps only its actor
    // (RunBACTReloadEnemiesCommand and func_ov025_021e7890).
    for (let k = 0; k < r(B + 0x8e24); k++) {
      const action = B + 0x821c + 40 * k;
      const id = mem.readUInt16LE(action);
      if (id !== 0x20a && id !== 0x153 && id !== 0x31a) continue;
      const keep = id === 0x20a ? replaced : 1 << (mem.readUInt16LE(r(action + 16) + 32) - 192);
      if (!(keep & replaced)) continue;
      for (let j = 0; j < 8; j++) if (!(keep & (1 << j)) && enemyAt(p.members.length + j)) vacate(j);
    }
  }
  function rollEscape(able: number[]) {
    const indices = S + 0x720;
    able.forEach((v, i) => {
      h(indices + 2 * i, v);
    });
    return !!g.RollFleeSuccess_ov000_0215f7a8(B, indices, able.length);
  }
  // The model reload task clamps MP, then reapplies the existing buffs.
  function refreshWeapon(i: number, cursed: boolean) {
    const s = required(stats[i]);
    const max = mem.readUInt16LE(member(i) + 0x6e);
    h(s + 6, max);
    h(s + 2, Math.min(mem.readUInt16LE(s + 2), max));
    if (cursed) setBit(s + 20, 2);
    g._Z19ApplyCombatantBuffsii(B, required(p.members[i]).id);
  }
  function turn(choices: Choice[], flee = false, suspended: number[] = []) {
    for (const id of suspended) setBit(0xb0200, id);
    g.ResetBattleActions_ov000_0215d090(B);
    for (const s of stats) w(s + 42, -1);
    for (let j = 0; j < 3; j++) mem[B + 0x81bf + 24 * j] = 0;
    p.members.forEach((m, i) => {
      const cmd = choices.find((c) => c.member === m.id);
      if (flee || cmd?.kind === "flee" || suspended.includes(m.id)) {
        w(object(i) + 0x300, 0);
        return;
      }
      const q = panel(m.id);
      let action = 1,
        target = 0;
      if (cmd) {
        if (cmd.kind === "defend") action = 3;
        else {
          target = cmd.target;
          if (cmd.kind === "item") {
            const items = panelItems(m, p.itemOrder);
            fillItems(i, items);
            const id = items[cmd.slot],
              row = id === undefined ? undefined : rules.itemRow(id);
            if (!row || id === undefined) throw Error("Missing battle item");
            action = row.readUInt16LE(22);
            h(q + 0x22, cmd.slot);
            h(q + 0x2c, id);
          } else if (cmd.kind !== "attack") action = cmd.id;
        }
      }
      if (!moves.has(action)) throw Error("Unknown action");
      // Group attacks and retargeting read the high byte independently
      // of the selected enemy ID (CollectPartyMemberActionTargets).
      const group = target >= 192 ? mem.readUInt8(enemyAt(p.members.length + target - 192) + 0x17c) : 0;
      w(object(i) + 0x300, action | (target << 16) | (group << 24));
    });
    g.ProcessCombatTurn(B, 0);
    installReplacements();
    g.EndBattleRound_ov000_0215e6e8(B);
    for (let i = stats.length; i < p.members.length + 8 && enemyAt(i); i++) stats.push(r(enemyAt(i) + 0x138));
  }
  return {
    mem,
    stats,
    moves,
    turn,
    rollEscape,
    refreshWeapon,
    steals,
    takeItem,
    G,
    pub,

    allies: p.members.length,
    enemyAt,
    vacate,
    enemy,
    form: (i: number, id: number) => w(enemyAt(i) + 0x148, g.FindMonsterBattleData_02070fd0(S + 0x684, id)),
  };
}
export type Arena = ReturnType<typeof arena>;
