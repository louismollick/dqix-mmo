import { expect } from "bun:test";
import type { BattlePrompt, Command } from "@dqix/wire/battle";
import type { RewardAction } from "@dqix/wire/room";
import type { Battle } from "@dqix/world/battle/battle";
import { fieldRoll } from "@dqix/world/battle/encounter";
import { earned } from "@dqix/world/collection";
import type { previewRewards } from "@dqix/world/fights";
import type { Hero } from "@dqix/world/hero";
import { learnSkills } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import { refreshStats } from "@dqix/world/stats";
import type { World } from "../../src/next/load.ts";
import type { VictoryBoundary } from "./sea.ts";

type Allocation = Extract<RewardAction, { kind: "allocate" }>;
export type VictoryOrders = { wait: number; turns: Command[][]; skills: Allocation[] };
type Rewards = ReturnType<typeof previewRewards>["result"];

export function victoryLedger(
  world: World,
  expected: Hero,
  { victory, levels, skills, allocations, previousItems, seventh }: VictoryBoundary,
) {
  // Two of the creation histories learned the movie's new skill earlier.
  const additions = skills.flatMap(([, id, bits]) => {
    const prior = expected.party(expected.order.indexOf(id)).skills;
    return bits.filter((skill) => !prior.has(skill)).map((skill) => ({ member: id, skill }));
  });
  const pending: Allocation[] = [];
  const mp: number[] = [];
  const prices = new Map<number, number>();
  return {
    victory,
    previousItems,
    command(prompt: BattlePrompt, commands: Command[]) {
      if (!mp.length) for (const i of expected.order.keys()) mp.push(expected.party(i).stat("mp"));
      prices.clear();
      for (const c of commands) {
        if (c.kind !== "spell" && c.kind !== "ability") continue;
        const m = required(prompt.members.find((m) => m.id === c.member));
        const move = required([...m.spells, ...m.abilities].find((move) => move.id === c.id));
        expect(move.disabled).toBeUndefined();
        prices.set(c.id, move.mp ?? 0);
      }
    },
    recap(b: Battle) {
      // An earlier hit may end the round before a selected move executes.
      for (const e of b.events) {
        for (const actor of e.actors) {
          const i = expected.order.indexOf(actor.id);
          if (i >= 0) mp[i] = required(mp[i]) - (prices.get(e.action) ?? 0);
        }
        // An MP drain follows the hit. A defending ally can take it
        // in place of the intended target.
        for (const target of e.targets) {
          const i = expected.order.indexOf(target.recipient);
          if (i < 0) continue;
          for (const extra of target.extra)
            if (extra.effect === 0x800) mp[i] = required(mp[i]) - extra.amount;
        }
      }
      expect(b.round.actors.slice(0, 4).map((a) => a.mp)).toEqual(mp);
      return required(mp[0]);
    },
    spend(action: Allocation, member: number) {
      expect(action.member).toBe(member);
      pending.push(action);
    },
    preview(b: Battle, result: Rewards) {
      const d = required(b.round.defeated[0]);
      const slots = world.battle.drops(d.monster, b.encounter.overrides).filter((s) => s.rate > 0);
      expect(slots).toHaveLength(1);
      const { slot, item, rate } = required(slots[0]);
      expect([slot, rate]).toEqual([1, 1]);
      // The movie records defeat and discovery on separate frames.
      expect(victory.movieBestiary.map(([, index, delta]) => [index, delta])).toEqual([
        [d.listEntry - 1, 1],
        [d.listEntry - 1, 1 << 11],
      ]);
      const { seed } = fieldRoll(b.encounter.seeds.field, rate);
      expect([result.seed, result.rolls, result.publicRolls]).toEqual([seed, [seed], []]);
      expect(victory.drops.map((drop) => [drop.item, drop.count])).toEqual([[item, 1]]);
      expect(required(result.participants[0]).payout.items).toEqual([
        { item, monster: d.monster, slot, recipient: seventh ? 0 : "bag", thief: null },
      ]);
    },
    confirm({ events }: Rewards["participants"][number]) {
      expect(
        events
          .filter((e) => e.kind === "level")
          .map((e) => [
            e.member,
            expected.party(expected.order.indexOf(e.member)).vocation,
            e.level,
            e.points,
          ]),
      ).toEqual(
        levels.map(([, id, vocation, level]) => [id, vocation, level, allocations.includes(id) ? 4 : 0]),
      );
      expect(events.filter((e) => e.kind === "learnedSpell")).toHaveLength(0);
      expect(pending.map((a) => a.member)).toEqual(allocations);
      const learned = [];
      for (const { member, choices } of pending.splice(0)) {
        const m = expected.party(expected.order.indexOf(member));
        expect(m.remainingSkillPoints).toBe(4);
        for (const { tree, points } of choices) {
          m.remainingSkillPoints -= points;
          m.skillPoints[tree] = required(m.skillPoints[tree]) + points;
        }
        expect(m.remainingSkillPoints).toBe(0);
        for (const skill of learnSkills(m, world.battle.hero)) learned.push({ member, skill });
        refreshStats(m, world.battle.hero);
      }
      expect(learned).toEqual(additions);
      expect(events.filter((e) => e.kind === "learnedSkill")).toEqual(
        additions.map((s) => ({ kind: "learnedSkill", ...s })),
      );
      expect(events.filter((e) => e.kind === "accolade")).toHaveLength(additions.length);
      for (const e of events)
        if (e.kind === "accolade") {
          expect(earned(expected).has(e.id)).toBeFalse();
          earned(expected).set(e.id);
          const counts = Buffer.from(expected.records.buffer, expected.records.byteOffset);
          counts.writeUInt16LE(counts.readUInt16LE(0x4c) + 1, 0x4c);
        }
    },
  };
}
