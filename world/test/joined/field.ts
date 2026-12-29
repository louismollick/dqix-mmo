import { buttonYaw } from "@dqix/rom/walk";
import { beginFight } from "../../src/field/fight.ts";
import { tickSpots } from "../../src/field/gather.ts";
import { reduce } from "../../src/field/map.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { advanceTime, area, arrive, ground, type Places, type Trip } from "../../src/field/trip.ts";
import { Hero } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { deep, restore } from "../restore.ts";
import type { Run } from "./battles.ts";

function stride({ leader: p, monsters, node, spawnMs, random }: Trip) {
  return {
    pose: [p.x, p.y, p.z, p.yaw, p.target, p.speed, Number(p.moving), node],
    monsters: monsters.map((m) => [
      m.slot,
      m.monster,
      m.group,
      m.point.x,
      m.point.y,
      m.point.z,
      m.yaw,
      m.facing,
      m.speed,
      m.state,
      m.time,
      m.node,
    ]),
    spawnMs,
    seed: random.seed,
  };
}

export function approach(hero: Hero, data: Places, run: Run & { spawnMs: number }, field: number[]) {
  const pos = required(hero.position ?? undefined);
  const room = area(data, hero.map);
  const seed = BigInt(`0x${run.seeds.public}`);
  const clock = { index: 0, seconds: 60 };
  const temp = Hero.read(hero.seal()),
    ignored = { seed: 1 };
  for (const ms of run.prior) tickSpots(temp, clock, ignored, ms, 0);
  let trip = arrive(
    hero,
    data,
    room,
    {
      random: { seed: run.seeds.field },
      field: { hi: Number(seed >> 32n), lo: Number(seed & 0xffffffffn) },
      tick: 0,
      clock,
      repel: null,
      cooldown: 0,
    },
    { point: pos, yaw: pos.facing, entry: 0 },
  );
  // The recorder sets both seeds after loading the map. Only the spawn timer is already running.
  trip.spawnMs = run.spawnMs;
  trip.random.seed = run.seeds.field;
  const geom = ground(hero, data, room, trip);
  const owned = new Set<number>();
  const strides = [];
  function tick(i: number) {
    const ms = required(run.time.gather[i]),
      ticks = required(run.time.day[i]);
    advanceTime(hero, data, trip, ticks, ms, true, 0);
    return { ms, trueMs: ms, ticks, stamp: i * 17500 };
  }
  // Three clock updates between the portable starting card and the first controllable stride.
  for (let i = 0; i < 3; i++) tick(i);
  for (const [i, buttons] of run.buttons.entries()) {
    if (trip.pending) throw Error("Early field prompt");
    if (deep || !i) trip = restore(trip);
    let seed = trip.random.seed;
    trip.random = {
      get seed() {
        return seed;
      },
      set seed(value: number) {
        seed = value;
        field.push(value);
      },
    };
    const frame = tick(i + 3);
    const yaw = buttons & 240 ? reduce(buttonYaw(buttons)) : null;
    const events = fieldStep(hero, data, room, trip, geom, { yaw }, frame, owned);
    if (events.some((e) => e.kind === "contact")) break;
    strides.push(stride(trip));
  }
  const { leader } = trip;
  hero.setPosition({ ...leader, facing: leader.yaw });
  trip = restore(trip);
  const fight = beginFight(hero, data, trip, BigInt(run.seeds.cycles));
  return { ...fight, strides, trip: restore(trip), clockIndex: 3 + run.buttons.length };
}
