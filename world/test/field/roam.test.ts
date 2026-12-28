import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { start } from "../../src/battle/battle.ts";
import { rules } from "../../src/battle/tables.ts";
import { snap } from "../../src/field/collision.ts";
import { formation, leaveFight } from "../../src/field/fight.ts";
import { canHide } from "../../src/field/repel.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { area, arrive, ground, readPlaces } from "../../src/field/trip.ts";
import { Hero } from "../../src/hero.ts";
import { importCard } from "../../src/save.ts";
import { program } from "../kit/reference.ts";
import { deep, restore } from "../restore.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "a restored trip retains the same roaming slots, draws and contact without nudging the Hero",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      data = readPlaces(p.rom, p.modules),
      hero = importCard(readFileSync(save)).hero;
    const lib = rules(
      p.rom,
      new WebAssembly.Module(readFileSync(new URL("../../build/rules.wasm", import.meta.url))),
      JSON.parse(readFileSync(new URL("../../build/rules.json", import.meta.url), "utf8")),
    );
    let tested = 0,
      checkedRepel = false;
    for (const [map, id] of data.list.authored) {
      if (!data.encounters.zones.has(id) || !data.paths(map) || !data.list.monsterZones.has(id)) continue;
      const room = area(data, id),
        node = room.path.nodes.find((n) => n.links.length);
      if (!node || !room.meshes.length) continue;
      const trip = arrive(
        hero,
        data,
        room,
        {
          random: { seed: 77 },
          field: { hi: 0, lo: 123 },
          clock: { index: 0, seconds: 60 },
          tick: 0,
          spawning: { random: { seed: id }, elapsed: 0 },
          repel: null,
          cooldown: 0,
        },
        { point: node.point, yaw: 0, entry: 0 },
      );
      const geom = ground(hero, data, room, trip);
      trip.leader.y = snap(geom, trip.leader);
      trip.spawning.elapsed = 10000;
      const step = (t: typeof trip, i: number, player = hero, stamp = i * 17500) =>
        fieldStep(
          player,
          data,
          room,
          t,
          geom,
          { yaw: null },
          { ms: 33, trueMs: 33, ticks: 2, stamp },
          new Set(),
        );
      if (!checkedRepel && canHide(data.list, id)) {
        const hidden = restore(trip);
        const since = 17500;
        const end = since + Math.ceil((300 * 0x1ff6210) / 64);
        hidden.repel = { source: "item", since };
        step(hidden, 0, hero, end - 17500);
        const resumed = restore(hidden);
        const player = Hero.read(hero.seal());
        for (const stamp of [end - 1, end]) {
          expect(step(resumed, 0, player, stamp)).toEqual(step(hidden, 0, hero, stamp));
          expect(resumed).toEqual(hidden);
          expect(resumed.repel).toEqual(stamp < end ? { source: "item", since } : null);
        }
        checkedRepel = true;
      }
      for (let i = 0; i < 60 && !trip.pending; i++) step(trip, i);
      if (trip.pending || !trip.monsters.length) continue;
      let restored = restore(trip),
        other = Hero.read(hero.seal());
      for (let i = 60; i < 240 && !trip.pending; i++) {
        if (deep || !tested) {
          restored = restore(restored);
          other = Hero.read(other.seal());
        }
        expect(step(trip, i)).toEqual(step(restored, i, other));
        expect(trip).toEqual(restored);
        expect(other.seal()).toEqual(hero.seal());
      }
      expect(trip).toEqual(restored);
      const monster = trip.monsters.find((m) => m.state && m.alpha === 31);
      if (!monster || trip.pending) continue;
      Object.assign(trip.leader, monster.point, { x: monster.point.x + 10 });
      trip.leader.fall = 0;
      const before = { ...trip.leader };
      const approach = restore(trip);
      const event = step(trip, 241);
      expect(event[0]?.kind).toBe("contact");
      expect(step(approach, 241, other)).toEqual(event);
      expect(approach).toEqual(trip);
      expect(trip.leader).toEqual(before);
      expect(step(trip, 242)).toEqual([]);
      trip.steps.protectedMap = id;
      const copy = restore(trip);
      const picked = formation(hero, data, trip, lib, 100000000n);
      expect(trip.steps.protectedMap).toBeNull();
      const again = formation(other, data, copy, lib, 100000000n);
      expect(again).toEqual(picked);
      expect(() => formation(hero, data, trip, lib, 100000000n)).toThrow();
      const battle = start(lib, [hero], picked);
      expect(battle.encounter.groups.length).toBeGreaterThan(0);
      leaveFight(trip, battle.round.publicSeed, battle.encounter.seeds.field);
      const resumed = start(lib, [other], again);
      const returning = restore(copy);
      leaveFight(returning, resumed.round.publicSeed, resumed.encounter.seeds.field);
      expect(returning).toEqual(trip);
      expect(trip.monsters).not.toContain(monster);
      expect(trip.pending).toBeNull();
      expect(trip.cooldown).toBe(150);
      if (++tested === 10) break;
    }
    expect(checkedRepel).toBeTrue();
    expect(tested).toBe(10);
  },
  120000,
);
