import { describe, expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { readProgram } from "@dqix/rom/program";
import { Rom, view } from "@dqix/rom/rom";
import { credit, type QuestBattle } from "../src/battle/quests.ts";
import type { Round } from "../src/battle/record.ts";
import { award, chooseTitle, earned, readAccolades } from "../src/collection.ts";
import { type Choice, page } from "../src/dialogue.ts";
import { leaveEvent, startEvent, updateEvent } from "../src/event.ts";
import { readFacilities } from "../src/facilities.ts";
import { Hero, Member, slotSize } from "../src/hero.ts";
import { inventory } from "../src/inventory.ts";
import { giveItem, readItems } from "../src/items.ts";
import { advance, offers } from "../src/progress.ts";
import { required } from "../src/records.ts";
import * as vm from "../src/script.ts";
import { battleQuests } from "../src/script.ts";
import { readSelection, selectAccolades } from "../src/selection.ts";
import { animationTicks } from "../src/stage.ts";
import { readHeroRules } from "../src/stats.ts";
import { type Action, act, type Scene, type StoryData, triggers } from "../src/story.ts";
import { restore } from "./restore.ts";

const dir = process.env.DQIX_STORY_TRIAL;
function rom() {
  const b = readFileSync(process.env.DQIX_ROM ?? "");
  return new Rom((at, length) => b.subarray(at, at + length));
}
function read(name: string) {
  return readFileSync(`${dir}/${name}`);
}
function data(name: string) {
  const b = read(`${name}.bin`);
  return new DataView(b.buffer, b.byteOffset, b.length);
}
function input(name: string) {
  const before = read(`${name}.sav`);
  return { before, hero: Hero.read(before.subarray(slotSize)) };
}
function controls(): StoryData["controls"] {
  return JSON.parse(read("controls.json").toString());
}
function advanceTime(hero: Hero, elapsed: number) {
  hero.playTime += elapsed;
  const records = new DataView(hero.records.buffer, hero.records.byteOffset);
  const seconds =
    records.getUint16(0xa4, true) * 3600 + records.getUint8(0xa6) * 60 + records.getUint8(0xa7) + elapsed;
  records.setUint16(0xa4, Math.floor(seconds / 3600), true);
  records.setUint8(0xa6, Math.floor(seconds / 60) % 60);
  records.setUint8(0xa7, seconds % 60);
}

type Boot = {
  name: string;
  elapsed: number;
  gatherUpdates: number;
  solid: boolean;
  radius: number;
  npcRadius: number;
  nearest: [number, number, number];
};

// Independent boot of the pre-conversation save gives elapsed field updates
// and placement after floor collision. Apply that field work to the new Hero.
// None of these short reloads reaches a respawn roll.
function bootField(hero: Hero, boot: Boot) {
  advanceTime(hero, boot.elapsed);
  const slot = new DataView(hero.records.buffer);
  for (let i = 0; i < boot.gatherUpdates; i++) {
    const at = 0x3448 + i * 4,
      word = slot.getUint32(at, true),
      condition = (word >>> 29) & 3;
    if (
      !(word >>> 31) ||
      (condition === 2 && !hero.flags.has(1944)) ||
      (condition === 3 && !hero.flags.has(1942))
    )
      continue;
    if (!(word & 511)) throw Error("Gathering roll outside reload trial");
    let count = 0;
    for (let bits = (word >>> 17) & 255; bits; bits &= bits - 1) count++;
    if (count !== ((word >>> 9) & 15) || i >= 98) slot.setUint32(at, word - 1, true);
  }
  // CollideObjectWithNPC pushes the leader out of an overlapping circle.
  // MoveFieldPartyMember discards adjustments of at most four units per axis.
  const p = hero.position,
    [x, y, z] = boot.nearest;
  if (boot.solid && p && Math.abs(p.y - y) < 8192) {
    const dx = p.x - x,
      dz = p.z - z;
    const distance = Math.max(boot.radius, Math.round(Math.hypot(dx, dz)));
    const contact = boot.radius + boot.npcRadius;
    if (distance < contact) {
      const scale = Math.round((4096 * contact) / distance);
      const nextX = x + Math.round((dx * scale) / 4096),
        nextZ = z + Math.round((dz * scale) / 4096);
      if (Math.abs(p.x - nextX) > 4 || Math.abs(p.z - nextZ) > 4)
        hero.setPosition({ ...p, x: nextX, z: nextZ });
    }
  }
  for (const [i, n] of boot.nearest.entries()) slot.setInt16(0x69f6 + i * 2, n >> 4, true);
}
type Step = ReturnType<typeof act>;
function trace(steps: Step[]) {
  return steps.flatMap((step) => step.trace);
}
// Raw ranges captured from the running game after each change. Keep the rest of the
// previous image, including padding, inactive quest slots and every untouched bit.
function memory(hero: Hero) {
  const b = hero.seal();
  return Buffer.concat([
    b.subarray(0x2d40, 0x3073),
    b.subarray(0x3074, 0x3114),
    b.subarray(0x3114, 0x3444),
    b.subarray(0x2d10, 0x2d2a),
    b.subarray(0x1de4, 0x1fb8),
    b.subarray(0x2cb8, 0x2cbc),
  ]);
}
function compareCard(before: Buffer, hero: Hero, name: string, field: "quest" | "event") {
  const after = read(`${name}.sav`),
    actual = Buffer.from(before);
  actual.set(hero.seal(), slotSize);
  // World clocks, gathering timers, field height and realignment on the reload approach
  // run outside the story trial. Mask in the comparison copy only, then check CRC too.
  const ignored = [
    ...Array.from({ length: 100 }, (_, i) => [0x3448 + 4 * i, 0x3449 + 4 * i]),
    [0x3e9a, 0x3e9c],
    [0x3f02, 0x3f04],
  ];
  if (field === "event") ignored.push([0x69e8, 0x69ec]);
  else if (name !== "accept" && name !== "refuse") ignored.push([0x69e8, 0x69f0]);
  for (const [lo = 0, hi = 0] of ignored) after.copy(actual, slotSize + lo, slotSize + lo, slotSize + hi);
  actual.writeUInt32LE(Bun.hash.crc32(actual.subarray(slotSize + 136, slotSize + 28644)), slotSize + 132);
  const diffs = Array.from(actual.keys())
    .filter((i) => actual[i] !== after[i])
    .map((i) => (i - slotSize).toString(16));
  expect(diffs).toEqual([]);
}
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };

