import { expect } from "bun:test";
import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { buttonYaw } from "@dqix/rom/walk";
import { credit, type QuestBattle, type QuestEvent } from "../../src/battle/quests.ts";
import { addPlayTime, day, period } from "../../src/clock.ts";
import type { Choice } from "../../src/dialogue.ts";
import { leaveEvent, startEvent, updateEvent } from "../../src/event.ts";
import { readFacilities } from "../../src/facilities.ts";
import { encounterGroups } from "../../src/field/encounters.ts";
import { beginFight, leaveFight } from "../../src/field/fight.ts";
import { tickSpots } from "../../src/field/gather.ts";
import { draw } from "../../src/field/loot.ts";
import { reduce } from "../../src/field/map.ts";
import { appear } from "../../src/field/monsters.ts";
import { fieldStep } from "../../src/field/roam.ts";
import {
  changeArea,
  enterScene,
  fieldStory,
  landScene,
  type SceneAction,
  sceneStep,
} from "../../src/field/scene.ts";
import { area, ground, phases, quickSave, readPlaces, resumeField } from "../../src/field/trip.ts";
import type { Generation } from "../../src/grotto/generate.ts";
import { awardQuestMap } from "../../src/grotto/maps.ts";
import { Hero } from "../../src/hero.ts";
import { inventory } from "../../src/inventory.ts";
import { enterMap } from "../../src/progress.ts";
import { required } from "../../src/records.ts";
import { reward } from "../../src/rewards.ts";
import { importCard } from "../../src/save.ts";
import { battleQuests } from "../../src/script.ts";
import { buy, type PurchaseEvent, readShops } from "../../src/shop.ts";
import { readHeroRules } from "../../src/stats.ts";
import { type Action, type act, answerEventQuestion, type Scene, type StoryData } from "../../src/story.ts";
import { readTricks } from "../../src/tricks.ts";
import { restore } from "../restore.ts";
import type { battleReplay, Combat } from "./battles.ts";
import { animationLengths } from "./events.ts";

type Script = {
  list: string;
  script: string;
  jingleLengths?: Record<number, number>;
  animations?: Record<number, string>;
  continuations: number[];
  dismiss: number[];
  closed: number[];
  answer?: Extract<Choice, "accept" | "decline" | "yes" | "no">;
  talk?: string;
};
type BattleReplay = ReturnType<typeof battleReplay>;
type Walk = { buttons: number[]; camera: number; landing?: number };
type Input =
  | { kind: "visit"; map: number; point: { x: number; y: number; z: number }; yaw: number }
  | (Combat & {
      kind: "fight";
      cycles: string;
      ambient: number[];
    } & (
        | {
            spawn: { lead: number; group: number; ms: number; field: number; public: string; offset: number };
          }
        | { walk: Walk; elapsedTicks: number }
      ))
  | {
      kind: "talk";
      answers: Choice[];
      event?: Script;
      mapReward?: { timer: number; keepExisting: boolean };
      item?: Extract<Action, { type: "give" }>["item"];
    }
  | { kind: "credit"; round: Omit<QuestBattle, "publicSeed"> }
  | { kind: "buy"; shop: number; item: number; count: number }
  | ({ kind: "walk" } & Walk)
  | { kind: "counter"; item: number }
  | { kind: "receive"; items: number[] }
  | { kind: "gesture"; area: number; slot: number; event?: Script }
  | Extract<Parameters<typeof inventory>[2], { kind: "equip" }>
  | { kind: "reload" };
export type Route = {
  start: string;
  // Older recordings also captured the dialogue. Playback resolves it on the field.
  rows?: string;
  talk?: string;
  npc: number;
  contactRadius?: number;
  name: string;
  quest: number;
  target: [number, number, number];
  people?: { id: number; pos: [number, number, number] }[];
  publicSeed?: string;
  generators?: { field: number; public: string };
  prior: number[];
  steps: {
    action: Input | Input[];
    minute: number;
    elapsed: number;
    gather: number[];
    townDraws?: number;
    day?: number[];
  }[];
};

type Tick = Pick<ReturnType<typeof updateEvent>, "pcs" | "calls">;
export type Observation = {
  combat?: Pick<ReturnType<BattleReplay>, "formation" | "picker" | "setup" | "turns"> & {
    drops: number[];
    approach: number;
    bias: number;
    group: number;
  };
  purchases?: PurchaseEvent[];
  movement?: number[][];
  credit?: { calls: number[][]; events: QuestEvent[]; seed: string };
  ticks?: Tick[];
  label: string;
  trace: ReturnType<typeof act>["trace"];
  effects: ReturnType<typeof act>["effects"];
  card: string;
};

