import assert from "node:assert/strict";
import { readdirSync, readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import type { Console } from "../../../server/src/console.ts";
import { hasQuickSave, resumeSlot, sealed } from "../../../server/src/save.ts";
import { Hero, type Member, slotSize } from "../../src/hero.ts";
import { flags, member, party, program, quests, ready, state } from "./reference.ts";

const debug = (c: Console) =>
  c.game as typeof c.game & {
    g_fileScratchSpace: WebAssembly.Global;
    _Z17LockResourceMutexv(): void;
    _Z19UnlockResourceMutexv(): void;
    LoadSaveData_020aaf84(progress: number, mode: number, quick: number, check: number): number;
    BuildPartyMemberData_02082d6c(live: number, stored: number): void;
    BuildPattyMember_020830cc(live: number, stored: number): void;
    GetQuestState_0206e120(flags: number, id: number): number;
    IsQuestMarkedCancelled_0206e260(flags: number, id: number): number;
    IsQuestUnlocked_0206e2dc(flags: number, id: number): number;
    _ZNK9GameState11GetDayTimerEv(state: number): number;
    func_02042764(glyphs: number, text: number, font: number): void;
  };

function checkMember(c: Console, m: Member, at: number, saved: number, lead: boolean) {
  const g = debug(c),
    v = c.view,
    ram = c.memory;
  const u16 = (offset: number) => v.getUint16(at + offset, true);
  const u32 = (offset: number) => v.getUint32(at + offset, true);
  const same = (offset: number, value: ArrayBufferView) => equal(c, at + offset, value);
  assert.equal(m.sex, v.getUint8(at + 0x49c) & 1);
  assert.equal(m.npcKind, v.getUint8(at + 0x56b) & 15);
  assert.equal(m.vocation, u32(0x950));
  assert.equal(lead ? 5 : m.tactic, u32(0x94c));
  assert.equal(m.remainingSkillPoints, u16(0x564));
  assert.equal(m.stat("hp"), u16(0x1c));
  assert.equal(m.stat("mp"), u16(0x1e));
  assert.equal((m.status.bytes[0] ?? 0) & 7, u32(0x18) & 7);
  for (let i = 0; i < 13; i++) assert.equal(m.levels[i], u16(0x16c + i * 2));
  same(0x186, m.revocations);
  same(0x138, m.xp);
  same(0x954, m.takenVocations.bytes);
  same(0x850, m.seedBonuses);
  same(0x464, m.skillPoints);
  same(0x910, m.spells.bytes);
  same(0x8ec, m.skills.bytes);
  same(0x488, m.equipment);
  same(0x488, m.appearance);
  same(0x4a4, m.vocationEquipment);

  // The loader looks up preset names from the ROM and converts glyphs to text.
  // Use the glyphs from the slot unless it actually specifies a preset.
  const scratch = 0x800000;
  ram.fill(0, scratch, scratch + 0x1000);
  ram.set(m.nameGlyphs, scratch);
  g.func_02042764(v.getUint8(saved + 0x13f) & 7 ? saved + 0x140 : scratch, scratch + 32, 1);
  equal(c, at + 0x3c, ram.subarray(scratch + 32, scratch + 32 + ram.subarray(scratch + 32).indexOf(0) + 1));

  // Derived stats in the slot are display caches. The loader recomputes them.
  // Feed the decoded fields into the C++ writer and check its packed result.
  const temp = scratch + 0x100,
    out = scratch + 0xb00;
  ram.copyWithin(temp, at, at + 0x964);
  v.setUint32(temp, m.stat("strength") | (m.stat("agility") << 10) | (m.stat("resilience") << 20), true);
  v.setUint32(
    temp + 4,
    m.stat("deftness") | (m.stat("charm") << 10) | (m.stat("magicalMending") << 20),
    true,
  );
  v.setUint32(temp + 8, m.stat("magicalMight"), true);
  new Uint16Array(ram.buffer, temp + 0x6c, 4).set([
    m.stat("maxHp"),
    m.stat("maxMp"),
    m.stat("attack"),
    m.stat("defense"),
  ]);
  v.setUint32(temp + 12, m.stat("style"), true);
  g.BuildPattyMember_020830cc(temp, out);
  for (let i = 0; i < 5; i++) {
    const mask = i === 4 ? 0xfffff : 0x3fffffff;
    assert.equal(
      v.getUint32(out + 0x14c + 4 * i, true) & mask,
      v.getUint32(saved + 0x14c + 4 * i, true) & mask,
    );
  }
}

function equal(c: Console, at: number, value: ArrayBufferView) {
  const bytes = new Uint8Array(value.buffer, value.byteOffset, value.byteLength);
  const i = bytes.findIndex((b, i) => b !== c.memory[at + i]);
  if (i >= 0)
    throw Error(`difference at 0x${(at + i).toString(16)}: ${bytes[i]} vs reference ${c.memory[at + i]}`);
}

export function checkBags(c: Console, h: Hero) {
  const v = c.view;
  for (const [base, bag] of [
    [party, h.bag],
    [party + 0xe04, h.importantBag],
  ] as const) {
    equal(c, v.getUint32(base, true), bag.ids);
    equal(c, v.getUint32(base + 4, true), bag.counts);
  }
  const equipment = party + 0x1d4;
  let start = 0;
  for (let i = 0; i < 8; i++) {
    const end = start + v.getUint16(equipment + 0xc10 + 2 * i, true);
    equal(c, v.getUint32(equipment + 0xbd0 + 4 * i, true), h.equipmentBag.ids.subarray(start, end));
    equal(c, v.getUint32(equipment + 0xbf0 + 4 * i, true), h.equipmentBag.counts.subarray(start, end));
    start = end;
  }
  assert.equal(start, h.equipmentBag.ids.length);
}

export function decode(c: Console, h: Hero, slot: Uint8Array) {
  const g = debug(c),
    v = c.view;
  // Synchronous buffered load as in the title screen. Hold the resource mutex
  // through the last loader unlock so its optional sleep cannot suspend the call.
  c.save.set(slot, 0);
  v.setUint32(0x02108e00, g.gSaveMemory.value, true);
  for (let i = 0; i < 4; i++) v.setInt16(state + 0x474 + i * 0x964 + 0x568, -1, true);
  g._Z17LockResourceMutexv();
  assert.equal(g.LoadSaveData_020aaf84(0, 0, +h.quick, 0), 1, "reference load");
  assert.equal(h.standbyCount, v.getUint8(party + 0x2c8c));
  assert.equal(h.order.length, v.getUint8(party + 0xf7c));
  equal(c, party + 0xf78, h.order);
  const stored = g.g_fileScratchSpace.value + 0x28004;
  for (let i = 0; i < h.standbyCount; i++) {
    const at = party + 0xf80 + 572 * i,
      live = 0x802000;
    g.BuildPartyMemberData_02082d6c(live, at);
    checkMember(c, h.standby(i), live, at, false);
  }
  for (const [i, id] of h.order.entries()) {
    const at = member(c, id);
    checkMember(c, h.party(i), at, stored + 572 * (i + h.standbyCount), id === 0);
    equal(c, at + 0x454, h.held(i));
  }
  g._Z19UnlockResourceMutexv();
  v.setUint32(0x02108e00, 0, true);
  checkBags(c, h);
  assert.equal(h.gold, v.getUint32(party + 0xf6c, true), "loaded gold");
  assert.equal(h.bank, v.getUint32(party + 0xf68, true));
  assert.equal(h.returnMap, v.getUint32(party + 0x2c94, true));
  assert.equal(h.dayTimer, g._ZNK9GameState11GetDayTimerEv(state));
  assert.deepEqual(Object.values(h.story), Array.from(new Int32Array(c.memory.buffer, state + 0x5cb0, 4)));
  equal(c, flags, h.storyRecords);
  assert.equal(h.storyIndex, v.getUint8(flags + 0x332));
  equal(c, flags + 28 * h.storyIndex + 3, h.chapterFlags.bytes);
  equal(c, flags + 28 * h.storyIndex + 16, h.stepFlags.bytes);
  const bits = h.flags.bytes.slice();
  bits[0] = (bits[0] ?? 0) & ~8; // LoadSaveData explicitly clears flag 3.
  equal(c, flags + 0x8c, bits);
  for (let i = 0; i < 204; i++) {
    const q = h.quest(i);
    assert.equal(q.stage, g.GetQuestState_0206e120(flags, i));
    assert.equal(q.cancelled, !!g.IsQuestMarkedCancelled_0206e260(flags, i));
    assert.equal(q.unlocked, !!g.IsQuestUnlocked_0206e2dc(flags, i));
  }
  equal(c, quests, h.questState);
  equal(c, quests + 0x178, h.questRecords);
  equal(c, quests + 0x4a8, h.acceptedQuests.bytes);
  equal(c, state + 0x75f0, h.monsters);
  equal(c, state + 0x7ac0, h.alchemy);
  equal(c, state + 0x7504, h.records);
  assert.equal(h.wardrobeCount, (v.getUint32(state + 0x7554, true) >>> 18) & 2047);
  assert.equal(h.itemCount, (v.getUint32(state + 0x7554, true) >>> 9) & 511);
  const time = state + 0x7540;
  assert.equal(h.playTime, v.getUint16(time, true) * 3600 + v.getUint8(time + 2) * 60 + v.getUint8(time + 3));
  if (h.position) {
    const zone = state + 0x3f8;
    assert.equal(h.map, v.getUint16(zone, true));
    assert.equal(h.position.facing, v.getInt16(zone + 0x1c, true));
    equal(c, zone + 16, Int32Array.of(h.position.x, h.position.y, h.position.z));
  } else assert.equal(h.map, h.returnMap);
}

function roundTrip(slot: Uint8Array) {
  const h = Hero.read(slot);
  const original = Hero.read(slot);
  h.setRoster(original.standbyCount, original.order);
  h.storyIndex = original.storyIndex;
  h.gold = original.gold;
  h.bank = original.bank;
  h.story = original.story;
  h.returnMap = original.returnMap;
  h.map = original.map;
  h.dayTimer = original.dayTimer;
  h.playTime = original.playTime;
  if (original.position) h.setPosition(original.position);
  h.itemCount = original.itemCount;
  for (let i = 0; i < 204; i++) h.setQuest(i, original.quest(i));
  for (let i = -h.standbyCount; i < h.order.length; i++) {
    const m = i < 0 ? h.standby(~i) : h.party(i);
    const source = i < 0 ? original.standby(~i) : original.party(i);
    m.npcKind = source.npcKind;
    m.vocation = source.vocation;
    m.tactic = source.tactic;
    m.remainingSkillPoints = source.remainingSkillPoints;
    for (const name of [
      "strength",
      "agility",
      "resilience",
      "deftness",
      "charm",
      "magicalMending",
      "magicalMight",
      "hp",
      "mp",
      "maxHp",
      "maxMp",
      "attack",
      "defense",
      "style",
    ] as const)
      m.setStat(name, source.stat(name));
  }
  assert.equal(Buffer.compare(h.seal(), slot), 0);
  return h;
}

if (import.meta.main) {
  const root = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
  const files = ["story-saves", "second-movie/saves", "player-saves"].flatMap((dir) =>
    readdirSync(join(root, dir))
      .filter((x) => x.endsWith(".sav"))
      .sort()
      .map((f) => join(root, dir, f)),
  );
  assert.equal(files.length, 1250);
  const c = ready(program(), readFileSync(files[0] ?? ""));
  const initial = c.memory.slice(0x2000000, 0x2400000);
  let slots = 0,
    quick = 0,
    members = 0;
  for (const file of files) {
    const card = readFileSync(file);
    assert.notEqual(resumeSlot(card), null);
    for (const offset of [0, slotSize]) {
      if (card[offset + 21] !== 1) continue;
      assert(sealed(card, offset));
      const slot = card.subarray(offset, offset + slotSize);
      c.memory.set(initial, 0x2000000);
      try {
        const hero = roundTrip(slot);
        // The original loader takes the slot kind as an argument. Confirm
        // that choice independently before testing what the loader restores.
        assert.equal(hero.quick, offset === slotSize && hasQuickSave(card));
        decode(c, hero, slot);
        slots++;
        if (hero.quick) quick++;
        members += hero.order.length + hero.standbyCount;
      } catch (error) {
        console.error(file, offset, slots);
        throw error;
      }
    }
  }
  // The title check reads the header and body, skipping the separate
  // preview block. Damage one byte at a time in the buffered slot.
  c.memory.set(initial, 0x2000000);
  const g = debug(c),
    slot = c.save.subarray(0, slotSize);
  const saved = Hero.read(slot);
  c.view.setUint32(0x02108e00, g.gSaveMemory.value, true);
  g._Z17LockResourceMutexv();
  const valid = () => g.LoadSaveData_020aaf84(0, 0, +saved.quick, 1);
  let damaged = 0;
  assert.equal(valid(), 1);
  for (const [start, end] of [
    [16, 36],
    [132, 28644],
  ] as const) {
    for (let i = start; i < end; i++) {
      const byte = c.view.getUint8(g.gSaveMemory.value + i);
      slot[i] = byte ^ 1;
      assert.equal(valid(), 0, i.toString(16));
      assert.throws(() => Hero.read(slot), /Broken seal|Missing save slot/);
      slot[i] = byte;
      damaged++;
    }
    assert.equal(valid(), 1);
    assert.equal(Buffer.compare(Hero.read(slot).seal(), slot), 0);
  }
  console.log({ files: files.length, slots, quick, members, damaged });
}
