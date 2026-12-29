import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Rom, view } from "@dqix/rom/rom";
import { credit, type QuestBattle, type QuestScript } from "../../src/battle/quests.ts";
import { generation } from "../../src/grotto/generate.ts";
import { Hero } from "../../src/hero.ts";
import { type Items, readItems } from "../../src/items.ts";
import { required } from "../../src/records.ts";
import { battleQuests } from "../../src/script.ts";
import { restore } from "../restore.ts";

type Banks = { quest: string; flags: string; bag: string };
type Input = Banks & { id: number; map: number; round: QuestBattle };
type Result = Banks & {
  calls: number[];
  seed: string;
  message: number;
  numbers: number[];
  monster: number;
  fade: boolean;
  event: number;
};

function play(start: Uint8Array, input: Input, program: QuestScript, items: Items, reload: boolean) {
  let hero = Hero.read(start);
  hero.map = input.map;
  hero.questState.set(Buffer.from(input.quest, "hex"));
  hero.flags.bytes.set(Buffer.from(input.flags, "hex"));
  const bag = Buffer.from(input.bag, "hex");
  const { ids, counts } = hero.importantBag;
  new Uint8Array(ids.buffer, ids.byteOffset, ids.byteLength).set(bag.subarray(0, ids.byteLength));
  counts.set(bag.subarray(ids.byteLength));
  if (reload) hero = Hero.read(hero.seal());
  const calls: number[] = [];
  const events = credit(
    hero,
    reload ? restore(input.round) : input.round,
    (id, call) => {
      expect(id).toBe(input.id);
      program(id, (n, args) => {
        calls.push(n);
        return call(n, args);
      });
    },
    items,
  );
  return { hero, events, calls };
}

const { DQIX_JOINED_TRIAL: joined, DQIX_ROM: path } = process.env;
if (!joined || !path) test.skip("battle quest program recordings", () => {});
else {
  const read = (name: string) => readFileSync(join(joined, "../quest-battle-1", name));
  const start = read("start.bin");
  const inputs: Input[] = JSON.parse(read("inputs.json").toString());
  const observed: Result[] = JSON.parse(read("observed.json").toString());
  const bytes = readFileSync(path),
    rom = new Rom((i, n) => bytes.subarray(i, i + n)),
    items = readItems(rom);
  const program = battleQuests((n) => view(rom.file(`data/scenario/quest_btl_${n}.stb`)));
  test("two active quests each count the same defeat once", () => {
    const pair = (part: string) => readFileSync(join(joined, "../quest-pair-1", `${part}.json`), "utf8");
    const { start, round }: { start: string; round: QuestBattle } = JSON.parse(pair("input"));
    const expected: { quest: string; calls: number[][] } = JSON.parse(pair("observed"));
    expect(round.kills).toHaveLength(1);
    expect(expected.calls).toHaveLength(2);
    for (const reload of [false, true]) {
      const initial = Hero.read(Buffer.from(start, "base64"));
      const hero = reload ? Hero.read(initial.seal()) : initial;
      const calls: number[][] = [];
      credit(
        hero,
        reload ? restore(round) : round,
        (id, call) => {
          const row = [id];
          calls.push(row);
          program(id, (native, args) => {
            row.push(native);
            return call(native, args);
          });
        },
        items,
      );
      expect(calls).toEqual(expected.calls);
      expect(Buffer.from(hero.questState).toString("hex")).toBe(expected.quest);
    }
  });
  test("quest map checks read the generated floor, boss room and map name parts", () => {
    const file = (name: string) => readFileSync(join(joined, "../quest-grotto-2", name), "utf8");
    const floors: { seed: number; quality: number; map: number; floor: number }[] = JSON.parse(
      file("inputs.json"),
    );
    const answers: { results: number[] }[] = JSON.parse(file("observed.json"));
    const code = new WebAssembly.Module(readFileSync(new URL("../../build/rules.wasm", import.meta.url)));
    const lib = generation(rom, code);
    expect(floors.length).toBeGreaterThan(0);
    expect(answers.length).toBe(floors.length);
    for (const [i, { seed, quality, map, floor }] of floors.entries()) {
      const hero = Hero.read(start);
      hero.map = map;
      const round: QuestBattle = {
        kills: [],
        turns: 1,
        questCounters: [],
        publicSeed: "13",
        grotto: { kind: "regular", floor, ...lib.questDetails(seed, quality) },
      };
      const readFloor = (battle: QuestBattle) => {
        const answers: (number | null | undefined)[] = [];
        credit(hero, battle, (_, call) => {
          for (const n of [29, 35, 36, 42, 46, 47, 48]) answers.push(call(n, []));
        });
        return answers;
      };
      const expected = required(answers[i]).results;
      expect(readFloor(round)).toEqual(expected);
      expect(readFloor(restore(round))).toEqual(expected);
    }
  });
  // A staged encounter at the original quest phase. The probe records
  // the message slot before dismissal, and the banks after the VM goes idle.
  test("every battle-enabled quest matches the original dispatch and writes", () => {
    expect(new Set(inputs.map((x) => x.id)).size).toBe(112);
    expect(observed.length).toBe(inputs.length);
    expect(new Set(observed.flatMap((x) => x.calls)).size).toBe(46);
    for (const [i, input] of inputs.entries()) {
      const expected = required(observed[i]);
      const { hero, events, calls } = play(start, input, program, items, false);
      const again = play(start, input, program, items, true);
      expect(again.calls).toEqual(calls);
      expect(again.events).toEqual(events);
      expect(Buffer.from(again.hero.seal()).equals(hero.seal())).toBeTrue();
      expect(calls).toEqual(expected.calls);
      const equal = (bytes: Uint8Array, hex: string) =>
        expect(Buffer.from(bytes).equals(Buffer.from(hex, "hex"))).toBeTrue();
      equal(hero.questState, expected.quest);
      equal(hero.flags.bytes, expected.flags);
      const { ids, counts } = hero.importantBag;
      equal(
        Buffer.concat([Buffer.from(ids.buffer, ids.byteOffset, ids.byteLength), Buffer.from(counts)]),
        expected.bag,
      );
      const messages = events.filter((e) => e.kind === "questMessage");
      expect(messages).toHaveLength(Number(expected.message > 0));
      for (const m of messages) {
        expect(m.message).toBe(expected.message);
        expect(m.numbers).toEqual(expected.numbers);
        expect(m.monster ?? 0).toBe(expected.monster);
        expect(m.fade ?? false).toBe(expected.fade);
      }
      expect(events.filter((e) => e.kind === "questScene").map((e) => e.event)).toEqual(
        expected.event ? [expected.event] : [],
      );
      expect(events.filter((e) => e.kind === "questRoll").at(-1)?.seed ?? input.round.publicSeed).toBe(
        expected.seed,
      );
    }
  });
}
