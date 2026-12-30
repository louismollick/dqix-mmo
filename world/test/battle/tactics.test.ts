import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { gunzipSync } from "node:zlib";
import { Rom } from "@dqix/rom/rom";
import { object, S, U } from "../../src/battle/arena.ts";
import {
  advance,
  type Battle,
  changeWeapon,
  choose,
  configure,
  joint,
  resolve,
  start,
  wait,
} from "../../src/battle/battle.ts";
import { settle } from "../../src/battle/rewards.ts";
import { rules } from "../../src/battle/tables.ts";
import { type Encounter, required } from "../../src/battle/types.ts";
import { Hero } from "../../src/hero.ts";
import { storage } from "../../src/items.ts";
import { deep } from "../restore.ts";
import { coupOrder, recorded } from "./panel.ts";
import { probe, recordedEvents } from "./probe.ts";

type Fight = {
  hero: string;
  joint?: number;
  enc: Encounter;
  tactics: number[];
  changes: ({
    j: number;
    charge?: boolean;
  } & Partial<
    Pick<Battle["round"]["actors"][number], "hp" | "mp" | "status" | "timedEffects" | "tension">
  >)[];
  commands: Battle["choices"][];
  weapons?: { id: number; item: number }[];
  menu?: Parameters<typeof configure>[2][][];
};
type Turn = {
  events: ReturnType<typeof recordedEvents>;
  stats: [number, string][];
  held: [number, number[]][];
  bag?: Battle["weapons"][number];
  positions?: [number, boolean, number][];
  panels?: [number, number[]][];
  worn?: [number, number[]][];
  draws: [string, string][];
  outcome: number;
  experience: number;
  gold: number;
};