describe("dialogue replies", () => {
  function question(tail: string) {
    const hero = Hero.create(
      new Uint8Array(slotSize),
      [],
      [{ id: 0, member: new Member(new Uint8Array(572)), held: new Int16Array(8) }],
    );
    const file = view(new TextEncoder().encode(`?<ask>${tail}\0`));
    const story: StoryData = {
      rows: [0, 1].map((value) => ({
        row: value + 1,
        map: hero.map,
        min: 0,
        max: 1,
        kind: 1,
        conditions: [{ code: 16, value, extra: [] }],
        actions: [{ code: 100, value, extra: [] }],
      })),
      quests: new DataView(new Int32Array([0, 16, 0, 0]).buffer),
      controls: {
        ask: "yesNo",
        y: "yes",
        n: "no",
        wait: "page",
        delay: "time",
        end: "close",
        quest: "quest",
        offer: "accept",
        take: "take",
        PAD_WAIT_NOCUR: "page",
      },
      facilities: [],
      talk: () => file,
    };
    let scene: Scene = {
      type: "dialogue",
      npc: 1,
      key: 0,
      quest: null,
      cursor: required(page(file, story.controls, 0, true, true)),
    };
    function reply(choice: Choice) {
      scene = act(hero, story, restore(scene), { type: "reply", choice }, now).scene;
      return scene;
    }
    function wait(ticks: number) {
      scene = act(hero, story, restore(scene), { type: "wait", ticks }, now).scene;
      return scene;
    }
    return { hero, reply, wait };
  }

  test("a missing branch runs the closing trigger with the chosen answer immediately", () => {
    for (const [choice, tail, flag] of [
      ["yes", "<n>stop<end>", 0],
      ["no", "<y>go<end>", 1],
    ] as const) {
      const { hero, reply } = question(tail);
      expect(reply(choice)).toEqual({ type: "field" });
      expect(hero.flags.has(flag)).toBeTrue();
      expect(hero.flags.has(1 - flag)).toBeFalse();
      expect(() => reply("continue")).toThrow("No dialogue");
    }
  });

  test("answer markers alone before the end close on the chosen answer", () => {
    for (const [choice, tail] of [
      ["yes", "<y><n><end>"],
      ["no", "<y><n><end>"],
      ["yes", "<n>stop<end><y><end>"],
      ["no", "<n><y><end>"],
    ] as const) {
      const { hero, reply } = question(tail);
      expect(reply(choice)).toEqual({ type: "field" });
      expect(hero.flags.has(0)).toBe(choice === "yes");
      expect(hero.flags.has(1)).toBe(choice === "no");
      expect(() => reply("continue")).toThrow("No dialogue");
    }
  });

  test("a refusal remains open until dismissed and keeps the answer across a reopen", () => {
    const { hero, reply } = question("<n>stop<end>");
    expect(() => reply("continue")).toThrow("Missing response");
    expect(reply("no")).toMatchObject({ answer: "no", cursor: { prompt: "close", start: 9, end: 13 } });
    expect(hero.flags.has(1)).toBeFalse();
    expect(reply("continue")).toEqual({ type: "field" });
    expect(hero.flags.has(1)).toBeTrue();
  });

  test("the no-cursor wait dismisses the visible reply and runs the trigger on that press", () => {
    const { hero, reply } = question("<y><quest=1>join?<offer><take>done<PAD_WAIT_NOCUR></quest><end>");
    expect(reply("yes")).toMatchObject({ quest: 1, cursor: { prompt: "accept" } });
    expect(hero.questRecords[1]).toBe(0);
    expect(reply("accept")).toMatchObject({
      answer: "accept",
      cursor: { prompt: "close", start: 36, end: 40 },
    });
    const date = hero.questRecords[1];
    expect(date).toBeGreaterThan(0);
    expect(hero.flags.has(0)).toBeFalse();
    expect(reply("continue")).toEqual({ type: "field" });
    expect(hero.flags.has(0)).toBeTrue();
    expect(hero.questRecords[1]).toBe(date);
    expect(() => reply("continue")).toThrow("No dialogue");
  });

  test("a timed reply holds its text for the next wait and closes only on confirmation", () => {
    const { hero, reply, wait } = question("<n>done<delay=4><PAD_WAIT_NOCUR></quest><end>");
    expect(reply("no")).toMatchObject({ cursor: { prompt: "time", ticks: 4, start: 9, end: 13 } });
    expect(wait(2)).toMatchObject({ cursor: { prompt: "time", ticks: 2 } });
    expect(() => reply("continue")).toThrow("Dialogue timer running");
    expect(wait(2)).toMatchObject({ answer: "no", cursor: { prompt: "close", start: 9, end: 13 } });
    expect(hero.flags.has(1)).toBeFalse();
    expect(reply("continue")).toEqual({ type: "field" });
    expect(hero.flags.has(1)).toBeTrue();
    expect(() => reply("continue")).toThrow("No dialogue");
  });

  test("only an adjacent wait inherits timed text, and keeps its own continuation", () => {
    const { reply, wait } = question("<y>one<delay=4><wait>two<delay=4>three<end>");
    reply("yes");
    expect(wait(4)).toMatchObject({ cursor: { prompt: "page", start: 9, end: 12 } });
    expect(reply("continue")).toMatchObject({ cursor: { prompt: "time", ticks: 4, start: 27, end: 30 } });
    expect(wait(4)).toMatchObject({ cursor: { prompt: "close", start: 39, end: 44 } });
  });

  test("an ordinary page break before an empty final wait still takes two presses", () => {
    const { hero, reply } = question("<y>done<wait></quest><end>");
    expect(reply("yes")).toMatchObject({ cursor: { prompt: "page" } });
    expect(reply("continue")).toMatchObject({ cursor: { prompt: "close" } });
    expect(hero.flags.has(0)).toBeFalse();
    expect(reply("continue")).toEqual({ type: "field" });
    expect(hero.flags.has(0)).toBeTrue();
  });

  test("a matching branch can start with an explicit wait or another question", () => {
    for (const [tag, prompt] of [
      ["wait", "page"],
      ["delay=4", "time"],
      ["ask", "yesNo"],
      ["PAD_WAIT_NOCUR", "close"],
    ]) {
      const { hero, reply } = question(`<n>stop<end><y><${tag}>`);
      expect(reply("yes")).toMatchObject({ answer: "yes", cursor: { prompt } });
      expect(hero.flags.has(0)).toBeFalse();
    }
  });
});

