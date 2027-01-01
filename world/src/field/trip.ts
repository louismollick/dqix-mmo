import { mul, normalize, type Point, radius } from "@dqix/rom/contact";
import { readProgram } from "@dqix/rom/program";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import {
  advance,
  type Blocker,
  buttonYaw,
  land,
  type Pose,
  SPEED_CHANGE,
  STEP,
  step,
  terrain,
} from "@dqix/rom/walk";
import type { SceneStage } from "@dqix/wire/stage";
import { day, period, readDay } from "../clock.ts";
import { readSpeakerTurn } from "../dialogue.ts";
import { Hero } from "../hero.ts";
import { readItems } from "../items.ts";
import type { FieldRandom } from "../random.ts";
import { records, required } from "../records.ts";
import { exportCard, type SaveState } from "../save.ts";
import { readCompanions } from "../starting.ts";
import { commands } from "./archive.ts";
import type { triggerArea } from "./areas.ts";
import { readBooks } from "./books.ts";
import { collision, ledges, pieces, placeLeader, snapNpc } from "./collision.ts";
import { type Doors, doorPrompt, isOpen, restoreDoors } from "./doors.ts";
import { readEncounters } from "./encounters.ts";
import {
  approachLadder,
  type Companion,
  companion,
  fieldFollowers,
  follower,
  walkCompanion,
} from "./follow.ts";
import { type GatherClock, gather, gathering, initSpots, tickSpots } from "./gather.ts";
import type { Performance } from "./gesture.ts";
import { idle, person } from "./idle.ts";
import {
  beginClimb,
  type ClimbDirection,
  type Climbing,
  ladder,
  ladderClips,
  resumeClimb,
  stepClimb,
} from "./ladder.ts";
import {
  type Container,
  closed,
  collect,
  containers,
  draw,
  keyLevel,
  type LootRandom,
  looted,
  treasure,
} from "./loot.ts";
import { type Arrival, contains, mapList, type Place, reduce, zone } from "./map.ts";
import { type Monster, readSpecies } from "./monsters.ts";
import { placements, readPeople, residents, roster } from "./people.ts";
import { type Focus, focus, talkPrompt, talkTarget } from "./prompts.ts";
import { canHide, type Repel } from "./repel.ts";
import { voyage } from "./ship.ts";
import { graph, nearest, readPaths, type SpawnState, trackNode } from "./spawn.ts";
import { readWalking, walking } from "./steps.ts";
import { readTravel } from "./travel.ts";
import type { PlaceChoice } from "./use.ts";

