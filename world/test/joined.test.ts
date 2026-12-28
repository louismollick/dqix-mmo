import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { readProgram } from "@dqix/rom/program";
import { Rom, view } from "@dqix/rom/rom";
import { step, terrain } from "@dqix/rom/walk";
import { addPlayTime } from "../src/clock.ts";
import type { Choice } from "../src/dialogue.ts";
import { readFacilities } from "../src/facilities.ts";
import { collision, pieces, snap } from "../src/field/collision.ts";
import { tickSpots } from "../src/field/gather.ts";
import { mapList, zone } from "../src/field/map.ts";
import { Hero, slotSize } from "../src/hero.ts";
import { inventory } from "../src/inventory.ts";
import { readItems } from "../src/items.ts";
import { visitWings } from "../src/party.ts";
import { required } from "../src/records.ts";
import { reward } from "../src/rewards.ts";
import { exportCard, importCard } from "../src/save.ts";
import { readHeroRules } from "../src/stats.ts";
import { type Action, act, type Scene, type StoryData, triggers } from "../src/story.ts";
import { readTricks } from "../src/tricks.ts";

type Input =
  | { kind: "talk"; answers: Choice[]; item?: Extract<Action, { type: "give" }>["item"] }
  | { kind: "receive"; items: number[] }
  | { kind: "gesture"; area: number; slot: number }
  | Extract<Parameters<typeof inventory>[2], { kind: "equip" }>
  | { kind: "reload" };
type Route = {
  name: string;
  quest: number;
  npc: number;
  target: [number, number, number];
  prior: number[];
  contactRadius?: number;
  steps: {
    label: string;
    action: Input | Input[];
    minute: number;
    elapsed: number;
    gather: number[];
    trace: ReturnType<typeof act>["trace"];
    effects?: ReturnType<typeof act>["effects"];
  }[];
};

const review = process.env.DQIX_REVIEW_TRIAL;
const staged: Record<string, Record<string, ReturnType<typeof act>["effects"]>> | undefined =
  review && JSON.parse(readFileSync(`${review}/staged-effects.json`, "utf8"));

for (const [dir, minimum] of [
  [process.env.DQIX_JOINED_TRIAL, 12],
  [review, 12],
] as const) {
  if (!dir) {
    test.skip("joined quest recordings", () => {});
    continue;
  }
  const read = (name: string) => readFileSync(`${dir}/${name}`);
  const bytes = readFileSync(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const facilities = readFacilities(readProgram(rom)),
    list = mapList(rom),
    items = readItems(rom),
    rules = readHeroRules(rom, items);
  const controls = JSON.parse(read("controls.json").toString()),
    quests = view(read("orders.bin"));
  const routes: Route[] = JSON.parse(read("walks.json").toString());
  if (routes.length < minimum) throw Error("Missing quest routes");
  if (dir === review) {
    test("a guest returns the borrowed item and keeps the discovery", () => {
      const guest = Hero.read(read("guest.sav").subarray(slotSize));
      const visiting = Hero.read(read("visiting1.sav").subarray(slotSize));
      const home = Hero.read(read("guest1-reference.sav").subarray(slotSize));
      const [loan] = visitWings(guest, items, "arrive");
      if (loan?.kind !== "received") throw Error("Missing Visit item");
      expect(guest.bag).toEqual(visiting.bag);
      expect(guest.itemCount).toBe(visiting.itemCount);
      const restored = Hero.read(guest.seal());
      const [returned] = visitWings(restored, items, "leave");
      expect(returned).toEqual({ ...loan, kind: "lost" });
      expect(restored.bag).toEqual(home.bag);
      expect(restored.itemCount).toBe(home.itemCount);
    });
    const unedited = routes.filter((r) => r.name.startsWith("real"));
    expect(new Set(unedited.map((r) => r.quest)).size).toBeGreaterThanOrEqual(10);
    for (const route of unedited) {
      expect(route.steps[0]?.label).toBe("decline");
      expect(route.steps[1]?.label).toBe("accept");
      expect(route.steps.at(-1)?.label).toBe("cold");
    }
  }
  for (const route of routes)
    test(`${route.name} from refusal to completion and cold reload`, () => {
      const { name, quest, npc, target } = route;
      const story: StoryData = {
        facilities,
        field: { timeOfDay: 0, npcPosition: target },
        items,
        heroRules: rules,
        quests,
        controls,
        rows: triggers(view(read(`${name}-rows.bin`))),
        talk: () => view(read(`${name}-talk.bin`)),
        trickOrder: Int16Array.from(readTricks(rom)),
      };
      let card: Uint8Array = read(`${name}-input.sav`),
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
      for (const { action: inputs, label, minute, elapsed, gather, trace, effects } of route.steps) {
        const seen: typeof trace = [];
        const emitted: ReturnType<typeof act>["effects"] = [];
        function apply(a: Action): Scene {
          const result = act(hero, story, scene, a, { year: 2009, month: 1, day: 1, hour: 0, minute });
          seen.push(...result.trace);
          emitted.push(...result.effects);
          hero = Hero.read(hero.seal());
          scene = JSON.parse(JSON.stringify(result.scene));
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
                const y = snap(ground, point);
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
              const answers = action.answers.slice();
              let s = apply({ type: "talk", npc });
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
        expect(scene.type).toBe("field");
        expect(seen).toEqual(trace);
        if (review || effects) expect(emitted).toEqual(required(effects ?? staged?.[name]?.[label]));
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
        const expected = read(`${name}-${label}.sav`);
        expect(card.length).toBe(65536);
        expect(expected.length).toBe(card.length);
        expect({ label, firstDifference: card.findIndex((v, i) => v !== expected[i]) }).toEqual({
          label,
          firstDifference: -1,
        });
      }
    });
}
