import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { arena, B, member, object, S, U } from "../../src/battle/arena.ts";
import {
  advance,
  type Battle,
  choose,
  flee,
  joint,
  resolve,
  start,
  suspend,
  wait,
} from "../../src/battle/battle.ts";
import { credit } from "../../src/battle/quests.ts";
import { restore, snapshot } from "../../src/battle/record.ts";
import { experience, loot, settle } from "../../src/battle/rewards.ts";
import { rules } from "../../src/battle/tables.ts";
import { type Encounter, required } from "../../src/battle/types.ts";
import { Hero } from "../../src/hero.ts";
import { probe } from "./probe.ts";

const dir = process.env.DQIX_BATTLE_TRIAL;
function drain(b: Battle) {
  for (const event of b.events) {
    expect(wait(b)).toEqual({ kind: "action", event });
    b = advance(b);
  }
  expect(wait(b).kind).not.toBe("action");
  return b;
}
const services = {
  experience: (_: Hero, id: number, xp: number) => [`xp/${id}/${xp}`],
  credit: () => ["credit"],
  give: (_: Hero, item: number, recipient: number) => [`item/${item}/${recipient}`],
  stolen: (_: Hero, item: number, held: boolean) => [`stolen/${item}/${held}`],
};
if (dir) {
  const rom = read(process.env.DQIX_ROM ?? "");
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)), true);
  const lib = rules(
    new Rom((i, n) => rom.subarray(i, i + n)),
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  function begin(name: string, changes: Partial<Encounter> = {}, seats?: number) {
    const { input }: { input: { heroes: string[]; encounter: Encounter } } = JSON.parse(
      read(`${dir}/${name}.json`, "utf8"),
    );
    const heroes = input.heroes.slice(0, seats).map((s) => Hero.read(Buffer.from(s, "hex")));
    return { b: start(lib, heroes, { ...input.encounter, ...changes }, p.attach), heroes };
  }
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
        for (const n of m.spellIds)
          expect(p.mem.readUInt8(member(i) + 0x910 + (n >> 3)) & (1 << (n & 7))).toBeTruthy();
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
  test("missing choices, dead actors and foreign seats never consume a turn", () => {
    const { b } = begin("guest");
    expect(() => resolve(lib, b, p.attach)).toThrow("Not ready");
    expect(() => flee(lib, b, p.attach)).toThrow("Unexpected flee");
    expect(() => choose(b, 1, defend)).toThrow("Unexpected command");
    expect(() => choose(b, 0, { member: 0, kind: "attack", target: 256 })).toThrow("Invalid target");
    expect(() => advance(b)).toThrow();
    expect(() => choose(b, 0, { member: 0, kind: "attack", target: 0 })).toThrow("Invalid attack");
    for (const kind of ["ability", "spell"] as const)
      expect(() => choose(b, 0, { member: 0, kind, id: -1, target: 192 })).toThrow();
    for (const slot of [8, 0.5])
      expect(() => choose(b, 0, { member: 0, kind: "item", slot, target: 0 })).toThrow();
    expect(() => suspend(begin("guest", { script: 1 }).b)).toThrow();
    required(b.round.actors[2]).hp = 0;
    expect(wait(b)).toEqual({ kind: "choose", members: [0, 1, 3] });
    expect(() => choose(b, 2, { ...defend, member: 2 })).toThrow();
    expect(wait(begin("ivor").b)).toEqual({ kind: "choose", members: [0] });
    expect(() => suspend(begin("guard").b)).toThrow();
  });
  test("suspension skips only unsubmitted seats for a single round", () => {
    for (const n of [2, 3, 4]) {
      const { b } = begin("guest", {}, n);
      const submitted = choose(b, 0, defend);
      const pending = suspend(submitted);
      expect(pending.choices).toEqual([defend]);
      expect(pending.suspended).toEqual(Array.from({ length: n - 1 }, (_, i) => i + 1));
      expect(() => suspend(pending)).toThrow();
      expect(wait(pending)).toEqual({ kind: "choose", members: [] });
      const done = drain(resolve(lib, JSON.parse(JSON.stringify(pending)), p.attach));
      expect(p.mem.readUInt32LE(0xb0200)).toBe((1 << n) - 2);
      expect(done.events.some((e) => e.action === 3 && e.actors.some((a) => a.id === 0))).toBeTrue();
      expect(done.events.flatMap((e) => e.actors).some((a) => a.id > 0 && a.id < n)).toBeFalse();
      expect(done.party.wallets.length).toBe(n);
      expect(done.alive).toEqual(new Array(n).fill(1));
      expect(wait(done)).toEqual({ kind: "choose", members: b.party.members.map((m) => m.id) });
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
    expect(() => choose(refused, 0, defend)).toThrow();
    expect(() => flee(lib, refused)).toThrow();
    const solo = begin("guard").b;
    expect(() => flee(lib, choose(solo, 0, defend))).toThrow();
    expect(refused.result).toBeNull();
    expect(refused.round.turns).toBe(1);
    for (const lead of [0x320, 0x321]) {
      const { b, heroes } = begin("guard", { lead, groups: [{ monster: lead, count: 1 }], script: 1 });
      let r = b;
      for (let i = 0; i < 2; i++) r = drain(resolve(lib, choose(r, 0, defend), p.attach));
      expect(r.result).toEqual({ outcome: "victory", turns: 2, lead, script: 1 });
      expect(required(r.round.actors[0]).hp).toBeGreaterThan(0);
      const out = settle(lib, r, heroes, services);
      expect(out.participants[0]?.events).toEqual([]);
      expect(out.participants[0]?.gold).toBe(0);
    }
  });
  test("joint action requires four charged members and a valid vocation option", () => {
    let { b } = begin("fin2");
    const id = required(b.party.members[1]).joint;
    expect(() => joint(b, 0, id, 192)).toThrow();
    for (const [i, m] of b.party.members.entries()) {
      const choice = { member: m.id, id: m.coup, kind: "coup", target: 192 } as const;
      expect(() => choose(b, 0, choice)).toThrow();
      required(b.round.actors[i]).actionFlags |= 1 << 27;
      b = choose(b, 0, choice);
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
  test("loss takes half the wallet and revives the fallen without victory services", () => {
    const { b, heroes } = begin("guard");
    const a = required(b.round.actors[0]);
    b.party.wallets[0] = 501;
    a.hp = a.mp = 0;
    a.status = 1;
    b.result = { outcome: "defeat", script: null, lead: b.encounter.lead, turns: 1 };
    const counter = (h: Hero, at: number) => Buffer.from(h.records).readUIntLE(60 + at, 3);
    b.party.steals.push({ member: 1, item: 1, held: false });
    const before = required(heroes[0]).seal();
    const { hero, events } = required(settle(lib, b, heroes, services).participants[0]);
    expect(hero.gold).toBe(250);
    expect(hero.party(0).stat("hp")).toBe(a.maxHp);
    expect(hero.party(0).stat("mp")).toBe(a.maxMp);
    expect(hero.party(0).status.has(0)).toBeFalse();
    expect(hero.party(0).status.has(1)).toBeFalse();
    expect(Buffer.from(hero.records).readUInt16LE(60 + 0x80)).toBe(
      Buffer.from(required(heroes[0]).records).readUInt16LE(60 + 0x80) + 1,
    );
    expect(events).toEqual(["stolen/1/false"]);
    for (const at of [0x40, 0x3c]) expect(counter(hero, at)).toBe(counter(required(heroes[0]), at) + 1);
    expect(required(heroes[0]).seal()).toEqual(before);
  });
  test("shared rewards preserve wallets, personal items, poison and each seat's service calls", () => {
    let { b, heroes } = begin("guest");
    for (const { id } of b.party.members) b = choose(b, id, { kind: "attack", target: 192, member: id });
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
    const dropRules = {
      ...lib,
      drops: () => [
        { item: 1, slot: 2 as const, index: 1, rate: 2 },
        { item: 2, slot: 1 as const, index: 1, rate: 2 },
      ],
    };
    const rolled = loot(dropRules, { ...b, party: { ...b.party, members: thieves } }, 0);
    expect(rolled.drops[0]).toEqual({ monster: d.monster, item: 1, slot: 2, thief: null });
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
    expect(() => settle(dropRules, b, heroes.slice(1), services)).toThrow();
    const { participants } = settle(dropRules, b, heroes, services);
    expect(participants.map((x) => x.hero.gold)).toEqual([600, 700, 800, 9999999]);
    for (const [i, { hero, events }] of participants.entries()) {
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
      if (i === 2) expect(events.some((e) => e.startsWith("item/"))).toBeFalse();
      else expect(events).toContain(`item/1/${hero.order[0]}`);
      expect(events.filter((e) => e === "credit")).toHaveLength(1);
      expect(events.filter((e) => e.startsWith("stolen/"))).toHaveLength(i === 1 ? 1 : 0);
      expect(events.filter((e) => e.startsWith("xp/"))).toEqual([`xp/${hero.order[0]}/${awards[i]}`]);
      expect(hero.held(0)).toEqual(Int16Array.from(required(b.round.actors[i]).held));
    }
    const guest = required(participants[1]).hero.party(0);
    expect(guest.tactic).toBe(changed.tactic);
    expect(guest.skills.has(3)).toBe(changed.learned.includes(3));
    expect(guest.status.has(1)).toBeTrue();
    expect(guest.stat("mp")).toBe(17);
  });
  test("a battle quest reads a round counter and marks a single completion", () => {
    const { b, heroes } = begin("guard"),
      hero = required(heroes[0]);
    hero.questState.fill(0);
    hero.questState[0] = 1;
    new DataView(hero.questState.buffer, hero.questState.byteOffset).setUint32(4, 0x10001, true);
    b.round.questCounters[0] = 7;
    const events = credit(hero, b.round, (id, call) => {
      const n = required(call(41, [0]));
      call(37, [id, n]);
      call(34, [0, required(call(14, [id]))]);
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
  test("regular map bosses and all legacy levels roll map treasure before thief attempts", () => {
    const sample: {
      boss: NonNullable<Encounter["boss"]>;
      monster: number;
      seed: string;
      rareGuaranteed: boolean;
      commonGuaranteed: boolean;
      expected: Pick<ReturnType<typeof loot>, "publicSeed" | "drops" | "discovered" | "map">;
    }[] = JSON.parse(read(`${dir}/maps.json`, "utf8"));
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
        const played = resolve(lib, choose(fight, 0, defend), p.attach);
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
