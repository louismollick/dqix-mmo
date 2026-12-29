import { type Rom, view } from "@dqix/rom/rom";
import { buttonYaw } from "@dqix/rom/walk";
import { advance, choose, resolve, start, wait } from "../../src/battle/battle.ts";
import { settle } from "../../src/battle/rewards.ts";
import type { Rules } from "../../src/battle/tables.ts";
import { addPlayTime } from "../../src/clock.ts";
import { leaveEvent, startEvent, updateEvent } from "../../src/event.ts";
import { eventBattle } from "../../src/field/encounters.ts";
import { draw } from "../../src/field/loot.ts";
import { reduce } from "../../src/field/map.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { changeArea, enterScene, landScene, sceneStep } from "../../src/field/scene.ts";
import { area, ground, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { importCard } from "../../src/save.ts";
import { battleQuests } from "../../src/script.ts";
import { animationTicks } from "../../src/stage.ts";
import { act, type Scene, type StoryData } from "../../src/story.ts";
import { next, type probe } from "../battle/probe.ts";
import { deep, restore } from "../restore.ts";
import { type Clock, card, copy, type Run, seconds, update, walk } from "./battles.ts";

type Script = {
  script: string;
  animations: Record<number, string>;
  continuations: number[];
  dismiss: number[];
};
export type Chapter = Pick<Run, "prior" | "commands" | "choices"> & {
  start: string;
  seeds: { field: number; public: string };
  intro: number[];
  approach: number[];
  scenes: Record<number, Script>;
  clocks: Clock[];
  boot: number;
  reload: Clock;
  fights: { cycles: string; field: number[]; camera: number[]; final: number }[];
  thresholds: { start: string; choices: Run["choices"]; before: number; after: number; clock: Clock }[];
};
const decode = (s: string) => Buffer.from(s, "base64");
const noRoll = {
  get seed(): number {
    throw Error("Unexpected gathering roll");
  },
};
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };

