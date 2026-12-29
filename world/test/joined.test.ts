import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Rom, view } from "@dqix/rom/rom";
import { rules } from "../src/battle/tables.ts";
import { generation } from "../src/grotto/generate.ts";
import { Hero, slotSize } from "../src/hero.ts";
import { itemCount, readItems } from "../src/items.ts";
import { visitWings } from "../src/party.ts";
import { required } from "../src/records.ts";
import { probe } from "./battle/probe.ts";
import { battleReplay } from "./joined/battles.ts";
import { type Observation, questPlayer, type Route } from "./joined/quests.ts";

const { DQIX_JOINED_TRIAL: staged, DQIX_REVIEW_TRIAL: review, DQIX_ROM: path } = process.env;
if (!staged || !review || !path) test.skip("joined quest recordings", () => {});
else {
  const bytes = readFileSync(path);
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const read = (name: string) => readFileSync(join(review, name));
  const routes: Route[] = [],
    observed: Observation[][] = [],
    deliveries: { route: Route; steps: Observation[] }[] = [];
  for (const [name, count] of Object.entries({
    "joined-runs-1": 24,
    "quest-delivery-1": 24,
    "quest-delivery-2": 15,
    "quest-map-reward-1": 9,
    "quest-scene-1": 6,
    "quest-scene-2": 9,
    "quest-equipment-1": 2,
    "quest-equipment-2": 12,
    "quest-exchange-1": 1,
    "quest-gesture-1": 1,
    "quest-travel-1": 3,
    "quest-defeat-1": 63,
    "quest-defeat-2": 6,
    "quest-shop-1": 12,
    "quest-walk-1": 1,
    "quest-hunt-1": 1,
    "quest-hunt-2": 2,
    "quest-hunt-3": 3,
    "quest-hunt-4": 1,
    "quest-hunt-5": 6,
    "quest-hunt-6": 1,
    "quest-hunt-walk-2": 1,
    "quest-hunt-repeat-1": 1,
  })) {
    const runs = join(staged, "..", name);
    const inputs: Route[] = JSON.parse(readFileSync(join(runs, "quests.inputs.json"), "utf8"));
    const results: Observation[][] = JSON.parse(readFileSync(join(runs, "quests.observed.json"), "utf8"));
    if (inputs.length !== count || inputs.length !== results.length) throw Error("Missing quest routes");
    if (name.startsWith("quest-delivery-"))
      for (const [i, route] of inputs.entries()) deliveries.push({ route, steps: required(results[i]) });
    routes.push(...inputs);
    observed.push(...results);
  }
  const wasm = readFileSync(new URL("../build/rules.wasm", import.meta.url));
  const code = new WebAssembly.Module(wasm);
  const p = probe(wasm);
  const lib = rules(
    rom,
    p.code,
    JSON.parse(readFileSync(new URL("../build/rules.json", import.meta.url), "utf8")),
  );
  const play = questPlayer(
    rom,
    JSON.parse(read("controls.json").toString()),
    view(read("orders.bin")),
    generation(rom, code),
    battleReplay(lib, p),
  );
  // Read the starting stack of every recorded reward, including full bags
  // where the attempted award leaves the inventory unchanged.
  const items = readItems(rom);
  for (const cap of [98, 99]) {
    const cases = deliveries.filter(({ route, steps }) => {
      const start = Hero.read(Buffer.from(route.start, "base64").subarray(slotSize));
      const rewards = steps.flatMap((s) =>
        s.effects.flatMap((e) => (e.type === "inventory" && e.delta >= 0 ? [e.id] : [])),
      );
      return rewards.length > 0 && rewards.every((id) => itemCount(start, required(items.get(id))) === cap);
    });
    expect(cases).toHaveLength(17);
    expect(new Set(cases.map(({ route }) => route.quest)).size).toBe(17);
    expect(
      cases.filter(
        ({ route }) => route.steps.flatMap((s) => s.action).filter((a) => a.kind === "reload").length === 2,
      ),
    ).toHaveLength(5);
  }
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
  // Multiple recordings can prove the same quest, including earlier
  // synthetic versions. Count the strongest run for each quest only once.
  test("quest coverage follows the inputs used to reach the objective", () => {
    const whole = new Set<number>(),
      seeded = new Set<number>(),
      supplied = new Set<number>();
    for (const route of routes) {
      const actions = route.steps.flatMap(({ action }) => action);
      if (actions.some((a) => a.kind === "credit" || (a.kind === "receive" && a.items.length > 0)))
        supplied.add(route.quest);
      else if (actions.some((a) => a.kind === "fight" && "spawn" in a)) seeded.add(route.quest);
      else whole.add(route.quest);
    }
    for (const quest of whole) seeded.delete(quest);
    for (const quest of [...whole, ...seeded]) supplied.delete(quest);
    expect({ whole: whole.size, seeded: seeded.size, supplied: supplied.size }).toEqual({
      whole: 9,
      seeded: 10,
      supplied: 44,
    });
  });
  test("repeat offers follow the same player's cold save", () => {
    const repeated = new Set<number>();
    for (const [i, route] of routes.entries()) {
      const steps = required(observed[i]);
      const accepted = steps.filter((s) =>
        s.effects.some((e) => e.type === "accepted" && e.id === route.quest),
      );
      const completed = steps.filter((s) =>
        s.effects.some((e) => e.type === "completed" && e.id === route.quest),
      );
      const reloads = route.steps.flatMap((s) => s.action).filter((a) => a.kind === "reload");
      expect(accepted.length).toBe(reloads.length);
      expect(completed.length).toBe(reloads.length);
      // A separate recording can restart from the previous route's cold card.
      if (
        reloads.length > 1 ||
        routes.some(
          (previous, j) =>
            i !== j && previous.quest === route.quest && observed[j]?.at(-1)?.card === route.start,
        )
      )
        repeated.add(route.quest);
    }
    expect(repeated.size).toBe(14);
  });
  for (const [i, route] of routes.entries())
    test(`${route.name} from refusal to completion and cold reload`, () => {
      const results = play(route);
      expect(results).toEqual(play(route, false));
      const steps = required(observed[i]);
      expect(results).toHaveLength(steps.length);
      expect(["decline", "refuse"]).toContain(required(steps[0]).label);
      expect(steps[1]?.label).toBe("accept");
      expect(steps.at(-1)?.label).toBe("cold");
      for (const [
        j,
        { card, trace, effects, ticks, credit, combat, purchases, movement },
      ] of results.entries()) {
        const step = required(steps[j]);
        const label = step.label;
        expect(credit).toEqual(step.credit);
        expect(combat).toEqual(step.combat);
        expect(purchases).toEqual(step.purchases);
        expect(movement).toEqual(step.movement ?? []);
        expect(ticks).toEqual(step.ticks ?? []);
        expect(trace).toEqual(step.trace);
        expect(effects).toEqual(step.effects);
        const expected = Buffer.from(step.card, "base64");
        expect(card.length).toBe(65536);
        expect(expected.length).toBe(card.length);
        expect({ label, firstDifference: card.findIndex((v, i) => v !== expected[i]) }).toEqual({
          label,
          firstDifference: -1,
        });
      }
    });
}
