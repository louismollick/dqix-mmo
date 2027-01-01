import { view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { land, step } from "@dqix/rom/walk";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import { required, triggers } from "../records.ts";
import { facing } from "../stage.ts";
import { type Action, act, type Calendar, type Scene, type StoryData } from "../story.ts";
import { triggerArea } from "./areas.ts";
import { snap, snapNpc } from "./collision.ts";
import { isOpen, openDoor, recordDoor } from "./doors.ts";
import { flightReply, station, touchDown } from "./flight.ts";
import { companion, fieldFollowers, follower } from "./follow.ts";
import { personYaw } from "./idle.ts";
import { keyLevel } from "./loot.ts";
import { reduce } from "./map.ts";
import { disembark } from "./ship.ts";
import { temple } from "./travel.ts";
import {
  type Area,
  arrive,
  blockers,
  ground,
  type Places,
  phases,
  restoreGate,
  searchPlace,
  type Trip,
  townspeople,
} from "./trip.ts";

// Include the departing zone for leave triggers. A single script can describe
// multiple rooms, so read each prefix at most once per transition.
export function fieldStory(
  data: Places,
  room: Area,
  base: Omit<StoryData, "rows" | "talk">,
  from?: Trip,
): StoryData {
  const name = room.name.toUpperCase();
  const prefixes = new Set(
    [name, from?.place.map.toUpperCase() ?? name].map((n) => n.slice(0, n.startsWith("F") ? 1 : 3)),
  );
  const rows = Array.from(prefixes).flatMap((prefix) => {
    const path = `data/scenario/trigger${prefix}.bin`;
    if (!data.rom.paths.has(path)) return [];
    return triggers(view(required(unfold(data.rom.file(path))[0]?.()[0])));
  });
  let chapter = -1,
    file: ReturnType<typeof namedArchive> | undefined;
  return {
    ...base,
    rows,
    talk(id, current) {
      if (!file || chapter !== current) {
        chapter = required(current);
        file = namedArchive(data.rom.file(data.dialogue(name, chapter)));
      }
      return view(required(file(`${String(id).padStart(3, "0")}_en.bin`)));
    },
  };
}

export type SceneAction =
  | Exclude<Action, { type: "talk" | "arrive" }>
  | { type: "interact" }
  | { type: "shipReply"; accept: boolean }
  | { type: "flightReply"; accept: boolean }
  | { type: "station"; stop: number }
  | { type: "closeBook" };

function context(hero: Hero, data: Places, room: number, entry: number, story: StoryData) {
  const { night, morning, day, evening } = data.cycle;
  return {
    ...story,
    dayThresholds: Float32Array.of(night, morning, day, evening),
    field: {
      ...story.field,
      timeOfDay: phases[period(hero, data.cycle)],
      zoneEntry: entry,
      zoneType: data.list.types.get(room) ?? 0,
      party: story.field?.party ?? ("solo" as const),
      partySize: story.field?.partySize ?? hero.order.length,
    },
  };
}

// The event allocator saves residents, then InitNPCManager (0203cf58)
// clears the saved zone. ReloadFieldObjects starts each patrol at its
// authored position and rolls a fresh delay, even on the same map.
export function reloadPeople(hero: Hero, data: Places, room: Area, trip: Trip) {
  trip.people = townspeople(hero, data, room, trip.random);
  if (!trip.people.length || !room.meshes.length) return;
  const geom = ground(hero, data, room, trip);
  for (const { actor } of trip.people) actor.point.y = snapNpc(geom, actor.point, actor.flags);
}

function applyScene(
  hero: Hero,
  data: Places,
  room: Area,
  trip: Trip,
  story: StoryData,
  result: ReturnType<typeof act>,
  opening?: number,
) {
  // A new conversation faces the live speaker, even from a trigger or
  // service. Page advances don't restart the talk task.
  const scene = result.scene;
  const message =
    scene.type === "dialogue"
      ? result.effects.find((e) => e.type === "message")
      : scene.type === "service"
        ? scene.counter
        : undefined;
  const speaker = message?.npc ?? (scene.type === "service" ? scene.farewell?.npc : undefined);
  const local = trip.people.find((p) => p.npc === speaker);
  if (local) {
    const leader = trip.leader,
      point = local.actor.point;
    leader.target = leader.yaw = facing(point.x - leader.x, point.z - leader.z);
    // The message window turns the speaker unless the line opts out.
    if (message && data.speakerTurns(story.talk(message.npc, hero.story.chapter), message.offset))
      local.actor.facing = local.actor.yaw = personYaw(local, facing(leader.x - point.x, leader.z - point.z));
    leader.speed = 0;
    leader.moving = false;
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
  }
  if (!hero.followerKind) trip.follower = null;
  else if (!trip.follower) {
    // Rebuilding the line after a join resets trails for every member (02190884).
    trip.companions = trip.companions.map(() => companion(trip.leader));
    trip.follower = follower(trip.leader);
  }
  trip.scene = scene;
  trip.place.time = hero.dayTimer;
  if (scene.type === "battle") {
    trip.steps.protectedMap = null;
    trip.detachedWeapons = 0;
  }
  for (const e of result.effects) {
    if (e.type === "recover") {
      // RecoverFieldParty runs after the trigger's deferred rewards and before travel.
      // The first formation slot leads even when the protagonist is elsewhere.
      const count = e.party ? hero.order.length : 1;
      for (let i = 0; i < count; i++) {
        const m = hero.party(i);
        const dead = m.status.has(0);
        if (dead && !e.revive) continue;
        if (dead) m.setStat("hp", Math.min(1, m.stat("maxHp")));
        // Revival also cures ailments. Both leave cursed equipment in effect.
        if (dead || e.cure) m.status.bytes[0] = m.status.has(2) ? 4 : 0;
        if (e.amount) {
          m.setStat("hp", Math.min(m.stat("maxHp"), m.stat("hp") + e.amount));
          m.setStat("mp", Math.min(m.stat("maxMp"), m.stat("mp") + e.amount));
        }
      }
      for (const c of trip.companions) c.newest = c.next = c.trail.length = 0;
    }
    if (e.type === "wings") {
      // Only a change of appearance queues a model reload (021bdc34).
      if ((trip.wornWings ?? trip.wings) !== e.mode) trip.detachedWeapons = (trip.detachedWeapons ?? 0) & ~1;
      trip.wings = trip.wornWings = e.mode;
    }
    if (e.type === "stop") hero.setTrainStop(e.destination, hero.flying);
    if (e.type === "sceneTask" && e.task === 164 && e.mode === 0 && trip.scene.type === "field") {
      // The helm checks the guest before the realm redirect (021c1af0).
      if (story.field?.party === "guest") trip.pending = { kind: "guestHelm" };
      else {
        const { point, yaw } = hero.ship;
        const landing = temple(hero) ?? { map: 10000, point, yaw };
        trip.pending = { kind: "travel", arrival: { ...landing, entry: -1, option: 0, companions: [] } };
      }
    }
    if (e.type === "destinations" && trip.scene.type === "field") {
      trip.scene = result.scene = { type: "service", name: "starflight", args: [e.mode, ...e.stops] };
    }
    if (e.type === "visible" || e.type === "zoneObject") {
      const group = e.type === "visible" ? (e.group ?? 0) : 0;
      trip.visibility[group] ??= {};
      trip.visibility[group][e.id] = e.on;
    }
    if (e.type === "removeNpc") {
      // Deferred action 124 (0206f81c) disables the resident in its existing slot.
      const resident = trip.people.find((p, i) => i < 32 && p.npc === e.id && !(p.actor.flags & 0x8000));
      if (!resident) continue;
      resident.actor.flags |= 0x8000;
      if (trip.prompt?.kind === "talk" && trip.prompt.npc === e.id) trip.prompt = null;
    }
    if (e.type === "reloadField") reloadPeople(hero, data, room, trip);
    if (e.type === "triggerArea") trip.areas.push(triggerArea(e));
    if (e.type === "lockFeature") trip.disabled[e.id] = e.locked;
    if (e.type === "door") {
      const doors = trip.doors;
      for (const [i, f] of room.layout.features.entries()) {
        const d = f.data;
        if (
          d.type !== "door" ||
          d.group !== e.id ||
          d.entry !== e.side ||
          f.facing !== e.angle ||
          isOpen(doors, d)
        )
          continue;
        // The current push still owns the transfer. Recording its hinge
        // here would make openDoor treat this first crossing as a repeat.
        if (e.operation === "open" || e.operation === "force") {
          if (opening !== i) recordDoor(room.layout, doors, i);
        } else {
          doors.locks ??= {};
          doors.locks[i] = e.operation === "lock";
        }
      }
    }
    if (e.type === "time" && e.running !== undefined) trip.clockRunning = e.running;
  }
}

// Run arrival triggers before selecting residents and building the collision mesh.
export function enterScene(
  hero: Hero,
  data: Places,
  room: Area,
  state: Parameters<typeof arrive>[3],
  story: StoryData,
  travel: Extract<Scene, { type: "travel" }>,
  now: Calendar,
  start?: Parameters<typeof arrive>[4],
) {
  if (travel.map !== room.id) throw Error("Wrong destination");
  // PlaceShipOnZoneEntry starts a voyage even when a story transfer bypasses
  // the mooring. The passenger liner and visiting players keep their own ship state.
  if (room.id === 10000 && travel.event !== 0x25f1 && story.field?.party !== "guest") {
    hero.atSea = true;
    const { point, yaw } = hero.ship;
    start = { point, yaw, entry: travel.entry };
  }
  const destination = travel.position;
  const point = destination
    ? { x: required(destination[0]), y: required(destination[1]), z: required(destination[2]) }
    : room.layout.start.point;
  const landing = start ?? { point, yaw: travel.facing ?? room.layout.start.yaw, entry: travel.entry };
  const result = act(
    hero,
    context(hero, data, room.id, travel.entry, story),
    travel,
    {
      type: "arrive",
      map: room.id,
      position: { ...landing.point, facing: landing.yaw },
    },
    now,
  );
  data.markVisited(hero, room.id);
  // 0219e384 runs the zone trigger first. Another queued event takes
  // precedence, but still consumes this visit's introduction.
  const intro = data.introductions.get(room.id);
  if (intro && travel.event === undefined && story.field?.party !== "guest" && !hero.flags.has(intro.flag)) {
    if (result.scene.type === "event") hero.flags.set(intro.flag);
    else if (result.scene.type === "field") result.scene = { ...result.scene, type: "event", id: 0xffff };
  }
  const trip = arrive(hero, data, room, state, landing, {
    beforePlacement: (trip) => applyScene(hero, data, room, trip, story, result),
  });
  // When a transfer leads straight into a scene, the initial party placement
  // has to wait for the scripted landing, including across a room reopen.
  if (travel.event !== undefined && trip.scene.type === "event" && trip.companions.length)
    trip.scene.arrival = true;
  return { ...result, trip };
}

// A door, exit, ladder, spell or item stores a concrete landing. Story travel
// can instead name an arrival event. Neither accepts a second destination.
export function changeArea(
  hero: Hero,
  data: Places,
  room: Area,
  trip: Trip,
  story: StoryData,
  now: Calendar,
) {
  const landing = trip.pending?.kind === "travel" ? trip.pending.arrival : undefined;
  const travel =
    trip.scene.type === "travel"
      ? trip.scene
      : trip.scene.type === "field" && landing
        ? { type: "travel" as const, map: landing.map, entry: landing.entry, mode: landing.option }
        : null;
  if (!travel) throw Error("No travel requested");
  if (travel.map !== room.id) throw Error("Wrong destination");
  if (trip.place.id === 10100 && room.id === 0x1901) trip.train = trip.leader;
  if (room.id === 10100) hero.setTrainStop(0, true);
  const docked =
    trip.place.id === 10100 && room.id >= 20000 && room.id <= 29999
      ? touchDown(data, room, trip)
      : trip.ship && (room.id === 0x76c || (room.id >= 20000 && room.id <= 29999))
        ? disembark(hero, data, room)
        : null;
  const aboard =
    room.id === 10100 && trip.train ? { point: trip.train, yaw: trip.train.yaw, entry: travel.entry } : null;
  const result = enterScene(hero, data, room, trip, story, travel, now, docked ?? aboard ?? landing);
  if (docked && room.id !== 0x76c && room.meshes.length) {
    const { leader } = result.trip;
    leader.y = snap(ground(hero, data, room, result.trip), leader);
    for (const c of fieldFollowers(result.trip)) c.pose.y = leader.y;
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
  }
  delete trip.closeup;
  Object.assign(trip, result.trip);
  return { ...result, trip };
}

export function walkTrigger(
  hero: Hero,
  data: Places,
  room: Area,
  trip: Trip,
  story: StoryData,
  now: Calendar,
  event: { kind: "enter" | "leave"; area: number } | { kind: "trigger" },
) {
  const script = context(hero, data, room.id, trip.place.entry, story);
  if (event.kind !== "trigger") script.field.entrance = event.area;
  const result = act(
    hero,
    script,
    trip.scene,
    { type: "fieldTrigger", kind: event.kind === "enter" ? 2 : event.kind === "leave" ? 5 : 25 },
    now,
  );
  applyScene(hero, data, room, trip, story, result);
  return result;
}

// The saved prompt owns the target and the counter's dialogue key. No target id
// or position comes from the button that confirms it.
export function sceneStep(
  hero: Hero,
  data: Places,
  room: Area,
  trip: Trip,
  story: StoryData,
  input: SceneAction,
  now: Calendar,
) {
  if (room.id !== trip.place.id) throw Error("Wrong room");
  const { scene, pending, leader } = trip;
  const script = context(hero, data, trip.place.id, trip.place.entry, story);
  const { field } = script;
  if (scene.type === "service" && scene.name === "board" && input.type === "interact") {
    if (room.id === 0x4e27 || room.id === 0x4e42) hero.setTrainStop(room.id === 0x4e27 ? 2 : 4, false);
    trip.scene = {
      type: "travel",
      map: 0x1901,
      entry: -1,
      mode: 0,
      position: [0x14cc, 0x199, -0x1000],
      facing: 0,
    };
    return { scene: trip.scene, effects: [trip.scene], events: [], trace: [] };
  }
  if (input.type === "station" || input.type === "flightReply") {
    if (input.type === "station") station(hero, trip, input.stop);
    else flightReply(hero, trip, input.accept);
    const effects: ReturnType<typeof act>["effects"] =
      trip.scene.type === "travel"
        ? [trip.scene]
        : trip.scene.type === "event"
          ? [{ type: "start", id: trip.scene.id }]
          : [];
    return { scene: trip.scene, effects, events: trip.pending ? [trip.pending] : [], trace: [] };
  }
  if (pending?.kind === "guestHelm" && input.type === "reply" && input.choice === "continue") {
    trip.pending = null;
    return { scene, effects: [], events: [], trace: [] };
  }
  if (input.type === "shipReply") {
    if (scene.type !== "field" || (pending?.kind !== "shore" && pending?.kind !== "cabin") || !trip.ship)
      throw Error("No ship prompt");
    trip.pending = null;
    if (!input.accept) return { scene, effects: [], events: [], trace: [] };
    trip.scene =
      pending.kind === "cabin"
        ? {
            type: "travel",
            map: 0x170c,
            position: [0x5f0a, 0x3614, 0x570],
            facing: 0x4b66,
            entry: -1,
            mode: 0,
          }
        : { type: "travel", map: pending.map, entry: -1, mode: 0 };
    return { scene: trip.scene, effects: [trip.scene], trace: [], events: [] };
  }
  if (scene.type === "field" && input.type === "interact" && pending?.kind === "board") {
    const d = room.layout.features[pending.index]?.data;
    if (d?.type !== "mooring" || !d.landing || hero.ship.map !== room.id || hero.ship.feature !== d.id)
      throw Error("No ship moored");
    hero.sailTo(d.landing.point, d.landing.yaw);
    hero.atSea = true;
    trip.pending = {
      kind: "travel",
      arrival: { map: 0x2710, ...d.landing, option: 0, entry: -1, companions: [] },
    };
    return { scene, effects: [], events: [trip.pending], trace: [] };
  }
  if (scene.type === "field" && input.type === "interact" && pending?.kind === "door") {
    const effects: ReturnType<typeof act>["effects"] = [],
      trace: ReturnType<typeof act>["trace"] = [],
      events: ReturnType<typeof openDoor>[number][] = [];
    trip.pending = null;
    for (const i of pending.targets) {
      const f = required(room.layout.features[i]),
        d = f.data;
      if (d.type !== "door") throw Error("Missing door");
      field.door = { id: d.group, side: d.entry, angle: f.facing };
      const result = act(hero, script, scene, { type: "fieldTrigger", kind: 17 }, now);
      effects.push(...result.effects);
      trace.push(...result.trace);
      // Each leaf receives trigger 17, even if the first opened a message.
      const held = trip.scene;
      applyScene(hero, data, room, trip, story, result, i);
      if (result.scene.type === "field") trip.scene = held;
      const locked = !!trip.doors.locks?.[i];
      // A lock set on this attempt is consumed even if the script opens a message.
      if (locked && trip.doors.locks) trip.doors.locks[i] = false;
      const opened = openDoor(room.layout, trip.doors, i, locked ? "locked" : "open");
      for (const e of opened) {
        if (e.kind === "travel") {
          if (result.scene.type === "travel") continue;
          trip.pending = e;
        }
        events.push(e);
      }
    }
    // A fourth push opens the hinge before collision. A transfer
    // consumes the stride, while a local door lets it through.
    if (pending.push && events.some((e) => e.kind === "openDoor")) {
      const { from, stride } = pending.push;
      trip.leader =
        trip.pending?.kind === "travel"
          ? { ...from, yaw: stride.yaw, speed: 0, moving: false }
          : land(from, stride, ground(hero, data, room, trip), blockers(hero, trip), true);
      if (hero.quick) hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
    }
    return { scene: trip.scene, effects, trace, events };
  }
  if (
    scene.type === "field" &&
    input.type === "interact" &&
    (pending?.kind === "gather" || pending?.kind === "container" || pending?.kind === "cupboard")
  ) {
    const c = pending.kind === "container" ? trip.loot[pending.index] : undefined;
    if (c?.kind === "chest" || c?.kind === "blue") {
      if (pending.kind !== "container") throw Error("Missing chest index");
      if (c.kind === "chest" && field.party === "guest") {
        trip.pending = null;
        return { scene, effects: [], trace: [], events: [] };
      }
      // Interrupting an active animation blend skips the new one.
      // Otherwise the lid waits another seven updates for the turn.
      const blend = leader.moving ? !trip.blend : !!trip.blend;
      leader.speed = 0;
      leader.moving = false;
      if (pending.facing !== undefined) leader.target = pending.facing;
      trip.pending = {
        kind: "opening",
        index: pending.index,
        ticks: 0,
        delay: 1 + (blend ? 7 : 0) + (c.lock && c.lock <= keyLevel(hero) ? 15 : 0),
        lockedMs: 0,
      };
      return { scene, effects: [], trace: [], events: [trip.pending] };
    }
    if (c?.kind === "pot" || c?.kind === "barrel") {
      field.selection = c.id;
      const result = act(hero, script, scene, { type: "fieldTrigger", kind: 23 }, now);
      if (result.trace.some(([k]) => k === "match")) {
        trip.pending = null;
        applyScene(hero, data, room, trip, story, result);
        return { ...result, events: [] };
      }
      if (pending.kind !== "container") throw Error("Missing breakable index");
      leader.speed = 0;
      leader.moving = false;
      trip.pending = { kind: "breaking", index: pending.index };
      return { scene, effects: [], trace: [], events: [trip.pending] };
    }
    return { scene, effects: [], trace: [], events: searchPlace(hero, data, trip) };
  }
  if (scene.type === "field" && input.type === "interact" && pending?.kind === "book") {
    const { id, facing } = pending;
    // DisablePlayerControl stops walking but the shelf keeps the braking stride.
    leader.moving = false;
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
    const page = data.books.page(hero, trip.place.map, trip.place.id, id);
    trip.pending = { kind: "reading", id, page, facing: reduce(facing), frames: 0 };
    return { scene, effects: [], trace: [], events: [trip.pending] };
  }
  if (input.type === "closeBook") {
    if (scene.type !== "field" || pending?.kind !== "reading") throw Error("No open book");
    const events = data.books.close(hero, trip.place.map, trip.place.id, pending.id);
    field.selection = pending.id;
    trip.pending = null;
    const result = act(hero, script, scene, { type: "fieldTrigger", kind: 24 }, now);
    applyScene(hero, data, room, trip, story, result);
    return { ...result, events };
  }
  let action: Action;
  if (input.type === "interact" && pending?.kind === "gesture") {
    const feature = room.layout.features[trip.occupied]?.data;
    const area = feature?.type === "trigger" ? feature.id : trip.currentArea;
    if (pending.performance) hero.gestureCounted = true;
    action = { type: "gesture", sequence: pending.sequence, area };
    trip.pending = null;
  } else if (input.type === "interact") {
    if (scene.type !== "field" || pending?.kind !== "talk") throw Error("No held conversation");
    const local = trip.people.find((p) => p.npc === pending.npc);
    if (!local) throw Error("Missing speaker");
    const { x, y, z } = local.actor.point;
    field.npcPosition = [x, y, z];
    field.message = pending.key;
    action = { type: "talk", npc: pending.npc };
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
  } else {
    if (pending) throw Error("Resolve the field prompt first");
    action = input;
  }
  const count = hero.order.length;
  const result = act(hero, script, scene, action, now);
  if (action.type === "finish") restoreGate(hero, trip);
  if (count !== hero.order.length) trip.companions = Array.from(hero.order.slice(1), () => companion(leader));
  if (action.type === "talk") {
    if (hero.position) leader.yaw = leader.target = hero.position.facing;
    trip.pending = null;
  }
  applyScene(hero, data, room, trip, story, result);
  return { ...result, events: [] };
}

// The final scripted position can be above the ground. Resolve one neutral
// stride before giving the controller back, without firing new prompts.
export function landScene(hero: Hero, data: Places, room: Area, trip: Trip) {
  const pos = required(hero.position ?? undefined);
  trip.leader = step(
    { ...pos, yaw: pos.facing, target: pos.facing, speed: 0, moving: false },
    0,
    ground(hero, data, room, trip),
    blockers(hero, trip),
  );
  hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
}
