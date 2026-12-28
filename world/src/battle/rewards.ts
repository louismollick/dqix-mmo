import { Hero } from "../hero.ts";
import { type Battle, increment, unwinnable, wait } from "./battle.ts";
import { fieldRoll } from "./encounter.ts";
import type { Round } from "./record.ts";
import type { Rules } from "./tables.ts";
import { required } from "./types.ts";

// CalculateExperienceShare_ov023_021f4098 rounds after each single-precision operation.
export function experience(rules: Rules, b: Battle) {
  const f = Math.fround;
  const xp = f(b.round.experience * f(1 + f((b.party.wallets.length - 1) / 10)));
  const adjustment = rules.adjustment(Math.trunc(xp));
  const weights = b.party.members.map((m, i) => (m.npc ? 0 : (m.level + adjustment) * required(b.alive[i])));
  const sum = weights.reduce((a, b) => a + b, 0) || 1;
  return b.party.members.map((m, i) => {
    const share = f(xp * f(required(weights[i]) / sum));
    const bonus = m.params.some((at) => at >= 0 && rules.param.readUInt32LE(at) & 65536);
    return Math.ceil(bonus ? f(share * f(1.05)) : share);
  });
}

export type Drop = { monster: number; item: number; slot: 0 | 1 | 2; thief: number | null };
export function loot(rules: Rules, b: Battle, seed: number) {
  const drops: Drop[] = [];
  const boss = b.encounter.boss && rules.boss(b.encounter.boss);
  const discovered = new Set<number>();
  const publicRolls: string[] = [];
  let publicSeed = b.round.publicSeed;
  let map: number | null = null;
  function result() {
    return { seed, rolls, drops, publicSeed, publicRolls, map, discovered: [...discovered] };
  }

  const rolls: number[] = [];
  // Roll once per kind, rare first. A successful rare roll skips the common one.
  const thieves = b.party.members.filter(
    (m, i) => b.round.actors[i]?.hp && 2 * required(b.alive[i]) >= b.round.turns && m.learned.includes(0xa4),
  );
  for (const m of [null, ...thieves]) {
    // Map treasures have independent chances and use the public generator,
    // including guaranteed and zero-rate slots. Only one map can be awarded.
    if (boss) {
      const d = b.round.defeated.find((d) => d.monster === boss.monster);
      const slots = rules.drops(boss.monster, b.encounter.overrides);
      for (let k = 2; k >= 0; k--) {
        const { item, rate } = required(boss.treasures[k]);
        const guaranteed = (k === 2 && d?.rareGuaranteed) || (k === 1 && d?.commonGuaranteed);
        const chance = m ? (rate >= 100 ? 0 : Math.trunc((rate * m.level) / 100)) : guaranteed ? 100 : rate;
        const state = BigInt.asUintN(64, BigInt(`0x${publicSeed}`) * 0x5d588b656c078965n + 0x269ec3n);
        publicSeed = state.toString(16);
        publicRolls.push(publicSeed);
        const roll = Math.min(
          99,
          Math.trunc(Math.fround(100 * Math.fround(Number(state >> 32n) / 0xffffffff))),
        );
        if (roll >= chance) continue;
        discovered.add(k);
        if (item >= 1000 && item <= 1013) {
          map ??= item;
          continue;
        }
        drops.push({
          item,
          monster: boss.monster,
          slot: slots.find((s) => s.item === item)?.slot ?? 0,
          thief: m?.id ?? null,
        });
        if (drops.length === 8) return result();
      }
    }
    for (const d of b.round.defeated) {
      if (d.monster === boss?.monster) continue;
      if (d.count === d.unrewarded) continue;
      for (const { item, rate, index, slot } of rules.drops(d.monster, b.encounter.overrides)) {
        if (rate <= 0 || (m && index === 0)) continue;
        const guaranteed = slot === 2 ? d.rareGuaranteed : d.commonGuaranteed;
        const denominator = m ? Math.trunc((rate * 100) / m.level) : guaranteed ? 1 : rate;
        const draw = fieldRoll(seed, denominator);
        seed = draw.seed;
        rolls.push(seed);
        if (draw.value !== 0) continue;
        drops.push({ item, monster: d.monster, slot, thief: m?.id ?? null });
        if (drops.length === 8) return result();
        break;
      }
    }
  }
  return result();
}
function bestiary(h: Hero, d: Round["defeated"][number], drops: Drop[]) {
  if (d.listEntry < 1 || d.listEntry > 308) return;
  const list = new Uint32Array(h.monsters.buffer, h.monsters.byteOffset, 308);
  const index = d.listEntry - 1,
    previous = required(list[index]),
    count = previous & 1023;
  if (!count && d.count) {
    const at = new DataView(h.records.buffer, h.records.byteOffset + 60);
    const word = at.getUint16(20, true);
    at.setUint16(20, (word & ~511) | Math.min(500, (word & 511) + 1), true);
  }
  let entry = (previous & ~1023) | Math.min(999, count + d.count);
  if (d.flags & 255) entry |= 1024;
  for (const drop of drops) {
    if (!drop.slot || drop.monster !== d.monster) continue;
    const shift = drop.slot === 1 ? 11 : 18;
    if (((entry >>> shift) & 127) < 99) entry += 1 << shift;
  }
  list[index] = entry;
}

