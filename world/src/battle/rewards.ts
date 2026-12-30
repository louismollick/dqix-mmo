import { award, monster, setMonster } from "../collection.ts";
import { Hero } from "../hero.ts";
import { giveItem, type Item, recordObtained } from "../items.ts";
import { allocate, gainExperience } from "../progression.ts";
import { next } from "../random.ts";
import * as vm from "../script.ts";
import { selectAccolades } from "../selection.ts";
import { refreshStats } from "../stats.ts";
import {
  type Battle,
  increment,
  partySurvived,
  recordEscape,
  restoreWeapons,
  unwinnable,
  wait,
} from "./battle.ts";
import { fieldRoll } from "./encounter.ts";
import { credit, type QuestGrotto, type QuestScript } from "./quests.ts";
import type { Round } from "./record.ts";
import type { Rules } from "./tables.ts";
import { required } from "./types.ts";

// The reward phase truncates the scaled total before sharing it between members.
function total(base: number, multiplier: number) {
  return Math.trunc(Math.fround(Math.fround(base) * multiplier));
}

// 021f44d0 divides the turn counts before multiplying. A positive
// fraction below one still earns a coin, but zero earns nothing.
function goldShare(b: Battle, seat: number) {
  const turns = required(b.localTurns[seat]);
  if (!turns) return 0;
  const amount = total(b.round.gold, b.round.goldMultiplier);
  const share = total(amount, Math.fround(turns / b.round.turns));
  return amount ? Math.max(1, share) : 0;
}

