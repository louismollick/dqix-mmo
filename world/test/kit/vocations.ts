import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Hero, slotSize } from "../../src/hero.ts";
import { itemFile } from "../../src/items.ts";
import { readHeroRules } from "../../src/stats.ts";
import { abbeyAction, readAbbey, vocations } from "../../src/vocations.ts";
import { flags, member, party, program, quests, ready, state } from "./reference.ts";

const cartridge = process.env.DQIX_CARTRIDGE;
if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
const p = program(),
  rules = readHeroRules(p.rom),
  data = readAbbey(p.rom, p.modules);
const c = ready(p, readFileSync(join(cartridge, "field/inn/input.sav")));
for (let i = 0; i < 240 && !(c.game.field_menu() & 1); i++) c.frame({ buttons: 0 });
const g = c.game as typeof c.game & {
  GetPartyMemberModelParts_02072afc(member: number, objects: number, models: number): void;
  func_02083508(member: number): void;
  func_020deef4(out: number, file: number, size: number, models: number, count: number): void;
  func_ov023_021ed6cc(id: number): number;
  AwardAccolades_ov023_021ed724(table: number, ids: number, count: number): number;
  AddEquipmentToBag_0207c378(bag: number, id: number, count: number, category: number): number;
  AddItem_0207d300(ctx: number, id: number, count: number, alive: number): number;
  ReadLevelEntries_02082490(out: number, file: number, size: number, level: number, xp: number): number;
  UpdateAbbeyVocationChange_ov003_0215704c(abbey: number): void;
  ApplyVocationChange_ov003_0215582c(abbey: number): void;
  ApplyAbbeyRevocation_ov003_02155e38(abbey: number): void;
  BuildAbbeyVocationList_ov003_02156054(abbey: number): void;
};
const overlay = p.modules.find((m) => m.name === "ov003");
assert(overlay);
const abbey = 0x810000,
  file = 0x820000;
const gear = itemFile(p.rom);
const gearFile = 0x840000;
const card = () => {
  const save = p.writeQuickSave(c.memory);
  assert(save);
  return save;
};
g.field_item_flags(1);
const baseline = c.memory.slice(0x02000000, 0x02400000);
const awarded = new Set<number>();
let changes = 0,
  revocations = 0;
