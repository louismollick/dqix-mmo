import { expect } from "bun:test";
import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { addPlayTime } from "../../src/clock.ts";
import type { Choice } from "../../src/dialogue.ts";
import { leaveEvent, startEvent, updateEvent } from "../../src/event.ts";
import { readFacilities } from "../../src/facilities.ts";
import { tickSpots } from "../../src/field/gather.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { fieldStory, landScene, type SceneAction, sceneStep } from "../../src/field/scene.ts";
import { area, arrive, ground, quickSave, readPlaces, resumeField } from "../../src/field/trip.ts";
import type { Generation } from "../../src/grotto/generate.ts";
import { awardQuestMap } from "../../src/grotto/maps.ts";
import { Hero } from "../../src/hero.ts";
import { inventory } from "../../src/inventory.ts";
import { required } from "../../src/records.ts";
import { reward } from "../../src/rewards.ts";
import { importCard } from "../../src/save.ts";
import { readHeroRules } from "../../src/stats.ts";
import { type Action, type act, answerEventOffer, type Scene, type StoryData } from "../../src/story.ts";
import { readTricks } from "../../src/tricks.ts";
import { restore } from "../restore.ts";
import { animationLengths } from "./events.ts";

type Input =
  | {
      kind: "talk";
      answers: Choice[];
      event?: {
        list: string;
        script: string;
        animations?: Record<number, string>;
        continuations: number[];
        dismiss: number[];
        closed: number[];
        answer?: Extract<Choice, "accept" | "decline">;
        talk?: string;
      };
      mapReward?: { timer: number; keepExisting: boolean };
      item?: Extract<Action, { type: "give" }>["item"];
    }
  | { kind: "receive"; items: number[] }
  | { kind: "gesture"; area: number; slot: number }
  | Extract<Parameters<typeof inventory>[2], { kind: "equip" }>
  | { kind: "reload" };
export type Route = {
  start: string;
  // Original recording metadata. Playback resolves speakers and dialogue on the field.
  rows: string;
  talk: string;
  npc: number;
  contactRadius?: number;
  name: string;
  quest: number;
  target: [number, number, number];
  prior: number[];
  steps: {
    action: Input | Input[];
    minute: number;
    elapsed: number;
    gather: number[];
  }[];
};

type Tick = Pick<ReturnType<typeof updateEvent>, "pcs" | "calls">;
export type Observation = {
  ticks?: Tick[];
  label: string;
  trace: ReturnType<typeof act>["trace"];
  effects: ReturnType<typeof act>["effects"];
  card: string;
};

const decode = (value: string) => Buffer.from(value, "base64");

export function questPlayer(rom: Rom, controls: StoryData["controls"], quests: DataView, maps: Generation) {
  const facilities = readFacilities(readProgram(rom)),
    places = readPlaces(rom),
    items = places.items,
    rules = readHeroRules(rom, items);
  return function play(route: Route, reload = true) {
    const results = [];
    const { quest, target } = route;
    let card: Uint8Array = decode(route.start),
      hero = importCard(card).hero;
    const room = area(places, hero.map);
    const story = fieldStory(places, room, {
      facilities,
      items,
      heroRules: rules,
      quests,
      controls,
      trickOrder: Int16Array.from(readTricks(rom)),
    });
    const initial = () => ({
      random: { seed: 1 },
      field: { hi: 0, lo: 1 },
      clock: { index: 0, seconds: 60 },
      tick: 0,
      cooldown: 0,
      repel: null,
    });
    const pos = required(hero.position ?? undefined);
    let trip = arrive(hero, places, room, initial(), { point: pos, yaw: pos.facing, entry: 0 });
    // The recording starts mid-patrol, before the first refusal.
    const local = required(trip.people.find((p) => p.npc === hero.nearestNpcId));
    local.actor.point = { x: target[0], y: target[1], z: target[2] };
    let geom = ground(hero, places, room, trip);
    const owned = new Set<number>();
    // The offer save is taken mid-pass. Advance only the clock for work
    // already included in the starting card. No later pass rolls on these maps.
    const prior = Hero.read(hero.seal()),
      random = { seed: 0 };
    for (const ms of route.prior) tickSpots(prior, trip.clock, random, ms, 0);
    const noRoll = {
      get seed(): number {
        throw Error("Unexpected gathering roll");
      },
    };
    for (const { action: inputs, minute, elapsed, gather } of route.steps) {
      const waits: Scene[] = [];
      const ticks: Tick[] = [];
      const seen: ReturnType<typeof act>["trace"] = [];
      const emitted: ReturnType<typeof act>["effects"] = [];
      const now = { year: 2009, month: 1, day: 1, hour: 0, minute };
      let speaker: number | undefined;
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
          if (trip.pending?.kind === "talk") speaker = trip.pending.npc;
        }
        const result = sceneStep(hero, places, room, trip, story, a, now);
        seen.push(...result.trace);
        emitted.push(...result.effects);
        waits.push(structuredClone(result.scene));
        if (reload) {
          hero = Hero.read(hero.seal());
          trip = restore(trip);
        }
        return trip.scene;
      }
      for (const action of Array.isArray(inputs) ? inputs : [inputs]) {
        switch (action.kind) {
          case "reload": {
            expect(hero.questStage(quest)).toBe(3);
            hero = importCard(card).hero;
            trip = resumeField(hero, places, room, initial());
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
            hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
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
            const event = apply({
              type: "gesture",
              sequence: [required(hero.tricks[action.slot])],
              area: action.area,
            });
            if (event.type !== "event") throw Error("Gesture missed");
            apply({ type: "finish", event: event.id });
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
              if (s.type === "event") {
                if (!event) throw Error("Missing quest event input");
                const npc = required(speaker);
                const person = required(trip.people.find((p) => p.npc === npc));
                const point = person.actor.point;
                const file = view(decode(event.script));
                let state = startEvent(s.id, required(story.events), file, {
                  leader: 0,
                  fieldNpc: { id: npc, position: [point.x, point.y, point.z] },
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
                    const offer = answerEventOffer(
                      hero,
                      view(decode(required(event.talk))),
                      controls,
                      state.message,
                      answer,
                      now,
                    );
                    if (offer) {
                      emitted.push(offer);
                      state.choice = Number(answer === "decline");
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
                const actor = Object.values(state.actors).find((a) => a.npc === npc);
                if (actor) {
                  const [x, y, z] = actor.position;
                  person.actor.point = { x: required(x), y: required(y), z: required(z) };
                }
                event = undefined;
                s = apply({ type: "finish", event: s.id, result: state.eventResult ?? 0 });
                if (s.type === "field") landScene(hero, places, room, trip);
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
      expect(trip.scene.type).toBe("field");
      for (const ms of gather) tickSpots(hero, trip.clock, noRoll, ms, 0);
      addPlayTime(hero, elapsed);
      const result = quickSave(card, hero, trip, "solo");
      if (result.kind !== "saved") throw Error(result.reason);
      card = result.card;
      results.push({ card, waits, ticks, trace: seen, effects: emitted });
    }
    return results;
  };
}
