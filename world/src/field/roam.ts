import { type Point, Q, sub } from "@dqix/rom/contact";
import { resolve, step } from "@dqix/rom/walk";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import type { Calendar, StoryData } from "../story.ts";
import { crossings } from "./areas.ts";
import { snap } from "./collision.ts";
import { battleZone, encounterGroups } from "./encounters.ts";
import { fly } from "./flight.ts";
import { appear, bias, engage, moveMonster, touching, updateMonster } from "./monsters.ts";
import { expired } from "./repel.ts";
import { sceneStep, walkTrigger } from "./scene.ts";
import { sail } from "./ship.ts";
import { spawn } from "./spawn.ts";
import { stepEffects } from "./steps.ts";
import {
  type Area,
  blockers,
  type ground,
  idlePeople,
  type Places,
  searchPlace,
  type Trip,
  updateChest,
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
  scenario?: {
    story: StoryData;
    now: Calendar;
    visitors?: (Point & { yaw: number; node: number })[];
    spawn?: boolean;
    generation?: number;
    idle?: boolean;
  },
) {
  if (room.id !== trip.place.id) throw Error("Wrong map");
  trip.prompt = null;
  if (trip.promptDelay) trip.promptDelay--;
  const scene = trip.scene;
  if (scene.type !== "field") return [];
  if (trip.pending?.kind === "release" && --trip.pending.frames === 0) {
    trip.promptDelay = trip.pending.cooldown ?? 0;
    trip.pending = null;
  }
  const task = trip.pending;
  if (task) {
    if (task.kind === "summon") {
      // The summon takes over when the lid animation releases its task.
      return task.delay > 0 && --task.delay === 0 ? [{ kind: "summon" as const, monster: task.monster }] : [];
    }
    if (
      task.kind !== "breaking" &&
      task.kind !== "reading" &&
      task.kind !== "opening" &&
      task.kind !== "release"
    )
      return [];
    idlePeople(trip, frame.ms, frame.ticks, owned);
    // Motion and collision continue while the task owns control. The
    // chest gives back movement two updates before leaving the queue.
    function move(yaw: number | null) {
      trip.leader = step(trip.leader, yaw === null ? 0 : 128, geom, blockers(hero, trip), yaw ?? 0, 0);
      if (hero.quick) hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
    }
    if (task.kind === "breaking") {
      move(null);
      trip.pending = { kind: "container", index: task.index };
      const events = searchPlace(hero, data, trip);
      if (!trip.pending) trip.pending = { kind: "release", frames: 1 };
      return events;
    }
    if (task.kind === "opening") {
      const events = updateChest(hero, data, trip, frame.ticks, frame.ms);
      move(trip.pending?.kind === "release" ? input.yaw : null);
      return events;
    }
    if (task.kind === "release") {
      move(task.cooldown ? null : input.yaw);
    } else {
      // The shelf turns the leader when the initial font load finishes.
      if (++task.frames === 3) trip.leader.target = task.facing;
      move(null);
      if (task.closing) {
        if (--task.closing === 0) {
          if (!scenario) throw Error("Closing the page needs a story");
          const result = sceneStep(
            hero,
            data,
            room,
            trip,
            scenario.story,
            { type: "closeBook" },
            scenario.now,
          );
          if (result.scene.type === "field") trip.pending = { kind: "release", frames: 2, cooldown: 12 };
          return [{ kind: "story" as const, result }];
        }
      } else if ((input.advancePage ?? input.examine) && scenario) {
        const book = data.books.lookup(trip.place.map, room.id, task.id);
        const glyphs = task.page === "missing" || task.page === "empty" ? 0 : (book?.glyphs[task.page] ?? 0);
        // The script loads for five updates. A press on the update
        // that prints the end marker still belongs to the message.
        if (task.frames > 5 + Math.ceil((glyphs + 1) / 2)) task.closing = 3;
      }
    }
    return [];
  }
  // The field runs both sides of a crossing in the same update, even
  // when leave requests an event or a different map (02198e30).
  const scripts: { kind: "story"; result: ReturnType<typeof walkTrigger> }[] = [];
  function dispatch(e: Parameters<typeof walkTrigger>[6]) {
    if (!scenario) return;
    const held = trip.scene;
    trip.scene = { type: "field" };
    const result = walkTrigger(hero, data, room, trip, scenario.story, scenario.now, e);
    if (result.scene.type === "field") trip.scene = held;
    if (result.trace.length) scripts.push({ kind: "story", result });
  }
  const { ticks, ms, stamp } = frame;
  if (scenario?.idle && (room.id === 10100 || trip.ship)) {
    trip.tick++;
    return [];
  }
  if (room.id === 10100) return fly(trip, geom, input, ticks);
  if (trip.ship) return sail(hero, trip, geom, input, ticks);
  const { leader, monsters } = trip;
  const { path, id } = room;
  const groups = encounterGroups(data.encounters, id, hero.story);
  const night = period(hero, data.cycle) === "night";
  if (
    (scenario?.spawn ?? scenario?.story.field?.party !== "guest") &&
    groups.length &&
    path.nodes.length &&
    !(id >= 400 && id <= 409 && hero.flags.has(0x79a))
  ) {
    const party = [leader, ...trip.companions.map((c) => c.pose), ...(scenario?.visitors ?? [])];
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
      scenario?.visitors,
    );
    if (request) {
      const m = appear(request);
      m.point.y = snap(geom, m.point);
      let slot = 0;
      while (monsters[slot]?.slot === slot) slot++;
      monsters.splice(slot, 0, { ...m, slot, generation: scenario?.generation ?? trip.tick, wall: null });
    }
  }
  const getSpecies = (monster: number) => {
    const s = data.species.get(monster);
    if (!s) throw Error("Missing field monster");
    return s;
  };
  // In a Visit the room has already checked contact in seat order.
  if (!scenario?.visitors && !trip.cooldown && !leader.fall && !trip.ladder.active)
    for (const m of monsters) {
      if (m.state && m.alpha === 31 && touching(m, getSpecies(m.monster), leader)) {
        engage(m);
        trip.gesture = 0;
        trip.pending = {
          kind: "contact",
          slot: m.slot,
          bias: bias(m, leader),
          zone: battleZone(leader.surface?.[0] ?? 0),
        };
        return [trip.pending];
      }
    }
  const areas = scenario?.idle || trip.ladder.active ? [] : crossings(trip, room.layout);
  for (const event of areas) dispatch(event);
  if (trip.scene.type !== "field") {
    // A crossing can take control before movement reads the pad. The
    // stride requested on the previous update still lands.
    if (trip.scene.type === "event") {
      trip.leader = step(leader, 0, geom, blockers(hero, trip));
      if (hero.quick) hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
    }
    return [...areas, ...scripts];
  }
  const effects = scenario?.idle ? [] : stepEffects(hero, data, trip);
  for (const effect of effects) if (effect.kind === "trigger") dispatch(effect);
  if (trip.scene.type !== "field") return [...areas, ...effects, ...scripts];
  const obstacles = blockers(hero, trip);
  if (scenario?.idle) trip.tick++;
  const events = scenario?.idle
    ? []
    : walk(
        hero,
        trip,
        room,
        geom,
        obstacles,
        input,
        hero.spotSet < 8 ? data.spots(hero.spotSet) : undefined,
        frame,
      );
  if (hero.quick) hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
  idlePeople(trip, ms, ticks, owned);
  trip.cooldown = Math.max(0, trip.cooldown - ticks);
  if (trip.repel && expired(trip.repel, data.list, id, stamp, !!trip.pending)) trip.repel = null;
  const member = hero.party(0);
  const target = {
    ...trip.leader,
    // Monster detection sees this update's walk request before the
    // gesture menu takes ownership of the next stride.
    moving: trip.leader.moving || (trip.gesture === 1 && input.yaw !== null),
    hidden: !!trip.repel,
    fallen: member.status.has(0),
    cooldown: trip.cooldown,
    climbing: !!trip.ladder.active,
    power: member.stat("attack") + member.stat("defense"),
  };
  const chests = obstacles.filter((p) => "chest" in p);
  const party = [trip.leader, ...trip.companions.map((c) => c.pose), ...(scenario?.visitors ?? [])];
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
  return [...areas, ...effects, ...scripts, ...events];
}
