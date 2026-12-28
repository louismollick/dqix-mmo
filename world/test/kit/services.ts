import assert from "node:assert/strict";
import { day, readDay } from "../../src/clock.ts";
import { Hero } from "../../src/hero.ts";
import { bank, church, churchFee, inn, rest } from "../../src/services.ts";
import { readHeroRules } from "../../src/stats.ts";
import { field } from "./items.ts";
import { member, party, state } from "./reference.ts";

const { c, p, h, items } = field();
const rules = readHeroRules(p.rom, items),
  cycle = readDay(p.rom, p.modules);
const g = c.game as typeof c.game & {
  func_ov003_02169938(bank: number, delta: number): number;
  TryAddPartyGold_ov003_0215b580(church: number, delta: number): number;
  GetPartyMemberBaseByIndex_0200ff1c(state: number, id: number): number;
  RevivePartyMember_02048150(actor: number, hp: number, rebuild: number): void;
  ClearStatusFlags_02048418(actor: number, mask: number): number;
  ReadLevelEntries_02082490(out: number, data: number, size: number, level: number, xp: number): number;
  CollectInnGuests_ov003_0215e1ec(ptr: number): void;
  SetInnPricePerGuest_ov003_0215ca90(ptr: number, rate: number): void;
  UpdateInnSleep_ov003_0215d4fc(ptr: number): void;
  _ZNK9GameState11GetDayTimerEv(state: number): number;
};
const at = member(c, 0),
  actor = g.GetPartyMemberBaseByIndex_0200ff1c(state, 0);
const m = h.party(h.order.indexOf(0)),
  v = c.view,
  temp = 0x810000,
  file = 0x820000;
let transfers = 0,
  divinations = 0,
  prayers = 0,
  stays = 0;
for (const kind of ["deposit", "withdraw"] as const)
  for (const gold of [0, 999, 1000, 1001, 9998999, 9999000, 9999999])
    for (const balance of [0, 1000, 999998000, 999999000])
      for (const amount of [-1000, 0, 1, 999, 1000, 2000, 9999000]) {
        h.gold = gold;
        h.bank = balance;
        const before = h.seal(),
          delta = kind === "deposit" ? amount : -amount;
        const result = bank(h, { kind, amount });
        const valid =
          amount > 0 &&
          !(amount % 1000) &&
          gold - delta >= 0 &&
          gold - delta <= 9999999 &&
          balance + delta >= 0 &&
          balance + delta <= 999999000;
        assert.equal(result[0]?.kind, valid ? kind : "refused");
        if (valid) {
          v.setUint32(party + 0xf6c, gold, true);
          assert.equal(g.func_ov003_02169938(0, -delta), 1);
          assert.equal(h.gold, v.getUint32(party + 0xf6c, true));
          assert.equal(h.bank + h.gold, gold + balance);
        } else {
          assert.equal(Buffer.compare(h.seal(), before), 0);
          if (amount <= 0 || amount % 1000) assert.deepEqual(result, [{ kind: "refused", reason: "choice" }]);
          else if (kind === "deposit" && balance === 999999000)
            assert.deepEqual(result, [{ kind: "refused", reason: "limit" }]);
          else if (kind === "withdraw" && balance === 0)
            assert.deepEqual(result, [{ kind: "refused", reason: "balance" }]);
          else if (kind === "withdraw" && gold >= 9999000)
            assert.deepEqual(result, [{ kind: "refused", reason: "limit" }]);
        }
        transfers++;
      }
