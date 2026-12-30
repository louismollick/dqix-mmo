import { expect, spyOn } from "bun:test";
import * as actors from "@dqix/world/field/idle";
import * as loot from "@dqix/world/field/loot";
import * as scenes from "@dqix/world/field/scene";
import * as trips from "@dqix/world/field/trip";
import { required } from "@dqix/world/records";
import type { Inputs, Observed } from "./opening-proof.ts";

export type Rendering = {
  event?: number;
  load: number;
  slowLoad?: number;
  setup: number;
  restore: number;
  slowRestore?: number;
  slow: number[];
  fade: number;
};

export const advanceLoot = (seed: number) => (Math.imul(seed, 0x41c64e6d) + 0x3039) >>> 0;

// Observe the actual callers. Neither the observed states nor the number of
// patrol decisions is available to the simulation.
export function observeField(input?: Inputs) {
  const { idle } = actors,
    { draw } = loot,
    { reloadPeople } = scenes,
    { idlePeople } = trips;
  const after: Observed["after"] = [],
    restored: Observed["restored"] = [],
    patrols: Observed["patrols"] = [];
  let seed: number | undefined,
    area = 0,
    start = 0,
    replay = false,
    expectedMs = 0,
    renderMs: number | undefined,
    locked = false;
  const render = () => input?.render[area];
  function record(caller: string) {
    seed = advanceLoot(required(seed));
    after.push([seed, caller]);
  }
  function check(random: loot.LootRandom) {
    if (seed !== undefined && !replay) expect(random.seed, "field generator through save").toBe(seed);
  }
  const hooks = [
    spyOn(loot, "draw").mockImplementation((r) => {
      const result = draw(r);
      if (seed !== undefined && !replay) {
        // Read the stack at the draw itself. In particular a destination
        // and a delay consume one value each, in a meaningful order.
        const stack = new Error().stack ?? "";
        if (stack.includes("at destination (")) record("func_02040f48");
        else if (stack.includes("at pause ("))
          record(stack.includes("at person (") ? "InitNPC_020404c0" : "func_02040c2c");
        else if (stack.includes("at person (")) record("InitNPCSprite_0203c794");
        else if (stack.includes("at sample ("))
          record("_ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator");
        else throw Error(`Unexpected field draw: ${stack}`);
        check(r);
      }
      return result;
    }),
    spyOn(scenes, "reloadPeople").mockImplementation((h, d, room, t) => {
      reloadPeople(h, d, room, t);
      if (t.people.length && !replay && t.scene.type === "event")
        restored.push(
          t.people.map(({ npc, actor: a }) => [
            npc,
            a.point.x,
            a.point.y,
            a.point.z,
            a.yaw,
            a.facing,
            a.flags & 0x8000,
          ]),
        );
    }),
    spyOn(actors, "idle").mockImplementation((actor, p, r, ms, ticks, paused) => {
      locked = !!paused;
      idle(actor, p, r, ms, ticks, paused);
    }),
    spyOn(trips, "idlePeople").mockImplementation((t, ms, ticks, owned, paused) => {
      if (renderMs === undefined) {
        expect(ms, "server patrol milliseconds").toBe(expectedMs);
        expect(ticks, "server patrol ticks").toBe(2);
      }
      const long = renderMs === undefined ? render()?.slow.includes(t.tick - start) : renderMs === 50;
      idlePeople(t, input ? (long ? 50 : 33) : ms, input ? (long ? 3 : 2) : ticks, owned, paused);
      if (seed !== undefined && !replay && t.people.length) {
        let row = patrols.at(-1);
        if (!row || row[0] !== t.place.id) {
          row = [t.place.id, 0, 0];
          patrols.push(row);
        }
        // Count the decision delivered to the residents, after the
        // server has classified the current task.
        if (locked) row[2]++;
        else row[1]++;
      }
    }),
  ];

  const owned = new Set<number>();
  function frames(t: trips.Trip, n = 0, long?: number) {
    for (let i = 1; i <= n; i++) {
      renderMs = i === long ? 50 : 33;
      trips.idlePeople(t, 33, 2, owned);
    }
    renderMs = undefined;
  }
  return {
    hooks,
    frame(fraction = 0) {
      expectedMs = (fraction + 1) % 3 === 0 ? 34 : 33;
    },
    check,
    replay(value: boolean) {
      replay = value;
    },
    landed(value: number) {
      seed = value;
    },
    load(t: trips.Trip) {
      area++;
      start = t.tick;
      // The DS loads the roster before it starts a queued arrival script.
      frames({ ...t, scene: { type: "field" } }, render()?.load, render()?.slowLoad);
    },
    setup(t: trips.Trip, id: number) {
      frames(t, render()?.setup);
      // The original creates a temporary visual actor and resets it at
      // teardown. These calls have no equivalent in the headless renderer.
      for (const caller of input?.sprites[id] ?? []) {
        draw(t.random);
        record(caller);
      }
    },
    restore(t: trips.Trip) {
      frames(t, render()?.restore, render()?.slowRestore);
    },
    fade(t: trips.Trip) {
      frames(t, render()?.fade);
      check(t.random);
    },
    finish(expected: Observed) {
      expect(restored, "restored NPC poses").toEqual(expected.restored);
      expect(patrols, "active and script-locked NPC updates").toEqual(expected.patrols);
      expect(after.length, "field draw count").toBe(expected.after.length);
      for (const [i, pair] of after.entries())
        expect(pair, `field draw and caller ${i + 1}`).toEqual(required(expected.after[i]));
      expect(seed, "last field draw").toBe(expected.loot);
    },
  };
}