// The Hero and story modules own level changes, inventory limits and quest programs.
// These operations run on copies. A refusal or exception cannot partly commit a party.
export type Services<Event> = {
  experience: (h: Hero, member: number, xp: number) => Event[];
  give: (h: Hero, item: number, recipient: number) => Event[];
  credit: (h: Hero, round: Round) => Event[];
  stolen: (h: Hero, item: number, held: boolean) => Event[];
};
export function settle<Event>(rules: Rules, b: Battle, heroes: readonly Hero[], services: Services<Event>) {
  if (!b.result || wait(b).kind !== "result" || heroes.length !== b.party.wallets.length)
    throw Error("Not ready to settle");
  const victory = b.result.outcome === "victory" && !unwinnable(b),
    defeat = b.result.outcome === "defeat";
  const treasure = victory
    ? loot(rules, b, b.encounter.seeds.field)
    : {
        drops: [],
        seed: b.encounter.seeds.field,
        rolls: [],
        publicSeed: b.round.publicSeed,
        publicRolls: [],
        map: null,
        discovered: [],
      };
  const { drops } = treasure;
  const awards = experience(rules, b);
  const participants = heroes.map((source, seat) => {
    const hero = Hero.read(source.seal()),
      events: Event[] = [];
    hero.gold = required(b.party.wallets[seat]);
    const records = hero.records.subarray(60);
    if (!seat) {
      records.set(b.round.records);
      hero.monsters.set(b.party.monsters);
    } else {
      increment(records, 0x3c, 3);
      increment(records, 0x78, 2);
      // The calculation has one local records table. Apply guest credit
      // only to the attacking Hero (RecordEnemyDefeat_ov000_021554f4).
      for (const kill of b.round.kills) {
        if (kill.attacker !== seat || kill.flags & 0x37) continue;
        increment(records, 0x44, 4);
        increment(records, 0x88, 3);
        increment(records, 0x26, 2);
      }
    }
    if (defeat) {
      increment(records, 0x40, 3);
      increment(records, 0x80, 2);
      hero.gold = Math.floor(hero.gold / 2);
    }
    if (victory) {
      increment(records, 8, 3, 99999);
      increment(records, 0x7a, 2);
      for (const d of b.round.defeated) bestiary(hero, d, drops);
    }
    b.party.members.forEach((m, i) => {
      if (heroes.length > 1 && i !== seat) return;
      const partyIndex = heroes.length > 1 ? 0 : i,
        member = hero.party(partyIndex);
      const a = required(b.round.actors[i]);
      member.tactic = m.tactic;
      member.seedBonuses.set(m.seed, m.job * 12);
      // Manuals grant skills while held. The original copies the refreshed
      // skills back even if this member did not use a command.
      const learned = new Set(m.learned);
      for (let skill = 0; skill < 287; skill++) member.skills.set(skill, learned.has(skill));
      member.setStat("hp", a.hp);
      member.setStat("mp", a.mp);
      member.status.bytes[0] = (m.status & ~7) | (a.status & 3) | (a.status & 2 && m.status & 4 ? 4 : 0);
      if (defeat && a.status & 1) {
        member.status.set(0, false);
        member.setStat("hp", a.maxHp);
        member.setStat("mp", a.maxMp);
      }
      hero.held(partyIndex).set(a.held);
      if (victory && !m.npc)
        events.push(...services.experience(hero, required(hero.order[partyIndex]), required(awards[i])));
    });
    for (const steal of b.party.steals) {
      if (heroes.length === 1 || seat === steal.member)
        events.push(...services.stolen(hero, steal.item, steal.held));
    }
    if (victory) {
      hero.gold = Math.min(9999999, hero.gold + b.round.gold);
      if (!seat && b.round.stealQuest && b.round.stolenItem)
        events.push(...services.stolen(hero, b.round.stolenItem, false));
      const eligible = b.alive.some((n, i) => (heroes.length === 1 || i === seat) && 2 * n >= b.round.turns);
      if (eligible)
        for (const d of drops) {
          const recipient = heroes.length === 1 && d.thief !== null ? d.thief : required(hero.order[0]);
          events.push(...services.give(hero, d.item, recipient));
        }
      events.push(...services.credit(hero, b.round));
    }
    return { hero, events, gold: hero.gold - source.gold };
  });
  return { result: b.result, participants, ...treasure };
}