// CalculateExperienceShare_ov023_021f4098 rounds after each single-precision operation.
export function experience(rules: Rules, b: Battle, base = b.round.experience) {
  const f = Math.fround;
  const scaled = total(base, b.round.experienceMultiplier);
  const xp = f(scaled * f(1 + f((b.party.wallets.length - 1) / 10)));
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
export type DeliveredDrop = Drop & { recipient: number | "bag" };
export function loot(rules: Rules, b: Battle, seed: number) {
  const drops: Drop[] = [];
  const boss = b.encounter.boss && rules.boss(b.encounter.boss);
  const discovered = new Set<number>();
  const publicRolls: string[] = [];
  let publicSeed = b.round.publicSeed;
  const state = BigInt(`0x${publicSeed}`);
  const rng = { hi: Number(state >> 32n), lo: Number(state & 0xffffffffn) };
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
        const roll = Math.min(99, Math.trunc(Math.fround(100 * next(rng))));
        publicSeed = ((BigInt(rng.hi) << 32n) | BigInt(rng.lo)).toString(16);
        publicRolls.push(publicSeed);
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
  const entry = monster(h, d.listEntry);
  entry.defeats = Math.min(999, entry.defeats + d.count);
  if (d.flags & 255) entry.complete = true;
  for (const drop of drops) {
    if (!drop.slot || drop.monster !== d.monster) continue;
    const field = drop.slot === 1 ? "first" : "second";
    if (entry[field] < 99) entry[field]++;
  }
  return setMonster(h, d.listEntry, entry);
}

// Ordinary drops go to the first living member with a free slot. A thief
// gets first claim on their own roll. Some items always go to the bag.
function receive(hero: Hero, item: Item, thief: number | null, local: readonly number[]) {
  if (item.category !== 8 || item.flags & (1 << 25)) return giveItem(hero, item, 1);
  if (thief !== null) return giveItem(hero, item, 1, local.includes(thief) ? thief : 0);
  const recipient = local.find((id) => {
    const i = hero.order.indexOf(id);
    return !hero.party(i).npcKind && hero.party(i).stat("hp") > 0 && hero.held(i).some((item) => item <= 0);
  });
  return giveItem(hero, item, 1, recipient ?? "bag");
}

type Reward =
  | ReturnType<typeof gainExperience>[number]
  | ReturnType<typeof award>[number]
  | ReturnType<typeof giveItem>[number]
  | ReturnType<typeof credit>[number]
  | ReturnType<typeof setMonster>;

// The result message records the defeated level on every console, before
// the host can offer experience or the title script reads either record.
export function recordGrotto(hero: Hero, kind: "regular" | "legacy", level: number) {
  const records = new DataView(hero.records.buffer, hero.records.byteOffset + 60);
  const word = records.getUint32(12, true),
    shift = kind === "regular" ? 0 : 7;
  const highest = Math.max(level, (word >>> shift) & 127),
    count = Math.min(9999, ((word >>> 14) & 16383) + 1);
  records.setUint32(
    12,
    (word & ~((127 << shift) | (16383 << 14))) | (highest << shift) | (count << 14),
    true,
  );
}

export type Spending = {
  month: number;
  day: number;
  choices: readonly { seat: number; member: number; tree: number; points: number }[];
};

// Both item and map drops need one qualifying member of the player's group.
// Host companions count for the host. A visitor qualifies separately.
export function eligibleForDrops(b: Battle, seat: number) {
  return b.alive.some((n, i) => b.party.members[i]?.seat === seat && 2 * n >= b.round.turns);
}

// All changes run on copies so an exception cannot partly commit a party.
export function settle(
  rules: Rules,
  b: Battle,
  heroes: readonly Hero[],
  run: QuestScript,
  spending?: Spending,
  visit?: QuestGrotto & { clear?: { level: number; offerExperience: boolean } },
) {
  if (!b.result || wait(b).kind !== "result" || heroes.length !== b.party.wallets.length)
    throw Error("Not ready to settle");
  // Check every seat before awarding the first one. A stale party must not
  // overwrite a changed wallet, member, or quest, even after a room restore.
  if (heroes.some((hero, seat) => hero.revision !== b.revisions[seat]))
    throw Error("Hero changed during battle");
  const victory = b.result.outcome === "victory" && !unwinnable(b),
    defeat = b.result.outcome === "defeat";
  const boss = b.encounter.boss;
  const grotto = visit?.clear;
  if (grotto && (!victory || !boss)) throw Error("No grotto victory");
  if (grotto?.offerExperience && (boss?.kind !== "legacy" || boss.level >= 99))
    throw Error("Cannot offer experience");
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
  // Metal XP is a separate share for the records on each console, never a second level gain.
  const metal =
    victory && b.round.metalExperience && b.encounter.boss?.kind !== "legacy"
      ? experience(rules, b, b.round.metalExperience)
      : null;
  let spent = 0;
  const participants = heroes.map((source, seat) => {
    const hero = Hero.read(source.seal()),
      events: Reward[] = [];
    // The result pages announce the gross award, independent of wallet
    // limits and battle costs. Drop messages are personal too. They must
    // not include a stolen item, a quest delivery or another seat's loot.
    const payout = { gold: 0, items: [] as DeliveredDrop[] };
    function titles(script: DataView, completedGrotto?: 1 | 2) {
      const context = completedGrotto ? { ...spending, completedGrotto } : spending;
      const ids = selectAccolades(hero, rules.hero, context, script, vm, { frames: [], globals: [] });
      events.push(...award(hero, rules.accolades, ids));
    }
    const guest = seat !== 0 || !b.party.local.includes(0);
    const local = guest ? [0] : b.party.local;
    const player = b.party.members.findIndex((m) => m.seat === seat && (guest || m.id === 0));
    restoreWeapons(rules, b, seat, hero);
    hero.gold = required(b.party.wallets[seat]);
    const records = hero.records.subarray(60);
    if (!seat) {
      records.set(b.round.records);
      hero.monsters.set(b.party.monsters);
    } else {
      const book = required(b.guests[seat - 1]);
      records.set(book.records);
      hero.monsters.set(book.monsters);
      if (b.guestFleeAttempts[seat])
        recordEscape(
          records,
          required(b.guestFleeAttempts[seat]),
          b.owner === seat && b.result?.outcome === "escaped" && partySurvived(b),
        );
    }
    if (defeat) {
      increment(records, 0x40, 3);
      increment(records, 0x80, 2);
      hero.gold = Math.floor(hero.gold / 2);
    }
    if (victory) {
      // ProcessBattleTurn sets the ending flag and return zone before the
      // victory script runs. The script may set a different return zone.
      if (b.encounter.script === 0x19) {
        hero.flags.set(3);
        hero.returnMap = 0x6d;
      }
      if (metal) {
        const share = required(metal[player]);
        increment(records, 0x48, 4, share);
        increment(records, 0x8c, 3, share);
      }
      // 021eefd0 counts a win only with a defeat entry. Fleeing enemies
      // still leave flagged quest records and can end the fight.
      if (b.round.defeated.length) {
        increment(records, 8, 3, 1, 99999);
        increment(records, 0x7a, 2);
      }
      if (grotto && boss) recordGrotto(hero, boss.kind, grotto.level);
      // Defeats are grouped by formation slot. Drops belong to the species
      // and the original records each one once (021f2a48).
      const recorded = new Set<number>();
      for (const d of b.round.defeated) {
        const event = bestiary(hero, d, recorded.has(d.monster) ? [] : drops);
        recorded.add(d.monster);
        if (event) events.push(event);
      }
    }
    const gains: { member: number; xp: number }[] = [];
    b.party.members.forEach((m, i) => {
      if (m.seat !== seat) return;
      const partyIndex = hero.order.indexOf(guest ? 0 : m.id),
        member = hero.party(partyIndex);
      const a = required(b.round.actors[i]);
      member.tactic = m.tactic;
      member.backRow = m.backRow;
      member.remainingSkillPoints = m.remainingSkillPoints;
      member.seedBonuses.set(m.seed, m.job * 12);
      // Manuals grant skills while held. The original copies the refreshed
      // skills back even if this member did not use a command.
      const learned = new Set(m.learned);
      for (let skill = 0; skill < 287; skill++) member.skills.set(skill, learned.has(skill));
      if (member.equipment.some((id, j) => id !== required(m.equipment[j]).item)) {
        member.equipment.set(m.equipment.slice(0, member.equipment.length).map((row) => row.item));
        refreshStats(member, rules.hero);
      }
      member.setStat("hp", a.hp);
      member.setStat("mp", a.mp);
      member.status.bytes[0] = (m.status & ~7) | (a.status & 7);
      if (defeat && a.status & 1) {
        // RevivePartyMember clears all conditions except a curse.
        member.status.bytes[0] = a.status & 4;
        member.setStat("hp", a.maxHp);
        member.setStat("mp", a.maxMp);
      }
      hero.held(partyIndex).set(a.held);
      if (victory && !m.npc && (seat || !grotto?.offerExperience))
        gains.push({ member: required(hero.order[partyIndex]), xp: required(awards[i]) });
    });
    // The result panel gives XP to all members before handling levels and
    // allocations one member at a time. Both passes use member ID order.
    const levels = gains
      .sort((a, b) => a.member - b.member)
      .map(({ member, xp }) => {
        const [experience, ...changes] = gainExperience(hero, rules.hero, member, xp);
        events.push(required(experience));
        return { member, changes };
      });
    const selections = spending?.choices.filter((choice) => choice.seat === seat) ?? [];
    for (const { member, changes } of levels) {
      events.push(...changes);
      if (changes[0]?.kind !== "level") continue;
      const choices = selections.filter((choice) => choice.member === member);
      if (!choices.length) continue;
      const result = allocate(hero, rules.hero, rules.vocations, member, choices);
      if (result[0]?.kind !== "allocated") throw Error("Invalid skill allocation");
      events.push(...result);
      spent += choices.length;
      titles(rules.skillTitles);
    }
    for (const steal of b.party.steals) {
      if (seat !== required(b.party.members.find((m) => m.id === steal.member)).seat) continue;
      const item = required(rules.hero.items.get(steal.item));
      if (steal.held) {
        // Already in the actor's slots, possibly used on a later turn.
        recordObtained(hero, item);
        events.push({
          kind: "received",
          item: item.id,
          count: 1,
          recipient: guest ? 0 : steal.member,
        });
      } else events.push(...giveItem(hero, item, 1));
    }
    if (victory) {
      payout.gold = goldShare(b, seat);
      hero.gold = Math.min(9999999, hero.gold + payout.gold);
      if (!seat && b.round.stealQuest && b.round.stolenItem)
        events.push(...giveItem(hero, required(rules.hero.items.get(b.round.stolenItem)), 1));
      if (eligibleForDrops(b, seat))
        for (const d of drops) {
          const delivery = receive(hero, required(rules.hero.items.get(d.item)), d.thief, local);
          events.push(...delivery);
          for (const e of delivery)
            if (e.kind === "received") payout.items.push({ ...d, recipient: e.recipient });
        }
      // UpdateBattleEndQuestPhase handles quest theft above the wireless
      // guest check. Only the host then runs scripts on the shared generator.
      const quest = guest
        ? []
        : credit(
            hero,
            { ...b.round, publicSeed: treasure.publicSeed, ...(visit && { grotto: visit }) },
            run,
            rules.hero.items,
          );
      for (const event of quest) {
        if (event.kind !== "questRoll") continue;
        treasure.publicSeed = event.seed;
        treasure.publicRolls.push(event.seed);
      }
      events.push(...quest);
      titles(rules.battleTitles, grotto ? (boss?.kind === "regular" ? 1 : 2) : undefined);
    }
    // Give the field its destination without changing the saved church or reusing quick-save coordinates.
    const override = b.encounter.script !== null && b.encounter.defeatMap;
    const returnMap = defeat ? override || hero.returnMap : null;
    return { hero, events, payout, gold: hero.gold - source.gold, returnMap };
  });
  if (spending && spent !== spending.choices.length) throw Error("Unclaimed skill allocation");
  return { result: b.result, participants, ...treasure };
}
