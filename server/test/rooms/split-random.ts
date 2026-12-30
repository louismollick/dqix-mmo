import { expect, spyOn } from "bun:test";
import type { Point } from "@dqix/rom/contact";
import * as encounters from "@dqix/world/field/encounters";
import * as idle from "@dqix/world/field/idle";
import * as loot from "@dqix/world/field/loot";
import * as spawning from "@dqix/world/field/spawn";
import { area, type Places, type Trip } from "@dqix/world/field/trip";
import type { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";

type Frame = {
  tick: number;
  map: number;
  ms: number;
  night: boolean;
  leaders: (Point & { yaw: number; node: number })[];
  visible: { node: number; point: Point }[];
};
type Checkpoint = "departure" | "entry" | "end";
type Operation =
  | [Checkpoint, number]
  | ["spawn", Frame]
  | ["ambient" | "loading", "func_02078e60" | "PickLoadingSlimeColor_020de0ec"];
export type Schedule = {
  spots: number[];
  seed: number;
  clock: Trip["clock"];
  spawnMs: number;
  operations: Operation[];
};
export type Trace = {
  checks: [Checkpoint, number, number][];
  spawns: [number, number][];
  draws: [string, number][];
};

// The capture starts *after* joining. Its gathering pass, monster timer
// and disk waits are already in progress. Run the real spawn rule on the
// observed poses at each original update, including during loading fades.
// Only the loading animation and an unrelated roaming path choice are external.
export function linkedDraws(
  data: Places,
  schedules: Schedule[],
  trip: (i: number) => Trip,
  hero: (i: number) => Hero,
) {
  const { spawn } = spawning,
    { containers, draw } = loot,
    { person } = idle,
    { pickGroup, pickMonster } = encounters;
  const players = schedules.map(({ seed, clock, spawnMs, operations }, i) => {
    trip(i).clock = clock;
    trip(i).spawnMs = spawnMs;
    const trace: Trace = { checks: [], spawns: [], draws: [] };
    return { seed, operations, trace, next: 0 };
  });
  let current = required(players[0]),
    loads = 0;
  function record(caller: string) {
    current.seed = (Math.imul(current.seed, 0x41c64e6d) + 0x3039) >>> 0;
    current.trace.draws.push([caller, current.seed]);
  }
  function check(r: loot.LootRandom) {
    expect(r.seed, "Visit generator between tasks").toBe(current.seed);
  }
  let selecting = false;
  const hooks = [
    spyOn(loot, "draw").mockImplementation((r) => {
      const value = draw(r);
      if (selecting) record("UpdateFieldMonsterSpawn_020733d8");
      return value;
    }),
    spyOn(spawning, "spawn").mockImplementation(() => undefined),
    spyOn(encounters, "pickGroup").mockImplementation((groups, mask, night, r) => {
      check(r);
      const result = pickGroup(groups, mask, night, r);
      if (result) record("PickFieldEncounterGroup_02073ec4");
      check(r);
      return result;
    }),
    spyOn(encounters, "pickMonster").mockImplementation((group, r) => {
      const result = pickMonster(group, r);
      record("func_02073fdc");
      check(r);
      return result;
    }),
    spyOn(loot, "containers").mockImplementation((tables, name, r) => {
      current = required(players[loads++ % players.length]);
      check(r);
      const result = containers(tables, name, r);
      for (const c of result)
        if (c.kind !== "chest")
          record("_ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator");
      check(r);
      const loading = current.operations[current.next];
      if (loading?.[0] === "loading") {
        current.next++;
        loot.draw(r);
        record(loading[1]);
        check(r);
      }
      return result;
    }),
    spyOn(idle, "person").mockImplementation((p, r) => {
      const result = person(p, r);
      record("InitNPC_020404c0");
      if (p.type !== 2 && p.type !== 5) record("InitNPCSprite_0203c794");
      check(r);
      return result;
    }),
  ];
  function through(i: number, until: Checkpoint, tick: number) {
    current = required(players[i]);
    const t = trip(i),
      h = hero(i);
    check(t.random);
    for (;;) {
      const op = required(current.operations[current.next++]);
      if (op[0] === "ambient") {
        loot.draw(t.random);
        record(op[1]);
        check(t.random);
      } else if (op[0] === "spawn") {
        const { leaders, visible, map, ms, night } = op[1];
        expect(t.place.id).toBe(map);
        const first = required(leaders[0]),
          { path } = area(data, map);
        const groups = encounters.encounterGroups(data.encounters, map, h.story);
        if (groups.length && path.nodes.length && !(map >= 400 && map <= 409 && h.flags.has(0x79a))) {
          selecting = true;
          spawn(
            t,
            ms,
            path,
            groups,
            night,
            first,
            first.node,
            leaders,
            visible.map((v) => ({ ...v, node: required(path.nodes[v.node]).id })),
            true,
            leaders.slice(1),
          );
        }
        selecting = false;
        check(t.random);
        current.trace.spawns.push([t.random.seed, t.spawnMs]);
      } else {
        expect(op[0]).toBe(until);
        if (until !== "entry") expect(op[1]).toBe(tick);
        current.trace.checks.push([until, Number(op[1]), t.random.seed]);
        return;
      }
    }
  }
  return {
    transfer(i: number, tick: number) {
      through(i, "departure", tick);
      through(i, "entry", tick);
    },
    finish(tick: number) {
      return players.map(({ trace }, i) => {
        through(i, "end", tick);
        return trace;
      });
    },
    [Symbol.dispose]() {
      for (const hook of hooks) hook.mockRestore();
    },
  };
}
