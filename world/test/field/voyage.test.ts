import { expect, test } from "bun:test";
import { unfold } from "@dqix/rom/unfold";
import { zone } from "../../src/field/map.ts";
import { focus } from "../../src/field/prompts.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { changeArea, sceneStep } from "../../src/field/scene.ts";
import { area, arrive, ground, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { field } from "../kit/items.ts";
import { counterStory, state } from "../kit/reference.ts";
import { restore } from "../restore.ts";

import { ctx, data, live, object, raw, reference } from "./terrain.ts";

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "sailing from moorings through collisions and shore prompts",
  () => {
    const { p, c } = field(),
      { view: v, memory: m } = c;
    const g = c.game as typeof c.game & {
      InitShip_020a75a0(at: number): void;
      SetFacingInstantly_02033874(at: number, yaw: number): void;
      UpdateShip_020a75ec(at: number): void;
      UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(at: number, walls: number): void;
      func_020a7ce0(at: number): void;
      func_020a7d74(at: number, map: number, kind: number): number;
      _ZNK9GameState12GetTickCountEv(state: number): number;
    };
    const places = readPlaces(p.rom, p.modules),
      sea = area(places, 10000),
      ref = reference(c, p.rom);
    ref.load(sea.name, sea.id, 0);
    // Unload the residents of the boot map before taking quick saves at sea.
    m.fill(0, 0x21075f4 + 12, 0x21075f4 + 12 + 32 * 4);
    const at = object,
      map = data,
      kind = data + 4;
    const w = (p: number) => v.getInt32(p, true),
      put = (p: number, n: number) => v.setInt32(p, n, true),
      short = (p: number, n: number) => v.setInt16(p, n, true);
    const ticks = g._ZNK9GameState12GetTickCountEv(state);
    let geom: ReturnType<typeof ground> | undefined,
      landings = 0,
      collisions = 0,
      steps = 0;
    for (const [name] of places.list.authored) {
      for (const f of zone(p.rom, places.list, name).features) {
        if (f.data.type !== "mooring" || !f.data.landing) continue;
        const { point, yaw } = f.data.landing;
        const heading = (yaw + 38604) % 25736;
        g.InitShip_020a75a0(at);
        short(at + 0xb0, 0xc9);
        short(at + 0xb4, 0x106);
        short(at + 0xb6, 10);
        m[at + 0xe0] = 0;
        put(at, w(at) & ~0x180);
        for (const a of [live + 0x2774, at + 0x44, at + 0x144]) {
          put(a, point.x);
          put(a + 4, point.y);
          put(a + 8, point.z);
        }
        put(live + 0x2780, yaw);
        put(live + 0x2794, 10000);
        m[live + 0x2788] = 1;
        g.SetFacingInstantly_02033874(at, yaw);
        short(at + 0xb2, 0);
        m[at + 0xbe] = 0;
        const start = p.writeQuickSave(m);
        if (!start) throw Error("No card");
        const hero = Hero.read(start.subarray(slotSize));
        let trip = arrive(hero, places, sea, {
          random: { seed: 15 },
          field: { hi: 68, lo: 73 },
          clock: { index: 1, seconds: 37 },
          tick: 23,
          cooldown: 1,
          repel: null,
        });
        geom ??= ground(hero, places, sea, trip);
        for (let i = 0; i < 100; i++) {
          g.UpdateShip_020a75ec(at);
          m[at + 0xbe] = 1;
          short(at + 0xae, heading);
          put(live + 0x2780, heading);
          put(at + 0x134, 1);
          g.UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(at, 1);
          g.func_020a7ce0(at);
          const land = g.func_020a7d74(at, map, kind);
          fieldStep(
            hero,
            places,
            sea,
            trip,
            geom,
            { yaw: heading },
            { ticks, ms: 33, trueMs: 33, stamp: i * 33 },
            new Set(),
          );
          if (!trip.ship) throw Error("Missing voyage");
          const { pose, pushes } = trip.ship;
          expect(
            [
              pose.x,
              pose.y,
              pose.z,
              pose.yaw,
              pose.speed,
              pushes,
              hero.seaSteps,
              trip.pending?.kind === "shore" ? trip.pending.map : null,
            ],
            String(steps),
          ).toEqual([
            w(at + 68),
            w(at + 72),
            w(at + 76),
            w(at + 84),
            v.getInt16(at + 178, true),
            w(at + 0x138),
            w(live + 0x2794),
            land ? (w(kind) === 1 ? 0x76c : w(map)) : null,
          ]);
          expect(pose.surface).toEqual([w(at + 0x114) >>> 0, w(at + 0x118) >>> 0]);
          if ((m[at + 0xe0] ?? 0) & 64) collisions++;
          steps++;
          if (land) {
            landings++;
            break;
          }
          if (i === 20) trip = restore(trip);
        }
        if (!hero.position) throw Error("Missing quick position");
        hero.setPosition({ ...trip.leader, facing: hero.position.facing });
        start.set(hero.seal(), slotSize);
        const end = p.writeQuickSave(m);
        if (!end) throw Error("No card");
        expect(Buffer.compare(start, end)).toBe(0);
      }
    }
    expect([landings, collisions, steps]).toEqual([145, 6753, 13031]);
  },
);

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE || !process.env.DQIX_STORY_TRIAL)(
  "landing, boarding and returning to sea at every mooring",
  () => {
    const { p, c } = field(),
      { view: v, memory: m } = c;
    const g = c.game as typeof c.game & {
      InitShip_020a75a0(at: number): void;
      RunMapListScript_0201c724(id: number, out: number, script: number, length: number): void;
      PlaceShipOnZoneEntry_020a6aac(resources: number, map: number, previous: number): void;
      func_ov017_02198618(resources: number): void;
      func_ov017_02199360(resources: number): void;
      ResetInteractionPrompt_ov017_0219a674(prompt: number): void;
    };
    const places = readPlaces(p.rom, p.modules),
      sea = area(places, 10000),
      ref = reference(c, p.rom);
    const list = unfold(p.rom.file("data/map/maplist9.bin"))[0]?.()[0];
    if (!list) throw Error("Missing map script");
    const w = (p: number) => v.getInt32(p, true),
      put = (p: number, n: number) => v.setInt32(p, n, true),
      h = (p: number) => v.getInt16(p, true);
    const resources = w(state),
      prompt = resources + 0x36b4,
      leader = w(state + 8 + w(state + 0x3ac) * 4);
    const story = { ...counterStory(p, "M03D0"), rows: [] },
      now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
    const xyz = (p: number) => ({ x: w(p), y: w(p + 4), z: w(p + 8) });
    const ship = () => ({
      map: v.getUint16(live + 0x2786, true),
      feature: h(live + 0x2784),
      point: xyz(live + 0x2774),
      yaw: w(live + 0x2780),
      atSea: !!m[live + 0x2788],
    });
    let boarded = 0,
      landed = 0;
    for (const [name, id] of places.list.authored) {
      const ports = zone(p.rom, places.list, name).features.filter((f) => f.data.type === "mooring");
      if (!ports.length) continue;
      const room = area(places, id);
      ref.load(name, id, 0);
      put(live + 0x6c + 0x3c + 10 * 4, w(ctx + 0x3c + 10 * 4));
      m.set(list, raw);
      g.RunMapListScript_0201c724(id, live + 12, raw, list.length);
      expect(places.list.origins.get(id)).toEqual({ x: w(live + 0x44), z: w(live + 0x48) });
      g.InitShip_020a75a0(object);
      put(state + 0x32c, object);
      for (const f of ports) {
        if (f.data.type !== "mooring" || !f.data.landing) throw Error("Missing ship coordinates");
        const { point } = f.data.landing;
        put(live + 0x2774, point.x + 23);
        put(live + 0x2778, point.y);
        put(live + 0x277c, point.z - 79);
        m[live + 0x2788] = 1;
        const start = p.writeQuickSave(m);
        if (!start) throw Error("Missing card");
        const hero = Hero.read(start.subarray(slotSize));
        hero.map = sea.id;
        let trip = arrive(hero, places, sea, {
          random: { seed: 15 },
          field: { hi: 68, lo: 73 },
          clock: { index: 1, seconds: 37 },
          tick: 23,
          cooldown: 1,
          repel: null,
        });
        trip.pending = { kind: "shore", map: id };
        const decline = restore(trip);
        sceneStep(hero, places, sea, decline, story, { type: "shipReply", accept: false }, now);
        expect(decline.pending).toBeNull();
        expect(hero.ship.atSea).toBeTrue();
        trip = restore(trip);
        sceneStep(hero, places, sea, trip, story, { type: "shipReply", accept: true }, now);
        changeArea(hero, places, room, trip, story, now);
        g.PlaceShipOnZoneEntry_020a6aac(resources, id, sea.id);
        expect(hero.ship).toEqual(ship());
        const { x, y, z, yaw } = trip.leader;
        expect({ x, y, z, yaw }).toEqual({ ...xyz(leader + 68), yaw: w(leader + 84) });
        landed++;
        // Stand at each mooring, even when a different one was nearest.
        v.setInt16(live + 0x2784, f.data.id, true);
        hero.moveShip({ map: id, feature: f.data.id, x: point.x, z: point.z });
        Object.assign(trip.leader, f.center);
        put(leader + 68, f.center.x);
        put(leader + 72, f.center.y);
        put(leader + 76, f.center.z);
        g.ResetInteractionPrompt_ov017_0219a674(prompt);
        g.func_ov017_02198618(resources);
        const action = focus(hero, trip, room.layout, undefined, []);
        expect(action?.kind === "board" ? action.index : null).toEqual(
          m[prompt] === 11 ? (w(prompt + 8) - w(ctx + 36)) / 116 : null,
        );
        if (action?.kind !== "board") continue;
        trip.pending = action;
        trip = restore(trip);
        sceneStep(hero, places, room, trip, story, { type: "interact" }, now);
        g.func_ov017_02199360(resources);
        expect(hero.ship).toEqual(ship());
        trip = restore(trip);
        changeArea(hero, places, sea, trip, story, now);
        expect(trip.ship?.previous).toEqual(ship().point);
        if (!boarded) {
          hero.flags.set(0x2b);
          const geom = ground(hero, places, sea, trip);
          fieldStep(
            hero,
            places,
            sea,
            trip,
            geom,
            { yaw: null, examine: true },
            { ticks: 2, ms: 33, trueMs: 33, stamp: 1 },
            new Set(),
          );
          expect(trip.pending).toEqual({ kind: "cabin" });
          trip = restore(trip);
          sceneStep(hero, places, sea, trip, story, { type: "shipReply", accept: true }, now);
          changeArea(hero, places, area(places, 0x170c), trip, story, now);
          expect(trip.ship).toBeNull();
          expect(hero.ship.atSea).toBeTrue();
        }
        boarded++;
      }
    }
    expect([boarded, landed]).toEqual([204, 204]);
  },
);