for (let job = 1; job <= 12; job++) {
  const bytes = p.rom.file(`data/prm/level${job}.bin`);
  c.memory.set(bytes, file);
  m.vocation = job;
  for (let level = 1; level <= 99; level++) {
    m.levels[job] = level;
    m.xp[job] = level - 1;
    if (level !== 99) g.ReadLevelEntries_02082490(temp, file, bytes.length, level + 1, 0);
    const remaining = level === 99 ? null : Math.max(0, v.getUint32(temp, true) - (level - 1));
    assert.deepEqual(church(h, rules, { kind: "divination" })[0], {
      kind: "divined",
      member: 0,
      job,
      level,
      remaining,
    });
    divinations++;
  }
}
for (const [kind, bit] of [
  ["resurrect", 0],
  ["purify", 1],
  ["uncurse", 2],
] as const)
  for (let level = 1; level <= 99; level++)
    for (let status = 0; status < 8; status++) {
      m.levels[m.vocation] = level;
      m.status.bytes[0] = status;
      v.setUint32(at + 0x18, status, true);
      m.setStat("hp", 0);
      v.setUint16(at + 0x1c, 0, true);
      const cost = bit === 0 ? 10 + 10 * Math.trunc(level ** 2 / 20) : bit === 1 ? 5 : 30 * level;
      const needed = !!(status & (1 << bit));
      assert.equal(churchFee(m, kind), needed ? cost : null);
      for (const gold of [cost - 1, cost]) {
        h.gold = gold;
        v.setUint32(party + 0xf6c, gold, true);
        const before = h.seal();
        const result = church(h, rules, { kind, member: 0 });
        if (!needed || !g.TryAddPartyGold_ov003_0215b580(0, -cost)) {
          assert.deepEqual(result, [{ kind: "refused", reason: needed ? "gold" : "noEffect" }]);
          assert.equal(Buffer.compare(h.seal(), before), 0);
        } else {
          if (bit)
            assert.deepEqual(result.at(-1), {
              kind: "cured",
              member: 0,
              status: bit === 1 ? "poison" : "curse",
            });
          if (!bit) g.RevivePartyMember_02048150(actor, 0, 0);
          else g.ClearStatusFlags_02048418(actor, 1 << bit);
          assert.deepEqual(result[0], { kind: "paid", gold: v.getUint32(party + 0xf6c, true) });
          assert.equal(m.status.bytes[0], v.getUint32(at + 0x18, true));
          assert.equal(m.stat("hp"), v.getUint16(at + 0x1c, true));
        }
        prayers++;
      }
    }
const seed = h.seal();
for (const until of ["day", "night"] as const)
  for (const rate of [0, 1, 100, 9999])
    for (const hp of [0, 1]) {
      const hero = Hero.read(seed);
      const guest = hero.party(0);
      day(hero, cycle, { kind: "setTime", time: "day" });
      guest.setStat("hp", hp);
      v.setUint16(at + 0x1c, hp, true);
      v.setUint16(at + 0x1e, 0, true);
      c.memory.fill(255, temp + 0x3c4, temp + 0x3c8);
      g.CollectInnGuests_ov003_0215e1ec(temp);
      g.SetInnPricePerGuest_ov003_0215ca90(temp, rate);
      const quote = inn(hero, cycle, rate);
      assert.equal(quote.price, v.getUint32(temp + 0x3cc, true));
      assert.deepEqual(
        quote.guests,
        Array.from(c.memory.subarray(temp + 0x3c4, temp + 0x3c4 + v.getUint8(temp + 0x3c3))),
      );
      hero.gold = quote.price;
      v.setUint32(party + 0xf6c, hero.gold, true);
      const events = rest(hero, cycle, rate, { kind: "rest", until });
      if (!hp) {
        assert.deepEqual(events, [{ kind: "refused", reason: "choice" }]);
        continue;
      }
      v.setUint8(temp + 0x3b8, 4);
      v.setUint8(temp + 0x3bc, until === "day" ? 2 : 3);
      v.setUint8(temp + 0x3f4, 1);
      v.setFloat32(temp + 0x3d8, cycle.day, true);
      v.setFloat32(temp + 0x3e0, cycle.night, true);
      g.UpdateInnSleep_ov003_0215d4fc(temp);
      assert.equal(v.getUint8(temp + 0x3b8), 5);
      assert.equal(guest.stat("hp"), v.getUint16(at + 0x1c, true));
      assert.equal(guest.stat("mp"), v.getUint16(at + 0x1e, true));
      assert.equal(hero.gold, v.getUint32(party + 0xf6c, true));
      assert.equal(hero.dayTimer, g._ZNK9GameState11GetDayTimerEv(state));
      stays++;
    }
console.log({ transfers, prayers, divinations, stays });
