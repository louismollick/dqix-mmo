import { expect } from "bun:test";
import type { BattlePrompt, Command } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import type { Battle } from "@dqix/world/battle/battle";
import type { Hero } from "@dqix/world/hero";
import { addStack, removeStack } from "@dqix/world/items";
import { learnSkills } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import { refreshStats } from "@dqix/world/stats";
import type { World } from "../../src/next/load.ts";
import type { Walk } from "./chapter-three.ts";

type Tactic = "train" | "guard" | "ward" | "pair" | "avoid";
type Prepare =
  | Extract<MenuRequest["action"], { kind: "equip" | "allocate" }>
  | { kind: "cast"; member: number; action: number; target: number }
  | { kind: "use"; from: { member: number; item: number; index: number }; target: number };
export type Hunt = {
  routes: Record<number, (Walk | "chest" | "save" | { prepare: Prepare[] } | { tactic: Tactic })[]>;
  back: (Walk | "evac" | "save" | "close" | { zoom: number } | { member: number; job: number })[];
  monster: number;
  slash: number;
  ward: number;
  flag: number;
};
export type HuntWin = {
  start: number;
  end: number;
  map: number;
  gold: number;
  xp: number[];
  bestiary: [number, number][];
};

export type AbbeyChanges = {
  hunt: Hunt;
  wins: HuntWin[];
  movieVocations: [frame: number, member: number, from: number, to: number][];
  movieVitals: [frame: number, member: number, hp: number, mp: number][];
  movieQuests: [frame: number, writes: [number, number][]][];
};