export function readPlaces(rom: Rom, modules = readProgram(rom)) {
  const overlay = modules.find((m) => m.name === "ov017");
  if (!overlay) throw Error("Missing field overlay");
  const at = 0x21d7c95 - overlay.base;
  const format = latin1(overlay.bytes.subarray(at, overlay.bytes.indexOf(0, at)));
  const main = modules.find((m) => m.name === "main");
  if (!main) throw Error("Missing field data");
  const exteriors = new Set<number>(),
    ids = view(main.bytes);
  for (let i = 0x20e6ea8 - main.base; ids.getUint16(i, true); i += 2) exteriors.add(ids.getUint16(i, true));
  const zoom = new Map<number, number>();
  const locations = view(overlay.bytes);
  for (let i = 0; i < 18; i++) zoom.set(locations.getUint16(0x21d6638 - overlay.base + 2 * i, true), i);
  const list = mapList(rom);
  const introductions = new Map<
    number,
    { flag: number; model: string; index: number; angle: number; point: Point; facing: number }
  >();
  for (const row of commands(required(unfold(rom.file("data/map/ineventdata3.bin"))[0]?.()[0]))) {
    // Same-zone introductions use one shared script. The separate staging
    // map used by other entries needs its own outward and return travel.
    if (row.op !== 102 || row.number(1) !== row.number(2)) continue;
    introductions.set(row.number(1), {
      flag: 0xbea + row.number(0),
      model: row.text(3),
      index: row.number(4),
      angle: row.number(5),
      point: row.point(6),
      facing: row.fixed(9),
    });
  }
  const overrides = new Map<number, number[]>();
  const music = required(unfold(rom.file("data/bin/mapbgm.bin"))[0]?.()[0]);
  for (const { op, args } of records(view(music))) {
    if (op !== 2) continue;
    const value = required(args[0]);
    const map = value & 0xffff;
    const entries = overrides.get(map) ?? [];
    entries.push(value);
    overrides.set(map, entries);
  }
  const resume = new Set<number>();
  for (let at = 0x020e8ebc - main.base; ids.getInt8(at) >= 0; at++) resume.add(ids.getInt8(at));
  const port = view(main.bytes.subarray(0x20e909c - main.base));
  const questIds = required(unfold(rom.file("data/scenario/questidtbl.bin"))[0]?.()[0]);
  const extras: number[] = [];
  for (const { args } of records(view(questIds))) {
    const [id, number] = args;
    if (id !== undefined && id < 204 && number !== undefined && number >= 121 && number <= 184)
      extras.push(id);
  }
  const spots = new Map<number, ReturnType<typeof gathering>>();
  return {
    introductions,
    storyCompanions: readCompanions(rom, 1, modules),
    exteriors,
    // Both creation and cold import grant missing download bits before
    // choosing residents. Keep quest progress and cancellation intact.
    unlockExtras(hero: Hero) {
      for (const id of extras) {
        const quest = hero.quest(id);
        if (quest.unlocked) continue;
        hero.setQuest(id, { ...quest, unlocked: true });
        hero.flags.set(0x797);
      }
    },
    speakerTurns: readSpeakerTurn(main),
    // MarkZoneVisited groups indoor rooms by hundreds. Remote field maps
    // have aliases in the program, and grotto floors share one flag.
    markVisited(hero: Hero, map: number) {
      const destination = zoom.get(map);
      if (destination !== undefined) hero.flags.set(0x200 + destination);
      if (map >= 100 && map < 10000) hero.flags.set(0xa96 + Math.trunc(map / 100));
      else if (map >= 40001 && map <= 41505) hero.flags.set(0x79d);
      else {
        let index = map - 20000;
        if (index >= 60 && index <= 63) index = ids.getInt8(0x20e6ddc - main.base + index - 60);
        else if (map === ids.getUint16(0x20e6dc2 - main.base, true))
          index = ids.getInt8(0x20e6dc0 - main.base);
        if (index >= 0 && index < 60) hero.flags.set(0xa5a + index);
      }
    },
    port: { x: port.getInt32(0, true), y: port.getInt32(4, true), z: port.getInt32(8, true) },
    dialogue(name: string, chapter: number) {
      if (chapter < 1 || chapter > 19) throw Error("Invalid chapter");
      const code = overlay.bytes[0x21d616c - overlay.base + chapter - 1];
      if (!code) throw Error("Missing dialogue chapter");
      return format.replace("%s", name.slice(0, 3)).replace("%c", String.fromCharCode(code));
    },
    books: readBooks(rom, modules),
    items: readItems(rom, modules),
    spots(set: number) {
      let data = spots.get(set);
      if (!data) {
        data = gathering(rom, set, modules);
        spots.set(set, data);
      }
      return data;
    },
    rom,
    list,
    song(map: number, night: boolean, visiting: boolean, slot: Uint8Array) {
      // The first active story override wins, including night-only entries.
      for (const value of overrides.get(map) ?? [])
        if ((night || !(value >>> 31)) && Hero.flags(slot).has((value >>> 22) & 511))
          return (value >>> 16) & 63;
      const base = list.music.get(map);
      if (base === undefined || base >= 47) return 0;
      const id = ids.getInt8(0x020e8ed8 - main.base + base);
      if (night && (id === 3 || id === 5)) return id + 1;
      if (visiting && id === 14) return 16;
      return Math.max(0, id);
    },
    resumeAfterBattle: (song: number) => resume.has(song),
    doorSound: (kind: number) =>
      kind >= 0 && kind < 5 ? ids.getInt32(0x020e6e74 - main.base + 4 * kind, true) : 0,
    volume(level: number, effects: boolean) {
      const at = (effects ? 0x020e7dd4 : 0x020e8ec4) - main.base;
      return Math.trunc(Math.fround(127 * ids.getFloat32(at + 4 * (level - 1), true)));
    },
    offsets: ledges(rom, modules),
    cycle: readDay(rom, modules),
    clips: ladderClips(rom, modules),
    treasure: treasure(rom),
    travel: readTravel(rom),
    walking: readWalking(rom, modules),
    encounters: readEncounters(rom),
    species: readSpecies(rom),
    paths: readPaths(rom),
  };
}
export type Places = ReturnType<typeof readPlaces>;
export function area(data: Places, id: number, asset?: string) {
  const name = data.list.maps.get(id);
  // Grotto bosses and private inn rooms share geometry across zone ids.
  const map = asset ?? (id >= 0xc546 && id <= 0xc55b ? data.list.maps.get(0xc545) : name);
  if (!map || !name) throw Error(`Unknown zone ${id}`);
  const layout = zone(data.rom, data.list, map);
  return {
    id,
    name,
    layout,
    path: graph(data.paths(map)),
    clips: data.clips,
    meshes: collision(data.rom, layout),
    people: readPeople(data.rom, map),
    locals: residents(data.rom, map),
  };
}
export type Area = ReturnType<typeof area>;
type Prompt =
  | Focus
  | { kind: "travel"; arrival: Arrival }
  | { kind: "door"; targets: number[]; push?: { from: Pose; stride: Pose } };