const root = process.env.DQIX_BATTLE_TRIAL;
if (!root) test.skip("recorded tactics", () => {});
else {
  const data = read(process.env.DQIX_ROM ?? "");
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = rules(
    new Rom((i, n) => data.subarray(i, i + n)),
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );

  // Only player commands are supplied. Companions and monsters choose their
  // actions and targets each round, including after merges and summons.
  function play(input: Fight, reload: boolean, items: boolean) {
    const hero = Hero.read(Buffer.from(input.hero, "hex"));
    for (const [i, id] of hero.order.entries()) hero.party(i).tactic = required(input.tactics[id]);
    const pause = (b: Battle): Battle => (reload ? JSON.parse(JSON.stringify(b)) : b);
    // These trials assigned the supplied groups directly to actor slots,
    // skipping LoadBattleMonsters. Keep that order and the recorded lead.
    let b = start(lib, [hero], { ...input.enc, lead: 0 }, p.attach);
    b.encounter = input.enc;
    if (input.enc.script === null) b.round.leadMonster = input.enc.lead;
    for (const { j, charge, ...stats } of input.changes) {
      const actor = required(b.round.actors[j]);
      Object.assign(actor, stats);
      if (charge) actor.actionFlags |= 1 << 27;
    }
    const turns: Turn[] = [];
    for (const commands of input.commands) {
      b = pause(b);
      const weapon = input.weapons?.[turns.length];
      if (weapon) b = pause(changeWeapon(lib, b, 0, hero, weapon.id, weapon.item, p.attach));
      for (const change of input.menu?.[turns.length] ?? []) b = pause(configure(b, 0, change));
      if (!turns.length && input.joint) {
        const first = required(commands[0]);
        if (first.kind !== "coup") throw Error("Missing joint command");
        for (const member of b.party.members) b = pause(choose(lib, b, 0, coupOrder(lib, b, member.id)));
        b = pause(joint(b, 0, input.joint, first.target));
      } else for (const cmd of commands) b = pause(recorded(lib, b, 0, cmd));
      b = resolve(lib, b, p.attach);
      const stats: Turn["stats"] = b.round.actors.flatMap((actor, i): Turn["stats"] => {
        const member = b.party.members[i];
        if (!member && !actor.enemy) return [];
        const enemy = i - b.party.members.length;
        const at = member ? object(i) + 0x200 : S + 0x158 + enemy * 164;
        return [[member?.id ?? 192 + enemy, p.mem.toString("hex", at, at + 162)]];
      });
      const { outcome, experience, gold } = b.round;
      turns.push({
        events: recordedEvents(b.events, p.mem),
        ...(input.weapons ? { bag: required(b.weapons[0]) } : {}),
        ...(input.menu
          ? {
              positions: b.party.members
                .map((m): [number, boolean, number] => [m.id, m.backRow, m.tactic])
                .sort(([a], [b]) => a - b),
            }
          : {}),
        ...(items
          ? {
              panels: b.party.members
                .map(({ id }): [number, number[]] => {
                  const panel = U + 0x958 + id * 0x448;
                  const slots = Array.from({ length: 16 }, (_, j) => {
                    const ptr = p.mem.readUInt32LE(panel + 0x3f0 + 4 * j);
                    return ptr ? p.mem.readInt16LE(ptr + 24) : -1;
                  });
                  return [id, slots];
                })
                .sort(([a], [b]) => a - b),
              worn: b.party.members
                .map((m): [number, number[]] => [m.id, m.equipment.slice(0, 10).map((e) => e.item)])
                .sort(([a], [b]) => a - b),
            }
          : {}),
        held: b.party.members.map((m): [number, number[]] => [m.id, m.held]).sort(([a], [b]) => a - b),
        draws: [...p.draws],
        stats: stats.sort(([a], [b]) => a - b),
        outcome,
        experience,
        gold,
      });
      while (wait(b).kind === "action") b = advance(pause(b));
    }
    if (items) {
      const result = settle(lib, pause(b), [hero], () => {});
      const saved = Hero.read(required(result.participants[0]).hero.seal());
      const last = required(turns.at(-1));
      if (last.bag) {
        const bag = storage(saved, required(lib.hero.wardrobe[0]));
        expect(
          Bun.deepEquals({ ids: Array.from(bag.ids), counts: Array.from(bag.counts) }, last.bag),
          "weapon bag after saving",
        ).toBeTrue();
      }
      for (const [id, backRow, tactic] of last.positions ?? []) {
        const member = saved.party(saved.order.indexOf(id));
        expect([member.backRow, member.tactic]).toEqual([backRow, tactic]);
      }
      for (const [id, worn] of required(last.worn)) {
        const actual = Array.from(saved.party(saved.order.indexOf(id)).equipment);
        expect(Bun.deepEquals(actual, worn), "equipment after saving").toBeTrue();
      }
    }
    return turns;
  }

  for (const [set, directory, count] of [
    ["normal", "battle-tactics-3", 29],
    ["items", "battle-items-1", 6],
    ["menu", "battle-menu-2", 6],
    ["spells", "battle-spells-1", 1],
    ["deep", "battle-tactics-3", 209],
  ] as const) {
    if (set === "deep" && !deep) continue;
    const items = set === "items" || set === "menu";
    test(`tactics and monster choices with equipment and enemy transformations (${set})`, () => {
      const load = (name: string) =>
        JSON.parse(gunzipSync(read(`${root}/../${directory}/${set}-${name}.json.gz`)).toString());
      const inputs: Fight[] = load("inputs"),
        outcomes: Turn[][] = load("observed");
      expect(inputs.length).toBe(count);
      expect(outcomes.length).toBe(inputs.length);
      for (const [i, input] of inputs.entries()) {
        const expected = required(outcomes[i]);
        for (const reload of [false, true]) {
          const actual = play(input, reload, items);
          expect(actual.length).toBe(expected.length);
          for (const [j, turn] of actual.entries()) {
            const reference = required(expected[j]);
            for (const key of Object.keys(turn) as (keyof Turn)[])
              expect(Bun.deepEquals(turn[key], reference[key]), `fight ${i} turn ${j} ${key}`).toBeTrue();
          }
        }
      }
    }, 600000);
  }
}
