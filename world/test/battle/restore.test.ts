import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { readProgram } from "@dqix/rom/program";
import { Rom } from "@dqix/rom/rom";
import { arena, B, member } from "../../src/battle/arena.ts";
import { advance, type Battle, choose, joint, resolve, start, wait } from "../../src/battle/battle.ts";
import { actions } from "../../src/battle/events.ts";
import { snapshot } from "../../src/battle/record.ts";
import { settle } from "../../src/battle/rewards.ts";
import { rules } from "../../src/battle/tables.ts";
import { type Encounter, required } from "../../src/battle/types.ts";
import { Hero } from "../../src/hero.ts";
import { coupOrder } from "./panel.ts";

const dir = process.env.DQIX_BATTLE_TRIAL;
if (!dir) test.skip("battle restore recordings", () => {});
else {
  const bytes = read(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const lib = rules(
    rom,
    new WebAssembly.Module(read(new URL("../../build/rules.wasm", import.meta.url))),
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const { input }: { input: { heroes: string[] } } = JSON.parse(read(`${dir}/fin2.json`, "utf8"));
  const heroes = input.heroes.map((s) => Hero.read(Buffer.from(s, "hex")));
  const combat = required(readProgram(rom).find((m) => m.name === "ov000"));
  const jobs = Buffer.from(combat.bytes);
  const joints = new Set(
    Array.from({ length: 12 }, (_, i) => jobs.readUInt16LE(0x218342a - combat.base + 2 * (i + 1))),
  );
  const reload = (b: Battle): Battle => JSON.parse(JSON.stringify(b));

  function awards(b: Battle) {
    const { participants, ...reward } = settle(lib, b, heroes, () => {});
    return { ...reward, participants: participants.map(({ hero, ...p }) => ({ ...p, save: hero.seal() })) };
  }
  const formation: Encounter = {
    lead: 107,
    script: null,
    surprise: 0,
    groups: [{ monster: 107, count: 2 }],
    seeds: { public: "5", battle: "9", field: 5 },
  };
  function compare(id: number, mode: "joint" | "self" | "enemy") {
    const enc = { ...formation, seeds: { public: String(id), battle: String(id * 7), field: 5 } };
    let b = start(lib, heroes, enc);
    const live = arena(lib, b.party, enc);
    const n = b.party.members.length;
    const alive = b.alive.slice();
    const party = structuredClone(b.party);
    let prior = b.round;
    if (mode === "joint") {
      required(b.party.members[0]).joint = id;
      for (const [i, m] of b.party.members.entries()) {
        const a = required(b.round.actors[i]);
        a.actionFlags |= 1 << 27;
        live.mem.writeUInt32LE(a.actionFlags, required(live.stats[i]) + 56);
        b = reload(choose(lib, b, 0, coupOrder(lib, b, m.id)));
      }
      b = joint(b, 0, id, 0);
    } else {
      // Inject at dispatch to exercise enemy-only moves too. Leave the other
      // members defending so the command can change the following round.
      b.choices = b.party.members.map(({ id: member }) =>
        member
          ? { member, kind: "defend" }
          : { member, kind: "ability", id, target: mode === "self" ? 0 : 192 },
      );
    }
    for (let turn = 1; turn <= 30; turn++) {
      const label = `${mode} ${id} turn ${turn}`;
      for (const [i, count] of alive.entries()) if (prior.actors[i]?.hp) alive[i] = count + 1;
      live.turn(b.choices);
      const round = snapshot(live, n);
      b = resolve(lib, reload(b));
      expect(b.events, label).toEqual(actions(live.mem));
      expect(b.round, label).toEqual(round);
      prior = round;
      expect(b.round.experienceMultiplier, label).toBe(live.mem.readFloatLE(B + 0x8e3c));
      expect(b.round.goldMultiplier, label).toBe(live.mem.readFloatLE(B + 0x8e40));
      expect(b.round.metalExperience, label).toBe(live.mem.readUInt32LE(B + 0x8e34));
      for (const [i, m] of b.party.members.entries()) {
        expect(m.remainingSkillPoints, label).toBe(live.mem.readUInt16LE(member(i) + 0x564));
      }
      b = reload(b);
      while (wait(b).kind === "action") b = reload(advance(b));
      if (b.result) {
        // Settle a second time directly from the live arena, without borrowing
        // the restored party, wallet, inventory changes or survival counters.
        party.wallets[0] = live.mem.readUInt32LE(live.G + 0x2a04 + 0xf6c);
        party.monsters = Array.from(live.mem.subarray(live.G + 0x75f0, live.G + 0x7ac0));
        party.steals = live.steals;
        for (const [i, m] of party.members.entries()) {
          const at = member(i) + 0x850 + 12 * m.job;
          m.remainingSkillPoints = live.mem.readUInt16LE(member(i) + 0x564);
          m.seed = Array.from(live.mem.subarray(at, at + 12));
        }
        expect(awards(b), label).toEqual(awards({ ...b, party, alive, round }));
        return;
      }
      const prompt = wait(b);
      if (prompt.kind !== "choose") throw Error(label);
      const target =
        round.actors.findIndex((a) => a.enemy && a.hp && !a.enemy.dead && !a.enemy.fled) - n + 192;
      for (const member of prompt.members) b = reload(choose(lib, b, 0, { member, kind: "attack", target }));
    }
    throw Error(`Command ${id} did not finish`);
  }
  test("every joint action through settlement, live and restored after every wait", () => {
    expect(joints.size).toBe(6);
    for (const id of joints) compare(id, "joint");
  });
  test("every command through settlement, live and restored after every wait", () => {
    const { moves } = arena(lib, lib.party(heroes), formation);
    expect(moves.size).toBe(681);
    for (const id of moves.keys()) {
      compare(id, "enemy");
      compare(id, "self");
    }
  }, 120000);
}
