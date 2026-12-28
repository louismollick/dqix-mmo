import assert from "node:assert/strict";
import { earned, readAccolades } from "../../src/collection";
import * as vm from "../../src/script.ts";
import { readSelection, selectAccolades } from "../../src/selection";
import { outfitStyles, readHeroRules } from "../../src/stats";
import { readAbbey } from "../../src/vocations";
import { field } from "./items";
import { flags, member, party, state } from "./reference";
// The story lane supplies its script machine. The reference runs the cartridge scripts
// separately, with the original overlay dispatch and native predicate handlers.
export function checkSelection<S extends { frames: unknown[] }>(
  vm: Parameters<typeof selectAccolades<S>>[4],
  fresh: () => S,
) {
  const { p, h, c, items } = field();
  const g = c.game as typeof c.game & {
    _Z16GetGameResourcesv(): number;
    GetZone3D_02012fe4(): number;
    _ZN17ActiveGrottoClass15GetDetailedDataEv(ptr: number): number;
    GetCurrentDate_020cf0fc(date: number): void;
    ResetSelectionScript_0209fe9c(ptr: number): void;
    InitScriptVM_ov017_021d4c04(
      vm: number,
      file: number,
      values: number,
      count: number,
      frames: number,
      limit: number,
    ): void;
    SetSelectionScriptNatives_ov023_021eb000(vm: number): void;
    QueueSelectionScriptEntry_0209ff64(ptr: number, entry: number): void;
    UpdateSelectionScript_0209ff6c(ptr: number): void;
  };
  g.GetCurrentDate_020cf0fc(0x860000);
  const ctx = { month: c.view.getInt32(0x860004, true), day: c.view.getInt32(0x860008, true) };
  const ov = p.modules.find((m) => m.name === "ov023");
  assert(ov);
  c.memory.set(ov.bytes, ov.base);
  for (const [at, index] of p.build.fixups.ov023 ?? [])
    c.view.setUint32(at, index < 0 ? 0 : c.view.getUint32(g.ds_functions.value + 4 * index, true), true);
  function native(f: DataView) {
    const ptr = 0x810000,
      file = 0x860000;
    c.memory.set(new Uint8Array(f.buffer, f.byteOffset, f.byteLength), file);
    g.ResetSelectionScript_0209fe9c(ptr);
    g.InitScriptVM_ov017_021d4c04(ptr + 12, file, 0x830000, 128, 0x840000, 512);
    g.SetSelectionScriptNatives_ov023_021eb000(ptr + 12);
    c.view.setUint32(0x02109d8c, ptr, true);
    g.QueueSelectionScriptEntry_0209ff64(ptr, 100);
    for (let i = 0; i < 200; i++) {
      g.UpdateSelectionScript_0209ff6c(ptr);
      if (c.view.getInt32(ptr + 0x64, true) < 0) break;
    }
    assert.equal(c.view.getInt32(ptr + 0x64, true), -1);
    const count = c.view.getUint16(ptr + 0x68, true);
    return Array.from(new Uint16Array(c.memory.buffer, ptr + 0x6a, count));
  }
  const files = readSelection(p.rom),
    rules = readHeroRules(p.rom, items),
    at = member(c, 0),
    m = h.party(h.order.indexOf(0));
  let seed = 1234567;
  function n(max: number) {
    seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
    return Math.floor((seed * max) / 2 ** 32);
  }
  let total = 0;
  const seen = new Set<number>(),
    awards = new Set<number>();
  for (let i = 0; i <= 512; i++) {
    if (i) {
      const job = i % 13;
      m.vocation = job;
      c.view.setInt32(at + 0x950, job, true);
      const level = i % 3 === 0 ? 1 : i % 3 === 1 ? 50 : 99;
      m.levels[job] = level;
      c.view.setUint16(at + 0x16c + job * 2, level, true);
      m.sex = i % 2;
      c.memory[at + 0x49c] = ((c.memory[at + 0x49c] ?? 0) & 254) | m.sex;
      for (let j = 1; j <= 26; j++) m.skillPoints[j] = i % 3 ? n(101) : 100;
      c.memory.set(m.skillPoints, at + 0x464);
      h.bank = n(10000000);
      c.view.setUint32(party + 0xf68, h.bank, true);
      const r = new DataView(h.records.buffer, h.records.byteOffset);
      for (let j = 0; j < h.records.length; j++) h.records[j] = j < 60 && i % 4 ? 0 : n(256);
      if (i % 5 < 3) h.records.fill(0, 0xcc);
      if (i % 5 === 1) for (let j = 0xd4; j < 0xec; j += 4) r.setUint32(j, n(1000), true);
      if (i % 5 === 2) for (let j = 0xd4; j < 0xec; j++) h.records[j] = n(4);
      if (i % 7 === 1) h.records.fill(255, 0, 60);
      if (i % 7 === 2) h.records.fill(255, 0, 10);

      for (const a of [0x3c, 0x40, 0xcc, 0xd0]) {
        r.setUint16(a, n(i % 5 < 3 ? 50 : 1500), true);
        r.setUint8(a + 2, n(60));
        r.setUint8(a + 3, n(60));
      }
      c.memory.set(h.records, state + 0x7504);
      for (let j = 0; j < h.monsters.length; j++) h.monsters[j] = n(256);
      c.memory.set(h.monsters, state + 0x75f0);
      for (let j = 0; j < 16; j++) h.flags.set(0xc02 + j, i % 2 === 0);
      c.memory.set(h.flags.bytes, flags + 0x8c);
      const alchemy = n(10000);
      new DataView(h.alchemy.buffer, h.alchemy.byteOffset).setUint32(0, alchemy, true);
      c.view.setUint32(state + 0x7ac0, alchemy, true);
    }
    for (const [name, file] of Object.entries(files)) {
      const exp = native(file),
        got = selectAccolades(
          h,
          rules,
          ctx,
          file,
          {
            ...vm,
            instruction(...args) {
              const result = vm.instruction(...args);
              if (typeof result === "object") seen.add(result.id);
              return result;
            },
          },
          fresh(),
        );
      assert.deepEqual(got, exp, `${name} case ${i}`);
      for (const id of exp) awards.add(id);
      total++;
    }
  }
  // Drive the original predicates from matching Hero states rather than
  // substituting answers in either VM. Each list has a 50-result ceiling.
  const outfits = new Map<string, { sex: number; pieces: number[] }>();
  function run(file: DataView, completedGrotto?: 1 | 2) {
    c.memory.set(h.records, state + 0x7504);
    c.memory.set(h.monsters, state + 0x75f0);
    c.memory.set(h.flags.bytes, flags + 0x8c);
    c.memory.set(h.alchemy, state + 0x7ac0);
    c.memory.set(h.profile, state + 0x569c);
    c.memory.set(m.skillPoints, at + 0x464);
    c.view.setInt32(at + 0x950, m.vocation, true);
    c.view.setUint16(at + 0x16c + m.vocation * 2, m.levels[m.vocation] ?? 0, true);
    c.view.setUint32(party + 0xf68, h.bank, true);
    c.memory[at + 0x49c] = ((c.memory[at + 0x49c] ?? 0) & 254) | m.sex;
    const exp = native(file);
    const got = selectAccolades(
      h,
      rules,
      completedGrotto ? { ...ctx, completedGrotto } : ctx,
      file,
      {
        ...vm,
        instruction(...args) {
          const result = vm.instruction(...args);
          if (typeof result === "object" && result.id === 103) {
            const pieces = result.args.slice(1, -1).map((a) => a.bits);
            outfits.set([m.sex, ...pieces].join(","), { sex: m.sex, pieces });
          }
          return result;
        },
      },
      fresh(),
    );
    assert.deepEqual(got, exp, `directed case ${total}`);
    for (const id of exp) awards.add(id);
    total++;
    return exp;
  }
  function exhaust(file: DataView) {
    for (let i = 0; i < 512; i++) {
      const added = run(file).filter((id) => !earned(h).has(id));
      if (!added.length) return;
      for (const id of added) earned(h).set(id);
    }
    throw Error("Accolade selection did not settle");
  }
  h.records.fill(0);
  m.skillPoints.fill(100);
  exhaust(files.skills);
  h.monsters.fill(255);
  for (let job = 1; job <= 12; job++) {
    m.vocation = job;
    m.levels[job] = 99;
    run(files.battle);
  }
  h.records.fill(0);
  h.bank = 999999000;
  new DataView(h.profile.buffer, h.profile.byteOffset).setUint32(
    0,
    (ctx.month << 12) | (ctx.day << 16),
    true,
  );
  const rec = new DataView(h.records.buffer, h.records.byteOffset);
  for (let i = 0; i < 16; i++) h.flags.set(0xc02 + i, i !== 0);
  for (let sex = 0; sex <= 1; sex++) {
    m.sex = sex;
    h.records.fill(0);
    run(files.general);
    h.records.fill(255, 60);
    rec.setUint32(0x44, 0xff000000 | 111111, true);
    rec.setUint32(0x54, (100 << 9) | (10 << 16), true);
    new DataView(h.alchemy.buffer, h.alchemy.byteOffset).setUint32(0, 99999, true);
    exhaust(files.general);
  }
  rec.setUint32(0x4c, 448 << 23, true);
  rec.setUint32(0x50, 307 | (232 << 9) | (944 << 18), true);
  exhaust(files.general);
  h.bank = 0;
  h.alchemy.fill(0);
  h.profile.fill(0);
  for (let i = 0; i < 16; i++) h.flags.set(0xc02 + i, false);
  // Native equipment records have one extra appearance slot. Set both
  // item IDs and the pointed-to stat blocks used for style totals.
  function wear(pieces: number[]) {
    m.equipment.fill(-1);
    for (let index = 0; index < 11; index++) {
      const row = at + 0x194 + index * 32;
      const data = 0x880000 + index * 32;
      c.view.setUint32(row, data, true);
      c.view.setInt16(row + 24, -1, true);
      c.memory.fill(0, data, data + 32);
    }
    for (let j = 0; j < pieces.length; j += 2) {
      const index = pieces[j],
        id = pieces[j + 1];
      assert(index !== undefined && id !== undefined);
      const item = items.get(id);
      assert(item?.gear);
      m.equipment[index > 2 ? index - 1 : index] = id;
      c.view.setInt16(at + 0x194 + index * 32 + 24, id, true);
      c.memory.set(
        new Uint8Array(item.gear.data.buffer, item.gear.data.byteOffset, 32),
        0x880000 + index * 32,
      );
    }
  }
  h.records.fill(0);
  for (const { sex, pieces } of [...outfits.values()]) {
    m.sex = sex;
    wear(pieces);
    run(files.general);
  }
  for (const sex of [0, 1])
    for (let style = 0; style < 6; style++) {
      m.sex = sex;
      const chosen = new Map<number, { value: number; item: number }>();
      for (const item of items.values()) {
        if (!item.gear) continue;
        const value = outfitStyles([item])[style] ?? 0,
          slot = item.gear.slot;
        if (value > (chosen.get(slot)?.value ?? 0)) chosen.set(slot, { value, item: item.id });
      }
      wear([...chosen].flatMap(([slot, { item }]) => [slot > 2 ? slot + 1 : slot, item]));
      exhaust(files.general);
    }
  for (const hours of [1, 19, 30, 38, 77, 160, 250]) {
    h.records.fill(0);
    rec.setUint16(0xcc, hours, true);
    rec.setUint16(0xd0, Math.trunc(hours * 0.4), true);
    rec.setUint32(0xd4, 300, true);
    rec.setUint32(0xe4, 1, true);
    exhaust(files.clear);
    h.records.fill(255, 0xd4);
    exhaust(files.clear);
  }
  for (let i = 0; i < 10; i++) {
    h.records.fill(0);
    rec.setUint16(0xcc, 38, true);
    rec.setUint32(0xd4, 400, true);
    rec.setUint32(0xe0, i << 22, true);
    rec.setUint32(0xe4, 1, true);
    rec.setUint32(0xe8, 100000, true);
    exhaust(files.clear);
  }
  const resources = g._Z16GetGameResourcesv();
  const zone = g.GetZone3D_02012fe4();
  const details = g._ZN17ActiveGrottoClass15GetDetailedDataEv(zone + 0x23ec);
  const queue = 0x890000,
    node = 0x890100;
  c.view.setUint32(resources + 0x36fc, queue, true);
  c.view.setUint32(resources + 0x3718, node, true);
  c.view.setUint32(queue, node, true);
  c.view.setUint16(zone, 0x9c41, true);
  h.records.fill(0);
  for (const mode of [1, 2] as const) {
    c.view.setUint8(node + 0x1c + 0x23 + mode, 1);
    c.view.setUint8(details + 1, mode);
    for (const count of [24, 25, 49, 50, 74, 75, 98, 99]) {
      rec.setUint32(0x48, count | (count << 7), true);
      run(files.battle, mode);
    }
  }
  const missing = [...readAccolades(p.rom).keys()].filter((id) => !awards.has(id));
  // The other awards are checked directly by the abbey after revocation.
  const abbey = readAbbey(p.rom, p.modules);
  assert.deepEqual(new Set(missing), new Set(abbey.titles.slice(1)));
  return {
    total,
    unique: abbey.accolades.size - missing.length,
    predicates: seen.size,
    outfits: outfits.size,
    abbey: missing.length,
  };
}

if (import.meta.main) console.log(checkSelection<vm.Machine>(vm, () => ({ frames: [], globals: [] })));