test("story travel rounds signed coordinates and keeps zero facing through a reopen", () => {
  const hero = Hero.create(
    new Uint8Array(slotSize),
    [],
    [{ id: 0, member: new Member(new Uint8Array(572)), held: new Int16Array(8) }],
  );
  const empty = new DataView(new Int32Array([0, 16, 0, 0]).buffer);
  const position = [-1.5, -0.25, 1.5].map((n) => vm.float(n / 4096).bits);
  for (const [facing, expected] of [
    [0, 0],
    [-0, 0],
    [-0.25, 0],
    [-1.5, -2],
    [0.5 - 2 ** -25, 1], // Adding half rounds up to 1 in binary32 before truncation.
  ] as const) {
    const actions = [
      { code: 121, value: 1, extra: [] },
      { code: 122, value: 0, extra: position },
      { code: 123, value: 0, extra: [vm.float(facing / 4096).bits] },
    ];
    const story: StoryData = {
      rows: [{ row: 1, map: hero.map, min: 0, max: 1, kind: 2, conditions: [], actions }],
      quests: empty,
      controls: {},
      facilities: [],
      talk: () => empty,
    };
    const { scene } = act(hero, story, { type: "field" }, { type: "fieldTrigger", kind: 2 }, now);
    if (scene.type !== "travel") throw Error("Expected travel");
    expect(scene.facing).toBe(expected);
    expect(scene.position).toEqual([-2, 0, 2]);
    expect(Bun.deepEquals(scene, restore(scene))).toBeTrue();
  }
});