type Pending =
  | Prompt
  | { kind: "menu"; menu: "field"; cursor: number; misc: number; saved: boolean }
  | { kind: "menu"; menu: "story" }
  | { kind: "gesture"; slot: number; sequence: number[]; performance?: Performance }
  | { kind: "breaking"; index: number }
  | { kind: "opening"; index: number; ticks: number; delay: number; lockedMs: number }
  | { kind: "release"; frames: number; cooldown?: number }
  | { kind: "summon"; monster: number; delay: number }
  | {
      kind: "reading";
      closing?: number;
      facing: number;
      frames: number;
      id: number;
      page: ReturnType<Places["books"]["page"]>;
    }
  | { kind: "zoom"; choice: PlaceChoice }
  | { kind: "battle"; slot: number | null }
  | { kind: "seaContact"; group: number }
  | { kind: "shore"; map: number }
  | { kind: "cabin" }
  | { kind: "guestHelm" }
  | { kind: "flight"; choice: "land" | "carriage" | "return"; blocked?: true; map: number | null }
  | { kind: "contact"; slot: number; bias: 0 | 1 | 2; zone: number };
export type Trip = SpawnState & {
  tick: number;
  place: Place;
  scene: SaveState["scene"];
  clockRunning: boolean;
  visibility: Record<number, Record<number, boolean>>;
  enteredFrom: number;
  steps: ReturnType<typeof walking>;
  ship: ReturnType<typeof voyage> | null;
  train: Pose | null;
  leader: Pose;
  companions: Companion[];
  follower: Companion | null;
  doors: Doors;
  ladder: { pushes: number; active: Climbing | null };
  loot: Container[];
  people: ReturnType<typeof townspeople>;
  broken: number[];
  lids: number[];
  monsters: (Monster & { slot: number; generation?: number; wall: Point | null })[];
  node: number;
  repel: Repel | null;
  cooldown: number;
  occupied: number;
  disabled: Record<number, boolean>;
  areas: ReturnType<typeof triggerArea>[];
  currentArea: number;
  blend: number;
  wings: number;
  // The resident model outlives a map. Its appearance is independent
  // of the current area's wing command used for interaction prompts.
  wornWings?: number;
  detachedWeapons?: number;
  lockedDisplay?: SceneStage["display"];
  gesture: number;
  closeup?: { approach: boolean; start: number; from: number };
  releasing: boolean;
  promptDelay: number;
  prompt: Prompt | null;
  pending: Pending | null;
  field: FieldRandom;
  clock: GatherClock;
};
type Start = Pick<Arrival, "point" | "yaw" | "entry" | "ladder">;

