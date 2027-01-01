import { type Point, Q } from "@dqix/rom/contact";
import { readProgram } from "@dqix/rom/program";
import { view } from "@dqix/rom/rom";
import { step, terrain } from "@dqix/rom/walk";
import type { FieldAction } from "@dqix/wire/room";
import type { Boss } from "./battle/grotto.ts";
import { collision, pieces, snap } from "./field/collision.ts";
import { companion, follower } from "./field/follow.ts";
import { type Place, zone } from "./field/map.ts";
import { stepEffects, walking } from "./field/steps.ts";
import { area, arrive, type Places, type Trip } from "./field/trip.ts";
import { generation } from "./grotto/generate.ts";
import { count, find, follow, following, readMap, replace } from "./grotto/maps.ts";
import { bossPosition, enter, openChest, resume, room, stairs, type Visit, walk } from "./grotto/visit.ts";
import { Hero } from "./hero.ts";
import { required } from "./records.ts";
import type { Room, Seat } from "./room.ts";

export type Journey = Trip & { grotto?: Visit };
export type Challenge = { monster: number; boss?: Boss };
type Start = Parameters<typeof arrive>[3];

function land(h: Hero, state: Start, place: Place, point: Point, yaw: number, visit?: Visit): Journey {
  const leader = { ...point, yaw, target: yaw, moving: false, speed: 0 };
  return {
    tick: state.tick,
    random: state.random,
    field: state.field,
    clock: state.clock,
    place,
    leader,
    scene: { type: "field" },
    clockRunning: true,
    visibility: {},
    enteredFrom: state.enteredFrom ?? 0,
    steps: state.steps ?? walking(),
    ship: null,
    train: null,
    companions: Array.from(h.order.slice(1), () => companion(leader)),
    follower: h.followerKind ? follower(leader, state.follower?.pose.yaw) : null,
    doors: { opened: [], pushes: 0 },
    ladder: { active: null, pushes: 0 },
    loot: [],
    people: [],
    broken: [],
    lids: [],
    monsters: [],
    spawnMs: 0,
    node: -1,
    repel: null,
    cooldown: state.cooldown,
    occupied: -1,
    disabled: {},
    areas: [],
    currentArea: -1,
    blend: 0,
    wings: 0,
    gesture: 0,
    releasing: false,
    promptDelay: 0,
    prompt: null,
    pending: null,
    ...(visit && { grotto: visit }),
  };
}

