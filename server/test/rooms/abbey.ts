import { expect } from "bun:test";
import type { BattlePrompt, Command } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import type { Battle } from "@dqix/world/battle/battle";
import type { Hero } from "@dqix/world/hero";
import { addStack, removeStack } from "@dqix/world/items";
import { learnSkills } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import { refreshStats } from "@dqix/world/stats";
import { vocations } from "@dqix/world/vocations";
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
export type Training = {
  routes: Record<
    number,
    (
      | Walk
      | "save"
      | "close"
      | "leave"
      | { prepare: Prepare[] }
      | { member: number; job: number }
      | { zoom: number }
      | { evacuate: number }
      | { buy: number; count: number; recipient?: "bag" }
      | { defend: number[] }
    )[]
  >;
  slime: number;
  medley: number;
  weapon: number;
  focus: number;
  slash: number;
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
  training: Training;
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
  const { hunt, training } = ref;
  const wins = ref.wins.slice();
  let tactic: Tactic = "avoid",
    credited = 0,
    slimes = 0,
    medleys = 0;
  let guards: number[] = [];
  let handedIn27 = false;
  const trainingJobs = [4, 5];
  const previousCaps = new Map<number, [number, number]>();
  let weaponChange = false;
  const single = required(wins[3]);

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
    training,
    defend(members: number[]) {
      guards = members;
    },
    trainingTurn(p: BattlePrompt, b: Battle, members: readonly number[], round: number, map: number) {
      const field = map === 20001;
      if (!field && map !== 7904) return;
      const name = world.enemies(p.language, field ? training.slime : training.medley, 0).name;
      const enemy = p.enemies.find((e) => e.name === name || e.name.startsWith(`${name} `));
      if (!enemy) return;
      const target = enemy.id;
      const tension = required(b.round.actors[expected.order.indexOf(3)]).tension;
      const fighter = required(p.members.find((m) => m.id === 3));
      if (field && tension === 4 && !fighter.setup?.weapon) {
        expect(fighter.setup?.weapons).toContain(training.weapon);
        expect(slimes).toBe(0);
        weaponChange = true;
        return { type: "changeWeapon" as const, member: 3, item: training.weapon };
      }
      const commands = members.map((member): Command => {
        const m = required(p.members.find((v) => v.id === member));
        const can = (id: number) => m.abilities.some((a) => a.id === id && !a.disabled);
        if (field) {
          if (member !== 3) return { kind: "defend", member };
          const id = tension === 4 ? training.slash : training.focus;
          expect(can(id)).toBeTrue();
          return { kind: "ability", member, id, ...(tension === 4 && { target }) };
        }
        if (guards[round] === member) return { kind: "defend", member };
        if (can(hunt.slash)) return { kind: "ability", id: hunt.slash, member, target };
        return { kind: "attack", member, target };
      });
      return { type: "submitTurn" as const, commands };
    },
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
              // Psyche Up reports the tension increase, not lost HP.
              if (event.action !== training.focus) g.hp -= hit.amount;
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
      // The third movie group also has a second species. For a lone
      // slime compare the award against the movie's first lone slime.
      const extra = map === 20001 && slimes === 2;
      if (extra) {
        expect(win.bestiary).toEqual([...single.bestiary, [3, 1]]);
        expect([win.gold, win.xp]).toEqual([12, [2, 2, 2, 2]]);
      }
      const reward = extra ? single : win;
      expect([map, r.gold, xp, r.defeated.map((d) => [d.listEntry - 1, d.count])]).toEqual([
        win.map,
        reward.gold,
        reward.xp,
        reward.bestiary,
      ]);
      if (map === 7904) {
        guards = [];
        const kills = r.kills.filter((k) => k.attacker < 4);
        expect(kills).toHaveLength(1);
        const kill = required(kills[0]);
        expect(kill.monster).toBe(training.medley);
        expect([1, hunt.slash]).toContain(kill.action);
        for (const k of r.kills)
          if (k !== kill) expect([k.monster, k.action]).toEqual([training.medley, 225]);
        expect(slimes).toBe(3);
        medleys++;
        return;
      }
      expect(r.kills).toHaveLength(1);
      const kill = required(r.kills[0]);
      if (map === 20001) {
        expect([kill.monster, kill.attacker, kill.action, kill.attackerStanceAndTension >>> 4]).toEqual([
          training.slime,
          3,
          training.slash,
          4,
        ]);
        if (!slimes) {
          expect(weaponChange).toBeTrue();
          this.prepare({ kind: "equip", member: 3, item: training.weapon, slot: "weapon" });
          weaponChange = false;
        }
        expect(expected.questState[14]).toBe(slimes);
        let frame = required(quests[0])[0];
        expect(frame).toBeGreaterThan(win.start);
        while (quests.length && required(quests[0])[0] < win.end) {
          frame = required(quests[0])[0];
          write();
        }
        expect(expected.questState[14]).toBe(++slimes);
        expect(expected.questState[5]).toBe(slimes === 3 ? 204 : 12);
        return frame;
      }
      expect(kill.monster).toBe(hunt.monster);
      if (win === ref.wins[0]) {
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
      // This party still needs to learn the tension skill. Revisit
      // the previous job and restore the remembered outfit from stock.
      if (handedIn27) expect([member, job]).toEqual([3, required(trainingJobs.shift())]);
      else {
        const [, id, , to] = required(jobs.shift());
        expect([member, job]).toEqual([id, to]);
      }
      const m = expected.party(expected.order.indexOf(member));
      expect(m.vocation).not.toBe(job);
      if (member === 3) previousCaps.set(m.vocation, [m.stat("maxHp"), m.stat("maxMp")]);
      expect([m.levels[job], m.xp[job]]).toEqual(handedIn27 && job === 4 ? [12, 3072] : [1, 0]);
      const start = (m.vocation - 1) * world.abbey.slots.length;
      for (const [i, slot] of world.abbey.slots.entries()) {
        const piece = required(m.equipment[slot]);
        m.vocationEquipment[start + i] = piece;
        if (piece > 0) expect(addStack(expected, required(world.room.items.get(piece)), 1)).toBe(1);
        m.equipment[slot] = -1;
      }
      if (handedIn27) {
        const next = (job - 1) * world.abbey.slots.length;
        for (const [i, slot] of world.abbey.slots.entries()) {
          const piece = required(m.vocationEquipment[next + i]);
          if (piece <= 0) continue;
          expect(removeStack(expected, required(world.room.items.get(piece)), 1)).toBe(1);
          m.equipment[slot] = piece;
        }
      }
      const head = required(m.equipment[0]);
      new DataView(m.appearance.buffer, m.appearance.byteOffset).setInt16(
        22,
        head > 0 ? 14000 + (head % 1000) : -1,
        true,
      );
      m.vocation = job;
      m.takenVocations.set(job);
      if (member === 0) for (const i of counts.keys()) counts[i] = required(counts[i]) + 1;
    },
    refill(member: number) {
      const m = expected.party(expected.order.indexOf(member));
      refreshStats(m, world.battle.hero);
      const hp = m.stat("maxHp"),
        mp = m.stat("maxMp");
      if (handedIn27) expect([hp, mp]).toEqual(required(previousCaps.get(m.vocation)));
      else {
        const [vital, ...row] = required(vitals.shift());
        expect([member, hp, mp]).toEqual(row);
        if (this.hunting && member === 0) {
          expect(quests[0]?.[0]).toBe(vital);
          write();
        }
      }
      m.setStat("hp", hp);
      m.setStat("mp", mp);
      return mp;
    },
    checkJobs(h: Hero) {
      expect(vocations(h, world.abbey)).toEqual(
        quests.length ? [1, 2, 3, 4, 5, 6, 8] : [1, 2, 3, 4, 5, 6, 7, 8],
      );
    },
    progress() {
      // Progress clears the chapter counter but preserves the career total.
      counts[1] = 0;
    },
    check(h: Hero) {
      expect(h.records[0x47]).toBe(tally);
      if (this.hunting) {
        expect(h.questStage(25)).toBe(quests.length ? 2 : 3);
        expect(h.questStage(27)).toBe(handedIn27 ? 3 : 2);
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
        const id = handedIn27 ? 25 : 27;
        handedIn27 = true;
        if (id === 25) expect([slimes, medleys]).toEqual([3, 2]);
        expect(expected.acceptedQuests.has(id)).toBeTrue();
        expected.questRecords[id] = stamp(tick);
        tally++;
      }
      write(stages);
    },
    finish() {
      expect(credited).toBe(2);
      expect([slimes, medleys, weaponChange]).toEqual([3, 2, false]);

      expect(turn).toBeUndefined();
      for (const pending of [jobs, vitals, quests, wins, trainingJobs]) expect(pending).toHaveLength(0);
    },
  };
}
