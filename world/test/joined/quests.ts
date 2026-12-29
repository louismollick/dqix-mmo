import { expect } from "bun:test";
import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { addPlayTime } from "../../src/clock.ts";
import type { Choice } from "../../src/dialogue.ts";
import { readFacilities } from "../../src/facilities.ts";
import { tickSpots } from "../../src/field/gather.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { type SceneAction, sceneStep } from "../../src/field/scene.ts";
import { area, arrive, boundary, ground, readPlaces, resumeField } from "../../src/field/trip.ts";
import { Hero } from "../../src/hero.ts";
import { inventory } from "../../src/inventory.ts";
import { required } from "../../src/records.ts";
import { reward } from "../../src/rewards.ts";
import { exportCard, importCard } from "../../src/save.ts";
import { readHeroRules } from "../../src/stats.ts";
import { type Action, type act, type Scene, type StoryData, triggers } from "../../src/story.ts";
import { readTricks } from "../../src/tricks.ts";
import { restore } from "../restore.ts";

type Input =
  | { kind: "talk"; answers: Choice[]; item?: Extract<Action, { type: "give" }>["item"] }
  | { kind: "receive"; items: number[] }
  | { kind: "gesture"; area: number; slot: number }
  | Extract<Parameters<typeof inventory>[2], { kind: "equip" }>
  | { kind: "reload" };
export type Route = {
  start: string;
  rows: string;
  talk: string;
  name: string;
  quest: number;
  npc: number;
  target: [number, number, number];
  prior: number[];
  contactRadius?: number;
  steps: {
    action: Input | Input[];
    minute: number;
    elapsed: number;
    gather: number[];
  }[];
};

export type Observation = {
  label: string;
  trace: ReturnType<typeof act>["trace"];
  effects: ReturnType<typeof act>["effects"];
  card: string;
};

const decode = (value: string) => Buffer.from(value, "base64");

export function questPlayer(rom: Rom, controls: StoryData["controls"], quests: DataView) {
  const facilities = readFacilities(readProgram(rom)),
    places = readPlaces(rom),
    items = places.items,
    rules = readHeroRules(rom, items);
  return function play(route: Route, reload = true) {
    const results = [];
    const { quest, npc, target } = route;
    const story: StoryData = {
      facilities,
      items,
      heroRules: rules,
      quests,
      controls,
      rows: triggers(view(decode(route.rows))),
      talk: (id) => {
        if (id !== npc) throw Error("Wrong speaker");
        return view(decode(route.talk));
      },
      trickOrder: Int16Array.from(readTricks(rom)),
    };
    let card: Uint8Array = decode(route.start),
      hero = importCard(card).hero;
    const room = area(places, hero.map);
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
      const seen: ReturnType<typeof act>["trace"] = [];
      const emitted: ReturnType<typeof act>["effects"] = [];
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
            { story, now: { year: 2009, month: 1, day: 1, hour: 0, minute } },
          );
          if (reload) trip = restore(trip);
        }
        const result = sceneStep(hero, places, room, trip, story, a, {
          year: 2009,
          month: 1,
          day: 1,
          hour: 0,
          minute,
        });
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
            const answers = action.answers.slice();
            let s = apply({ type: "interact" });
            let selection = action.item;
            for (let i = 0; i < 100; i++) {
              if (s.type === "item") {
                s = apply({ type: "give", item: required(selection) });
                selection = undefined;
                continue;
              }
              if (s.type !== "dialogue") break;
              const { prompt, ticks } = s.cursor;
              s = apply(
                prompt === "time"
                  ? { type: "wait", ticks: Math.min(ticks, 60) }
                  : {
                      type: "reply",
                      choice:
                        prompt === "accept" || prompt === "yesNo" ? required(answers.shift()) : "continue",
                    },
              );
            }
            expect(answers).toHaveLength(0);
            expect(selection).toBeUndefined();
            break;
          }
        }
      }
      expect(trip.scene.type).toBe("field");
      for (const ms of gather) tickSpots(hero, trip.clock, noRoll, ms, 0);
      addPlayTime(hero, elapsed);
      const spot = hero.position;
      if (!spot) throw Error("Missing quick save");
      const result = exportCard(card, hero, boundary(trip, "solo"), {
        kind: "quick",
        spot: { ...spot, map: hero.map },
      });
      if (result.kind !== "saved") throw Error(result.reason);
      card = result.card;
      results.push({ card, waits, trace: seen, effects: emitted });
    }
    return results;
  };
}
