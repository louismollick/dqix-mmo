import { expect, spyOn } from "bun:test";
import * as actors from "@dqix/world/field/idle";
import * as loot from "@dqix/world/field/loot";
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
  const { person, idle } = actors,
    { containers } = loot,
    { idlePeople } = trips;
  const after: Observed["after"] = [],
    patrols: Observed["patrols"] = [];
  let seed: number | undefined,
    area = 0,
    start = 0,
    replay = false,
    slow = false,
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
    spyOn(actors, "person").mockImplementation((p, r) => {
      const result = person(p, r);
      if (seed !== undefined && !replay) {
        record("InitNPC_020404c0");
        if (p.type !== 2 && p.type !== 5) record("InitNPCSprite_0203c794");
        check(r);
      }
      return result;
    }),
    spyOn(loot, "containers").mockImplementation((data, name, r) => {
      const result = containers(data, name, r);
      if (seed !== undefined && !replay) {
        for (const c of result)
          if (c.kind !== "chest")
            record("_ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator");
        check(r);
      }
      return result;
    }),
    spyOn(actors, "idle").mockImplementation((actor, p, r, ms, ticks, paused) => {
      locked = !!paused;
      const before = r.seed;
      idle(actor, p, r, ms, ticks, paused);
      if (seed !== undefined && !replay && before !== r.seed) {
        if (!p.placement.path.length) record("func_02040f48");
        if (!(actor.flags & 8)) record("func_02040c2c");
        check(r);
      }
    }),
    spyOn(trips, "idlePeople").mockImplementation((t, ms, ticks, owned, paused) => {
      const long = slow || render()?.slow.includes(t.tick - start);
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
      slow = i === long;
      trips.idlePeople(t, 33, 2, owned);
    }
    slow = false;
  }
  return {
    hooks,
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
        loot.draw(t.random);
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
      expect(patrols, "active and script-locked NPC updates").toEqual(expected.patrols);
      expect(after, "field draws and callers").toEqual(expected.after);
      expect(seed, "last field draw").toBe(expected.loot);
    },
  };
}