// A map change starts another room. Restoring a trip must skip this entirely:
// the rolls, the minute pass in progress and every footprint are already saved.
export function arrive(
  hero: Hero,
  data: Places,
  room: Area,
  state: Pick<Trip, "random" | "field" | "clock" | "tick" | "repel" | "cooldown"> & {
    enteredFrom?: number;
    follower?: Companion | null;
    wings?: number;
    wornWings?: number;
    detachedWeapons?: number;
    lockedDisplay?: Trip["lockedDisplay"];
    steps?: Trip["steps"];
    clockRunning?: boolean;
    train?: Pose | null;
  },
  start?: Start,
  setup?: { beforeRoster?: (trip: Trip) => void; beforePlacement?: (trip: Trip) => void },
): Trip {
  const { point, yaw } = start ?? room.layout.start;
  const leader = { ...point, yaw: reduce(yaw), target: reduce(yaw), speed: 0, moving: false };
  const { tick, random, field, clock } = state;
  if (state.steps && state.steps.protectedMap !== room.id) state.steps.protectedMap = null;
  const active = start?.ladder ? resumeClimb(room.layout, leader, start.ladder) : null;
  const trip: Trip = {
    tick,
    random,
    field,
    clock,
    // Evac remembers the last type-zero area, even across several floors.
    enteredFrom: data.list.types.get(room.id) === 0 ? room.id : (state.enteredFrom ?? 0),
    steps: state.steps ?? walking(),
    train: room.id >= 0x1901 && room.id <= 0x1904 ? (state.train ?? null) : null,
    ship: room.id === 0x2710 ? voyage(hero) : null,
    scene: { type: "field" },
    visibility: {},
    clockRunning: state.clockRunning ?? true,
    place: { id: room.id, map: room.layout.map, entry: start?.entry ?? 0, time: hero.dayTimer },
    leader,
    companions: Array.from(hero.order.slice(1), () => companion(leader)),
    follower: hero.followerKind ? follower(leader, state.follower?.pose.yaw) : null,
    doors: { opened: [], pushes: 0 },
    ladder: { pushes: 0, active },
    loot: containers(data.treasure, room.name, random),
    people: [],
    broken: [],
    lids: [],
    monsters: [],
    spawnMs: 0,
    node: nearest(room.path, leader),
    repel: canHide(data.list, room.id) ? state.repel : null,
    cooldown: state.cooldown,
    occupied: -1,
    disabled: {},
    areas: [],
    currentArea: -1,
    blend: 0,
    wings: 0,
    wornWings: state.wornWings ?? state.wings ?? 0,
    detachedWeapons: state.detachedWeapons ?? 0,
    ...(state.lockedDisplay && { lockedDisplay: state.lockedDisplay }),
    gesture: 0,
    releasing: false,
    promptDelay: 0,
    prompt: null,
    pending: null,
  };
  // Quest availability affects who lives here. Roll their patrols once,
  // then restore the saved neighbour before grounding the roster (021a2c14).
  setup?.beforeRoster?.(trip);
  trip.people = townspeople(hero, data, room, random);
  restoreGate(hero, trip);
  setup?.beforePlacement?.(trip);
  for (const c of trip.loot) if (c.kind === "blue" && looted(hero, c)) c.loot.type = 0;
  if (trip.people.length) {
    const geom = ground(hero, data, room, trip);
    for (const { actor } of trip.people) actor.point.y = snapNpc(geom, actor.point, actor.flags);
  }
  return trip;
}

// The active zone holds twelve breakable bits in container-list order.
function breakables(trip: Trip) {
  return trip.loot.filter((c) => c.kind === "pot" || c.kind === "barrel").slice(0, 12);
}

// A quick save rounds the nearest actor to 1/16 units. Restore that position
// before checking the first stride for a new overlap.
export function savedRoom(
  hero: Hero,
  data: Places,
  room: Area,
  state: Parameters<typeof arrive>[3],
  beforeRoster?: (trip: Trip) => void,
) {
  const pos = hero.position;
  if (!pos || hero.map !== room.id) throw Error("No saved position in this room");
  const point = hero.nearestNpcPosition;
  const trip = arrive(
    hero,
    data,
    room,
    state,
    { point: pos, yaw: pos.facing, entry: 0 },
    {
      beforeRoster(trip) {
        beforeRoster?.(trip);
        const { broken, doors } = hero.roomMasks;
        restoreDoors(room.layout, trip.doors, doors);
        for (const [i, c] of breakables(trip).entries()) if (broken & (1 << i)) trip.broken.push(c.id);
      },
      beforePlacement(trip) {
        const local = trip.people.find((p) => p.npc === hero.nearestNpcId);
        if (point && local) local.actor.point = point;
      },
    },
  );
  if (point) hero.setNearestNpcHeight(point.y);
  return trip;
}

