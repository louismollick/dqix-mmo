import assert from "node:assert/strict";
import { readSelection, selectAccolades } from "../../src/selection";
import { readHeroRules } from "../../src/stats";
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
  return { total, unique: awards.size, predicates: seen.size };
}
