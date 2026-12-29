import { expect, test } from "bun:test";
import { readFileSync as read, readdirSync } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import { object, S } from "../../src/battle/arena.ts";
import { advance, type Battle, choose, resolve, start, wait } from "../../src/battle/battle.ts";
import { type Contact, encounter } from "../../src/battle/encounter.ts";
import type { BattleAction } from "../../src/battle/events.ts";
import { enemyTargets } from "../../src/battle/options.ts";
import { rules } from "../../src/battle/tables.ts";
import type { Choice, Encounter } from "../../src/battle/types.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { probe } from "./probe.ts";

type Fighter = Battle["round"]["actors"][number];
type Fight = {
  changes?: {
    i: number;
    stats: Partial<
      Pick<
        Fighter,
        "hp" | "mp" | "status" | "timedEffects" | "stance" | "tension" | "statusTypes" | "buffStages"
      >
    >;
    duration?: number;
    wear?: number;
  }[];
  encounter: Encounter;
  value?: number;
  turns: {
    cmd: Choice;
    events: BattleAction[];
    stats: string[];
    draws: [string, string][];
    outcome: number;
    gold: number;
    experience: number;
  }[];
};
const dir = process.env.DQIX_BATTLE_TRIAL;
if (!dir) test.skip("battle breadth recordings", () => {});
else {
  const rom = read(process.env.DQIX_ROM ?? "");
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)), true);
  const lib = rules(
    new Rom((i, n) => rom.subarray(i, i + n)),
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const files = (name: string) => read(join(dir, `${name}.json`), "utf8");
  const { input }: { input: { heroes: string[]; encounter: Encounter } } = JSON.parse(files("guard"));
  const heroes = input.heroes.map((s) => Hero.read(Buffer.from(s, "hex")));
  test("formation, limits, surprise and clock-derived battle seeds", () => {
    const sample: {
      contact: Omit<Contact, "rows"> & { rows: string };
      seeds: { public: string; field: number; cycles: string };
      expected: Encounter;
    }[] = JSON.parse(files("formations"));
    const party = lib.party(heroes);
    expect(sample.length).toBe(384);
    for (const { contact, seeds, expected } of sample) {
      expect(
        encounter(
          lib,
          party,
          { ...contact, rows: Buffer.from(contact.rows, "hex") },
          { ...seeds, cycles: BigInt(seeds.cycles) },
          p.attach,
        ),
      ).toEqual(expected);
    }
  });
  for (const [name, count, title] of [
    ["all", 440, "every monster and form"],
    ["rare", 681, "every command ID"],
    ["statuses", 681, "every command against poison, paralysis, dazzle and timed protection"],
    ["envenom", 681, "every command against envenomation, stance and expiring effects"],
    ["steals", 192, "theft attempts match the original action and item transfer"],
    ["broad", 230, "whole fights from seed through outcome"],
    ["../battle-gaps/turns", 100, "lethal hits, self-targets, buff limits and status expiration"],
  ] as const) {
    test(title, () => {
      // Recaptured with the native scene's enemy rebuild between the turn
      // calculation and recovery. The starts and command sequences are unchanged.
      const scene = name === "all" || name === "broad";
      const sample: Fight[] = JSON.parse(files(scene ? `../battle-scenes-1/${name}` : name));
      expect(sample.length).toBe(count);
      const ids = new Set<number>();
      let random = 0x5ca1ab1e;
      function checkpoint(b: Battle): Battle {
        random = (Math.imul(random, 1664525) + 1013904223) >>> 0;
        return random & 0x80000000 ? JSON.parse(JSON.stringify(b)) : b;
      }
      let stolen = 0;
      for (const { encounter, turns, value, changes } of sample) {
        let b = checkpoint(start(lib, heroes, encounter, p.attach));
        // Change just the inputs varied in the C++ trial. Keep the rest of the
        // fighter and the action order from the normal battle setup.
        for (const { i, stats, duration, wear } of changes ?? []) {
          const fighter = b.round.actors[i];
          if (!fighter) throw Error("Missing fighter");
          Object.assign(fighter, stats);
          if (duration !== undefined) fighter.durations.fill(duration);
          if (wear !== undefined) fighter.wear.fill(wear);
        }
        const injected = !!changes || name === "rare" || name === "statuses" || name === "envenom";
        if (!injected) ids.add(encounter.lead);
        if (name === "statuses" || name === "envenom") {
          const target = b.round.actors[1];
          if (!target) throw Error("Missing status target");
          const severe = name === "envenom";
          target.status |= 0x4a;
          target.timedEffects |= 64;
          target.statusTypes |= severe ? 2 : 1;
          target.tension = severe ? 3 : 2;
          if (severe) target.stance = 1;
          for (const slot of [0, 3, 30]) {
            target.durations[slot] = (slot === 0) === severe ? 3 : 1;
            target.wear[slot] = 5;
          }
        }
        for (const [i, t] of turns.entries()) {
          const label = `${encounter.lead}/${encounter.seeds.battle} turn ${i + 1}`;
          // The reference injects every command, including enemy-only effects, at
          // the calculation boundary. Only whole fights go through player validation.
          if (injected && t.cmd.kind === "ability") {
            ids.add(t.cmd.id);
            b = { ...b, choices: [t.cmd] };
          } else if (t.cmd.kind === "attack" && !enemyTargets(b).includes(t.cmd.target)) {
            // The recording injected a defeated slot. The calculator spends a
            // draw retargeting it, even though the panel refuses that order.
            expect(() => choose(b, 0, t.cmd), label).toThrow("Invalid target");
            b = { ...b, choices: [t.cmd] };
          } else b = choose(b, 0, t.cmd);
          b = resolve(lib, checkpoint(b), p.attach);
          expect(p.draws, label).toEqual(t.draws);
          expect(b.events, label).toEqual(t.events);
          if (name === "steals") {
            expect(b.party.steals.map((x) => x.item)).toEqual(value ? [value] : []);
            if (value) stolen++;
          }
          expect(b.round.outcome, label).toBe(t.outcome);
          expect(b.round.gold, label).toBe(t.gold);
          expect(b.round.experience, label).toBe(t.experience);
          expect(b.round.actors.length, label).toBe(t.stats.length);
          for (const [j, stats] of t.stats.entries()) {
            const at = j === 0 ? object(0) + 0x200 : S + 0x158 + (j - 1) * 164;
            expect(p.mem.toString("hex", at, at + 162), label).toBe(stats);
            const recorded = Buffer.from(stats, "hex");
            const actor = b.round.actors[j];
            expect(actor?.stance, label).toBe(recorded.readUInt8(33));
            expect(actor?.rageTarget, label).toBe(recorded.readInt16LE(46));
            expect(actor?.buffStages, label).toBe(recorded.readUInt32LE(88));
          }
          while (wait(b).kind === "action") b = checkpoint(advance(b));
        }
        if (name === "broad") expect(wait(checkpoint(b)).kind).toBe("result");
      }
      expect(ids.size).toBe(name === "all" ? 438 : name === "../battle-gaps/turns" ? 29 : count);
      if (name === "steals") expect(stolen).toBe(50);
    }, 120000);
  }
  test("a restored turn from every card, rotating all six tactics", () => {
    const root = join(dir, "..");
    const cards = ["story-saves", "second-movie/saves", "player-saves"].flatMap((folder) =>
      readdirSync(join(root, folder))
        .filter((f) => f.endsWith(".sav"))
        .sort()
        .map((f) => join(root, folder, f)),
    );
    expect(cards.length).toBe(1250);
    const tactics = new Set<number>(),
      sizes = new Set<number>();
    for (const [i, path] of cards.entries()) {
      const card = read(path);
      const offset = card[slotSize + 21] === 1 ? slotSize : 0;
      const hero = Hero.read(card.subarray(offset, offset + slotSize));
      sizes.add(hero.order.length);
      if (hero.order.length > 1 && !hero.party(1).npcKind) hero.party(1).tactic = i % 6;
      const lead = lib.battle.readUInt16LE(4 + (i % (lib.battle.readUInt32LE() & 4095)) * 132) & 32767;
      const encounter = {
        ...input.encounter,
        lead,
        groups: [{ monster: lead, count: 1 }],
        seeds: { battle: (19 + 103 * i).toString(16), public: (5 + i).toString(16), field: i },
      };
      let b = start(lib, [hero], encounter, p.attach);
      const prompt = wait(b);
      if (prompt.kind !== "choose") throw Error("Expected first turn");
      for (const m of b.party.members) tactics.add(m.tactic);
      for (const member of prompt.members) b = choose(b, 0, { member, kind: "attack", target: 192 });
      const live = resolve(lib, b, p.attach);
      for (const [j, m] of b.party.members.entries()) expect(p.mem.readUInt16LE(object(j) + 4)).toBe(m.id);
      const draws = p.draws.slice();
      const restored = resolve(lib, JSON.parse(JSON.stringify(b)), p.attach);
      expect(restored).toEqual(JSON.parse(JSON.stringify(live)));
      expect(p.draws).toEqual(draws);
    }
    expect(tactics.size).toBe(6);
    expect(sizes.size).toBe(4);
  }, 600000);
}