export function resumeField(
  hero: Hero,
  data: Places,
  room: Area,
  state: Parameters<typeof arrive>[3],
  beforeRoster?: (trip: Trip) => void,
) {
  if (hero.map !== room.id) throw Error("Wrong map");
  // 0218b688 resets populated spots only when loading a regular log.
  const regular = !hero.quick;
  if (regular) initSpots(hero, data.spots(hero.spotSet === 8 ? draw(state.random) % 8 : hero.spotSet));
  data.unlockExtras(hero);
  const trip = hero.quick
    ? savedRoom(hero, data, room, state, beforeRoster)
    : arrive(hero, data, room, state, undefined, beforeRoster ? { beforeRoster } : undefined);
  // Zone setup requests one ground snap per party member (0219e384).
  // The player uses the walking ray, not the shorter NPC placement ray.
  if (!trip.ladder.active && !trip.ship && !trip.train && room.meshes.length) {
    const leader = trip.leader;
    const floor = placeLeader(ground(hero, data, room, trip), leader, leader.yaw);
    if (floor) {
      const { x, y, z } = floor;
      Object.assign(leader, { x, y, z });
      for (const member of fieldFollowers(trip)) Object.assign(member.pose, { x, y, z });
      if (hero.quick) hero.setPosition({ x, y, z, facing: leader.yaw });
    }
  }
  if (regular) {
    // The loading screen finishes one pass after residents roll their patrols.
    // Charge just those 30 Hz updates to gathering, leaving the field clock alone.
    trip.clock = { index: 0, seconds: 60 };
    do tickSpots(hero, trip.clock, trip.random, 1000 / 30, 0);
    while (trip.clock.index);
  }
  return trip;
}

export function townspeople(hero: Hero, data: Places, room: Area, random: LootRandom) {
  const present = placements(hero, room.people, room.id, period(hero, data.cycle) === "night");
  return roster(present, room.locals, room.id).map((local) => ({ ...local, actor: person(local, random) }));
}

// Keep the manager slot stable for the other actors and their patrols.
// Both deferred action 124 and event command 573 remove a field resident.
export function removeNpc(trip: Trip, id: number) {
  const resident = trip.people.find((p, i) => i < 32 && p.npc === id && !(p.actor.flags & 0x8000));
  if (!resident) return;
  resident.actor.flags |= 0x8000;
  if (trip.prompt?.kind === "talk" && trip.prompt.npc === id) trip.prompt = null;
}

// Scripts take ownership by NPC id. An actor resumes its own patrol on release.
export function idlePeople(
  trip: Trip,
  ms: number,
  ticks: number,
  owned: ReadonlySet<number>,
  paused = trip.scene.type === "event",
) {
  for (const local of trip.people) {
    if (!owned.has(local.npc)) idle(local.actor, local, trip.random, ms, ticks, paused);
  }
}

export const phases = { night: 0, morning: 1, day: 2, evening: 3 };
// 020ae53c reapplies the saved event flag when the map resumes.
// The closed and open gate each own a different collision mesh.
export function restoreGate(hero: Hero, trip: Trip) {
  if (trip.place.id !== 0x1bbd) return;
  const open = hero.flags.has(0x347);
  trip.visibility[0] ??= {};
  trip.visibility[0][13] = !open;
  trip.visibility[0][15] = open;
}

export function ground(hero: Hero, data: Places, room: Area, trip: Trip) {
  if (room.id !== trip.place.id) throw Error("Wrong map");
  const phase = phases[period(hero, data.cycle)];
  const parts = pieces(room.meshes, phase);
  for (const [i, piece] of parts.entries()) {
    const mesh = room.meshes[i];
    if (!mesh) continue;
    const visible = trip.visibility[mesh.group]?.[mesh.entry];
    if (visible === false) piece[6] |= 4;
    if (visible && mesh.mask & (1 << phase)) piece[6] &= ~4;
    if (isOpen(trip.doors, mesh)) piece[6] |= 1;
  }
  // A cutscene can hide its last floor before travelling away. No
  // surface can move an actor from its scripted height in that case.
  if (trip.scene.type === "event" && parts.every((piece) => piece[6] & 4))
    return { blocks: [], prompts: [], exits: [], ledges: data.offsets };
  // The browser stops prediction on an exit. Here we resolve the actual destination.
  const geom = terrain(data.rom, room.layout.map, parts);
  if (trip.doors.opened.length || trip.doors.locks) {
    // An open or locked door no longer slows the approach.
    geom.prompts = geom.prompts.filter(
      (p) =>
        p.kind !== 2 ||
        !room.layout.features.some(
          (f, i) =>
            f.data.type === "door" &&
            f.center.x === p.x &&
            f.center.y === p.y &&
            f.center.z === p.z &&
            (isOpen(trip.doors, f.data) || trip.doors.locks?.[i]),
        ),
    );
  }
  return { ...geom, exits: [], ledges: data.offsets };
}