for (const memberId of [0, 3])
  for (let job = 1; job <= 12; job++)
    for (const mode of [
      "change",
      "remembered",
      "outfit",
      "weapon",
      "shield",
      "missing",
      "portable",
      "first",
      "revocate",
      "tenth",
      "cap",
    ]) {
      c.memory.set(baseline, 0x02000000);
      c.memory.set(overlay.bytes, overlay.base);
      c.memory.fill(0, abbey, abbey + 0x800);
      c.memory.copyWithin(abbey + 0x178, 0x0402000c, 0x0402000c + 0x40);
      c.view.setUint32(abbey + 0x20, abbey + 0x400, true);
      c.view.setUint16(abbey + 0x1e4, 0x13, true);
      c.memory[abbey + 0x1f7] = memberId;
      c.memory[abbey + 0x1fc] = +(mode === "portable");
      const at = member(c, memberId),
        revoke = mode === "first" || mode === "revocate" || mode === "tenth" || mode === "cap";
      if (revoke) {
        c.view.setUint32(at + 0x950, job, true);
        c.view.setUint16(at + 0x16c + job * 2, 99, true);
        c.memory[at + 0x186 + job] = mode === "cap" ? 10 : mode === "tenth" ? 9 : mode === "first" ? 0 : 1;
      } else if (c.view.getUint32(at + 0x950, true) === job) continue;
      c.view.setUint16(at + 0x1c, 3, true);
      c.view.setUint16(at + 0x1e, 2, true);
      c.view.setUint16(state + 0x569c + 6, (mode === "portable" ? 800 : 700) << 3, true);
      c.memory[quests] = 3;
      for (let i = 0; i < 3; i++) c.memory[quests + 6 + 16 * i] = i + 1;
      for (const offset of [0x64, 0xc0])
        c.view.setUint32(state + 0x7504 + offset, mode === "remembered" ? 0xffffffff : 0x432100ff, true);
      for (const bit of [0x113f + job, 0x118b + job]) {
        const offset = flags + 0x8c + (bit >> 3);
        c.memory[offset] = (c.memory[offset] ?? 0) | (1 << (bit & 7));
      }
      const bit = 0x118b + job,
        offset = flags + 0x8c + (bit >> 3);
      if (mode === "first") c.memory[offset] = (c.memory[offset] ?? 0) & ~(1 << (bit & 7));
      if (mode === "remembered") {
        const saved = at + 0x4a4 + 16 * (job - 1);
        for (const [i, slot] of data.slots.entries())
          c.view.setInt16(saved + 2 * i, c.view.getInt16(at + 0x488 + 2 * slot, true), true);
      }
      if (mode === "outfit" || mode === "weapon" || mode === "shield") {
        const slot = mode === "weapon" ? 7 : mode === "shield" ? 8 : 0;
        const current = c.view.getInt16(at + 0x488 + 2 * slot, true);
        const piece = Array.from(rules.items.values()).find(
          (item) => item.gear?.slot === slot && item.id !== current && !(item.flags & (1 << 18)),
        );
        assert(piece);
        g.AddEquipmentToBag_0207c378(party + 0x1d4, piece.id, 1, piece.category);
        c.view.setInt16(at + 0x4a4 + 16 * (job - 1) + 2 * data.slots.indexOf(slot), piece.id, true);
      }
      if (mode === "missing") {
        // A remembered outfit used the accessory, but it has since left the bag.
        const saved = at + 0x4a4 + 16 * (job - 1),
          sex = (c.memory[at + 0x49c] ?? 0) & 1;
        const piece = Array.from(rules.items.values()).find(
          (item) =>
            item.gear &&
            item.gear.slot === 6 &&
            !(item.gear.data.getUint32(4, true) & ((1 << (27 + sex)) | (1 << 29))),
        );
        assert(piece);
        g.AddEquipmentToBag_0207c378(party + 0x1d4, piece.id, 1, piece.category);
        c.view.setInt16(saved + 2 * data.slots.indexOf(6), piece.id, true);
        c.view.setInt16(saved + 14, 0x4680, true);
      }
      const dirty = flags + 0x8c + (0x113f >> 3);
      c.memory[dirty] = (c.memory[dirty] ?? 0) & 127;
      const start = card(),
        h = Hero.read(start.subarray(slotSize));
      g.BuildAbbeyVocationList_ov003_02156054(abbey);
      assert.deepEqual(
        vocations(h, data),
        Array.from(new Int32Array(c.memory.buffer, abbey + 0x400, 12)).filter(Boolean),
      );
      c.view.setUint32(abbey + 0x400, job, true);
      const level = revoke ? 1 : c.view.getUint16(at + 0x16c + job * 2, true);
      const bytes = p.rom.file(`data/prm/level${job}.bin`);
      c.memory.set(bytes, file);
      g.ReadLevelEntries_02082490(abbey + 0x90, file, bytes.length, level, 0);
      const events = abbeyAction(
        h,
        rules,
        data,
        revoke
          ? { kind: "revocate", member: memberId }
          : { kind: "change", member: memberId, job, portable: mode === "portable" },
      );
      assert.equal(
        events[0]?.kind,
        revoke ? "revoked" : "changed",
        JSON.stringify({ memberId, job, mode, events }),
      );
      if (revoke) {
        g.ApplyAbbeyRevocation_ov003_02155e38(abbey);
        if (mode === "first") {
          c.memory[offset] = (c.memory[offset] ?? 0) | (1 << (bit & 7));
          c.view.setUint32(abbey + 0x500 + 0x2c, 0x0402000c, true);
          g.AddItem_0207d300(abbey + 0x500, c.view.getInt16(0x0217f2e8 + job * 2, true), 1, 0);
        }
        const ids = [];
        const protagonist = member(c, 0);
        for (let i = 1; i <= 12; i++) {
          const id = c.view.getInt16(0x0217f2ce + 2 * i, true);
          if (c.view.getUint8(protagonist + 0x186 + i) >= 10 && !g.func_ov023_021ed6cc(id)) {
            c.view.setInt16(abbey + 0x700 + 2 * ids.length, id, true);
            ids.push(id);
            awarded.add(id);
          }
        }
        assert.deepEqual(
          events.filter((e) => e.kind === "accolade").map((e) => e.id),
          ids,
        );
        if (ids.length) g.AwardAccolades_ov023_021ed724(abbey, abbey + 0x700, ids.length);
        revocations++;
      } else {
        g.ApplyVocationChange_ov003_0215582c(abbey);
        // The model task at 021b3560 reloads the newly selected gear
        // before the abbey's final stat calculation. Skip only the file wait.
        c.memory.set(new Uint8Array(gear.buffer, gear.byteOffset, gear.byteLength), gearFile);
        g.GetPartyMemberModelParts_02072afc(memberId, abbey + 0x800, abbey + 0x840);
        g.func_02083508(at);
        g.func_020deef4(at + 0x194, gearFile, gear.byteLength, abbey + 0x840, 11);
        // End the animation and settle the gauges and tracked quests together.
        c.memory[abbey + 0x1f9] = 9;
        c.memory[abbey + 0x280 + 0x40] = 1;
        g.UpdateAbbeyVocationChange_ov003_0215704c(abbey);
        changes++;
      }
      const expected = start.slice(),
        after = card();
      expected.set(h.seal(), slotSize);
      if (Buffer.compare(expected, after)) {
        const diff = [];
        for (let i = 0; i < after.length; i++)
          if (expected[i] !== after[i] && diff.length < 25)
            diff.push([(i - slotSize).toString(16), expected[i], after[i]]);
        throw Error(JSON.stringify({ mode, job, memberId, diff }));
      }
    }
assert.equal(awarded.size, 12);
console.log({ changes, revocations, awarded: awarded.size });
const h = Hero.read(card().subarray(slotSize));
const m = h.party(h.order.indexOf(0));
function refused(reason: string, job?: number) {
  const before = h.seal();
  const action =
    job === undefined
      ? { kind: "revocate" as const, member: 0 }
      : { kind: "change" as const, member: 0, job, portable: false };
  assert.deepEqual(abbeyAction(h, rules, data, action), [{ kind: "refused", reason }]);
  assert.equal(Buffer.compare(before, h.seal()), 0);
}
refused("vocation", 0);
refused("vocation", 13);
refused("unchanged", m.vocation);
m.levels[m.vocation] = 98;
refused("level");
m.levels[m.vocation] = 99;
m.status.set(0);
refused("dead");
m.status.set(0, false);
m.status.set(2);
refused("cursed");
