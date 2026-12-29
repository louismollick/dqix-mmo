import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom, view } from "@dqix/rom/rom";
import { advance, choose, flee, resolve, start, wait } from "../../src/battle/battle.ts";
import { type Contact, encounter } from "../../src/battle/encounter.ts";
import { settle } from "../../src/battle/rewards.ts";
import { rules } from "../../src/battle/tables.ts";
import { contact, encounterGroups, eventBattle, readEncounters } from "../../src/field/encounters.ts";
import { draw } from "../../src/field/loot.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { battleQuests } from "../../src/script.ts";
import { next, probe } from "./probe.ts";

type Case = {
  name: string;
  travel: number | null;
  contact: Pick<Contact, "lead" | "origin" | "group" | "bias">;
  seeds: { public: string; field: number; cycles: string };
  formation: {
    lead: number;
    groups: { monster: number; count: number }[];
    surprise: 0 | 1 | 2;
    public: string;
  };
  field: [number, string][];
  picker: [string, string][];
};

const dir = process.env.DQIX_REVIEW_TRIAL;
if (!dir) test.skip("battle contact recordings", () => {});
else {
  const romBytes = read(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => romBytes.subarray(i, i + n));
  const data = readEncounters(rom);
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = rules(
    rom,
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const cases: Case[] = JSON.parse(read(`${dir}/contacts.json`, "utf8"));
  if (cases.length !== 7) throw Error("Missing contact cases");
  for (const c of cases)
    test(`${c.name} rolls surprise and selects its formation from contact`, () => {
      // The visiting party fights on the host's map, using the local Hero's deftness.
      const h = Hero.read(read(`${dir}/${c.name}.sav`).subarray(slotSize));
      if (c.travel !== null) h.map = c.travel;
      const { lead, origin, group, bias } = c.contact;
      const hit = contact(data, encounterGroups(data, h.map, h.story), lead, group, origin, bias);
      if (c.name === "guard") expect(hit.limit).toBe(JSON.parse(read(`${dir}/limit.json`, "utf8")));
      const field: Case["field"] = [];
      const result = encounter(
        lib,
        lib.party([h]),
        hit,
        { ...c.seeds, cycles: BigInt(c.seeds.cycles) },
        p.attach,
        (source, seed) => {
          field.push([
            seed,
            source === "surprise" ? "RollSurpriseSide_ov017_021970a0" : "RollScriptedBattleId_ov017_021b8a34",
          ]);
        },
      );
      expect(field).toEqual(c.field);
      expect(p.draws).toEqual(c.picker);
      expect({
        lead: result.lead,
        groups: result.groups,
        surprise: result.surprise,
        public: result.seeds.public,
      }).toEqual(c.formation);
      if (c.name !== "quest" && c.name !== "count") return;

      if (c.name === "count") {
        // The original contact was staged to select a three-group script.
        // On success the public picker never runs and the lead stays zero.
        const fixed: { id: number; chance: number; formation: Case["formation"] } = JSON.parse(
          read(`${dir}/fixed.json`, "utf8"),
        );
        const draws: number[] = [];
        const replacement = encounter(
          lib,
          lib.party([h]),
          {
            ...hit,
            special: { id: fixed.id, chance: fixed.chance, groups: data.scripts.get(fixed.id)?.groups },
          },
          { ...c.seeds, cycles: BigInt(c.seeds.cycles) },
          undefined,
          (_, seed) => draws.push(seed),
        );
        expect(draws).toEqual(c.field.map(([seed]) => seed));
        expect({
          lead: replacement.lead,
          groups: replacement.groups,
          surprise: replacement.surprise,
          public: replacement.seeds.public,
        }).toEqual(fixed.formation);
      }

      const expected: {
        setup: Case["picker"];
        turn: Case["picker"];
        ambient: Case["field"];
        drops: number[];
        quest: string[];
      } = JSON.parse(read(`${dir}/${c.name}-turn.json`, "utf8"));
      let fight = start(lib, [h], result, p.attach);
      expect(p.draws).toEqual(expected.setup);
      if (c.name === "count") {
        const attempt = flee(lib, fight, p.attach);
        expect(attempt.result?.outcome).toBe("escaped");
        const original = Hero.read(read(`${dir}/escape.sav`).subarray(slotSize));
        const [returned] = settle(lib, attempt, [h], () => {}).participants;
        // Lifetime and current chapter each track attempts and successes.
        for (const [at, size] of [
          [0x34, 8],
          [0x74, 4],
        ] as const) {
          const start = 60 + at;
          expect(returned?.hero.records.slice(start, start + size)).toEqual(
            original.records.slice(start, start + size),
          );
        }
      }
      fight = choose(lib, fight, 0, { member: 0, kind: "attack", target: 192 });
      fight = resolve(lib, fight, p.attach);
      expect(p.draws).toEqual(expected.turn);
      while (wait(fight).kind === "action") fight = advance(fight);

      // Field spawns and presentation still run in parallel before loot.
      const random = { seed: result.seeds.field };
      for (const [seed, caller] of expected.ambient) {
        expect([
          "LoadPartyLineupScene_ov026_021dc440",
          "func_02073fdc",
          "PickFieldEncounterGroup_02073ec4",
          "UpdateCamera_0202e0a4",
          "UpdateFieldMonsterSpawn_020733d8",
          "func_ov000_021663a0",
        ]).toContain(caller);
        draw(random);
        expect(random.seed).toBe(seed);
      }
      fight.encounter.seeds.field = random.seed;
      const script = battleQuests((n) => view(rom.file(`data/scenario/quest_btl_${n}.stb`)));
      const end = settle(lib, fight, [h], script);
      expect(end.rolls).toEqual(expected.drops);
      expect(end.publicRolls).toEqual(expected.quest);
      const reference = JSON.parse(read(`${dir}/settlement.json`, "utf8"));
      expect(end.participants.map(({ events, gold }) => ({ events, gold }))).toEqual(reference[c.name]);
      if (c.name === "count") {
        const original = Hero.read(read(`${dir}/count-end.sav`).subarray(slotSize));
        expect(end.participants[0]?.hero.questState).toEqual(original.questState);
        // A separate reference run set the inspection flag on the same
        // tally just before the original updated the monster list.
        const marked = Hero.read(read(`${dir}/mark.sav`).subarray(slotSize));
        const defeated = fight.round.defeated.map((d) => ({ ...d, flags: 1 }));
        const inspected = settle(lib, { ...fight, round: { ...fight.round, defeated } }, [h], script);
        expect(inspected.participants[0]?.hero.monsters).toEqual(marked.monsters);
        expect(marked.monsters).not.toEqual(original.monsters);
        // Only one enemy was defeated. The other fled.
        const kill = fight.round.kills.find((k) => !(k.flags & 0x36));
        if (!kill) throw Error("Expected a qualifying kill");
        for (const kills of [fight.round.kills.filter((k) => k !== kill), [...fight.round.kills, kill]]) {
          const changed = { ...fight, round: { ...fight.round, kills } };
          const control = settle(lib, changed, [h], script);
          expect(control.participants[0]?.hero.questState).not.toEqual(original.questState);
        }
      }
    });

  test("the second scripted victory preserves every party member through settlement", () => {
    const input: {
      script: number;
      seeds: Case["seeds"];
      turns: { draws: Case["picker"]; camera: Case["picker"] }[];
    } = JSON.parse(read(`${dir}/second-fight.json`, "utf8"));
    const hero = Hero.read(read(`${dir}/chapter-10632.sav`).subarray(slotSize));
    const entry = eventBattle(data, input.script, { ...input.seeds, cycles: BigInt(input.seeds.cycles) });
    let battle = start(lib, [hero], entry, p.attach);
    expect(p.draws).toEqual([]);
    for (const turn of input.turns) {
      const prompt = wait(battle);
      if (prompt.kind !== "choose") throw Error("No player turn");
      for (const member of prompt.members)
        battle = choose(lib, battle, 0, { member, kind: "attack", target: 192 });
      battle = resolve(lib, battle, p.attach);
      expect(p.draws).toEqual(turn.draws);
      while (wait(battle).kind === "action") battle = advance(battle);
      for (const [seed, caller] of turn.camera) {
        expect(caller).toBe("StartActorTargetCamera_ov000_0216e678");
        battle.round.battleSeed = next(battle.round.battleSeed);
        expect(battle.round.battleSeed).toBe(seed);
      }
    }
    const quests = battleQuests((n) => view(rom.file(`data/scenario/quest_btl_${n}.stb`)));
    const end = settle(lib, battle, [hero], quests);
    expect(end.result.outcome).toBe("victory");
    expect(end.rolls).toEqual([]);
    const reference = JSON.parse(read(`${dir}/settlement.json`, "utf8"));
    expect(end.participants.map(({ events, gold }) => ({ events, gold }))).toEqual(reference.chapter);
    const actual = end.participants[0]?.hero;
    if (!actual) throw Error("Missing Hero");
    const expected = Hero.read(read(`${dir}/chapter-14195.sav`).subarray(slotSize));
    expect(actual.order).toEqual(expected.order);
    for (const i of expected.order.keys()) {
      expect(actual.party(i).record).toEqual(expected.party(i).record);
      expect(actual.held(i)).toEqual(expected.held(i));
    }
    expect(actual.bag).toEqual(expected.bag);
    expect(actual.equipmentBag).toEqual(expected.equipmentBag);
    expect(actual.importantBag).toEqual(expected.importantBag);
  });
}