export function blockers(hero: Hero, trip: Trip) {
  const actors: Blocker[] = [];
  for (const { actor, type, placement } of trip.people) {
    if (type === 1 || actor.flags & 0x48000) continue;
    const [x = 0, y = 0, z = 0, r = radius] = placement.offset;
    actors.push({ x: actor.point.x + x, y: actor.point.y + y, z: actor.point.z + z, radius: r + radius });
  }
  for (const c of trip.loot) {
    if (c.kind === "pot" || c.kind === "barrel") {
      if (!trip.broken.includes(c.id))
        actors.push({ ...c.point, pot: true, suppressPrompt: trip.wings === 1 });
    } else if (c.kind !== "cupboard")
      actors.push({ ...c.point, chest: c.orientation, closed: closed(hero, c, trip.lids) });
  }
  return actors;
}

export function advanceTime(
  hero: Hero,
  data: Places,
  trip: Trip,
  ticks: number,
  elapsedMs: number,
  running: boolean,
  guests: number | null,
) {
  const type = data.list.types.get(trip.place.id);
  const events = day(hero, data.cycle, {
    kind: "tick",
    ticks,
    running:
      running &&
      trip.clockRunning &&
      (type === 0 || type === 7) &&
      trip.scene.type !== "travel" &&
      trip.pending?.kind !== "travel",
  });
  for (const event of events)
    if (event.period === "morning" || event.period === "night") hero.flags.set(0x1140);
  trip.place.time = hero.dayTimer;
  // 0208ec78 returns before the refill clock on a visiting console.
  if (guests !== null) tickSpots(hero, trip.clock, trip.random, elapsedMs, guests);
  return events;
}

// Climbing uses the screen's vertical input, independent of world yaw.
export type Walk = {
  yaw: number | null;
  examine?: boolean;
  advancePage?: boolean;
  aim?: Point;
  gesture?: "press" | "hold" | undefined;
  trick?: number | undefined;
  menu?: "field" | "story" | undefined;
  carriage?: boolean;
  climb?: ClimbDirection;
};

// A direction can select an equipped slot after four field updates with B held.
export function gestureReady(trip: Trip) {
  return trip.gesture >= 4;
}

// A and the menu keys act on the press. A new direction during a held B
// selects a trick, in the same priority order as the field controller.
export function fieldButtons(
  buttons: number,
  previous: number,
  camera: number,
  view?: { eye: Pick<Point, "x" | "z">; leader: Point },
): Walk {
  const pressed = buttons & ~previous;
  // D-pad movement uses camera yaw. The door check instead takes the
  // vector from the leader to the camera eye, which can lag behind.
  let aim: Point | undefined;
  if (view && buttons & 240) {
    const x = view.eye.x - view.leader.x,
      z = view.eye.z - view.leader.z;
    const dx = buttons & 16 ? 1 : buttons & 32 ? -1 : 0;
    const dz = buttons & 128 ? 1 : buttons & 64 ? -1 : 0;
    aim = normalize(x * dz + z * dx, 0, z * dz - x * dx);
  }
  return {
    ...(aim && { aim }),
    yaw: buttons & 240 ? reduce(buttonYaw(buttons) + camera) : null,
    examine: !!(pressed & 1),
    // The message window tests each mask as one button. Switching
    // directly from B to A, or left to up, is not a new press.
    advancePage: (!!(buttons & 0x403) && !(previous & 0x403)) || (!!(buttons & 240) && !(previous & 240)),
    gesture: pressed & 2 ? "press" : buttons & 2 ? "hold" : undefined,
    trick: pressed & 64 ? 0 : pressed & 16 ? 2 : pressed & 32 ? 1 : pressed & 128 ? 3 : undefined,
    menu: pressed & 1024 ? "field" : pressed & 2048 ? "story" : undefined,
    climb: buttons & 64 ? "up" : buttons & 128 ? "down" : "hold",
  };
}