export function expeditions(data: Places, code: WebAssembly.Module) {
  const lib = generation(data.rom, code);
  const overlay = required(readProgram(data.rom).find((m) => m.name === "ov017"));
  function build(h: Hero, v: Visit) {
    const a = room(lib, h, v, h.dayTimer);
    if (a.kind === "floor") return { ...a, geom: terrain(data.rom, a.floor.asset, a.floor.pieces) };
    const layout = zone(data.rom, data.list, a.asset);
    const geom = terrain(data.rom, a.asset, pieces(collision(data.rom, layout), 0));
    // SpawnFieldMonster in ov017/021b5648 overrides Z by environment.
    const environment = Math.trunc((a.place.id - 41001) / 100);
    const at = 0x021b57f0 - overlay.base;
    const z =
      environment === 3
        ? -0x13800
        : view(overlay.bytes).getInt32(at + (environment === 2 ? 4 : environment === 5 ? 8 : 0), true);
    const point = { x: 0, y: 0, z };
    point.y = snap(geom, point);
    return { ...a, geom, point };
  }
  const cache = new Map<string, ReturnType<typeof build>>();
  function level(h: Hero, v: Visit) {
    const key = JSON.stringify([v.key, v.number, v.seconds, h.grottoResume[512]]);
    let a = cache.get(key);
    if (!a) {
      a = build(h, v);
      if (cache.size >= 16) cache.delete(required(cache.keys().next().value));
      cache.set(key, a);
    }
    return a;
  }

  type Party = { s: Seat; h: Hero; t: Journey }[];
  function move(players: Party, dest: ReturnType<typeof stairs>) {
    const outside = dest.visit ? null : area(data, dest.map);
    for (const { h, s, t } of players) {
      const trip = dest.visit
        ? land(h, t, dest.area.place, dest.point, dest.yaw, s.home ? undefined : dest.visit)
        : arrive(h, data, required(outside ?? undefined), t, { point: dest.point, yaw: 0, entry: 0 });
      s.trip = trip;
      s.map = trip.place.id;
      s.x = trip.leader.x;
      s.walk = null;
      delete s.touching;
      if (!s.home) data.markVisited(h, s.map);
      if (h.quick) {
        h.map = s.map;
        h.setPosition({ ...trip.leader, facing: trip.leader.yaw });
      }
    }
  }
  function advance(players: Party, v: Visit) {
    const { h: host, t: trip } = required(players[0]);
    const a = level(host, v);
    let direction: "up" | "down" | null = null;
    for (const { s, h, t } of players) {
      if (s.pendingMap || s.menu) continue;
      const yaw = s.walk?.direction ?? null;
      t.tick++;
      stepEffects(h, data, t);
      if (a.kind === "floor") {
        // Reveal and chest state belong to the played map. Do not mark
        // a visitor's unrelated map, even at the same floor number.
        const result = walk(lib, host, a.floor, a.geom, t.leader, yaw);
        t.leader = result.pose;
        direction ??= result.exit;
      } else t.leader = step(t.leader, yaw === null ? 0 : 128, a.geom, [], yaw ?? 0, 0);
      if (!s.home && h.quick) h.setPosition({ ...t.leader, facing: t.leader.yaw });
    }
    if (direction && players.every(({ s }) => !s.pendingMap && !s.menu))
      move(players, stairs(lib, host, v, direction, trip.place.time, host.playTime));
  }
  function act(r: Room, seat: Seat, action: FieldAction) {
    const first = required(r.seats[0]);
    const trip = required(first.trip ?? undefined);
    const h = Hero.read(seat.slot);
    if (action.kind === "replaceMap") {
      if (
        !seat.pendingMap ||
        action.index >= count(h) ||
        (action.index >= 0 && action.index === following(h))
      )
        return false;
      if (action.index >= 0) replace(h, { kind: "full", pending: seat.pendingMap }, action.index);
      delete seat.pendingMap;
      seat.slot = h.seal();
      return true;
    }
    if (
      first !== seat ||
      r.seats.some(
        (s) =>
          s.menu ||
          s.pendingMap ||
          s.examine ||
          s.trip?.ladder.active ||
          s.trip?.leader.fall ||
          s.trip?.pending ||
          s.trip?.scene.type !== "field",
      )
    )
      return false;
    const players = r.seats.map((s) => ({
      s,
      h: s === seat ? h : Hero.read(s.slot),
      t: required(s.trip ?? undefined),
    }));
    const { grotto: v, leader: p } = trip;
    if (action.kind === "followMap") {
      if (v || action.index >= count(h) || action.index === following(h)) return false;
      follow(h, action.index);
    } else if (action.kind === "enterMap") {
      const index = following(h);
      if (v || index < 0) return false;
      if (readMap(h, index).state === "undiscovered") find(lib, h, seat.map, p);
      else move(players, enter(lib, h, seat.map, p, trip.place.time, h.playTime));
    } else if (v) {
      const a = level(h, v);
      if (action.kind === "up" && a.kind === "boss") {
        if (Math.hypot(p.x, p.z - 0xc000) > 2 * Q) return false;
        move(players, stairs(lib, h, v, "up", trip.place.time, h.playTime));
      } else if (action.kind === "examine" && a.kind === "boss") {
        if (a.defeated || Math.hypot(p.x - a.point.x, p.z - a.point.z) > 4 * Q) return false;
        const { facing, ...point } = bossPosition(a.point);
        Object.assign(p, point, { yaw: facing, target: facing, speed: 0, moving: false });
        if (h.quick) h.setPosition({ ...point, facing });
        seat.challenge = { monster: a.monster, boss: a.boss };
      } else if (action.kind === "chest" && a.kind === "floor") {
        const events = openChest(h, a.floor, action.index, p, data.items);
        const ambush = events.find((e) => e.kind === "ambush");
        if (ambush) seat.challenge = { monster: ambush.monster };
        if (events[0]?.kind === "searched") return false;
      } else return false;
      if (seat.challenge) seat.contact = true;
    } else return false;
    for (const { s, h } of players) {
      s.slot = h.seal();
      s.x = required(s.trip ?? undefined).leader.x;
    }
    return true;
  }
  return {
    lib,
    advance,
    act,
    level,
    open(h: Hero, state: Start) {
      const active = resume(lib, h);
      if (!active) return;
      const p = required(h.position ?? undefined);
      return land(h, state, active.area.place, { x: p.x, y: p.y, z: p.z }, p.facing, active.visit);
    },
  };
}
