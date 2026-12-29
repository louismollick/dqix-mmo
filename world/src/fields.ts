import { period } from "./clock.ts";
import { fieldStep } from "./field/roam.ts";
import { advanceTime, area, arrive, ground, type Places, resumeField, type Trip } from "./field/trip.ts";
import { Hero } from "./hero.ts";
import { required } from "./records.ts";
import type { Room, Seat } from "./room.ts";

export type Seeds = { seed: number; hi: number; lo: number };
export type Field = {
  open(hero: Hero, seeds: Seeds): Trip | null;
  advance(room: Room, tick: number): void;
};

export function position(s: Seat) {
  const p = s.trip?.leader;
  return p ? { x: p.x, y: p.y, z: p.z, yaw: p.yaw, moving: p.moving } : { x: s.x };
}

export function running(s: Seat) {
  return s.trip && !s.trip.pending && s.trip.scene.type === "field";
}

// A place shares only immutable layout and terrain. Patrols, containers, doors,
// story and the encounter generator are part of the saved trip.
export function fields(data: Places): Field {
  const maps = new Map<number, ReturnType<typeof area>>();
  const meshes = new Map<string, ReturnType<typeof ground>>();
  function layout(id: number) {
    let a = maps.get(id);
    if (!a) {
      a = area(data, id);
      maps.set(id, a);
    }
    return a;
  }
  function geometry(h: Hero, trip: Trip) {
    const key = JSON.stringify([trip.place.id, period(h, data.cycle), trip.doors.opened, trip.visibility]);
    let g = meshes.get(key);
    if (!g) {
      g = ground(h, data, layout(trip.place.id), trip);
      if (meshes.size >= 64) meshes.delete(required(meshes.keys().next().value));
      meshes.set(key, g);
    }
    return g;
  }
  const owned = new Set<number>();
  return {
    open(h, { seed, hi, lo }) {
      const room = layout(h.map);
      const state = {
        tick: 0,
        random: { seed },
        field: { hi, lo },
        clock: { index: 0, seconds: 60 },
        repel: null,
        cooldown: 0,
      };
      return h.position ? resumeField(h, data, room, state) : arrive(h, data, room, state);
    },
    advance(room) {
      const s = required(room.seats[0]);
      const h = Hero.read(s.slot),
        trip = required(s.trip ?? undefined);
      const ms = trip.tick % 3 === 2 ? 34 : 33;
      const frame = { ticks: 2, ms, trueMs: ms, stamp: trip.tick * 17500 };
      advanceTime(h, data, trip, frame.ticks, ms, true, 0);
      fieldStep(
        h,
        data,
        layout(s.map),
        trip,
        geometry(h, trip),
        { yaw: s.walk?.direction ?? null },
        frame,
        owned,
      );
      s.x = trip.leader.x;
      s.slot = h.seal();
    },
  };
}