export function playChapter(
  rom: Rom,
  lib: Rules,
  p: ReturnType<typeof probe>,
  story: StoryData,
  run: Chapter,
) {
  const source = decode(run.start),
    places = readPlaces(rom),
    { cycle, encounters: data } = places;
  const quests = battleQuests((n) => view(rom.file(`data/scenario/quest_btl_${n}.stb`)));
  let h = Hero.read(source.subarray(slotSize));
  const position = required(h.position ?? undefined);
  const seed = BigInt(`0x${run.seeds.public}`);
  let room = area(places, h.map);
  const loaded = enterScene(
    h,
    places,
    room,
    {
      random: { seed: run.seeds.field },
      field: { hi: Number(seed >> 32n), lo: Number(seed & 0xffffffffn) },
      tick: 0,
      clock: { index: 0, seconds: 60 },
      repel: null,
      cooldown: 0,
    },
    story,
    { type: "travel", map: h.map, entry: 0, mode: 0 },
    now,
    { point: position, yaw: position.facing, entry: 0 },
  );
  let trip = restore(loaded.trip);
  const first = ground(h, places, room, trip);
  const owned = new Set<number>();
  function move(buttons: number, examine = false) {
    if (deep) trip = restore(trip);
    const yaw = buttons & 240 ? reduce(buttonYaw(buttons)) : null;
    fieldStep(
      h,
      places,
      room,
      trip,
      first,
      { yaw, examine },
      { ms: 33, trueMs: 33, ticks: 2, stamp: trip.tick * 17500 },
      owned,
      { story, now },
    );
    h.setPosition({ ...trip.leader, facing: trip.leader.yaw });
  }
  const cards: string[] = [],
    traces: ReturnType<typeof act>["trace"][] = [],
    records: string[] = [],
    effects: ReturnType<typeof act>["effects"] = [];
  type Tick = Pick<ReturnType<typeof updateEvent>, "pcs" | "calls" | "effects" | "cues">;
  const ticks: Record<number, Tick[]> = {};
  function play(scene: Scene) {
    if (scene.type !== "event") throw Error("Expected event");
    const id = scene.id,
      input = required(run.scenes[id]),
      file = view(decode(input.script)),
      animationLengths: Record<number, number> = {};
    for (const [key, config] of Object.entries(input.animations)) {
      const off = Number(key);
      let i = file.getUint32(8, true) + off,
        name = "";
      while (file.getUint8(i)) name += String.fromCharCode(file.getUint8(i++));
      animationLengths[off] = animationTicks(view(decode(config)), name, 33);
    }
    let state = startEvent(id, required(story.events), file, {
      animationLengths,
      continuations: input.continuations,
      modelLoadTicks: 5,
    });
    const log: Tick[] = [];
    ticks[id] = log;
    for (let i = 0; state.frames.length; i++) {
      if (i >= 10000) throw Error("Event did not finish");
      const result = updateEvent(
        file,
        state,
        state.task ? "resume" : input.dismiss.includes(i) ? "dismiss" : "tick",
        h,
        undefined,
        lib.hero,
      );
      const { pcs, calls, effects, cues } = result;
      log.push({ pcs, calls, effects, cues });
      state = copy(state);
      h = Hero.read(h.seal());
    }
    if (Object.values(state.actors).some((a) => a.object === 0 && a.npc === null)) {
      leaveEvent(h, state);
      landScene(h, places, room, trip);
    }
  }
  // The game continues between exports. Advance the clock only for new work.
  let previous = 10,
    days = 0,
    gather = 0;
  const prior = run.prior.slice();
  function clockStep(hero: Hero, time: Clock) {
    update(cycle, hero, { day: time.day.slice(days), gather: time.gather.slice(gather) }, prior, noRoll);
  }
  function elapsed(t: number) {
    addPlayTime(h, seconds(915 + t) - seconds(915 + previous));
    previous = t;
  }
  function checkpoint(t: number) {
    const clock = required(run.clocks[cards.length]);
    clockStep(h, clock);
    prior.push(...clock.gather.slice(gather));
    gather = clock.gather.length;
    days = clock.day.length;
    elapsed(t + 1);
    cards.push(Buffer.from(card(h, source)).toString("base64"));
  }
  const field = { seed: run.seeds.field };
  let publicSeed = run.seeds.public;
  const npc: number[] = [],
    fights = [],
    thresholds = [];
  let returned = "",
    reload = "";
  for (const i of [0, 1] as const) {
    for (const buttons of i ? run.approach : run.intro) move(buttons);
    checkpoint(i ? 9225 : 561);
    move(0, true);
    if (trip.pending?.kind !== "talk") throw Error("Missed speaker");
    npc.push(trip.pending.npc);
    trip = restore(trip);
    const talk = sceneStep(h, places, room, trip, story, { type: "interact" }, now);
    if (talk.scene.type !== "event") throw Error("No introduction");
    play(talk.scene);
    checkpoint(i ? 10632 : 1787);
    trip = restore(trip);
    const battle = sceneStep(h, places, room, trip, story, { type: "finish", event: talk.scene.id }, now);
    if (battle.scene.type !== "battle") throw Error("No battle");
    const input = required(run.fights[i]);
    const fieldDraws: number[] = [],
      camera: string[] = [],
      final: string[] = [];
    function advanceField(phase: number) {
      for (let count = required(input.field[phase]); count > 0; count--) {
        draw(field);
        fieldDraws.push(field.seed);
      }
    }
    advanceField(0);
    const selected = eventBattle(data, battle.scene.script, {
      public: publicSeed,
      field: field.seed,
      cycles: BigInt(input.cycles),
    });
    const formation = {
      groups: selected.groups,
      surprise: selected.surprise,
      public: selected.seeds.public,
      lead: 0,
    };
    let fight = copy(start(lib, [h], selected, p.attach));
    const setup = p.draws.slice(),
      turns = [],
      actions = [];
    for (let turn = 0; !fight.result; turn++) {
      if (turn > 100) throw Error("Battle did not end");
      const prompt = wait(fight);
      if (prompt.kind !== "choose") throw Error("Expected command");
      const commands = i
        ? prompt.members.map((member) => ({ member, kind: "attack" as const, target: 192 }))
        : required(run.commands[turn]);
      for (const command of commands) fight = copy(choose(fight, 0, command));
      fight = copy(resolve(lib, fight, p.attach));
      turns.push(p.draws.slice());
      const events = [];
      for (let at = wait(fight); at.kind === "action"; at = wait(fight)) {
        events.push(at.event);
        fight = copy(advance(fight));
      }
      actions.push(events);
      for (let count = required(input.camera[turn]); count > 0; count--) {
        fight.round.battleSeed = next(fight.round.battleSeed);
        camera.push(fight.round.battleSeed);
      }
    }
    advanceField(1);
    fight.encounter.seeds.field = field.seed;
    const result = settle(
      lib,
      fight,
      [h],
      quests,
      i ? undefined : { month: 1, day: 1, choices: run.choices },
    );
    if (!i)
      for (const change of run.thresholds) {
        const variant = copy(fight),
          hero = Hero.read(h.seal()),
          leader = hero.party(0),
          j = leader.vocation;
        const staged = Hero.read(decode(change.start).subarray(slotSize)).party(0);
        leader.levels[j] = required(staged.levels[j]);
        required(variant.party.members[0]).level = leader.levels[j];
        leader.xp[j] = required(staged.xp[j]);
        // This variant deliberately starts settlement from a different reference card.
        variant.revisions = [hero.revision];
        const alt = settle(lib, variant, [hero], quests, { month: 1, day: 1, choices: change.choices });
        const other = required(alt.participants[0]).hero;
        addPlayTime(other, change.before);
        const fin = act(other, story, copy(battle.scene), { type: "battleResult", result: alt.result }, now);
        if (fin.scene.type !== "field") throw Error("No field return");
        clockStep(other, change.clock);
        addPlayTime(other, change.after);
        thresholds.push({
          settlement: alt.participants.map(({ events, gold }) => ({ events, gold })),
          card: Buffer.from(card(other, source)).toString("base64"),
        });
      }
    fieldDraws.push(...result.rolls);
    field.seed = result.seed;
    publicSeed = result.publicSeed;
    advanceField(2);
    for (let count = input.final; count > 0; count--) {
      fight.round.battleSeed = next(fight.round.battleSeed);
      final.push(fight.round.battleSeed);
    }
    fights.push({
      formation,
      field: fieldDraws,
      camera,
      final,
      turns,
      setup,
      actions,
      settlement: result.participants.map(({ events, gold }) => ({ events, gold })),
    });
    h = required(result.participants[0]).hero;
    elapsed(i ? 14196 : 7395);
    trip = restore(trip);
    const victory = sceneStep(
      h,
      places,
      room,
      trip,
      story,
      { type: "battleResult", result: result.result },
      now,
    );
    records.push(Buffer.from(h.storyRecords).toString("hex"));
    const trace = [...talk.trace, ...battle.trace, ...victory.trace];
    traces.push(trace);
    effects.push(...talk.effects, ...battle.effects, ...victory.effects);
    if (!i) {
      checkpoint(7423);
      const saved = card(h, source),
        loaded = importCard(saved).hero;
      returned = Buffer.from(saved).toString("base64");
      addPlayTime(loaded, seconds(run.boot + 42) - seconds(run.boot - (loaded.map === 4403 ? 39 : 41) + 1));
      update(cycle, loaded, run.reload, [], noRoll);
      walk(loaded, first, [128, 128, 128, 128, 0, 0, 0, 0, 0]);
      reload = Buffer.from(card(loaded, saved)).toString("base64");
    } else {
      h = Hero.read(h.seal());
      checkpoint(14195);
      if (victory.scene.type !== "travel") throw Error("No map change");
      const map = victory.scene.map;
      room = area(places, map);
      const arrival = changeArea(h, places, room, trip, story, now);
      trip = restore(arrival.trip);
      trace.push(...arrival.trace);
      effects.push(...arrival.effects);
      landScene(h, places, room, trip);
      checkpoint(14300);
      play(arrival.scene);
      checkpoint(19143);
    }
  }
  return { npc, cards, reload, returned, traces, story: records, effects, fights, thresholds, ticks };
}