describe.skipIf(!dir)("story trial", () => {
  const review = process.env.DQIX_REVIEW_TRIAL;
  if (!review) test.skip("story review recordings", () => {});
  else {
    const trickOrder = Int16Array.from(JSON.parse(readFileSync(`${review}/tricks.json`, "utf8")));
    const edge = (name: string) => Hero.read(readFileSync(`${review}/edge-${name}.sav`).subarray(slotSize));
    const trigger = (hero: Hero, code: number, values: number[]) => {
      // The reference invokes RunTriggerAction directly with the same operands.
      const story: StoryData = {
        trickOrder,
        rows: [
          {
            row: 1,
            map: hero.map,
            min: 0,
            max: 999999,
            kind: 0,
            conditions: [],
            actions: values.map((value) => ({ code, value, extra: [] })),
          },
        ],
        quests: data("orders"),
        controls: controls(),
        facilities: readFacilities(readProgram(rom())),
        talk: () => {
          throw Error("Unexpected conversation");
        },
      };
      act(hero, story, { type: "field" }, { type: "talk", npc: 0 }, now);
    };
    test("accepting a lower quest number inserts it before the active quest", () => {
      const hero = edge("before"),
        original = edge("order");
      trigger(hero, 125, [1]);
      expect(hero.questState).toEqual(original.questState);
      expect(hero.acceptedQuests.bytes).toEqual(original.acceptedQuests.bytes);
      expect(hero.flags.bytes).toEqual(original.flags.bytes);
    });
    test("the first unlockable and final party tricks both set their flags", () => {
      const hero = edge("order");
      trigger(hero, 142, [required(trickOrder[17]), required(trickOrder.at(-1))]);
      expect(hero.flags.bytes).toEqual(edge("trick").flags.bytes);
    });
    test("a chapter change resets both banks of flags while preserving the other stories", () => {
      const hero = edge("flags"),
        original = edge("chapter");
      expect(advance(hero, hero.storyIndex, [hero.story.chapter + 1, 1, 0])).toBeTrue();
      expect(hero.storyRecords).toEqual(original.storyRecords);
      expect(hero.story).toEqual(original.story);
    });
    test("first-clear wealth includes money in the bank", () => {
      const hero = edge("trick"),
        original = edge("wealth");
      expect(hero.bank).toBeGreaterThan(0);
      // The quicksave writer adds elapsed time on a copy. The first-clear
      // snapshot uses the live record clock before that save.
      hero.records.set(readFileSync(`${review}/clear-before.bin`), 60);
      trigger(hero, 231, [1]);
      expect(hero.records.slice(60)).toEqual(new Uint8Array(readFileSync(`${review}/clear-after.bin`)));
      expect(hero.flags.bytes).toEqual(original.flags.bytes);
    });
  }
  test("refuse, accept, cold load, wrong item, retry, hand in and cold load", () => {
    const run: {
      npc: number;
      quest: number;
      route: {
        name: string;
        trace: ReturnType<typeof trace>;
        effects: Step["effects"];
        steps: { action: Action; minute: number; memory: string }[];
      }[];
    } = JSON.parse(read("quest.json").toString());
    const start = input("start");
    let hero = start.hero;
    let scene: Scene = { type: "field" };
    const story = {
      rows: triggers(data("quest")),
      quests: data("orders"),
      controls: controls(),
      facilities: readFacilities(readProgram(rom())),
      talk: (npc: number) => {
        expect(npc).toBe(run.npc);
        return data("talk");
      },
    };
    for (const leg of run.route) {
      const steps: Step[] = [];
      for (const { action, minute, memory: expected } of leg.steps) {
        while (
          scene.type === "dialogue" &&
          (scene.cursor.prompt === "page" || scene.cursor.prompt === "time")
        ) {
          const skip: Action =
            scene.cursor.prompt === "page"
              ? { type: "reply", choice: "continue" }
              : { type: "wait", ticks: scene.cursor.ticks };
          const page: Step = act(hero, story, scene, skip, { ...now, minute });
          steps.push(page);
          scene = JSON.parse(JSON.stringify(page.scene));
        }
        const result: Step = act(hero, story, scene, action, { ...now, minute });
        steps.push(result);
        scene = JSON.parse(JSON.stringify(result.scene));
        hero = Hero.read(hero.seal());
        const actual = memory(hero),
          bytes = Buffer.from(expected, "hex");
        expect(actual.length).toBe(bytes.length);
        expect(Array.from(actual.keys()).filter((i) => actual[i] !== bytes[i])).toEqual([]);
      }
      expect(trace(steps)).toEqual(leg.trace);
      expect(steps.flatMap((s) => s.effects)).toEqual(leg.effects);
      expect(scene.type).toBe("field");
      compareCard(start.before, hero, leg.name, "quest");
      if (leg.name === "finish") expect(hero.questStage(run.quest)).toBe(3);
    }
    expect(hero.questStage(run.quest)).toBe(1);
  });
  for (const pace of [126, 196])
    test(`cutscene with dialogue input at pace ${pace}`, () => {
      const run: {
        npc: number;
        dismiss: number;
        ticks: {
          effects: ReturnType<typeof updateEvent>["effects"];
          pcs: number[];
          calls: ReturnType<typeof updateEvent>["calls"];
          actors: number[][] | null;
        }[];
        trace: ReturnType<typeof trace>;
        effects: Step["effects"];
      } = JSON.parse(read(`event${pace}.json`).toString());
      const { before, hero } = input("scene-start");
      const story = {
        rows: triggers(data("scene")),
        quests: data("orders"),
        controls: controls(),
        facilities: readFacilities(readProgram(rom())),
        talk: () => {
          throw Error("Unexpected conversation");
        },
      };
      const first = act(hero, story, { type: "field" }, { type: "talk", npc: run.npc }, now);
      if (first.scene.type !== "event") throw Error("No event");
      const file = data("program");
      const s = startEvent(first.scene.id, data("list"), file);
      let restored = restore(s);
      for (const [tick, expected] of run.ticks.entries()) {
        const input = tick === run.dismiss ? "dismiss" : "tick";
        const step = updateEvent(file, s, input);
        restored = restore(restored);
        expect(updateEvent(file, restored, input)).toEqual(step);
        expect(restored).toEqual(s);
        expect(step.tick).toBe(tick);
        expect(step.pcs).toEqual(expected.pcs);
        expect(step.calls).toEqual(expected.calls);
        expect(step.effects).toEqual(expected.effects);
        if (expected.actors)
          expect(
            Object.entries(s.actors).map(([id, a]) => [Number(id), ...a.position, ...a.rotation]),
          ).toEqual(expected.actors);
      }
      expect(s.frames.length).toBe(0);
      const last = act(hero, story, first.scene, { type: "finish", event: first.scene.id }, now);
      expect(trace([first, last])).toEqual(run.trace);
      expect([...first.effects, ...last.effects]).toEqual(run.effects);
      leaveEvent(hero, s);
      compareCard(before, hero, `scene-end${pace}`, "event");
    });
});