export function abbeyChanges(world: World, expected: Hero, ref: AbbeyChanges) {
  const jobs = ref.movieVocations.slice();
  const vitals = ref.movieVitals.slice();
  const quests = ref.movieQuests.slice();
  const counters = (h: Hero) => {
    const view = new DataView(h.records.buffer, h.records.byteOffset);
    return [view.getUint32(0x64, true) >>> 22, view.getUint32(0xc0, true) & 1023];
  };
  const counts = counters(expected);
  const { hunt } = ref;
  const wins = ref.wins.slice();
  let tactic: Tactic = "avoid",
    credited = 0;
  const gauges = () =>
    Array.from(expected.order.keys(), (i) => {
      const m = expected.party(i);
      return { hp: m.stat("hp"), mp: m.stat("mp") };
    });
  let turn: ReturnType<typeof gauges> | undefined;
  let tally = required(expected.records[0x47]);
  function stamp(tick: number) {
    const d = new Date(tick);
    return (
      (d.getUTCFullYear() - 2000) |
      ((d.getUTCMonth() + 1) << 7) |
      (d.getUTCDate() << 11) |
      (d.getUTCHours() << 16) |
      (d.getUTCMinutes() << 21)
    );
  }
  // Apply the original's packed writes. Dates come from this account's
  // request clock, which differs from the movie.
  function write(stages?: Uint8Array) {
    const [, writes] = required(quests.shift());
    for (const [offset, value] of writes) {
      if (offset < 102) required(stages)[offset] = value;
      else if (offset < 128) expected.acceptedQuests.bytes[offset - 102] = value;
      else if (offset < 288) expected.questState[offset - 128] = value;
      else expect(expected.questRecords[Math.floor((offset - 288) / 4)]).toBeGreaterThan(0);
    }
  }
  return {
    hunt,
    hunting: false,
    choose(next: Tactic) {
      tactic = next;
    },
    // Use the live menu. Once the target flees, retreat from the rest of
    // the group even if the party had planned a second turn.
    commands(p: BattlePrompt, members: readonly number[], round: number) {
      const name = world.enemies(p.language, hunt.monster, 0).name;
      const enemy = p.enemies.find((e) => e.name === name);
      if (!enemy || tactic === "avoid") return;
      return members.map((member): Command => {
        const target = enemy.id;
        const ability = (id: number): Command => {
          const m = required(p.members.find((m) => m.id === member));
          const move = required(m.abilities.find((a) => a.id === id && !a.disabled));
          if (id === hunt.ward) {
            expect(move.mp).toBe(5);
            return { kind: "ability", member, id };
          }
          return { kind: "ability", member, id, target };
        };
        if (tactic === "train" || tactic === "guard") {
          if (member === 0) return ability(hunt.slash);
          if (tactic === "guard" && member === 3) return { kind: "defend", member };
          return { kind: "attack", member, target };
        }
        if (member === 1) return ability(round === 0 ? hunt.ward : hunt.slash);
        if (!round && member === 0) return ability(hunt.slash);
        if (!round && member === 2 && tactic === "ward") return { kind: "attack", member, target };
        return { kind: "defend", member };
      });
    },
    // A successful escape can repeat the previous recap. Charge only
    // executed abilities and carry every hit through to settlement.
    recap(b: Battle) {
      const party = turn ?? gauges();
      if (b.result?.outcome !== "escaped") {
        for (const [i, g] of party.entries()) expect(b.before?.[i]).toMatchObject(g);
        for (const event of b.events) {
          for (const actor of event.actors) {
            if (event.action === hunt.ward && actor.id === 1)
              required(party[expected.order.indexOf(actor.id)]).mp -= 5;
          }
          for (const target of event.targets) {
            const g = party[expected.order.indexOf(target.recipient)];
            if (!g) continue;
            // Drain's extra result belongs to the enemy receiving the HP.
            for (const hit of target.results) {
              g.hp -= hit.amount;
              expect([hit.hp, hit.mp]).toEqual([g.hp, g.mp]);
            }
          }
        }
      }
      for (const [i, g] of party.entries()) expect(b.round.actors[i]).toMatchObject(g);
      turn = b.result ? undefined : party;
    },
    prepare(action: Extract<Prepare, { kind: "equip" | "allocate" }>) {
      const m = expected.party(expected.order.indexOf(action.member));
      if (action.kind === "equip") {
        const piece = required(world.room.items.get(action.item)),
          slot = required(piece.gear).slot;
        expect(m.equipment[slot]).toBe(-1);
        expect(removeStack(expected, piece, 1)).toBe(1);
        m.equipment[slot] = action.item;
        if (slot === 0)
          new DataView(m.appearance.buffer, m.appearance.byteOffset).setInt16(
            22,
            14000 + (action.item % 1000),
            true,
          );
      } else {
        for (const { tree, points } of action.choices) {
          expect(m.remainingSkillPoints).toBeGreaterThanOrEqual(points);
          m.remainingSkillPoints -= points;
          m.skillPoints[tree] = required(m.skillPoints[tree]) + points;
        }
        learnSkills(m, world.battle.hero);
      }
      refreshStats(m, world.battle.hero);
    },
    chest(water: number) {
      expect(expected.flags.has(hunt.flag)).toBeFalse();
      expected.flags.set(hunt.flag);
      const hand = expected.held(0),
        i = hand.indexOf(-1);
      expect(i).toBeGreaterThanOrEqual(0);
      hand[i] = water;
    },
    award(map: number, b: Battle, xp: number[]) {
      const r = b.round;
      if (!r.gold) {
        expect([r.experience, r.defeated]).toEqual([0, []]);
        return;
      }
      const win = required(wins.shift());
      expect([map, r.gold, xp, r.defeated.map((d) => [d.listEntry - 1, d.count])]).toEqual([
        win.map,
        win.gold,
        win.xp,
        win.bestiary,
      ]);
      expect(r.kills).toHaveLength(1);
      const kill = required(r.kills[0]);
      expect(kill.monster).toBe(hunt.monster);
      if (wins.length === 2) {
        expect(kill.attackerStatus & 0x10000).toBe(0);
        return;
      }
      // The quest tests the killer's active modifier at the instant of
      // death. Its final increment and ready bit settle together here.
      expect([
        kill.attacker,
        kill.action,
        kill.attackerStatus & 0x10000,
        (kill.attackerBuffs >>> 18) & 7,
      ]).toEqual([1, hunt.slash, 0x10000, 1]);
      while (quests.length && required(quests[0])[0] < win.end) {
        expect(required(quests[0])[0]).toBeGreaterThan(win.start);
        write();
      }
      expect(expected.questState[30]).toBe(++credited);
    },
    // Match by member ID. These recruits arrive in different jobs from the
    // movie and must remember and return their own outfits.
    change(member: number, job: number) {
      const [, id, , to] = required(jobs.shift());
      expect([member, job]).toEqual([id, to]);
      const m = expected.party(expected.order.indexOf(id));
      expect(m.vocation).not.toBe(job);
      expect([m.levels[job], m.xp[job]]).toEqual([1, 0]);
      const start = (m.vocation - 1) * world.abbey.slots.length;
      for (const [i, slot] of world.abbey.slots.entries()) {
        const piece = required(m.equipment[slot]);
        m.vocationEquipment[start + i] = piece;
        if (piece > 0) expect(addStack(expected, required(world.room.items.get(piece)), 1)).toBe(1);
        m.equipment[slot] = -1;
      }
      // The alternate helmet graphic also clears.
      new DataView(m.appearance.buffer, m.appearance.byteOffset).setInt16(22, -1, true);
      m.vocation = job;
      m.takenVocations.set(job);
      if (id === 0) for (const i of counts.keys()) counts[i] = required(counts[i]) + 1;
    },
    refill(member: number) {
      const [vital, id, hp, mp] = required(vitals.shift());
      expect(member).toBe(id);
      const m = expected.party(expected.order.indexOf(id));
      refreshStats(m, world.battle.hero);
      expect([m.stat("maxHp"), m.stat("maxMp")]).toEqual([hp, mp]);
      if (this.hunting && member === 0) {
        expect(quests[0]?.[0]).toBe(vital);
        write();
      }
      m.setStat("hp", hp);
      m.setStat("mp", mp);
      return mp;
    },
    check(h: Hero) {
      expect(h.records[0x47]).toBe(tally);
      if (this.hunting) {
        expect(h.questStage(25)).toBe(2);
        expect(h.questStage(27)).toBe(quests.length ? 2 : 3);
      }
      expect(counters(h)).toEqual(counts);
    },
    // The movie packs stages, accepted bits, live slots, then dates.
    // The offer writes only its date, using this account's request clock.
    accept(id: number, tick: number) {
      const [, writes] = required(quests[0]);
      const at = 288 + 4 * id;
      expect(writes.map(([offset]) => offset)).toEqual([at, at + 1, at + 2, at + 3]);
      expect(expected.questStage(id)).toBe(1);
      expect(expected.questRecords[id]).toBe(0);
      expected.questRecords[id] = stamp(tick);
    },
    advance(frame: number, stages: Uint8Array, tick: number) {
      if (quests[0]?.[0] !== frame) return;
      if (this.hunting) {
        expect(credited).toBe(2);
        expect(expected.acceptedQuests.has(27)).toBeTrue();
        expected.questRecords[27] = stamp(tick);
        tally++;
      }
      write(stages);
    },
    finish() {
      expect(credited).toBe(2);
      expect(turn).toBeUndefined();
      for (const pending of [jobs, vitals, quests, wins]) expect(pending).toHaveLength(0);
    },
  };
}