// World yaw is in fixed-point radians. The caller supplies one confirmed 30 Hz
// update, including an explicit release when the stick goes neutral.
export function walk(
  hero: Hero,
  trip: Trip,
  room: Area,
  geom: ReturnType<typeof ground>,
  actors: Blocker[],
  input: Walk,
  spots?: ReturnType<typeof gathering>,
  frame = { ticks: 2, ms: 33 },
) {
  if (room.id !== trip.place.id) throw Error("Wrong map");
  if (trip.pending || trip.scene.type !== "field") return [];
  trip.prompt = null;
  const { yaw } = input;
  if (yaw !== null && (!Number.isInteger(yaw) || yaw < 0 || yaw > 25736))
    throw RangeError("Invalid world direction");
  const events: Pending[] = [];
  const leader = trip.leader;
  trip.tick++;
  trip.releasing = false;
  if (trip.ladder.active) {
    trip.node = trackNode(room.path, leader);
    const before = { ...leader };
    const result = stepClimb(
      room.layout,
      room.clips,
      trip.ladder.active,
      leader,
      input.climb ?? "hold",
      frame.ms,
      frame.ticks,
    );
    for (const member of fieldFollowers(trip))
      approachLadder(member, leader, trip.ladder.active.step.phase, frame.ticks, geom);
    if (result) {
      trip.ladder.active = null;
      if (result.kind === "landed") {
        // Terrain and actor pushes resume on the last dismount update.
        trip.leader = land(before, leader, geom, actors, true);
        trip.releasing = true;
      }
      if (result.kind === "travel") {
        trip.pending = result;
        events.push(result);
      }
    }
    return events;
  }
  trip.blend = Math.max(0, trip.blend - frame.ms);
  const talk = talkTarget(trip.people, leader);
  // Holding B or X skips the approach counter entirely (021975e4).
  const route = !input.gesture && !input.menu && ladder(room.layout, leader, yaw, trip.ladder);
  if (route) {
    // The mount starts after the last stride, bypassing normal wall pushes.
    trip.leader = advance(leader, STEP / 2, SPEED_CHANGE, 804 * frame.ticks, frame.ticks);
    trip.ladder.active = beginClimb(route, trip.leader, trip.blend ? 0 : 200);
    for (const member of fieldFollowers(trip))
      approachLadder(member, trip.leader, "mount", frame.ticks, geom);
    trip.prompt = talkPrompt(trip.people, trip.place.id, talk) ?? null;
    const target = input.examine && trip.prompt;
    if (target) {
      trip.pending = target;
      events.push(target);
    }
    return events;
  }
  const doors = doorPrompt(room.layout, trip.doors, leader, yaw, input.aim);
  if (input.aim && geom.prompts.some((p) => p.kind === 2)) {
    if (doors.slow) leader.speed = mul(leader.speed, 3276);
    geom = { ...geom, prompts: geom.prompts.filter((p) => p.kind !== 2) };
  }
  // Most prompts use the pre-stride pose. Breakables see the stride
  // before the wall pass, and exits see the final landing.
  const holding = trip.gesture > 0;
  const menu = input.menu && !holding && !leader.fall && !doors.open ? input.menu : null;
  const frozen = holding || !!menu;
  let stride = leader;
  const next = step(
    frozen ? { ...leader, moving: false, speed: 0 } : leader,
    frozen || yaw === null ? 0 : 128,
    geom,
    actors,
    yaw ?? 0,
    0,
    (point) => {
      stride = point;
      trip.node = trackNode(room.path, point);
    },
  );
  const exit = !next.fall && room.layout.exits.find((e) => e.kind !== 1 && contains(e, next));
  // B takes control after the stride. Facing and collision keep updating
  // even on the release tick. The gesture menu loads in four updates.
  const slot = !exit && input.gesture && gestureReady(trip) ? input.trick : undefined;
  if ((input.gesture === "press" || (holding && input.gesture)) && !next.fall && !menu && !exit) {
    next.speed = 0;
    next.moving = false;
    trip.gesture++;
  } else {
    trip.gesture = 0;
    trip.releasing = holding;
  }
  trip.prompt =
    holding || trip.promptDelay
      ? null
      : (focus(hero, trip, room.layout, talk, doors.targets, spots, next, stride) ??
        (doors.targets.length ? { kind: "door", targets: doors.targets } : null));
  if (leader.moving !== next.moving) trip.blend = trip.blend ? 0 : 200;
  if (leader.fall && !next.fall) trip.releasing = true;
  trip.leader = next;
  let ahead = trip.leader;
  for (const [i, member] of trip.companions.entries()) {
    walkCompanion(member, ahead, geom, hero.party(i).status.has(0) && hero.party(i + 1).status.has(0));
    ahead = member.pose;
  }
  if (trip.follower) walkCompanion(trip.follower, ahead, geom, false);
  if (slot !== undefined) {
    const sequence = Array.from(hero.tricks.subarray(slot, slot === 3 ? 7 : slot + 1)).filter(
      (id) => id > 0 && id < 32,
    );
    if (sequence.length) trip.pending = { kind: "gesture", slot, sequence };
  } else if (menu)
    trip.pending =
      menu === "field" ? { kind: "menu", menu, cursor: 0, misc: -1, saved: false } : { kind: "menu", menu };
  else if (exit) trip.pending = { kind: "travel", arrival: exit.destination };
  else if (doors.open)
    trip.pending = { kind: "door", targets: doors.targets, push: { from: leader, stride } };
  else if (input.examine) trip.pending = trip.prompt;
  if (trip.pending) events.push(trip.pending);
  return events;
}