const decode = (value: string) => Buffer.from(value, "base64");

export function questPlayer(
  rom: Rom,
  controls: StoryData["controls"],
  quests: DataView,
  maps: Generation,
  replay: BattleReplay,
) {
  const facilities = readFacilities(readProgram(rom)),
    places = readPlaces(rom),
    items = places.items,
    shops = readShops(rom, items),
    rules = readHeroRules(rom, items);
  const program = battleQuests((n) => view(rom.file(`data/scenario/quest_btl_${n}.stb`)));
  return function play(route: Route, reload = true) {
    const results = [];
    let publicSeed = route.publicSeed;

    const { quest, target } = route;
    let card: Uint8Array = decode(route.start),
      hero = importCard(card).hero;
    let room = area(places, hero.map);
    const base = {
      facilities,
      items,
      heroRules: rules,
      quests,
      controls,
      trickOrder: Int16Array.from(readTricks(rom)),
    };
    let story = fieldStory(places, room, base);
    const initial = () => ({
      random: { seed: 1 },
      field: { hi: 0, lo: 1 },
      clock: { index: 0, seconds: 60 },
      tick: 0,
      cooldown: 0,
      repel: null,
    });
    const pos = required(hero.position ?? undefined);
    // Rebuild the area triggers for the pre-offer snapshot. The saved Hero
    // already includes the original arrival's permanent effects.
    const prior = Hero.read(hero.seal());
    let { trip } = enterScene(
      prior,
      places,
      room,
      initial(),
      story,
      { type: "travel", map: hero.map, entry: 0, mode: 121 },
      { year: 2009, month: 1, day: 1, hour: 0, minute: 0 },
      { point: pos, yaw: pos.facing, entry: 0 },
    );
    // The recording starts mid-patrol, before the first refusal.
    const local = required(trip.people.find((p) => p.npc === hero.nearestNpcId));
    local.actor.point = { x: target[0], y: target[1], z: target[2] };
    for (const {
      id,
      pos: [x, y, z],
    } of route.people ?? []) {
      const person = required(trip.people.find((p) => p.npc === id));
      person.actor.point = { x, y, z };
    }
    let geom = ground(hero, places, room, trip);
    const owned = new Set<number>();
    if (route.generators) {
      // These states are sampled before the first refusal. The snapshot
      // starts mid-patrol without NPC timers. Hold residents at their recorded
      // positions until departure and replay the recorded patrol and marker
      // draws. Roaming and combat consume both streams from there on.
      for (const p of trip.people) owned.add(p.npc);
      const seed = BigInt(`0x${route.generators.public}`);
      trip.field = { hi: Number(seed >> 32n), lo: Number(seed & 0xffffffffn) };
      trip.random.seed = route.generators.field;
    }

    // The offer save is taken mid-pass. Advance only the clock for work
    // already included in the starting card. No later pass rolls on these maps.
    const random = { seed: 0 };
    for (const ms of route.prior) tickSpots(prior, trip.clock, random, ms, 0);
    const noRoll = {
      get seed(): number {
        throw Error("Unexpected gathering roll");
      },
    };
    for (const { action: inputs, minute, elapsed, gather, townDraws = 0, day: daylight } of route.steps) {
      const purchases: PurchaseEvent[] = [];
      const movement: number[][] = [];
      let battle: Observation["credit"];
      let combat: Observation["combat"];
      const waits: Scene[] = [];
      const ticks: Tick[] = [];
      const seen: ReturnType<typeof act>["trace"] = [];
      const emitted: ReturnType<typeof act>["effects"] = [];
      const now = { year: 2009, month: 1, day: 1, hour: 0, minute };
      function apply(a: SceneAction): Scene {
        if (a.type === "interact") {
          fieldStep(
            hero,
            places,
            room,
            trip,
            geom,
            { yaw: null, examine: true },
            { ms: 33, trueMs: 33, ticks: 2, stamp: trip.tick * 17500 },
            owned,
            { story, now },
          );
          if (reload) trip = restore(trip);
        }
        return observe(sceneStep(hero, places, room, trip, story, a, now));
      }
      function observe(result: ReturnType<typeof act>): Scene {
        seen.push(...result.trace);
        emitted.push(...result.effects);
        waits.push(structuredClone(result.scene));
        if (reload) {
          hero = Hero.read(hero.seal());
          trip = restore(trip);
        }
        return trip.scene;
      }
      function playEvent(s: Extract<Scene, { type: "event" }>, event: Script): Scene {
        story.events = view(decode(event.list));
        const file = view(decode(event.script));
        let state = startEvent(s.id, required(story.events), file, {
          leader: 0,
          lighting: phases[period(hero, places.cycle)],
          jingleLengths: event.jingleLengths ?? {},
          fieldNpcs: Object.fromEntries(
            trip.people.map(({ npc, actor }) => [npc, { point: actor.point, yaw: actor.yaw }]),
          ),
          continuations: event.continuations,
          animationLengths: animationLengths(file, event.animations ?? {}),
        });
        let answer = event.answer;
        while (state.frames.length) {
          if (state.tick >= 10000) throw Error("Quest event did not finish");
          const input = event.closed.includes(state.tick)
            ? "closed"
            : event.dismiss.includes(state.tick) && state.message !== null && !state.closing
              ? "dismiss"
              : "tick";
          if (input === "closed" && answer && state.message !== null) {
            const result = answerEventQuestion(
              hero,
              view(decode(required(event.talk))),
              controls,
              state.message,
              answer,
              now,
            );
            if (result) {
              if (result.offer) emitted.push(result.offer);
              state.choice = result.choice;
              answer = undefined;
            }
          }
          const { pcs, calls } = updateEvent(file, state, input, hero, undefined, rules);
          ticks.push({ pcs, calls });
          if (reload) {
            state = restore(state);
            hero = Hero.read(hero.seal());
          }
        }
        expect(answer).toBeUndefined();
        leaveEvent(hero, state);
        for (const actor of Object.values(state.actors)) {
          if (actor.npc === null) continue;
          const person = trip.people.find((p) => p.npc === actor.npc);
          if (!person) continue;
          const [x, y, z] = actor.position;
          person.actor.point = { x: required(x), y: required(y), z: required(z) };
          person.actor.yaw = person.actor.facing = required(actor.rotation[1]);
        }
        const next = apply({ type: "finish", event: s.id, result: state.eventResult ?? 0 });
        if (next.type === "field") landScene(hero, places, room, trip);
        return next;
      }
      function land(count = 0) {
        for (let i = gather.length - count; i < gather.length; i++) {
          const ms = required(gather[i]);
          const ticks = daylight?.[i] ?? 2;
          fieldStep(
            hero,
            places,
            room,
            trip,
            geom,
            { yaw: null },
            { ms, trueMs: ms, ticks, stamp: trip.tick * 17500 },
            owned,
          );
          if (trip.pending) throw Error("Unexpected arrival prompt");
        }
      }
      function walk(action: Walk, hunting = false) {
        for (const [i, buttons] of action.buttons.entries()) {
          const yaw = buttons & 240 ? reduce(buttonYaw(buttons) + action.camera) : null;
          const ms = gather[i] ?? 33;
          const ticks = hunting ? required(daylight?.[i]) : 2;
          const events = fieldStep(
            hero,
            places,
            room,
            trip,
            geom,
            { yaw, examine: !!(buttons & 1) },
            { ms, trueMs: ms, ticks, stamp: trip.tick * 17500 },
            owned,
            { story, now },
          );
          for (const event of events) if (event.kind === "story") observe(event.result);
          const { x, y, z, yaw: facing } = trip.leader;
          movement.push([x, y, z, facing]);
          if (trip.pending?.kind === "door")
            observe(sceneStep(hero, places, room, trip, story, { type: "interact" }, now));
          if (trip.pending?.kind === "travel") {
            room = area(places, trip.pending.arrival.map);
            owned.clear();
            story = fieldStory(places, room, base, trip);
            observe(changeArea(hero, places, room, trip, story, now));
            geom = ground(hero, places, room, trip);
          }
          if (trip.pending?.kind === "contact" && hunting && i === action.buttons.length - 1) return;
          if (trip.pending) throw Error("Unexpected walk prompt");
          if (reload) trip = restore(trip);
        }
      }
      for (const action of Array.isArray(inputs) ? inputs : [inputs]) {
        switch (action.kind) {
          case "visit":
          case "reload": {
            hero = importCard(card).hero;
            if (action.kind === "visit") {
              // Skip travel only. Reopen this player's own save at the next visit.
              expect(hero.questStage(quest)).toBe(2);
              hero.returnMap = action.map;
              enterMap(hero, action.map);
              hero.setPosition({ ...action.point, facing: action.yaw });
              room = area(places, hero.map);
              story = fieldStory(places, room, base);
              // The arrival script can open doors before the field is saved.
              trip = enterScene(
                hero,
                places,
                room,
                initial(),
                story,
                { type: "travel", map: hero.map, entry: 0, mode: 121 },
                now,
                { point: action.point, yaw: action.yaw, entry: 0 },
              ).trip;
            } else {
              expect(hero.questStage(quest)).toBe(3);
              trip = resumeField(hero, places, room, initial());
            }
            apply({ type: "reload" });
            geom = ground(hero, places, room, trip);
            fieldStep(
              hero,
              places,
              room,
              trip,
              geom,
              { yaw: null },
              { ms: 33, trueMs: 33, ticks: 2, stamp: 0 },
              owned,
            );
            break;
          }
          case "fight": {
            let approach = 0;
            if ("walk" in action) {
              walk(action.walk, true);
              approach = movement.length;
            } else {
              // Stage a visit to a roaming monster allowed in this area. Field contact
              // still decides surprise and the formation comes from this ground.
              const { spawn } = action;
              const groups = encounterGroups(places.encounters, room.id, hero.story);
              const origin = required(groups.find((g) => g.id === spawn.group));
              const species = required(origin.monsters.find((m) => m.id === spawn.lead));
              const { x, y, z } = trip.leader;
              const monster = appear({
                monster: species.id,
                group: origin.id,
                scale: species.scale,
                point: { x: x + spawn.offset, y, z },
                yaw: 0,
                node: 0,
              });
              expect(trip.monsters).toHaveLength(0);
              trip.monsters.push({ ...monster, slot: 0, wall: null });
              const seed = BigInt(`0x${spawn.public}`);
              trip.field = { hi: Number(seed >> 32n), lo: Number(seed & 0xffffffffn) };
              trip.random.seed = spawn.field;
              trip.spawnMs = spawn.ms;

              for (const ms of gather) {
                if (trip.pending) break;
                approach++;
                fieldStep(
                  hero,
                  places,
                  room,
                  trip,
                  geom,
                  { yaw: null },
                  { ms, trueMs: ms, ticks: 2, stamp: trip.tick * 17500 },
                  owned,
                );
              }
            }
            if (trip.pending?.kind !== "contact" || ("spawn" in action && trip.pending.slot !== 0))
              throw Error("Missing monster contact");
            if (reload) trip = restore(trip);
            const { hit, seeds } = beginFight(hero, places, trip, BigInt(action.cycles));
            const calls: number[][] = [];
            let at = 0;
            const { result, fieldSeed, formation, picker, setup, turns } = replay(
              [hero],
              hit,
              seeds,
              action,
              (id, call) => {
                const row = [id];
                calls.push(row);
                program(id, (n, args) => {
                  row.push(n);
                  return call(n, args);
                });
              },
              (seed) => {
                const random = { seed };
                for (let i = required(action.ambient[at++]); i > 0; i--) draw(random);
                return random.seed;
              },
            );
            expect(at).toBe(action.ambient.length);
            expect(result.result.outcome).toBe("victory");
            const player = required(result.participants[0]);
            hero = reload ? Hero.read(player.hero.seal()) : player.hero;
            geom = ground(hero, places, room, trip);
            leaveFight(trip, result.publicSeed, {
              kind: "cleared",
              seed: fieldSeed,
              elapsedTicks: "walk" in action ? action.elapsedTicks : 26,
              geom,
            });
            if ("walk" in action) land(action.walk.landing);
            combat = {
              approach,
              bias: hit.bias,
              group: hit.group,
              formation,
              picker,
              setup,
              turns,
              drops: result.rolls,
            };
            battle = {
              calls,
              events: player.events.filter((e): e is QuestEvent => e.kind.startsWith("quest")),
              seed: result.publicSeed,
            };
            break;
          }
          // A staged encounter supplies the defeats. The active quests and all
          // counters come from the player who accepted them on this route.
          case "credit": {
            const calls: number[][] = [];
            const round = { ...action.round, publicSeed: required(publicSeed) };
            const events = credit(
              hero,
              reload ? restore(round) : round,
              (id, call) => {
                const row = [id];
                calls.push(row);
                program(id, (n, args) => {
                  row.push(n);
                  return call(n, args);
                });
              },
              items,
            );
            for (const event of events) if (event.kind === "questRoll") publicSeed = event.seed;
            battle = { calls, events, seed: required(publicSeed) };
            if (reload) hero = Hero.read(hero.seal());
            break;
          }
          case "buy": {
            // Access to the merchant is staged. Prices and stock come from the shop.
            const { item, count, shop } = action;
            purchases.push(...buy(hero, required(shops.get(shop)), { item, count, recipient: "bag" }));
            if (reload) hero = Hero.read(hero.seal());
            break;
          }
          case "walk": {
            walk(action);
            land(action.landing);
            break;
          }
          case "counter": {
            const counter = apply({ type: "interact" });
            if (counter.type !== "service" || counter.name !== "shop") throw Error("No merchant");
            purchases.push(
              ...buy(hero, required(shops.get(required(counter.args[0]))), {
                item: action.item,
                count: 1,
                recipient: "bag",
              }),
            );
            apply({ type: "return", service: counter.name });
            break;
          }
          case "receive":
            for (const id of action.items) expect(reward(hero, required(items.get(id)), 1)).toBe(1);
            break;
          case "equip": {
            const gear = required(items.get(action.item)?.gear);
            const old = required(hero.party(action.member).equipment[gear.slot]);
            expect(inventory(hero, rules, action)).toEqual([
              { ...action, kind: "equipped", previous: old < 0 ? null : old },
            ]);
            break;
          }
          case "gesture": {
            const feature = room.layout.features[trip.occupied]?.data;
            const occupied = feature?.type === "trigger" ? feature.id : trip.currentArea;
            expect(occupied).toBe(action.area);
            const event = apply({
              type: "gesture",
              sequence: [required(hero.tricks[action.slot])],
              area: occupied,
            });
            if (event.type !== "event") throw Error("Gesture missed");
            if (action.event) playEvent(event, action.event);
            else apply({ type: "finish", event: event.id });
            break;
          }
          case "talk": {
            if (action.event) story.events = view(decode(action.event.list));
            const answers = action.answers.slice();
            let s = apply({ type: "interact" });
            let selection = action.item,
              map = action.mapReward,
              event = action.event;
            for (let i = 0; i < 100; i++) {
              if (s.type === "travel") {
                room = area(places, s.map);
                story = fieldStory(places, room, base, trip);
                const arrival = changeArea(hero, places, room, trip, story, now);
                s = observe(arrival);
                geom = ground(hero, places, room, trip);
                continue;
              }
              if (s.type === "event") {
                if (!event) throw Error("Missing quest event input");
                s = playEvent(s, event);
                event = undefined;
                continue;
              }
              if (s.type === "service" && s.name === "treasureMap") {
                if (!map) throw Error("Missing map reward input");
                // The probe samples the 16-bit timer after the 64-cycle read.
                const cycles = BigInt((map.timer - 1) & 65535) * 64n;
                const result = awardQuestMap(maps, hero, cycles, s.args);
                expect(result.kind).toBe(map.keepExisting ? "full" : "receivedMap");
                map = undefined;
                s = apply({ type: "return", service: s.name });
                continue;
              }
              if (s.type === "item") {
                s = apply({ type: "give", item: required(selection) });
                selection = undefined;
                continue;
              }
              if (s.type !== "dialogue") break;
              const { prompt, ticks: delay } = s.cursor;
              s = apply(
                prompt === "time"
                  ? { type: "wait", ticks: Math.min(delay, 60) }
                  : {
                      type: "reply",
                      choice:
                        prompt === "accept" || prompt === "yesNo" ? required(answers.shift()) : "continue",
                    },
              );
            }
            expect(answers).toHaveLength(0);
            expect(selection).toBeUndefined();
            expect(map).toBeUndefined();
            expect(event).toBeUndefined();
            break;
          }
        }
      }
      for (let j = 0; j < townDraws; j++) draw(trip.random);
      expect(trip.scene.type).toBe("field");
      for (const ms of gather) tickSpots(hero, trip.clock, noRoll, ms, 0);
      for (const ticks of daylight ?? []) day(hero, places.cycle, { kind: "tick", ticks, running: true });
      addPlayTime(hero, elapsed);
      const result = quickSave(card, hero, trip, "solo");
      if (result.kind !== "saved") throw Error(result.reason);
      card = result.card;
      results.push({
        card,
        waits,
        ticks,
        movement,
        purchases: purchases.length ? purchases : undefined,
        credit: battle,
        combat,
        trace: seen,
        effects: emitted,
      });
    }
    return results;
  };
}
