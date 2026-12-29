import { expect } from "bun:test";
import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { step, terrain } from "@dqix/rom/walk";
import { addPlayTime, period, readDay } from "../../src/clock.ts";
import type { Choice } from "../../src/dialogue.ts";
import { leaveEvent, startEvent, updateEvent } from "../../src/event.ts";
import { readFacilities } from "../../src/facilities.ts";
import { collision, pieces, snapNpc } from "../../src/field/collision.ts";
import { tickSpots } from "../../src/field/gather.ts";
import { mapList, zone } from "../../src/field/map.ts";
import { placements, readPeople } from "../../src/field/people.ts";
import type { Generation } from "../../src/grotto/generate.ts";
import { awardQuestMap } from "../../src/grotto/maps.ts";
import { Hero } from "../../src/hero.ts";
import { inventory } from "../../src/inventory.ts";
import { readItems } from "../../src/items.ts";
import { required } from "../../src/records.ts";
import { reward } from "../../src/rewards.ts";
import { exportCard, importCard } from "../../src/save.ts";
import { readHeroRules } from "../../src/stats.ts";
import { type Action, act, answerEventOffer, type Scene, type StoryData, triggers } from "../../src/story.ts";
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
  const modules = readProgram(rom),
    cycle = readDay(rom, modules),
    facilities = readFacilities(modules),
    list = mapList(rom),
    items = readItems(rom),
    rules = readHeroRules(rom, items);
  return function play(route: Route, reload = true) {
    const results = [];
    const { quest, npc, target } = route;
    const story: StoryData = {
      facilities,
      field: { timeOfDay: 0, npcPosition: target },
      items,
      heroRules: rules,
      quests,
      controls,
      rows: triggers(view(decode(route.rows))),
      talk: () => view(decode(route.talk)),
      trickOrder: Int16Array.from(readTricks(rom)),
    };
    let card: Uint8Array = decode(route.start),
      hero = importCard(card).hero;
    let scene: Scene = { type: "field" };
    const clock = { index: 0, seconds: 60 };
    // The offer save is taken mid-pass. Advance only the clock for work
    // already included in the starting card. No later pass rolls on these maps.
    const prior = Hero.read(hero.seal()),
      random = { seed: 0 };
    for (const ms of route.prior) tickSpots(prior, clock, random, ms, 0);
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
      function apply(a: Action): Scene {
        const result = act(hero, story, scene, a, now);
        seen.push(...result.trace);
        emitted.push(...result.effects);
        scene = result.scene;
        waits.push(structuredClone(scene));
        if (reload) {
          hero = Hero.read(hero.seal());
          scene = restore(scene);
        }
        return scene;
      }
      for (const action of Array.isArray(inputs) ? inputs : [inputs]) {
        switch (action.kind) {
          case "reload": {
            expect(hero.questStage(quest)).toBe(3);
            hero = importCard(card).hero;
            apply({ type: "reload" });
            clock.index = 0;
            clock.seconds = 60;
            const map = required(list.maps.get(hero.map)),
              point = hero.nearestNpcPosition;
            const ground = terrain(rom, map, pieces(collision(rom, zone(rom, list, map)), 0));
            if (point) {
              const people = placements(
                hero,
                readPeople(rom, map),
                hero.map,
                period(hero, cycle) === "night",
              );
              const local = people.find((p) => p.npc === hero.nearestNpcId);
              if (!local) break;
              const y = snapNpc(ground, point, local.flags);
              hero.setNearestNpcHeight(y);
              // The quick save rounds the nearest NPC down to 1/16 units.
              // A formerly touching pair can now overlap on the first update.
              const p = hero.position;
              if (p && route.contactRadius) {
                const pose = { ...p, yaw: p.facing, target: p.facing, moving: false, speed: 0 };
                const moved = step(pose, 0, ground, [{ ...point, y, radius: route.contactRadius }]);
                hero.setPosition({ ...moved, facing: moved.yaw });
              }
            }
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
            let s = apply({ type: "talk", npc });
            let selection = action.item,
              map = action.mapReward,
              event = action.event;
            for (let i = 0; i < 100; i++) {
              if (s.type === "event") {
                if (!event) throw Error("Missing quest event input");
                const file = view(decode(event.script));
                let state = startEvent(s.id, required(story.events), file, {
                  leader: 0,
                  fieldNpc: { id: npc, position: required(story.field?.npcPosition) },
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
                  required(story.field).npcPosition = [required(x), required(y), required(z)];
                }
                event = undefined;
                s = apply({ type: "finish", event: s.id, result: state.eventResult ?? 0 });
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
      expect(scene.type).toBe("field");
      for (const ms of gather) tickSpots(hero, clock, noRoll, ms, 0);
      addPlayTime(hero, elapsed);
      const spot = hero.position;
      if (!spot) throw Error("Missing quick save");
      const result = exportCard(
        card,
        hero,
        { map: hero.map, scene, controlled: true, fight: false, visit: "solo", visible: hero.order.length },
        { kind: "quick", spot: { ...spot, map: hero.map } },
      );
      if (result.kind !== "saved") throw Error(result.reason);
      card = result.card;
      results.push({ card, waits, ticks, trace: seen, effects: emitted });
    }
    return results;
  };
}