export function boundary(trip: Trip, visit: SaveState["visit"]): SaveState {
  const { scene } = trip;
  const busy =
    trip.gesture ||
    trip.releasing ||
    trip.pending ||
    trip.ladder.active ||
    trip.leader.fall ||
    scene.type === "travel";
  return {
    map: busy ? null : trip.place.id,
    scene,
    fight: trip.pending?.kind === "summon" || trip.pending?.kind === "battle" || scene.type === "battle",
    visit,
    controlled: !busy && scene.type === "field",
    visible: 1 + trip.companions.length,
  };
}

export function quickSave(
  card: Uint8Array,
  hero: Hero,
  trip: Trip,
  visit: SaveState["visit"],
  writer: "portable" | "menu" = "portable",
) {
  const { x, y, z, yaw: facing } = trip.leader;
  // Rank by the authored position, but pack the current position. Equal
  // distances keep the earlier manager slot (0203e524).
  let nearest = null,
    best = 0x400000;
  for (const { placement, actor } of trip.people.slice(0, 32)) {
    if (actor.flags & 0x8000) continue;
    const p = placement.point;
    const distance = Math.round(Math.hypot(x - p.x, y - p.y, z - p.z));
    if (distance >= best) continue;
    best = distance;
    nearest = { id: actor.npc, point: actor.point };
  }
  let broken = 0;
  for (const [i, c] of breakables(trip).entries()) if (trip.broken.includes(c.id)) broken |= 1 << i;
  return exportCard(card, hero, boundary(trip, visit), {
    writer,
    room: { masks: { broken, doors: trip.doors.mask ?? 0 }, nearest },
    kind: "quick",
    spot: { x, y, z, facing, map: trip.place.id },
  });
}

// Resolve only the saved prompt. A repeated confirmation cannot select a
// different object or repeat a reward after a restore.
export function searchPlace(hero: Hero, data: Places, trip: Trip) {
  const p = trip.pending;
  if (!p) throw Error("No search requested");
  if (p.kind === "gather") {
    const events = gather(
      hero,
      data.spots(hero.spotSet),
      trip.place.map,
      trip.leader,
      trip.field,
      data.items,
    );
    trip.pending = null;
    return events;
  }
  if (p.kind !== "container" && p.kind !== "cupboard") throw Error("No container requested");
  const c =
    p.kind === "container"
      ? trip.loot[p.index]
      : trip.loot.find((c) => c.kind === "cupboard" && c.orientation === p.id);
  if (!c && p.kind === "container") throw Error("Missing container");
  const events = c ? collect(hero, c, data.items) : [{ kind: "empty" as const }];
  if (c && (c.kind === "pot" || c.kind === "barrel") && !trip.broken.includes(c.id)) trip.broken.push(c.id);
  if (c?.kind === "blue" && looted(hero, c)) c.loot.type = 0;
  const ambush = events.find((e) => e.kind === "ambush");
  trip.pending = ambush ? { kind: "summon", monster: ambush.monster, delay: 3 } : null;
  return events;
}

// Motion 7 reaches the 70% reward marker after 66 ticks at field speed.
// The next task update transfers the contents. A summon replaces the
// opening task directly so there is no intervening field control.
export function updateChest(hero: Hero, data: Places, trip: Trip, ticks: number, ms: number) {
  const task = trip.pending;
  if (task?.kind !== "opening") throw Error("No chest opening");
  const chest = trip.loot[task.index];
  if (!chest) throw Error("Missing chest");
  if (task.delay > 0) {
    task.delay--;
    return [];
  }
  if (chest.lock > keyLevel(hero)) {
    task.lockedMs += ms;
    if (task.lockedMs <= 750) return [];
  } else if (task.ticks < 66) {
    task.ticks += ticks;
    return [];
  }
  trip.pending = { kind: "container", index: task.index };
  const events = searchPlace(hero, data, trip);
  if (!trip.pending) trip.pending = { kind: "release", frames: 2 };
  return events;
}
