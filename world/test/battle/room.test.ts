import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom } from "@dqix/rom/rom";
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
  give: (_: Hero, item: number) => [`item/${item}`],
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
  const defend = { kind: "defend", member: 0 } as const;
  test("missing choices, dead actors and foreign seats never consume a turn", () => {
    const { b } = begin("guest");
    expect(() => resolve(lib, b, p.attach)).toThrow("Not ready");
    expect(() => flee(lib, b, p.attach)).toThrow("Unexpected flee");
    expect(() => choose(b, 1, defend)).toThrow("Unexpected command");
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
      expect(wait(pending)).toEqual({ kind: "choose", members: [] });
      const done = drain(resolve(lib, JSON.parse(JSON.stringify(pending)), p.attach));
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
    const before = required(heroes[0]).seal();
    const { hero, events } = required(settle(lib, b, heroes, services).participants[0]);
    expect(hero.gold).toBe(250);
    expect(hero.party(0).stat("hp")).toBe(a.maxHp);
    expect(hero.party(0).stat("mp")).toBe(a.maxMp);
    expect(hero.party(0).status.has(0)).toBeFalse();
    expect(events).toEqual([]);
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
    const { participants } = settle(dropRules, b, heroes, services);
    expect(participants.map((x) => x.hero.gold)).toEqual([600, 700, 800, 9999999]);
    for (const [i, { hero, events }] of participants.entries()) {
      expect(events.filter((e) => e === "credit")).toHaveLength(1);
      expect(events.filter((e) => e.startsWith("stolen/"))).toHaveLength(i === 1 ? 1 : 0);
      expect(events.filter((e) => e.startsWith("xp/"))).toEqual([`xp/${hero.order[0]}/${awards[i]}`]);
      expect(hero.held(0)).toEqual(Int16Array.from(required(b.round.actors[i]).held));
    }
    const guest = required(participants[1]).hero.party(0);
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
}
