import { Q, sub } from "@dqix/rom/contact";
import { resolve } from "@dqix/rom/walk";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import type { Calendar, StoryData } from "../story.ts";
import { crossings } from "./areas.ts";
import { snap } from "./collision.ts";
import { battleZone, encounterGroups } from "./encounters.ts";
import { fly } from "./flight.ts";
import { appear, bias, moveMonster, touching, updateMonster } from "./monsters.ts";
import { expired } from "./repel.ts";
import { walkTrigger } from "./scene.ts";
import { sail } from "./ship.ts";
import { spawn } from "./spawn.ts";
import { stepEffects } from "./steps.ts";
import {
  type Area,
  blockers,
  type ground,
  idlePeople,
  type Places,
  type Trip,
  type Walk,
  walk,
} from "./trip.ts";

type Frame = { ticks: number; ms: number; trueMs: number; stamp: number };

// The original tests for contact at the old positions. Both parties can
// then move without a predictive push when their next strides overlap.
export function fieldStep(
  hero: Hero,
  data: Places,
  room: Area,
  trip: Trip,
  geom: ReturnType<typeof ground>,
  input: Walk,
  frame: Frame,
  owned: ReadonlySet<number>,
  scenario?: { story: StoryData; now: Calendar },
) {
  if (room.id !== trip.place.id) throw Error("Wrong map");
  if (trip.scene.type !== "field" || trip.pending) return [];
  const { ticks, ms, stamp } = frame;
  if (room.id === 10100) return fly(trip, geom, input, ticks);
  if (trip.ship) return sail(hero, trip, geom, input, ticks);
  const { leader, monsters } = trip;
  const { path, id } = room;
  const groups = encounterGroups(data.encounters, id, hero.story);
  const night = period(hero, data.cycle) === "night";
  if (groups.length && path.nodes.length && !(id >= 400 && id <= 409 && hero.flags.has(0x79a))) {
    const party = [leader, ...trip.companions.map((c) => c.pose)];
    const request = spawn(
      trip,
      frame.trueMs,
      path,
      groups,
      night,
      leader,
      trip.node,
      party,
      monsters,
      monsters.length < 12,
    );
    if (request) {
      const m = appear(request);
      m.point.y = snap(geom, m.point);
      let slot = 0;
      while (monsters[slot]?.slot === slot) slot++;
      monsters.splice(slot, 0, { ...m, slot, wall: null });
    }
  }
  const getSpecies = (monster: number) => {
    const s = data.species.get(monster);
    if (!s) throw Error("Missing field monster");
    return s;
  };
  if (!trip.cooldown && !leader.fall && !trip.ladder.active)
    for (const m of monsters) {
      if (m.state && m.alpha === 31 && touching(m, getSpecies(m.monster), leader)) {
        trip.pending = {
          kind: "contact",
          slot: m.slot,
          bias: bias(m, leader),
          zone: battleZone(leader.surface?.[0] ?? 0),
        };
        return [trip.pending];
      }
    }
  const effects = stepEffects(hero, data, trip);
  const areas = trip.ladder.active ? [] : crossings(trip, room.layout);
  const scripts: { kind: "story"; result: ReturnType<typeof walkTrigger> }[] = [];
  if (scenario)
    for (const e of [...effects, ...areas]) {
      if (e.kind !== "enter" && e.kind !== "leave" && e.kind !== "trigger") continue;
      const result = walkTrigger(hero, data, room, trip, scenario.story, scenario.now, e);
      if (result.trace.length) scripts.push({ kind: "story", result });
      if (result.scene.type !== "field") return [...effects, ...areas, ...scripts];
    }
  const obstacles = blockers(hero, trip);
  const events = walk(
    hero,
    trip,
    room,
    geom,
    obstacles,
    input,
    input.examine && hero.spotSet < 8 ? data.spots(hero.spotSet) : undefined,
    frame,
  );
  idlePeople(trip, ms, ticks, owned);
  trip.cooldown = Math.max(0, trip.cooldown - ticks);
  if (trip.repel && expired(trip.repel, data.list, id, stamp, !!trip.pending)) trip.repel = null;
  const member = hero.party(0);
  const target = {
    ...trip.leader,
    hidden: !!trip.repel,
    fallen: member.status.has(0),
    cooldown: trip.cooldown,
    climbing: !!trip.ladder.active,
    power: member.stat("attack") + member.stat("defense"),
  };
  const chests = obstacles.filter((p) => "chest" in p);
  const party = [trip.leader, ...trip.companions.map((c) => c.pose)];
  for (const m of monsters) {
    const s = getSpecies(m.monster),
      group = groups.find((g) => g.id === m.group);
    moveMonster(m, ticks);
    const before = m.state;
    const alive = updateMonster(
      m,
      s,
      target,
      path,
      ((group?.settings ?? 0) >>> 13) & 255,
      monsters,
      trip.random,
      ms,
      m.wall ?? undefined,
    );
    const nearby = party.some((member) => {
      const d = sub(m.point, member);
      return Math.max(Math.abs(d.x), Math.abs(d.y), Math.abs(d.z)) <= 25 * Q;
    });
    if (!alive || !nearby) {
      trip.monsters = trip.monsters.filter((a) => a !== m);
      continue;
    }
    if ((before === 2 || before === 6) && m.state === 1) m.point.y = snap(geom, m.point);
    m.point.y -= m.fall;
    if (m.point.y < -30 * Q) m.point.y = 30 * Q;
    const walls = m.state === 2 ? m.patrolWalls : m.state !== 3 && m.state !== 12;
    const hit = resolve(geom, m.point, chests, null, m.yaw, undefined, m.point.y, walls, s.body);
    if (hit) {
      m.point = { x: hit.x, y: hit.y, z: hit.z };
      m.wall = hit.wallNormal ?? null;
      m.fall = hit.drop ? Math.min(Q, m.fall + 81) : 0;
    }
  }
  return [...effects, ...areas, ...scripts, ...events];
}