import { condition, equipmentCheck, type FieldContext, scriptFlag } from "../src/conditions.ts";
import type { BattleResult } from "../src/story.ts";

describe.skipIf(!dir)("story comparison", () => {
  test("a temporary party member needs both object 3 and a free record before the trigger runs", () => {
    const { hero } = input("objective-single-input");
    const player = hero.party(0);
    const companion = Hero.read(hero.seal()).party(0);
    companion.npcKind = 1;
    const story: StoryData = {
      rows: [],
      quests: data("orders"),
      controls: controls(),
      facilities: readFacilities(readProgram(rom())),
      talk: () => {
        throw Error("Unexpected conversation");
      },
      companion: (index) => (index === 1 ? companion : { follower: index + 1 }),
    };
    function finish(...commands: [number, number][]) {
      story.rows = [
        {
          row: 1,
          map: hero.map,
          min: 0,
          max: 999999,
          kind: 11,
          conditions: [],
          actions: commands.map(([code, value]) => ({ code, value, extra: [] })),
        },
      ];
      return act(hero, story, { type: "event", id: 1 }, { type: "finish", event: 1 }, now).scene;
    }
    function party(waiting: number, ...ids: number[]) {
      hero.replaceRoster(
        Array.from({ length: waiting }, () => player),
        ids.map((id) => ({
          member: player,
          id,
          held: new Int16Array(8).fill(id + 1),
        })),
      );
      return hero.seal();
    }
    for (const [waiting, ...ids] of [
      [3, 0, 1, 2, 3],
      [3, 3, 0],
      [10, 0, 1, 2],
    ]) {
      const before = party(required(waiting), ...ids);
      const change = hero.flags.has(1) ? 101 : 100;
      expect(() => finish([change, 1], [205, 1])).toThrow("No room for story companion");
      expect(hero.seal()).toEqual(before);
      expect(finish([204, 0])).toEqual({ type: "field" });
      expect(hero.seal()).toEqual(before);
      expect(finish([205, 2])).toEqual({ type: "field" });
      expect(Hero.read(hero.seal()).followerKind).toBe(3);
      expect(finish([204, 0])).toEqual({ type: "field" });
      expect(hero.seal()).toEqual(before);
    }
    const before = party(9, 2, 0, 1);
    expect(finish([205, 1])).toEqual({ type: "field" });
    expect(hero.order).toEqual(Uint8Array.of(2, 0, 1, 3));
    expect(hero.party(3).record).toEqual(companion.record);
    expect(finish([204, 0])).toEqual({ type: "field" });
    expect(hero.seal()).toEqual(before);
  });

  test("protagonist conditions still select member zero behind a companion", () => {
    const { hero } = input("objective-single-input");
    hero.setRoster(0, Uint8Array.of(1, 0));
    const companion = hero.party(0),
      player = hero.party(1);
    companion.vocation = 2;
    companion.setStat("hp", 0);
    companion.equipment[0] = 8;
    player.vocation = 3;
    player.setStat("hp", 20);
    player.equipment[0] = 7;
    expect(condition(hero, {}, { code: 36, value: 0, extra: [] })).toBe(1);
    expect(condition(hero, {}, { code: 42, value: 3, extra: [] })).toBe(1);
    expect(condition(hero, {}, { code: 82, value: 7, extra: [] })).toBe(1);
    expect(condition(hero, {}, { code: 82, value: 8, extra: [] })).toBe(0);
    expect(condition(hero, {}, { code: 50, value: 8, extra: [] })).toBe(1);
  });

  test("all distinct trigger predicates, including both equipment nodes", () => {
    const samples: {
      label: string;
      field: FieldContext;
      rows: [number, number, number[], number, number][];
    }[] = JSON.parse(read("conditions.json").toString());
    expect(samples.length).toBeGreaterThan(0);
    for (const { label, field, rows } of samples) {
      const { hero } = input(`check-${label}`);
      const kinds = new Set<number>();
      let mask = 0;
      for (const [code, value, extra, node, expected] of rows) {
        const cmd = { code, value, extra };
        const c = { ...field, equipmentMask: node ? mask : 0 };
        const result =
          code === 50 || code === 82 ? equipmentCheck(hero, c, cmd, node === 0) : condition(hero, c, cmd);
        mask = c.equipmentMask;
        expect(result).toBe(expected);
        kinds.add(code);
      }
      expect(kinds.size).toBe(85);
    }
  });
  test("a gesture in its trigger area completes the objective after the scene", () => {
    const run: { sequence: number[]; area: number; trickOrder: number[]; trace: Step["trace"] } = JSON.parse(
      read("objectives.json").toString(),
    );
    const { hero } = input("trick-input"),
      expected = input("trick-output").hero;
    const story = {
      rows: triggers(data("trick")),
      quests: data("orders"),
      controls: controls(),
      facilities: readFacilities(readProgram(rom())),
      trickOrder: Int16Array.from(run.trickOrder),
      talk: () => {
        throw Error("Unexpected conversation");
      },
    };
    const field = { type: "field" } as const;
    const gesture = { type: "gesture", sequence: run.sequence, area: run.area } as const;
    expect(act(hero, story, field, { ...gesture, sequence: [] }, now).scene).toEqual(field);
    const start = act(hero, story, field, gesture, now);
    if (start.scene.type !== "event") throw Error("No gesture event");
    const result = act(hero, story, start.scene, { type: "finish", event: start.scene.id }, now);
    expect(trace([start, result])).toEqual(run.trace);
    expect(hero.questState).toEqual(expected.questState);
    expect(hero.questRecords).toEqual(expected.questRecords);
    expect(hero.acceptedQuests.bytes).toEqual(expected.acceptedQuests.bytes);
    expect(hero.flags.bytes).toEqual(expected.flags.bytes);
  });
  test("a battle objective one short reaches the cap and emits the quest message once", () => {
    const { hero } = input("nonlethal-input"),
      expected = input("nonlethal-output").hero;
    const round: Round = JSON.parse(read("round.json").toString());
    const run: { questCounters: number[] } = JSON.parse(read("objectives.json").toString());
    const program = battleQuests(() => data("objective"));
    const before = Hero.read(hero.seal());
    expect(credit(hero, round, program).map((event) => event.kind)).toEqual(["questMessage", "questReady"]);
    expect(hero.questState).toEqual(expected.questState);
    expect(credit(Hero.read(hero.seal()), round, program)).toEqual([]);
    // A second encounter has different counters and the same cap.
    credit(before, { ...round, questCounters: run.questCounters }, program);
    expect(before.questState).toEqual(expected.questState);
  });
  test("battle quests inspect the original defeat order, flags, counters and item roll", () => {
    const runs: { name: string; facts: QuestBattle; calls: number[]; seed: string }[] = JSON.parse(
      read("kills.json").toString(),
    );
    const cartridge = rom(),
      items = readItems(cartridge);
    const program = battleQuests((index) => view(cartridge.file(`data/scenario/quest_btl_${index}.stb`)));
    expect(runs.length).toBeGreaterThan(0);
    for (const { name, facts, calls, seed } of runs) {
      const { hero } = input(`kill-${name}-input`),
        expected = input(`kill-${name}-output`).hero;
      const seen: number[] = [],
        written: number[] = [];
      const events = credit(
        hero,
        facts,
        (quest, call) =>
          program(quest, (id, args) => {
            seen.push(id);
            if (id === 22 && args[0] !== undefined) written.push(scriptFlag(args[0]));
            return call(id, args);
          }),
        items,
      );
      expect(seen).toEqual(calls);
      expect(hero.questState).toEqual(expected.questState);
      expect(hero.importantBag).toEqual(expected.importantBag);
      for (const flag of written) expect(hero.flags.has(flag)).toEqual(expected.flags.has(flag));
      let after = facts.publicSeed;
      for (const event of events) if (event.kind === "questRoll") after = event.seed;
      expect(after).toBe(seed);
    }
  });
  test("field objectives respond to receiving an item, equipping gear and selecting a new title", () => {
    const {
      item,
      gear,
      title,
    }: { item: number; gear: Extract<Parameters<typeof inventory>[2], { kind: "equip" }>; title: number } =
      JSON.parse(read("changes.json").toString());
    const cartridge = rom(),
      items = readItems(cartridge),
      rules = readHeroRules(cartridge, items);
    const single = input("objective-single-input");
    const gift = items.get(item);
    if (!gift) throw Error("Missing gift");
    const check = (hero: Hero, code: number, value: number, extra: number[] = []) =>
      !!condition(hero, {}, { code, value, extra });
    expect(check(single.hero, 18, item)).toBe(false);
    giveItem(single.hero, gift, 1);
    expect(check(single.hero, 18, item)).toBe(true);
    single.before.set(single.hero.seal(), slotSize);
    expect(single.before.equals(read("objective-single-output.sav"))).toBe(true);

    const equipped = input("objective-equipment-input").hero,
      outfit = input("objective-equipment-output").hero;
    const wearing = () => check(equipped, 50, 0, [0, gear.item, 0, 0]);
    expect(wearing()).toBe(false);
    expect(inventory(equipped, rules, gear)[0]?.kind).toBe("equipped");
    expect(wearing()).toBe(true);
    expect(equipped.equipmentBag).toEqual(outfit.equipmentBag);
    expect(equipped.party(0).record).toEqual(outfit.party(0).record);

    const hero = input("objective-title-input").hero,
      expected = input("objective-title-output").hero;
    const table = readAccolades(cartridge);
    expect(check(hero, 43, title)).toBe(false);
    expect(chooseTitle(hero, table, title).kind).toBe("refused");
    const ids = selectAccolades(hero, rules, now, readSelection(cartridge).general, vm, {
      frames: [],
      globals: [],
    });
    award(hero, table, ids);
    expect(chooseTitle(hero, table, title).kind).toBe("title");
    expect(check(hero, 43, title)).toBe(true);
    expect(earned(hero).bytes).toEqual(earned(expected).bytes);
    expect(hero.title).toBe(expected.title);
  });
  test("dialogue choices, exchange, inventory limits and unmasked cards", () => {
    const routes: {
      name: string;
      npc: number;
      first: number;
      last: number;
      timeOfDay: number;
      target: [number, number, number];
      choices: Choice[];
      trace: Step["trace"];
    }[] = JSON.parse(read("test-handins.json").toString());
    const items = readItems(rom());
    const boots: Boot[] = JSON.parse(read("reloads.json").toString());
    expect(routes.length).toBeGreaterThan(0);
    for (const { name, npc, first, last, target, timeOfDay, choices, trace: expected } of routes) {
      const { before, hero } = input(`${name}-input`);
      const offerIds = offers(data("orders"), hero).map((q) => required(q[0]));
      const story = {
        rows: triggers(data(`${name}-rows`)),
        talk: () => data(`${name}-talk`),
        quests: data("orders"),
        field: {
          timeOfDay,
          npcPosition: target,
        },
        items,
        controls: controls(),
        facilities: readFacilities(readProgram(rom())),
      };
      const steps: Step[] = [];
      let scene: Scene = { type: "field" };
      function apply(action: Action): Scene {
        const result = act(hero, story, scene, action, now);
        steps.push(result);
        return JSON.parse(JSON.stringify(result.scene));
      }
      scene = apply({ type: "talk", npc });
      for (let budget = 100; scene.type === "dialogue" && budget > 0; budget--) {
        const { prompt, ticks } = scene.cursor;
        if (prompt === "time") {
          expect(() => act(hero, story, scene, { type: "reply", choice: "continue" }, now)).toThrow(
            "Dialogue timer running",
          );
          scene = apply({ type: "wait", ticks: Math.min(ticks, 60) });
        } else {
          const choice = prompt === "yesNo" || prompt === "accept" ? choices.shift() : "continue";
          if (!choice) throw Error(`Unexpected question in ${name}`);
          scene = apply({ type: "reply", choice });
        }
      }
      expect(choices).toEqual([]);
      const completed = expected.some(
        ([kind, code]) => kind === "action" && (code === 127 || code === 156 || code === 157),
      );
      expect(scene).toEqual(completed ? { type: "field", offerIds } : { type: "field" });
      expect(trace(steps)).toEqual(expected);
      // The reference boots through the first VBlank. Both portable writes use the
      // integer part of the bus clock, before the next VBlank.
      const clock = (frame: number) => Math.floor(((frame - 1) * 560190) / 0x1ff6210);
      const elapsed = clock(last) - clock(first);
      advanceTime(hero, elapsed);
      const actual = Buffer.from(before);
      actual.set(hero.seal(), slotSize);
      const after = read(`${name}-output.sav`);
      expect({
        name,
        diffs: Array.from(actual.keys())
          .filter((i) => actual[i] !== after[i])
          .map((i) => (i - slotSize).toString(16)),
      }).toEqual({ name, diffs: [] });
      const loaded = Hero.read(hero.seal());
      const boot = boots.find((b) => b.name === name);
      if (!boot) throw Error(`Missing boot inputs for ${name}`);
      act(loaded, story, { type: "field" }, { type: "reload" }, now);
      bootField(loaded, boot);
      actual.set(loaded.seal(), slotSize);
      const cold = read(`${name}-reload.sav`);
      expect({
        name,
        diffs: Array.from(actual.keys())
          .filter((i) => actual[i] !== cold[i])
          .map((i) => (i - slotSize).toString(16)),
      }).toEqual({ name, diffs: [] });
    }
  });
  test("boss scenes resume at every yield including the battle introduction", () => {
    const rules = readHeroRules(rom());
    const runs: {
      id: number;
      continuations: number[];
      animations: Record<number, string>;
      ticks: (Pick<ReturnType<typeof updateEvent>, "pcs" | "calls"> & { dismiss: boolean })[];
    }[] = JSON.parse(read("scripts.json").toString());
    expect(runs.length).toBeGreaterThan(0);
    const review = process.env.DQIX_REVIEW_TRIAL;
    type Tick = ReturnType<typeof updateEvent>;
    const cues: Record<number, Tick["cues"][]> | undefined =
      review && JSON.parse(readFileSync(`${review}/cues.json`, "utf8"));
    const effects: Record<number, Tick["effects"][]> | undefined =
      review && JSON.parse(readFileSync(`${review}/sceneeffects.json`, "utf8"));
    for (const run of runs) {
      const file = data(`script-${run.id}`);
      const arrival = review && run.id === 29300;
      const hero = arrival
        ? Hero.read(readFileSync(`${review}/chapter-14300.sav`).subarray(slotSize))
        : input("boss").hero;
      const animationLengths: Record<number, number> = {};
      for (const [offset, config] of Object.entries(run.animations)) {
        let at = file.getUint32(8, true) + Number(offset);
        let name = "";
        while (file.getUint8(at)) name += String.fromCharCode(file.getUint8(at++));
        animationLengths[Number(offset)] = animationTicks(data(config), name, 33);
      }
      const state = startEvent(run.id, data("boss-list"), file, {
        animationLengths,
        continuations: run.continuations,
        // One scheduler update then the four steps of a normal equipment reload.
        modelLoadTicks: 5,
      });
      let saved = restore(state),
        other = Hero.read(hero.seal());
      for (const [tick, expected] of run.ticks.entries()) {
        const input = state.task ? "resume" : expected.dismiss ? "dismiss" : "tick";
        const step = updateEvent(file, state, input, hero, undefined, rules);
        expect(step.tick).toBe(tick);
        expect(step.pcs).toEqual(expected.pcs);
        expect(step.calls).toEqual(expected.calls);
        if (cues && effects) {
          expect(step.cues).toEqual(required(cues[run.id]?.[tick]));
          expect(step.effects).toEqual(required(effects[run.id]?.[tick]));
        }
        saved = restore(saved);
        other = Hero.read(other.seal());
        expect(updateEvent(file, saved, input, other, undefined, rules)).toEqual(step);
        expect(saved).toEqual(state);
        expect(other.seal()).toEqual(hero.seal());
      }
      expect(state.frames.length).toBe(0);
      if (arrival) {
        const after = Hero.read(readFileSync(`${review}/chapter-19143.sav`).subarray(slotSize));
        expect(hero.order).toEqual(after.order);
        for (const i of hero.order.keys()) expect(hero.party(i).record).toEqual(after.party(i).record);
      }
    }
  });
  test("a scripted victory restores the field and advances progress once", () => {
    const run: {
      npc: number;
      result: BattleResult;
      trace: Step["trace"];
      before: string;
      after: string;
      progress: number;
    } = JSON.parse(read("boss.json").toString());
    const { hero } = input("boss");
    const story = {
      rows: triggers(data("boss")),
      events: data("boss-list"),
      quests: data("orders"),
      controls: controls(),
      facilities: readFacilities(readProgram(rom())),
      talk: () => {
        throw Error("Unexpected conversation");
      },
    };
    const start = act(hero, story, { type: "field" }, { type: "talk", npc: run.npc }, now);
    if (start.scene.type !== "event") throw Error("No boss event");
    const battle = act(hero, story, start.scene, { type: "finish", event: start.scene.id }, now);
    if (run.result.script === null) throw Error("Expected scripted battle");
    expect(battle.scene).toEqual({ type: "battle", script: run.result.script });
    expect(Buffer.from(hero.storyRecords).toString("hex")).toBe(run.before);
    const action = { type: "battleResult", result: run.result } as const;
    const saved = Hero.read(hero.seal());
    const result = act(hero, story, battle.scene, action, now);
    expect(act(saved, story, restore(battle.scene), action, now)).toEqual(result);
    expect(saved.seal()).toEqual(hero.seal());
    expect(trace([start, battle, result])).toEqual(run.trace);
    expect(result.scene).toEqual({ type: "field" });
    expect(hero.story.progress).toBe(run.progress);
    expect(Buffer.from(hero.storyRecords).toString("hex")).toBe(run.after);
    expect(() => act(hero, story, result.scene, action, now)).toThrow("Unexpected battle result");
    const follow: {
      before: string;
      after: string;
      npc: number;
      map: number;
      script: number;
      progress: number;
      trace: Step["trace"];
    } = JSON.parse(read("second.json").toString());
    const again = act(hero, story, result.scene, { type: "talk", npc: follow.npc }, now);
    if (again.scene.type !== "event") throw Error("No next event");
    const fight = act(hero, story, again.scene, { type: "finish", event: again.scene.id }, now);
    expect(fight.scene).toEqual({ type: "battle", script: follow.script });
    expect(Buffer.from(hero.storyRecords).toString("hex")).toBe(follow.before);
    const victory = act(
      hero,
      story,
      fight.scene,
      { type: "battleResult", result: { ...run.result, script: follow.script } },
      now,
    );
    expect(victory.scene.type).toBe("travel");
    expect(hero.nearestNpcId).toBe(255);
    expect(hero.story.progress).toBe(follow.progress);
    expect(Buffer.from(hero.storyRecords).toString("hex")).toBe(follow.after);
    const arrived = act(
      hero,
      story,
      JSON.parse(JSON.stringify(victory.scene)),
      { type: "arrive", map: follow.map },
      now,
    );
    expect(arrived.scene.type).toBe("event");
    expect(hero.map).toBe(follow.map);
    expect(trace([again, fight, victory, arrived])).toEqual(follow.trace);
  });
});
