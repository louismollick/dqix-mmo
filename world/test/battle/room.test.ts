import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom, view } from "@dqix/rom/rom";
import { arena, B, member, object, S, U } from "../../src/battle/arena.ts";
import {
  advance,
  type Battle,
  choose,
  configure,
  flee,
  joint,
  resolve,
  start,
  suspend,
  wait,
} from "../../src/battle/battle.ts";
import { readTurn } from "../../src/battle/events.ts";
import { credit } from "../../src/battle/quests.ts";
import { restore, snapshot } from "../../src/battle/record.ts";
import { eligibleForDrops, experience, loot, settle } from "../../src/battle/rewards.ts";
import { rules } from "../../src/battle/tables.ts";
import { type Encounter, required } from "../../src/battle/types.ts";
import { Hero } from "../../src/hero.ts";
import { giveItem, itemCount } from "../../src/items.ts";
import { battleQuests, scriptRoll } from "../../src/script.ts";
import { levelEntry } from "../../src/stats.ts";
import { coupOrder, recorded } from "./panel.ts";
import { next, probe, recordedEvents } from "./probe.ts";

const dir = process.env.DQIX_BATTLE_TRIAL;
function drain(b: Battle) {
  for (const event of b.events) {
    expect(wait(b)).toEqual({ kind: "action", event });
    b = advance(b);
  }
  expect(wait(b).kind).not.toBe("action");
  return b;
}
const noQuests = () => {};
if (!dir) test.skip("battle room recordings", () => {});
else {
  const rom = read(process.env.DQIX_ROM ?? "");
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)), true);
  const game = new Rom((i, n) => rom.subarray(i, i + n));
  const lib = rules(
    game,
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  function begin(
    name: string,
    changes: Partial<Encounter> = {},
    seats?: number,
    prepare?: (heroes: Hero[]) => void,
  ) {
    const { input }: { input: { heroes: string[]; encounter: Encounter } } = JSON.parse(
      read(`${dir}/${name}.json`, "utf8"),
    );
    const heroes = input.heroes.slice(0, seats).map((s) => Hero.read(Buffer.from(s, "hex")));
    prepare?.(heroes);
    return { b: start(lib, heroes, { ...input.encounter, ...changes }, p.attach), heroes };
  }
  test("coin awards stay with each attacker through restore and victory", () => {
    const load = (name: string) => JSON.parse(read(`${dir}/../battle-coins-2/${name}.json`, "utf8"));
    const inputs: { active: number[]; seed: string; gold: number[]; lead: number; ability: number }[] =
      load("inputs");
    const observed: { member: number; amount: number; credit: number }[][] = load("observed");
    expect(inputs.length).toBe(6);
    expect(Math.max(...observed.flat().map((award) => award.amount))).toBe(100);
    for (const [i, { active, seed, gold, lead, ability }] of inputs.entries()) {
      const { b, heroes } = begin(
        "guest",
        { lead, groups: [{ monster: lead, count: 1 }], owner: 1 },
        4,
        (hs) => {
          for (const [seat, h] of hs.entries()) h.gold = required(gold[seat]);
        },
      );
      b.round.battleSeed = seed;
      let fight = b;
      for (const id of active) {
        required(b.party.members[id]).abilities.unshift({ id: ability, usable: true });
        fight = choose(lib, fight, id, { kind: "ability", member: id, id: ability, target: 192 });
      }
      const absent = [0, 1, 2, 3].filter((seat) => !active.includes(seat));
      fight = resolve(lib, suspend(fight, absent), p.attach);
      const expected = gold.slice();
      for (const { member, amount, credit } of required(observed[i])) {
        expect(readTurn(p.mem).coins.get(member)).toBe(amount);
        expected[member] = required(gold[member]) + credit;
      }
      expect(fight.party.wallets).toEqual(expected);
      expect(fight.result).toBeNull();
      fight = drain(JSON.parse(JSON.stringify(fight)));
      for (const seat of [0, 1, 2, 3])
        fight = choose(lib, fight, seat, { kind: "attack", member: seat, target: 192 });
      fight = drain(resolve(lib, fight, p.attach));
      expect(fight.result?.outcome).toBe("victory");
      const reward = Math.trunc(Math.fround(fight.round.gold * fight.round.goldMultiplier));
      const { participants } = settle(lib, fight, heroes, noQuests);
      expect(participants.map(({ hero }) => Hero.read(hero.seal()).gold)).toEqual(
        expected.map((balance) => Math.min(9999999, balance + reward)),
      );
    }
  });
  type RewardFight = {
    hero: string;
    enc: Encounter;
    commands: Battle["choices"][];
    lineup: number;
    camera: number[];
    choices: NonNullable<Parameters<typeof settle>[4]>["choices"];
  };
  type RewardObservation = {
    records: number[];
  } & (
    | { monsters: number[]; xp: number[]; gold: number; quest: number[] }
    | {
        mixed: {
          entries: number;
          kills: number[];
          totalXp: number;
          totalGold: number;
          drops: ReturnType<typeof loot>["drops"];
          seed: number;
          xp: number[];
        };
      }
  );
  const rewards = (name: string) => JSON.parse(read(`${dir}/../battle-rewards-1/${name}.json`, "utf8"));
  const fights: RewardFight[] = rewards("inputs");
  const observations: RewardObservation[] = rewards("observed");
  const quests = battleQuests((n) => view(game.file(`data/scenario/quest_btl_${n}.stb`)));
  for (const [i, name] of [
    "a drop counts once when two groups share a species",
    "all enemies flee without awarding a victory",
    "fleeing and defeated enemies in the same victory",
  ].entries()) {
    test(name, () => {
      const input = required(fights[i]);
      const reference = required(observations[i]);
      const hero = Hero.read(Buffer.from(input.hero, "base64"));
      let fight = start(lib, [hero], input.enc, p.attach);
      for (let j = 0; j < input.lineup; j++) fight.round.publicSeed = next(fight.round.publicSeed);
      for (const [j, commands] of input.commands.entries()) {
        for (const cmd of commands) fight = recorded(lib, fight, 0, cmd);
        fight = drain(resolve(lib, fight, p.attach));
        for (let n = required(input.camera[j]); n > 0; n--)
          fight.round.battleSeed = next(fight.round.battleSeed);
        fight = JSON.parse(JSON.stringify(fight));
      }
      expect(fight.result?.outcome).toBe("victory");
      const result = settle(lib, fight, [hero], quests, { month: 1, day: 1, choices: input.choices });
      const participant = required(result.participants[0]);
      const saved = Hero.read(participant.hero.seal());
      // The field clock advances while messages are open in the native walk.
      const counters = (bytes: number[]) =>
        "mixed" in reference ? bytes : bytes.filter((_, n) => n >= 4 && (n < 0x68 || n >= 0x6c));
      expect(
        Bun.deepEquals(counters(Array.from(saved.records.subarray(60))), counters(reference.records)),
        "battle counters",
      ).toBeTrue();
      if ("mixed" in reference) {
        const { mixed } = reference;
        expect(fight.round.defeated.length).toBe(mixed.entries);
        expect(fight.round.kills.map((k) => k.flags)).toEqual(mixed.kills);
        expect(fight.round.experience).toBe(mixed.totalXp);
        expect(fight.round.gold).toBe(mixed.totalGold);
        expect(saved.gold).toBe(Math.min(9999999, hero.gold + mixed.totalGold));
        expect(result.drops).toEqual(mixed.drops);
        expect(result.seed).toBe(mixed.seed);
        expect(participant.events.filter((e) => e.kind === "experience").map((e) => e.xp)).toEqual(mixed.xp);
      } else {
        expect(Bun.deepEquals(Array.from(saved.monsters), reference.monsters), "bestiary").toBeTrue();
        expect(Bun.deepEquals(Array.from(saved.questState), reference.quest), "quest state").toBeTrue();
        expect(saved.gold).toBe(reference.gold);
        for (const [j, xp] of reference.xp.entries()) {
          const member = saved.party(j);
          expect(member.xp[member.vocation]).toBe(xp);
        }
        if (i === 1) {
          expect(fight.round.defeated).toHaveLength(0);
          expect(fight.round.kills.map((k) => k.flags)).toEqual([2]);
          expect([fight.round.experience, fight.round.gold]).toEqual([0, 0]);
          expect(result.drops).toHaveLength(0);
        }
      }
    });
  }
  test("settlement refuses changes in any seat before paying the party", () => {
    for (const name of ["guard", "guest"]) {
      const { b, heroes } = begin(name);
      const cards = heroes.map((h) => h.seal());
      for (const outcome of ["escaped", "defeat", "victory"] as const) {
        b.result = { outcome, turns: 1, script: null, lead: b.encounter.lead };
        const restored: Battle = JSON.parse(JSON.stringify(b));
        expect(
          settle(
            lib,
            restored,
            cards.map((h) => Hero.read(h)),
            noQuests,
          ).participants.length,
        ).toBe(heroes.length);
        for (const seat of heroes.keys()) {
          for (const change of [
            (h: Hero) => h.gold++,
            (h: Hero) => h.party(0).setStat("hp", h.party(0).stat("hp") + 1),
            (h: Hero) => h.flags.set(3, !h.flags.has(3)),
          ]) {
            const current = cards.map((h) => Hero.read(h));
            change(required(current[seat]));
            const before = current.map((h) => h.seal());
            expect(() => settle(lib, restored, current, noQuests)).toThrow("Hero changed during battle");
            expect(current.every((h, i) => !Buffer.compare(required(before[i]), h.seal()))).toBeTrue();
          }
        }
        if (heroes.length > 1)
          expect(() => settle(lib, restored, [...heroes].reverse(), noQuests)).toThrow(
            "Hero changed during battle",
          );
      }
    }
  });
  test("the ending battle sets the return point only on victory", () => {
    const { b, heroes } = begin("fin2", { script: 25 }, undefined, (hs) => {
      const h = required(hs[0]);
      h.flags.set(3, false);
      h.returnMap = 1;
    });
    const h = required(heroes[0]);
    for (const outcome of ["escaped", "defeat", "victory"] as const) {
      b.result = { script: 25, lead: b.encounter.lead, outcome, turns: 1 };
      const { hero } = required(settle(lib, b, heroes, noQuests).participants[0]);
      expect(hero.flags.has(3)).toBe(outcome === "victory");
      expect(hero.returnMap).toBe(outcome === "victory" ? 109 : 1);
    }
    expect(h.flags.has(3)).toBe(false);
    expect(h.returnMap).toBe(1);
  });
  test("Visit actors and rewards follow each Hero and the host's companions across formation changes", () => {
    for (const companion of [1, 2]) {
      const { b: source, heroes } = begin("guest");
      const host = required(heroes[0]),
        guest = required(heroes[1]);
      for (const [seat, h] of [host, guest].entries()) {
        const other = required(heroes[seat + 2]);
        h.replaceRoster(
          [],
          [
            { id: companion, member: other.party(0), held: other.held(0) },
            { id: 0, member: h.party(0), held: h.held(0) },
          ],
        );
        h.party(0).setStat("hp", 12 + seat);
        h.party(1).setStat("hp", 16 + seat);
      }
      const waiting = guest.party(0).record.slice();
      const seats = [host, guest];
      const visitor = companion === 1 ? 2 : 1;
      expect(lib.party([host]).members.map((m) => [m.id, m.hp])).toEqual([
        [companion, 12],
        [0, 16],
      ]);
      const fight = start(lib, seats, source.encounter, p.attach);
      expect(fight.party.members.map((m) => [m.id, m.hp])).toEqual([
        [0, 16],
        [companion, 12],
        [visitor, 17],
      ]);
      expect(fight.party.local).toEqual([0, companion]);
      const hostVote = choose(lib, fight, 0, { kind: "flee", member: 0 });
      expect(wait(hostVote)).toEqual({ kind: "choose", members: [visitor] });
      expect(suspend(hostVote, [1]).suspended).toEqual([visitor]);
      const guestVote = choose(lib, fight, 1, { kind: "flee", member: visitor });
      const missingHost = suspend(guestVote, [0]);
      expect(missingHost.owner).toBe(1);
      expect(missingHost.suspended).toEqual([0, companion]);
      const unanimous = choose(lib, hostVote, 1, { kind: "flee", member: visitor });
      expect(resolve(lib, JSON.parse(JSON.stringify(unanimous)), p.attach).fleeResult).not.toBe("split");
      expect(() => choose(lib, fight, 1, { kind: "defend", member: companion })).toThrow(
        "Unexpected command",
      );
      let round = choose(lib, fight, 0, { kind: "defend", member: companion });
      round = choose(lib, round, 0, { kind: "defend", member: 0 });
      round = choose(lib, round, 1, { kind: "defend", member: visitor });
      round = drain(resolve(lib, JSON.parse(JSON.stringify(round)), p.attach));
      expect(round.party.wallets).toEqual(seats.map((h) => h.gold));
      // Distinct damage and survival counts make a swap visible in both records.
      round.result = { outcome: "victory", turns: 3, script: null, lead: round.encounter.lead };
      round.round.turns = 3;
      round.alive = [1, 2, 0];
      expect(eligibleForDrops(round, 0)).toBeTrue();
      expect(eligibleForDrops(round, 1)).toBeFalse();
      round.alive = [1, 2, 3];
      round.round.experience = 12;
      round.round.experienceMultiplier = 1;
      round.party.wallets = [400, 500];
      round.round.gold = 0;
      for (const [i, hp] of [9, 8, 7].entries()) required(round.round.actors[i]).hp = hp;
      const shares = experience(lib, round);
      expect(shares.every((x) => x > 0)).toBeTrue();
      const { participants } = settle(lib, round, seats, noQuests);
      const a = required(participants[0]),
        b = required(participants[1]);
      expect(a.hero.gold).toBe(400);
      expect(b.hero.gold).toBe(500);
      expect(a.hero.party(1).stat("hp")).toBe(9);
      expect(a.hero.party(0).stat("hp")).toBe(8);
      expect(b.hero.party(1).stat("hp")).toBe(7);
      expect(b.hero.party(0).record).toEqual(waiting);
      expect(a.events.filter((e) => e.kind === "experience")).toEqual([
        { kind: "experience", member: 0, xp: required(shares[0]) },
        { kind: "experience", member: companion, xp: required(shares[1]) },
      ]);
      expect(b.events.filter((e) => e.kind === "experience")).toEqual([
        { kind: "experience", member: 0, xp: required(shares[2]) },
      ]);
    }
  });
  test("party order, actor identity and member data match each command seat", () => {
    for (const name of ["fin2", "guest", "ivor", "guard"]) {
      const { b } = begin(name);
      const z = arena(lib, b.party, b.encounter, p.attach);
      expect(z.mem.readUInt8(S + 0x34)).toBe(b.party.members.reduce((mask, m) => mask | (1 << m.id), 0));
      expect(p.mem.readUInt8(z.G + 0x5721)).toBe(b.party.members.length);
      expect(p.mem.readUInt8(z.G + 0x2a04 + 0xf7c)).toBe(b.party.local.length);
      expect(p.mem.readUInt16LE(z.G + 0x8018)).toBe(b.party.zone);
      expect(p.mem.readUInt8(z.enemyAt(z.allies) + 0x17c)).toBe(0);
      expect(p.mem.readUInt8(B + 0x81b0)).toBe(b.round.actors.length - z.allies);
      for (const [i, m] of b.party.members.entries()) {
        expect(p.mem.readUInt32LE(object(i) + 0x150)).toBe(member(i));
        if (b.party.wallets.length > 1 && i)
          expect(p.mem.readUInt32LE(B + 0x8e84 + i * 4)).toBe(required(b.party.wallets[i]));
        expect(Array.from(p.mem.subarray(member(i) + 0x910, member(i) + 0x919))).toEqual(m.learnedSpells);
        const q = U + 0x958 + 0x448 * m.id;
        const abilities = m.abilities.filter(({ id }) => {
          const a = z.moves.get(id);
          return a && p.mem.readUInt8(a + 9) & 8 && p.mem.readUInt8(a + 25) >> 4 === 1;
        });
        for (const [j, v] of abilities.entries())
          expect(!!(p.mem.readUInt8(q + 0x88 + (j >> 3)) & (1 << (j & 7)))).toBe(v.usable);
        const t = member(i);
        expect(p.mem.readUInt16LE(object(i) + 4)).toBe(m.id);
        expect(p.mem.readUInt32LE(t + 0x950)).toBe(m.job);
        expect(p.mem.readUInt16LE(t + 0x16c + 2 * m.job)).toBe(m.level);
        expect(p.mem.readUInt8(S + 0x34) & (1 << m.id)).toBe(1 << m.id);
        if (m.job)
          expect(Array.from(p.mem.subarray(t + 0x850 + 12 * m.job, t + 0x85c + 12 * m.job))).toEqual(m.seed);
      }
    }
  });
  test("a leader command flag reaches companions and stays out of other guest groups", () => {
    for (const name of ["fin2", "guest"]) {
      const { b } = begin(name);
      const z = arena(lib, b.party, b.encounter, p.attach);
      // ProcessCombatTurn distributes bit zero to the initiating member's group.
      z.mem[object(0) + 0x304] = 1;
      z.turn(b.party.members.map(({ id }) => ({ kind: "defend", member: id })));
      expect(b.party.members.map((_, i) => z.mem.readUInt8(object(i) + 0x304) & 1)).toEqual(
        name === "fin2" ? [1, 1, 1, 1] : [1, 0, 0, 0],
      );
    }
  });
  test("nonzero actor, group, kill and reward fields survive a JSON wait byte for byte", () => {
    const { b } = begin("guard");
    const z = arena(lib, b.party, b.encounter, p.attach);
    const m = z.mem;
    const ranges = [
      [required(z.stats[0]), 14],
      [required(z.stats[0]) + 16, 23],
      [required(z.stats[0]) + 40, 122],
      [z.enemyAt(1) + 0x17c, 9],
      [z.enemyAt(1) + 0x186, 8],
      [B + 0x5c60, 39],
      [B + 0x5c60 + 40, 24],
      [B + 0x81b0, 1],
      [B + 0x81b4, 11],
      [B + 0x81c0, 12],
      [B + 0x81fc, 8],
      [B + 0x8d5c, 20],
      [B + 0x8e04, 3],
      [B + 0x8e14, 1],
      [B + 0x8e1c, 8],
      [B + 0x8e28, 8],
      [B + 0x8e34, 4],
      [B + 0x8e3c, 8],
      [B + 0x8e4a, 6],
    ] as const;
    for (const [at, n] of ranges) for (let j = 0; j < n; j++) m[at + j] = (at + 13 * j) & 255;
    m[B + 0x8e07] = 1;
    m.writeUInt32LE(1, B + 0x8e30);
    m.writeFloatLE(0.75, B + 0x5c60 + 32);
    m.writeUInt16LE(0x4108, B + 0x8d66);
    const round = snapshot(z, 1);
    const copy = arena(lib, b.party, b.encounter, p.attach, true);
    restore(copy, JSON.parse(JSON.stringify(round)));
    for (const [at, n] of ranges)
      expect(copy.mem.subarray(at, at + n), at.toString(16)).toEqual(m.subarray(at, at + n));
  });
  const defend = { kind: "defend", member: 0 } as const;
  test("each seat controls its lineup before giving orders and Heroes stay manual", () => {
    const { b } = begin("guest");
    const back = { kind: "setLineup", member: 1, row: "back" } as const;
    expect(() => configure(b, 0, back)).toThrow();
    expect(() => configure(b, 1, { kind: "setTactics", member: 1, tactic: 0 })).toThrow();
    expect(() => configure(b, 0, { kind: "setTactics", member: 0, tactic: 0 })).toThrow();
    const hostReady = choose(lib, b, 0, defend);
    expect(() => configure(hostReady, 0, { ...back, member: 0 })).toThrow();
    const guest = configure(hostReady, 1, back);
    expect(guest.choices).toEqual([defend]);
    expect(guest.party.members.find((m) => m.id === 1)?.backRow).toBeTrue();
  });
  test("missing choices, dead actors and foreign seats never consume a turn", () => {
    const { b } = begin("guest");
    expect(() => resolve(lib, b, p.attach)).toThrow("Not ready");
    expect(() => flee(lib, b, p.attach)).toThrow("Unexpected flee");
    expect(() => choose(lib, b, 1, defend)).toThrow("Unexpected command");
    expect(() => choose(lib, b, 0, { member: 0, kind: "attack", target: 256 })).toThrow("Invalid target");
    expect(() => advance(b)).toThrow();
    expect(() => choose(lib, b, 0, { member: 0, kind: "attack", target: 0 })).toThrow("Invalid attack");
    for (const kind of ["ability", "spell"] as const)
      expect(() => choose(lib, b, 0, { member: 0, kind, id: -1, target: 192 })).toThrow();
    // Opening Items places all eight pieces of equipment after this full bag.
    const equipped = { member: 0, kind: "item", slot: 8, target: 0 } as const;
    expect(choose(lib, b, 0, equipped).choices).toEqual([equipped]);
    expect(choose(lib, b, 0, { ...equipped, slot: 15 }).choices).toHaveLength(1);
    for (const slot of [-1, 0.5, 16])
      expect(() => choose(lib, b, 0, { member: 0, kind: "item", slot, target: 0 })).toThrow();
    expect(() => suspend(begin("guest", { script: 1 }).b, [1])).toThrow();
    required(b.round.actors[2]).hp = 0;
    expect(wait(b)).toEqual({ kind: "choose", members: [0, 1, 3] });
    expect(() => choose(lib, b, 2, { ...defend, member: 2 })).toThrow();
    expect(wait(begin("ivor").b)).toEqual({ kind: "choose", members: [0] });
    expect(() => suspend(begin("guard").b, [0])).toThrow();
  });
  test("suspension skips only unsubmitted seats for a single round", () => {
    for (const n of [2, 3, 4]) {
      const { b } = begin("guest", {}, n);
      const submitted = choose(lib, b, 0, defend);
      expect(() => suspend(submitted, [0])).toThrow("Cannot suspend");
      expect(() =>
        suspend(
          submitted,
          b.party.members.map((m) => m.id),
        ),
      ).toThrow("Cannot suspend");
      expect(() => suspend(submitted, [...b.party.members.slice(1).map((m) => m.id), n])).toThrow(
        "Cannot suspend",
      );
      const pending = suspend(
        submitted,
        submitted.party.members.slice(1).map((m) => m.id),
      );
      expect(pending.choices).toEqual([defend]);
      expect(pending.suspended).toEqual(Array.from({ length: n - 1 }, (_, i) => i + 1));
      expect(() => suspend(pending, pending.suspended)).toThrow();
      expect(wait(pending)).toEqual({ kind: "choose", members: [] });
      const done = drain(resolve(lib, JSON.parse(JSON.stringify(pending)), p.attach));
      expect(p.mem.readUInt32LE(0xb0200)).toBe((1 << n) - 2);
      expect(done.events.some((e) => e.action === 3 && e.actors.some((a) => a.id === 0))).toBeTrue();
      expect(done.events.flatMap((e) => e.actors).some((a) => a.id > 0 && a.id < n)).toBeFalse();
      const rejoined = choose(lib, JSON.parse(JSON.stringify(done)), 1, { ...defend, member: 1 });
      expect(rejoined.choices).toEqual([{ ...defend, member: 1 }]);
      expect(done.party.wallets.length).toBe(n);
      expect(done.alive).toEqual(new Array(n).fill(1));
      expect(wait(done)).toEqual({ kind: "choose", members: b.party.members.map((m) => m.id) });
    }
  });
  test("Visit flee votes survive drops and reconnects, and only the owner records the roll", () => {
    type Vote = {
      encounter: Encounter;
      commands: Battle["choices"];
      absent: number[];
      foes: Pick<Battle["round"]["actors"][number], "hp" | "maxHp" | "durations">[];
      status?: number;
      seedBonus?: number[];
      records?: number[][];
    };
    type Outcome = {
      owner: number;
      code: number;
      turn?: number;
      battle?: string;
      events?: ReturnType<typeof recordedEvents>;
      stats?: string[];
      records?: number[][];
      attempts?: number;
    };
    const root = `${dir}/../battle-votes-1`;
    const inputs: Vote[] = JSON.parse(read(`${root}/inputs.json`, "utf8"));
    const results: Outcome[] = JSON.parse(read(`${root}/observed.json`, "utf8"));
    expect(inputs.length).toBe(12);
    expect(results.length).toBe(inputs.length);
    function play(input: Vote, reload: boolean) {
      const pause = (b: Battle): Battle => (reload ? JSON.parse(JSON.stringify(b)) : b);
      const { heroes } = begin("guest", {}, 3);
      for (const [seat, values] of input.records?.entries() ?? []) {
        const records = required(heroes[seat]).records.subarray(60);
        records.set(values.slice(0, 3), 0x34);
        records.set(values.slice(3, 6), 0x38);
        records.set(values.slice(6), 0x74);
      }
      let b = start(lib, heroes, input.encounter, p.attach);
      // The command phase begins after the encounter's HP and camera draws.
      b.round.publicSeed = input.encounter.seeds.public;
      for (const [i, foe] of input.foes.entries()) Object.assign(required(b.round.actors[i + 3]), foe);
      if (input.status !== undefined) {
        required(b.round.actors[2]).status = input.status;
        required(b.party.members[2]).seed = required(input.seedBonus);
      }
      for (const cmd of input.commands) b = pause(recorded(lib, b, cmd.member, cmd));
      if (input.absent.length) b = pause(suspend(b, input.absent));
      b = pause(resolve(lib, b, p.attach));
      while (wait(b).kind === "action") b = pause(advance(b));
      const outcome: Outcome = {
        owner: b.owner,
        code:
          b.fleeResult === "split" ? 4 : b.fleeResult === "failed" ? 3 : b.fleeResult === "escaped" ? 2 : 1,
      };
      if (input.status !== undefined) outcome.attempts = b.round.fleeAttempts;
      else if (input.records) {
        outcome.records = settle(lib, b, heroes, noQuests).participants.map(({ hero }) => {
          const r = hero.records.subarray(60);
          return [...r.slice(0x34, 0x37), ...r.slice(0x38, 0x3b), ...r.slice(0x74, 0x78)];
        });
      } else {
        outcome.turn = b.round.turns;
        outcome.battle = b.round.battleSeed;
        outcome.events = recordedEvents(b.events, p.mem);
        outcome.stats = b.round.actors.map((_, i) => {
          const at = p.mem.readUInt32LE(object(i) + 0x138);
          return p.mem.subarray(at, at + 162).toString("hex");
        });
        expect(b.suspended).toEqual([]);
        expect(wait(b)).toEqual({ kind: "choose", members: [0, 1, 2] });
      }
      return outcome;
    }
    for (const [i, input] of inputs.entries()) {
      const expected = required(results[i]);
      for (const reload of [false, true]) {
        const actual = play(input, reload);
        for (const key of Object.keys(expected) as (keyof Outcome)[])
          expect(Bun.deepEquals(actual[key], expected[key]), `vote ${i} ${key}`).toBeTrue();
      }
    }
  });
  test("enemy surprise, refusal to flee and forced story losses", () => {
    const surprise = begin("guard", { surprise: 2 }).b;
    expect(wait(surprise)).toEqual({ kind: "choose", members: [] });
    expect(() => flee(lib, surprise)).toThrow();
    expect(
      resolve(lib, surprise, p.attach).events.some((e) => e.action === 1 && e.actors.some((a) => a.id === 0)),
    ).toBeFalse();
    const refused = flee(lib, begin("guard", { script: 1 }).b, p.attach);
    expect(() => choose(lib, refused, 0, defend)).toThrow();
    expect(() => flee(lib, refused)).toThrow();
    const solo = begin("guard").b;
    expect(() => flee(lib, choose(lib, solo, 0, defend))).toThrow();
    expect(refused.result).toBeNull();
    expect(refused.round.turns).toBe(1);
    for (const lead of [0x320, 0x321]) {
      const { b, heroes } = begin("guard", { lead, groups: [{ monster: lead, count: 1 }], script: 1 });
      let r = b;
      for (let i = 0; i < 2; i++) r = drain(resolve(lib, choose(lib, r, 0, defend), p.attach));
      expect(r.result).toEqual({ outcome: "victory", turns: 2, lead, script: 1 });
      expect(required(r.round.actors[0]).hp).toBeGreaterThan(0);
      const out = settle(lib, r, heroes, noQuests);
      expect(out.participants[0]?.events).toEqual([]);
      expect(out.participants[0]?.gold).toBe(0);
    }
  });
  test("joint action requires four charged members and a valid vocation option", () => {
    let { b } = begin("fin2");
    const id = required(b.party.members[1]).joint;
    expect(() => joint(b, 0, id, 192)).toThrow();
    for (const [i, m] of b.party.members.entries()) {
      const choice = coupOrder(lib, b, m.id);
      expect(() => choose(lib, b, 0, choice)).toThrow();
      required(b.round.actors[i]).actionFlags |= 1 << 27;
      b = choose(lib, b, 0, choice);
    }
    expect(() => joint(b, 1, id, 192)).toThrow();
    expect(() => joint(b, 0, -1, 192)).toThrow();
    const r = drain(resolve(lib, joint(b, 0, id, 192), p.attach));
    expect(
      r.events
        .find((e) => e.action === id)
        ?.actors.map((a) => a.id)
        .sort(),
    ).toEqual([0, 1, 2, 3]);
  });
  test("a joint replacement keeps the reused enemy slots through the next attack", () => {
    let { b } = begin("fin2", {
      lead: 107,
      script: null,
      surprise: 0,
      groups: [{ monster: 107, count: 2 }],
      seeds: { public: "5", battle: "9", field: 5 },
    });
    required(b.party.members[1]).joint = 0x20a;
    for (const [i, m] of b.party.members.entries()) {
      required(b.round.actors[i]).actionFlags |= 1 << 27;
      b = choose(lib, b, 0, coupOrder(lib, b, m.id));
    }
    const choice = joint(b, 0, 0x20a, 0);
    const live = arena(lib, b.party, b.encounter);
    restore(live, b.round);
    live.turn(choice.choices);
    b = JSON.parse(JSON.stringify(drain(resolve(lib, choice, p.attach))));
    expect(b.round.enemyCount).toBeGreaterThan(2);
    for (const { id } of b.party.members) b = choose(lib, b, 0, { member: id, kind: "attack", target: 192 });
    live.turn(b.choices);
    const next = resolve(lib, b, p.attach);
    expect(next.round).toEqual(snapshot(live, b.party.members.length));
    expect(next.round.metalExperience).toBeGreaterThan(0);
  });
  test("a wipeout matches the return map, curse, revival, records and wallet of the original", () => {
    const samples: {
      gold: number;
      afflicted: boolean;
      turns: { events: Battle["events"]; draws: [string, string][] }[];
      observed: { gold: number; zone: number; hp: number; mp: number; status: number; records: number[] };
    }[] = JSON.parse(read(`${dir}/../battle-gaps/loss.json`, "utf8"));
    expect(samples).toHaveLength(2);
    for (const { gold, afflicted, turns, observed } of samples) {
      const { b, heroes } = begin("guard");
      const source = required(heroes[0]);
      source.gold = gold;
      source.party(0).setStat("hp", 1);
      source.party(0).status.set(2, afflicted);
      let fight = start(lib, heroes, b.encounter, p.attach);
      for (const turn of turns) {
        fight = drain(resolve(lib, choose(lib, fight, 0, defend), p.attach));
        expect(recordedEvents(fight.events, p.mem)).toEqual(turn.events);
        expect(p.draws).toEqual(turn.draws);
        fight = JSON.parse(JSON.stringify(fight));
      }
      expect(fight.result?.outcome).toBe("defeat");
      const { hero, returnMap } = required(settle(lib, fight, heroes, noQuests).participants[0]);
      const member = hero.party(0);
      const records = Buffer.from(hero.records).subarray(60);
      expect({
        gold: hero.gold,
        zone: returnMap,
        hp: member.stat("hp"),
        mp: member.stat("mp"),
        status: member.status.bytes[0],
        records: [records.readUIntLE(0x40, 3), records.readUInt16LE(0x80)],
      }).toEqual(observed);
      expect(source.gold).toBe(gold);
      expect(source.party(0).stat("hp")).toBe(1);
    }
  });
  test("loss takes half the wallet and revives the fallen without victory services", () => {
    const { b, heroes } = begin("guard");
    const a = required(b.round.actors[0]);
    b.party.wallets[0] = 501;
    a.hp = a.mp = 0;
    a.status = 1;
    b.result = { outcome: "defeat", script: null, lead: b.encounter.lead, turns: 1 };
    const counter = (h: Hero, at: number) => Buffer.from(h.records).readUIntLE(60 + at, 3);
    const item = required(
      [...lib.hero.items.values()].find(
        (x) => x.category === 8 && x.obtained && !itemCount(required(heroes[0]), x),
      ),
    );
    b.party.steals.push({ member: 0, item: item.id, held: false });
    const before = required(heroes[0]).seal();
    const { hero, events } = required(settle(lib, b, heroes, noQuests).participants[0]);
    expect(hero.gold).toBe(250);
    const scripted = { ...b, encounter: { ...b.encounter, script: 1, defeatMap: 7 } };
    const redirected = required(settle(lib, scripted, heroes, noQuests).participants[0]);
    expect(redirected.returnMap).toBe(7);
    expect(redirected.hero.returnMap).toBe(required(heroes[0]).returnMap);
    expect(hero.party(0).stat("hp")).toBe(a.maxHp);
    expect(hero.party(0).stat("mp")).toBe(a.maxMp);
    expect(hero.party(0).status.has(0)).toBeFalse();
    expect(hero.party(0).status.has(1)).toBeFalse();
    expect(Buffer.from(hero.records).readUInt16LE(60 + 0x80)).toBe(
      Buffer.from(required(heroes[0]).records).readUInt16LE(60 + 0x80) + 1,
    );
    expect(events).toEqual([{ kind: "received", item: item.id, count: 1, recipient: "bag" }]);
    expect(itemCount(hero, item)).toBe(1);
    for (const at of [0x40, 0x3c]) expect(counter(hero, at)).toBe(counter(required(heroes[0]), at) + 1);
    expect(required(heroes[0]).seal()).toEqual(before);
  });
  test("shared rewards preserve wallets, personal items, poison and each seat's service calls", () => {
    let { b, heroes } = begin("guest");
    for (const { id } of b.party.members) b = choose(lib, b, id, { kind: "attack", target: 192, member: id });
    b = drain(resolve(lib, b, p.attach));
    expect(b.result?.outcome).toBe("victory");
    b.party.wallets = [100, 200, 300, 9999999];
    b.round.gold = 500;
    b.round.experience = 101;
    b.alive = [1, 1, 0, 1];
    const actor = required(b.round.actors[1]);
    actor.status = 2;
    actor.mp = 17;
    actor.held[1] = -1;
    b.party.steals.push({ member: 1, item: required(actor.held[0]), held: true });
    const awards = experience(lib, b);
    expect(awards[2]).toBe(0);
    expect(required(awards[1])).toBeGreaterThan(0);
    const d = required(b.round.defeated[0]);
    d.rareGuaranteed = d.commonGuaranteed = true;
    const thieves = b.party.members.map((m) => ({ ...m, learned: [0xa4] }));
    const reward = required(
      [...lib.hero.items.values()].find(
        (x) =>
          x.category === 8 &&
          x.flags & (1 << 25) &&
          x.obtained &&
          heroes.every((h) => !itemCount(h, x, true)),
      ),
    );
    const dropRules = {
      ...lib,
      drops: () => [
        { item: reward.id, slot: 2 as const, index: 1, rate: 2 },
        { item: reward.id, slot: 1 as const, index: 1, rate: 2 },
      ],
    };
    const rolled = loot(dropRules, { ...b, party: { ...b.party, members: thieves } }, 0);
    expect(rolled.drops[0]).toEqual({ monster: d.monster, item: reward.id, slot: 2, thief: null });
    expect(rolled.rolls.length).toBeGreaterThan(1);
    expect(rolled.seed).toBe(required(rolled.rolls.at(-1)));
    const half = loot(dropRules, { ...b, party: { ...b.party, members: thieves } }, 0x10000);
    expect(half.drops[0]?.slot).toBe(2);
    const thief = required(thieves[1]);
    thief.level = 10;
    const edge = {
      ...b,
      party: { ...b.party, members: thieves },
      alive: [0, 1, 1, 0],
      round: { ...b.round, turns: 3 },
    };
    const single = loot(dropRules, edge, 0);
    expect(single.rolls.length).toBe(1);
    expect(single.seed).toBe(required(single.rolls[0]));
    edge.alive[1] = 2;
    const actor1 = required(edge.round.actors[1]),
      hp = actor1.hp;
    actor1.hp = 0;
    expect(loot(dropRules, edge, 0)).toEqual(single);
    actor1.hp = hp;
    expect(loot(dropRules, edge, 0).rolls.length).toBe(3);
    const changed = required(b.party.members[1]);
    changed.tactic = 4;
    changed.learned = changed.learned.includes(3)
      ? changed.learned.filter((id) => id !== 3)
      : [...changed.learned, 3];
    expect(() => settle(dropRules, b, heroes.slice(1), noQuests)).toThrow();
    const { participants, drops } = settle(dropRules, b, heroes, noQuests);
    expect(participants.map((x) => x.hero.gold)).toEqual([600, 700, 800, 9999999]);
    for (const [i, { hero, events, payout }] of participants.entries()) {
      // Neither a full wallet nor a previous in-turn theft changes the drop list.
      expect(payout.gold).toBe(500);
      expect(payout.items).toEqual(i === 2 ? [] : drops.map((d) => ({ ...d, recipient: "bag" })));
      const home = required(heroes[i]);
      expect(required(participants[i]).gold).toBe(hero.gold - home.gold);
      expect(Buffer.from(hero.records).readUInt16LE(60 + 0x7a)).toBe(
        Buffer.from(home.records).readUInt16LE(60 + 0x7a) + 1,
      );
      if (i) {
        const credit = b.round.kills.filter((k) => k.attacker === i && !(k.flags & 0x37)).length;
        expect(Buffer.from(hero.records).readUIntLE(60 + 0x88, 3)).toBe(
          Buffer.from(home.records).readUIntLE(60 + 0x88, 3) + credit,
        );
      }
      const received = events.filter((e) => e.kind === "received");
      expect(received.filter((e) => e.item === reward.id)).toHaveLength(i === 2 ? 0 : drops.length);
      expect(itemCount(hero, reward)).toBe(i === 2 ? 0 : drops.length);
      expect(received.filter((e) => e.item === actor.held[0])).toEqual(
        i === 1
          ? [
              {
                kind: "received",
                item: required(actor.held[0]),
                recipient: required(hero.order[0]),
                count: 1,
              },
            ]
          : [],
      );
      expect(events.filter((e) => e.kind === "experience")).toEqual([
        { kind: "experience", member: required(hero.order[0]), xp: required(awards[i]) },
      ]);
      expect(hero.held(0)).toEqual(Int16Array.from(required(b.round.actors[i]).held));
    }
    const guest = required(participants[1]).hero.party(0);
    expect(guest.tactic).toBe(changed.tactic);
    expect(guest.skills.has(3)).toBe(changed.learned.includes(3));
    expect(guest.status.has(1)).toBeTrue();
    expect(guest.stat("mp")).toBe(17);
  });
  test("gold counts a party once per surviving turn, including alternating survivors", () => {
    let { b, heroes } = begin("fin2");
    for (const survivor of [0, 1]) {
      b.choices = [{ kind: "defend", member: required(b.party.members[survivor]).id }];
      for (const [i] of b.party.members.entries()) {
        const a = required(b.round.actors[i]);
        a.hp = i === survivor ? a.maxHp : 0;
        a.status = i === survivor ? 0 : 1;
      }
      b = drain(resolve(lib, JSON.parse(JSON.stringify(b))));
    }
    expect(b.alive).toEqual([1, 1, 0, 0]);
    expect(b.localTurns).toEqual([2]);
    b.round.gold = 13;
    b.result = { outcome: "victory", turns: 2, lead: b.encounter.lead, script: null };
    expect(settle(lib, b, heroes, noQuests).participants[0]?.gold).toBe(13);
  });
  test("gold rounds a positive fraction up to one but awards nothing for zero surviving turns", () => {
    const { b, heroes } = begin("guest");
    b.round.turns = 5;
    b.localTurns = [0, 1, 2, 5];
    b.round.gold = 2;
    b.round.goldMultiplier = 1.5;
    b.result = { outcome: "victory", turns: 5, lead: b.encounter.lead, script: null };
    expect(settle(lib, b, heroes, noQuests).participants.map((p) => p.gold)).toEqual([0, 1, 1, 3]);
  });
  test("reward multipliers persist until victory and truncate before division", () => {
    const { b, heroes } = begin("guard");
    b.choices = [{ kind: "coup", member: 0, target: 0, id: 0x200 }];
    const boosted = drain(resolve(lib, b, p.attach));
    const multiplier = boosted.round.experienceMultiplier;
    expect(multiplier).toBeGreaterThan(1);
    expect(boosted.round.goldMultiplier).toBe(1);
    const next = drain(resolve(lib, choose(lib, JSON.parse(JSON.stringify(boosted)), 0, defend), p.attach));
    expect(next.round.experienceMultiplier).toBe(multiplier);
    next.round.goldMultiplier = next.round.experienceMultiplier = 1.5;
    next.round.gold = 13;
    next.round.experience = 31;
    next.result = { outcome: "victory", turns: 2, lead: b.encounter.lead, script: null };
    required(next.party.members[0]).params.fill(-1); // Isolate the total from equipment bonuses.
    expect(experience(lib, next)).toEqual([46]);
    expect(required(settle(lib, next, heroes, noQuests).participants[0]).gold).toBe(19);
  });
  test("a joint boost survives a reload through the original XP, gold and metal records", () => {
    const expected: { xp: number[]; gold: number; records: [[number], [number]] } = JSON.parse(
      read(`${dir}/../battle-gaps/metal.json`, "utf8"),
    );
    let { b, heroes } = begin("fin2");
    // Match the reference prestate after earlier metal defeats, with one enemy left.
    b.round.metalExperience = b.round.experience = 4096;
    b.round.gold = 13;
    b.round.battleSeed = (190889).toString(16);
    required(b.round.actors[4]).hp = 1;
    for (const [i, m] of b.party.members.entries()) {
      required(b.round.actors[i]).actionFlags |= 1 << 27;
      b = choose(lib, b, 0, coupOrder(lib, b, m.id));
    }
    b = drain(resolve(lib, joint(b, 0, required(b.party.members[0]).joint, 192), p.attach));
    b = JSON.parse(JSON.stringify(b));
    for (const { id } of b.party.members) b = choose(lib, b, 0, { member: id, kind: "attack", target: 192 });
    b = drain(resolve(lib, b, p.attach));
    expect(b.result?.outcome).toBe("victory");
    expect(experience(lib, b)).toEqual(expected.xp);
    const result = required(settle(lib, b, heroes, noQuests).participants[0]);
    expect(result.gold).toBe(expected.gold);
    const records = Buffer.from(result.hero.records).subarray(60);
    expect(records.readUInt32LE(0x48)).toBe(expected.records[0][0]);
    expect(records.readUIntLE(0x8c, 3)).toBe(expected.records[1][0]);
  });
  test("each guest records only their metal XP share, capped at each counter width", () => {
    const { b, heroes } = begin("guest", {}, undefined, (heroes) => {
      const last = required(heroes[3]).records;
      last.fill(255, 60 + 0x48, 60 + 0x4c);
      last.fill(255, 60 + 0x8c, 60 + 0x8f);
    });
    b.round.metalExperience = 4096;
    b.round.experience = 5000;
    b.alive = [1, 2, 3, 4];
    b.round.turns = 4;
    b.result = { outcome: "victory", turns: 4, lead: b.encounter.lead, script: null };

    const shares = experience(lib, b, b.round.metalExperience);
    const { participants } = settle(lib, b, heroes, noQuests);
    for (const [i, { hero }] of participants.entries()) {
      for (const [at, n] of [
        [0x48, 4],
        [0x8c, 3],
      ] as const) {
        const before = Buffer.from(required(heroes[i]).records).readUIntLE(60 + at, n);
        expect(Buffer.from(hero.records).readUIntLE(60 + at, n)).toBe(
          Math.min(2 ** (8 * n) - 1, before + required(shares[i])),
        );
      }
    }
  });
  test("a skill seed survives a wait and caps the recipient before settlement", () => {
    for (const points of [12, 2599, 2600]) {
      const { b, heroes } = begin("guard");
      const source = required(heroes[0]);
      source.party(0).remainingSkillPoints = points;
      const initial = start(lib, heroes, b.encounter, p.attach);
      // Exercise the same self-targeted effect as the reference at command dispatch.
      initial.choices = [{ kind: "ability", member: 0, target: 0, id: 427 }];
      const turn = drain(resolve(lib, initial, p.attach));
      const expected = Math.min(points + 2, 2600);
      expect(required(turn.party.members[0]).remainingSkillPoints).toBe(expected);
      const restored = drain(
        resolve(lib, choose(lib, JSON.parse(JSON.stringify(turn)), 0, defend), p.attach),
      );
      expect(required(restored.party.members[0]).remainingSkillPoints).toBe(expected);
      restored.result = { outcome: "escaped", turns: 1, lead: b.encounter.lead, script: null };
      const result = settle(lib, restored, heroes, noQuests);
      expect(required(result.participants[0]).hero.party(0).remainingSkillPoints).toBe(expected);
      expect(source.party(0).remainingSkillPoints).toBe(points);
    }
  });
  function activeQuest(heroes: Hero[]) {
    const source = required(heroes[0]);
    source.questState.fill(0);
    source.questState[0] = 1;
    new DataView(source.questState.buffer, source.questState.byteOffset).setUint32(4, 0x10001, true);
  }
  test("victory grants level thresholds and skill points atomically with quest credit", () => {
    const { b, heroes } = begin("ivor", {}, undefined, activeQuest),
      source = required(heroes[0]),
      m = source.party(0),
      job = m.vocation;
    const initial = required(m.levels[job]),
      from = levelEntry(lib.hero, job, initial);
    const level = required(lib.hero.levels[job]).findIndex((row) => row.points > from.points) + 1;
    const next = levelEntry(lib.hero, job, level);
    b.alive = b.party.members.map((_, i) => Number(i === 0));
    b.round.experience = next.xp - required(m.xp[job]);
    b.result = { outcome: "victory", script: null, lead: b.encounter.lead, turns: 1 };

    const before = source.seal();
    expect(() =>
      settle(lib, b, heroes, () => {
        throw Error("rejected");
      }),
    ).toThrow("rejected");
    expect(source.seal()).toEqual(before);
    const { hero, events } = required(
      settle(lib, b, heroes, (id, call) => {
        call(15, [id]);
      }).participants[0],
    );
    expect(events).toContainEqual({
      kind: "level",
      member: required(source.order[0]),
      level,
      points: next.points - from.points,
    });
    expect(events.at(-1)).toEqual({ kind: "questReady", quest: 1 });
    expect(hero.party(0).remainingSkillPoints).toBe(m.remainingSkillPoints + next.points - from.points);
    expect(hero.party(0).levels[job]).toBe(level);
    expect(hero.party(0).xp[job]).toBe(next.xp);
    expect(source.seal()).toEqual(before);
  });
  test("quest rolls and important items settle on the copied Hero", () => {
    const { b, heroes } = begin("ivor", {}, undefined, activeQuest),
      source = required(heroes[0]);
    b.result = { outcome: "victory", script: null, lead: b.encounter.lead, turns: 1 };

    const item = required(
      [...lib.hero.items.values()].find((i) => i.category === 9 && !source.importantBag.ids.includes(i.id)),
    );
    const seed = b.round.publicSeed;
    const result = settle(lib, b, heroes, (_, call) => {
      call(19, [99]);
      call(38, [item.id, 1]);
    });
    const { hero, events } = required(result.participants[0]);
    expect(hero.importantBag.ids.includes(item.id)).toBeTrue();
    expect(source.importantBag.ids.includes(item.id)).toBeFalse();
    expect(b.round.publicSeed).toBe(seed);
    expect(result.publicSeed).not.toBe(seed);
    expect(result.publicRolls).toEqual([result.publicSeed]);
    expect(events.find((e) => e.kind === "questRoll")?.seed).toBe(result.publicSeed);
  });
  test("host quests run in slot order before battle accolades for both Heroes", () => {
    const { b, heroes } = begin("guest", {}, 2, (heroes) => {
      for (const hero of heroes) {
        hero.records.fill(0, 0, 60);
        const protagonist = hero.party(0);
        protagonist.levels[protagonist.vocation] = 99;
        hero.questState.fill(0);
        hero.questState[0] = 2;
        const slots = new DataView(hero.questState.buffer, hero.questState.byteOffset);
        slots.setUint32(4, 0x10002, true);
        slots.setUint32(20, 0x10001, true);
      }
    });
    b.result = { outcome: "victory", script: null, lead: b.encounter.lead, turns: 1 };
    const seen: number[] = [];
    const result = settle(lib, b, heroes, (id, call) => {
      seen.push(id);
      call(19, [9]);
      call(15, [id]);
    });
    expect(seen).toEqual([2, 1]);
    expect(result.publicRolls).toHaveLength(2);
    const host = required(result.participants[0]),
      guest = required(result.participants[1]);
    expect(host.events.filter((e) => e.kind === "questReady")).toEqual([
      { kind: "questReady", quest: 2 },
      { kind: "questReady", quest: 1 },
    ]);
    const lastQuest = host.events.findLastIndex((event) => event.kind === "questReady");
    expect(host.events.findIndex((event) => event.kind === "accolade")).toBeGreaterThan(lastQuest);
    expect(guest.events.some((event) => event.kind === "accolade")).toBeTrue();
    expect(guest.hero.questState).toEqual(required(heroes[1]).questState);
    expect(guest.events.some((e) => e.kind.startsWith("quest"))).toBeFalse();
  });
  test("quest theft pays once on victory and guest theft belongs to the acting guest", () => {
    const row = Buffer.from(required(lib.data[2]).bytes).subarray(0x9b8),
      quest = row.readUInt16LE(),
      lead = row.readUInt16LE(2),
      item = required(lib.hero.items.get(row.readUInt16LE(10)));
    const { heroes, b } = begin("guard"),
      host = required(heroes[0]);
    host.map = row.readUInt16LE(6);
    host.questState.fill(0);
    host.questState[0] = 1;
    new DataView(host.questState.buffer, host.questState.byteOffset).setUint32(4, 0x10000 | quest, true);
    const encounter = {
      ...b.encounter,
      lead,
      groups: [{ monster: lead, count: 1 }],
      seeds: { ...b.encounter.seeds, battle: "1" },
    };
    const steal = { member: 0, kind: "ability", id: 0xa5, target: 192 } as const;
    const turn = () =>
      drain(resolve(lib, choose(lib, start(lib, heroes, encounter, p.attach), 0, steal), p.attach));
    const r = turn();
    expect(r.round.stealQuest).toBe(quest);
    expect(r.round.stolenItem).toBe(item.id);
    expect(r.party.steals).toEqual([]);
    r.result = { outcome: "victory", script: null, lead, turns: 1 };
    const paid = required(settle(lib, r, heroes, noQuests).participants[0]);
    expect(itemCount(paid.hero, item, true)).toBe(1);
    expect(itemCount(host, item, true)).toBe(0);
    giveItem(host, item, 1);
    expect(turn().round.stealQuest).toBe(0);

    const party = begin("guest").heroes;
    const guest = start(lib, party, encounter, p.attach);
    const earned = drain(
      resolve(lib, suspend(choose(lib, guest, 1, { ...steal, member: 1 }), [0, 2, 3]), p.attach),
    );
    const receipt = required(earned.party.steals[0]);
    expect(receipt.member).toBe(1);
    expect(receipt.held).toBeFalse();
    expect(earned.events.find((e) => e.action === steal.id)?.stolenItem).toBe(receipt.item);
    earned.result = { outcome: "escaped", script: null, lead, turns: 1 };
    const { participants } = settle(lib, earned, party, noQuests);
    const stolen = required(lib.hero.items.get(receipt.item));
    for (const [i, { hero }] of participants.entries())
      expect(itemCount(hero, stolen, true)).toBe(
        itemCount(required(party[i]), stolen, true) + Number(i === 1),
      );
  });
  test("regular and thief drops respect living members, bag flags and personal slots", () => {
    const { b, heroes } = begin("guest");
    const item = required(
      [...lib.hero.items.values()].find(
        (x) =>
          x.category === 8 &&
          !(x.flags & (1 << 25)) &&
          x.obtained &&
          heroes.every((h) => !itemCount(h, x, true)),
      ),
    );
    const r = drain(
      resolve(
        lib,
        b.party.members.reduce(
          (v, m) => choose(lib, v, m.id, { kind: "attack", target: 192, member: m.id }),
          b,
        ),
        p.attach,
      ),
    );
    required(r.round.defeated[0]).commonGuaranteed = true;
    const drops = () => [{ item: item.id, rate: 1, slot: 1 as const, index: 1 }];
    for (const a of r.round.actors.slice(0, 4)) a.held.fill(-1);
    for (const m of r.party.members) m.learned = m.learned.filter((s) => s !== 0xa4);
    required(r.party.members[1]).learned.push(0xa4);
    required(r.party.members[1]).level = 99;
    required(r.round.actors[2]).hp = 0;
    const out = settle({ ...lib, drops }, r, heroes, noQuests);
    expect(out.drops.map((d) => d.thief)).toEqual([null, 1]);
    for (const [i, { hero, events, payout }] of out.participants.entries()) {
      expect(payout.items.map((d) => d.thief)).toEqual([null, 1]);
      expect(payout.items.map((d) => d.recipient)).toEqual([
        i === 2 ? "bag" : required(hero.order[0]),
        required(hero.order[0]),
      ]);
      expect(events.filter((e) => e.kind === "received").map((e) => e.recipient)).toEqual([
        i === 2 ? "bag" : required(hero.order[0]),
        required(hero.order[0]),
      ]);
      expect(itemCount(hero, item, true)).toBe(2);
    }
  });
  test("a battle quest reads a round counter and marks a single completion", () => {
    const { b, heroes } = begin("guard"),
      hero = required(heroes[0]);
    hero.questState.fill(0);
    hero.questState[0] = 1;
    new DataView(hero.questState.buffer, hero.questState.byteOffset).setUint32(4, 0x10001, true);
    b.round.questCounters[0] = 7;
    const events = credit(hero, b.round, (id, call) => {
      const n = required(call(41, [0]) ?? undefined);
      call(37, [id, n]);
      call(34, [0, required(call(14, [id]) ?? undefined)]);
      call(33, [1]);
      call(15, [id]);
    });
    expect(events).toEqual([
      { kind: "questMessage", quest: 1, message: 1, numbers: [7, 0, 0, 0] },
      { kind: "questReady", quest: 1 },
    ]);
    expect(
      credit(hero, b.round, () => {
        throw Error("repeated");
      }),
    ).toEqual([]);
  });
  function bossSamples() {
    const sample: {
      boss: NonNullable<Encounter["boss"]>;
      monster: number;
      seed: string;
      rareGuaranteed: boolean;
      commonGuaranteed: boolean;
      expected: Pick<ReturnType<typeof loot>, "publicSeed" | "drops" | "discovered" | "map">;
    }[] = JSON.parse(read(`${dir}/maps.json`, "utf8"));
    return sample;
  }
  test("the quest draw starts after the boss treasure draws in one settlement", () => {
    const { boss, monster, seed, rareGuaranteed, commonGuaranteed, expected } = required(bossSamples()[0]);
    const { b, heroes } = begin(
      "guard",
      { boss, script: 1, lead: monster, groups: [{ monster, count: 1 }] },
      undefined,
      activeQuest,
    );
    b.round.publicSeed = seed;
    b.round.turns = 2;
    b.alive = [2];
    b.round.defeated = [
      {
        monster,
        count: 1,
        unrewarded: 0,
        rareGuaranteed,
        commonGuaranteed,
        category: 0,
        listEntry: 0,
        flags: 0,
        credited: 0,
      },
    ];
    b.result = { outcome: "victory", turns: 2, script: null, lead: b.encounter.lead };
    const next = scriptRoll(BigInt(`0x${expected.publicSeed}`), 100);
    const result = settle(lib, b, heroes, (_, call) => {
      call(19, [99]);
    });
    expect(result.publicRolls).toHaveLength(7);
    expect(result.publicRolls[5]).toBe(expected.publicSeed);
    expect(result.publicSeed).toBe(next.seed.toString(16));
    expect(required(result.participants[0]).events).toContainEqual({
      kind: "questRoll",
      quest: 1,
      seed: result.publicSeed,
      value: next.value,
    });
  });
  test("regular map bosses and all legacy levels roll map treasure before thief attempts", () => {
    const sample = bossSamples();
    expect(sample.length).toBe(1299);
    const { b, heroes } = begin("guard");
    required(heroes[0]).map = 0x9c41;
    const forms = new Set<number>();
    for (const { boss, monster, seed, rareGuaranteed, commonGuaranteed, expected } of sample) {
      const row = lib.boss(boss);
      expect(row.monster).toBe(monster);
      if (!forms.has(monster)) {
        forms.add(monster);
        const fight = start(
          lib,
          heroes,
          { ...b.encounter, boss, script: 1, lead: monster, groups: [{ monster, count: 1 }] },
          p.attach,
        );
        const actor = required(fight.round.actors[1]);
        expect(p.mem.readUInt8(S + (row.stats ? 0x25 : 0x24))).toBe(1);
        if (row.stats) {
          const info = p.mem.readUInt32LE(object(1) + 0x148);
          expect(p.mem.readUInt32LE(info + 8)).toBe(row.stats.xp);
          expect(p.mem.readUInt16LE(info + 12)).toBe(row.stats.gold);
          const legacy = 0x3b3f0 + 0x23ec + 0x4c;
          expect(p.mem.readUInt8(legacy + 10)).toBe(row.stats.level);
          expect(p.mem.readUInt32LE(legacy + 40 + 16)).toBe(row.stats.version);
          expect(actor.defense).toBe(row.stats.defense);
          expect(actor.agility).toBe(row.stats.agility);
          expect(actor.maxHp).toBe(row.stats.hp);
          expect(actor.attack).toBe(row.stats.attack);
        }
        const played = resolve(lib, choose(lib, fight, 0, defend), p.attach);
        expect(played.round.turns).toBe(1);
      }
      b.encounter.boss = boss;
      b.round.publicSeed = seed;
      b.round.turns = 2;
      b.alive = [2];
      b.round.defeated = [
        {
          monster,
          count: 1,
          unrewarded: 0,
          rareGuaranteed,
          commonGuaranteed,
          category: 0,
          listEntry: 0,
          flags: 0,
          credited: 0,
        },
      ];
      const result = loot(lib, b, 0);
      expect(result.rolls).toEqual([]);
      expect(result.seed).toBe(0);
      if (boss.kind === "legacy") expect(row.stats?.level).toBe(boss.level);
      expect(result.publicRolls.length).toBe(6);
      expect({
        drops: result.drops,
        map: result.map,
        publicSeed: result.publicSeed,
        discovered: result.discovered.sort((a, b) => b - a),
      }).toEqual(expected);
    }
    expect(forms.size).toBe(51);
  }, 30000);
}
