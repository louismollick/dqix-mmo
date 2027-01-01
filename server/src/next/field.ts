import { mul, type Point, Q } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { type Pose, signed } from "@dqix/rom/walk";
import type { Look } from "@dqix/wire/appearance";
import type { Field, FieldActor, Placement } from "@dqix/wire/facts";
import { slots } from "@dqix/wire/menu";
import type { MemberVitals } from "@dqix/wire/vitals";
import { sceneLayout } from "@dqix/world/chapters";
import { period } from "@dqix/world/clock";
import { archive, commands } from "@dqix/world/field/archive";
import { pieces } from "@dqix/world/field/collision";
import { isOpen } from "@dqix/world/field/doors";
import { markers } from "@dqix/world/field/gather";
import { closed as lidClosed } from "@dqix/world/field/loot";
import { reduce } from "@dqix/world/field/map";
import { wrapChart } from "@dqix/world/field/ship";
import {
  type Area,
  area,
  blockers,
  gestureReady,
  type Places,
  phases,
  type Trip,
} from "@dqix/world/field/trip";
import { type Hero, type Member, readName } from "@dqix/world/hero";
import { inInn } from "@dqix/world/inn";
import { required } from "@dqix/world/records";
import { appearanceAt, slots as indices } from "../appearance.ts";
import type { World } from "./load.ts";

export function look(m: Member): Look {
  const worn: Look["worn"] = {};
  for (const slot of slots) {
    const item = m.equipment[indices[slot]];
    if (item !== undefined && item >= 0) worn[slot] = item;
  }
  return { ...appearanceAt(view(m.appearance), 0, m.colour), worn };
}

export function vitals(h: Hero) {
  return Array.from(h.order, (id, i): MemberVitals => {
    const m = h.party(i);
    return {
      id,
      hero: id === 0,
      name: readName(m.nameGlyphs) ?? "",
      vocation: m.vocation,
      level: m.levels[m.vocation] ?? 0,
      hp: m.stat("hp"),
      mp: m.stat("mp"),
      hpMax: m.stat("maxHp"),
      mpMax: m.stat("maxMp"),
    };
  });
}

// Read placement transforms once on entry. Only the active phase and
// disclosed entries belong on the socket, never the visibility tables.
function placements(data: Places, room: Area) {
  const path = `data/map/${room.layout.map}.amdj`;
  const paths = data.rom.paths.has(path) ? [path] : room.layout.groups.map((g) => `data/map/${g.name}.amdj`);
  const result: { prop: Placement; mask: number; parent: number }[] = [];
  for (const key of paths) {
    for (const file of archive(data.rom, key)) {
      if (!file.name.endsWith(".bmdj")) continue;
      const group = room.layout.groups.find((g) => file.name === `${g.name}.bmdj`);
      if (!group) continue;
      const collision = new Set<number>();
      const entries: typeof result = [];
      for (const row of commands(file.read())) {
        if (row.op === 108 && row.text(1)[3] === "A") collision.add(row.number(0));
        if (row.op !== 111 || collision.has(row.number(1))) continue;
        const n = row.args.length;
        const prop = {
          group: group.id,
          entry: row.number(0),
          ...coordinates(row.point(2)),
          yaw: n > 7 ? row.fixed(n > 10 ? 11 : 8) : 0,
          scale: n > 10 ? row.point(7) : { x: Q, y: Q, z: Q },
        };
        entries.push({ prop, mask: n > 13 ? row.number(13) ^ 48 : 15, parent: row.number(5) });
      }
      result.unshift(...entries);
    }
  }
  return result;
}

function coordinates({ x, y, z }: Point) {
  return { x, y, z };
}

export function party(h: Hero, t: Trip, slot = 0, tick = t.tick) {
  const performance = t.pending?.kind === "gesture" ? t.pending.performance : undefined;
  const actors: FieldActor[] = [];
  for (const [i, id] of h.order.entries()) {
    const follower = i ? t.companions[i - 1] : undefined;
    const pose: Pose | undefined = i ? follower?.pose : t.leader;
    if (!pose || follower?.alpha === 0) continue;
    const { x, y, z, yaw, speed, moving } = pose;
    const appearance = look(h.party(i));
    const clip = !i && performance && t.tick >= performance.start - 1 ? performance.clips[0] : undefined;
    if ((t.detachedWeapons ?? 0) & (1 << id)) delete appearance.worn.weapon;
    const wings = t.wornWings ?? t.wings;
    actors.push({
      id: `party/${id || slot}`,
      x,
      y,
      z,
      yaw,
      height: 0x1800,
      ...(id === 0 && wings && { halo: true as const, wings: { flying: wings === 2, start: 0 } }),
      ...(follower && follower.alpha !== 31 && { opacity: follower.alpha }),
      body: { kind: i ? "companion" : "hero", look: appearance },
      activity:
        clip && performance
          ? {
              kind: "gesture",
              gesture: clip.gesture,
              motion: clip.motion,
              rate: clip.rate,
              speed,
              start: tick + (performance.start - t.tick),
              ...(!clip.loop && { once: true }),
            }
          : { kind: moving ? "run" : "idle", speed, start: 0 },
    });
  }
  return actors;
}

// An arrival can retain map-specific data alongside its walking pose.
// Construct the wire record explicitly so those fields cannot leak out.
function walkingPose({ x, y, z, yaw, target, speed, moving, paused, stopped, fall, surface }: Pose): Pose {
  return {
    x,
    y,
    z,
    yaw,
    target,
    speed,
    moving,
    ...(paused !== undefined && { paused }),
    ...(stopped !== undefined && { stopped }),
    ...(fall !== undefined && { fall }),
    ...(surface && { surface }),
  };
}

// The second character in the ship effect archive is the detached trail.
// Use the same 33 ms animation step as FieldView.
function trailDuration({ rom }: Places) {
  let index = 0;
  for (const open of unfold(rom.file("data/effect/ev99_ship.gp1"))) {
    for (const file of open()) {
      if (file.length < 20 || view(file).getUint16(16, true) !== 100) continue;
      if (++index !== 2) continue;
      for (const row of commands(file))
        if (row.op === 102) return Math.ceil((row.fixed(2) - row.fixed(1)) / mul(7951, row.fixed(3)));
    }
  }
  throw Error("Missing ship trail");
}

type Ship = NonNullable<Field["ship"]>;

export class FieldProjection {
  #layout?: Area;
  #minimap = "";
  #props: ReturnType<typeof placements> = [];
  #previous: FieldActor[] = [];
  #motions = new Map<string, string[]>();
  #origin = 0;
  #prompt: Field["prompt"];
  #clocks = new Map<number, { start: number; phase: number }>();
  #trailDuration?: number;
  #wake: Required<Ship["wake"][number]>[] = [];
  #wakeTick = -1;
  #strokes = 0;
  constructor(private data: World["places"]) {}

  private ship(h: Hero, t: Trip, room: Area): Ship | undefined {
    // UpdateShip advances the hull twice per field tick. Its corrected pose
    // can differ from both the party and the next saved sailing position.
    const sway = (t.tick * 2 * 364) & 0xffff;
    if (!t.ship) {
      const berth = h.ship;
      // Boarding sets atSea before the last picture of the shore.
      if (berth.map !== room.id || (berth.atSea && t.pending?.kind !== "travel")) return;
      const port = room.layout.features.find((f) => f.data.type === "mooring" && f.data.id === berth.feature);
      if (!port) return;
      return { ...port.center, yaw: reduce(port.facing), scale: 0x180, sway, aboard: false, wake: [] };
    }

    const { pose } = t.ship;
    const hull = { ...coordinates(pose), yaw: pose.yaw };
    this.#trailDuration ??= trailDuration(this.data);
    const duration = this.#trailDuration;
    if (t.tick !== this.#wakeTick) {
      // 020da31c emits a separate effect every third moving or turning
      // update. Repeated pictures of the same tick must not emit again.
      if ((pose.speed > 0x3d || signed(pose.yaw - pose.target) !== 0) && ++this.#strokes === 3) {
        // Effects reuse the first free slot and draw in slot order.
        const slot = this.#wake.findIndex((w) => t.tick - w.start >= duration);
        this.#wake[slot < 0 ? this.#wake.length : slot] = { start: t.tick, at: hull };
        this.#strokes = 0;
      }
      this.#wakeTick = t.tick;
    }
    const wake: Ship["wake"] = [{ start: 0 }];
    for (const { start, at } of this.#wake) {
      if (t.tick - start >= duration) continue;
      const offset = { x: at.x - pose.x, y: 0, z: at.z - pose.z };
      wake.push(
        wrapChart(offset)
          ? { start, at: { ...at, x: pose.x + offset.x, z: pose.z + offset.z } }
          : { start, at },
      );
    }
    return { ...hull, scale: 0xa0, sway, aboard: true, wake };
  }

  // Some props are residents. Their placement names a clip in the
  // model's own BCFG action list instead of giving its numeric index.
  private modelMotion(resource: string, placement: Trip["people"][number]["placement"]) {
    const [extra, name] = placement.model;
    if (extra || !name) return { motion: placement.animation };
    let names = this.#motions.get(resource);
    if (!names) {
      names = [];
      const path = `data/chara_sub/${resource}.chr`;
      const { rom } = this.data;
      if (rom.paths.has(path)) {
        for (const file of unfold(rom.file(path)).flatMap((open) => open())) {
          if (file.length < 20 || view(file).getUint16(16, true) !== 100) continue;
          for (const row of commands(file)) if (row.op === 102) names.push(row.text(0));
        }
      }
      this.#motions.set(resource, names);
    }
    const motion = names.indexOf(name);
    return motion < 0 ? { motion: placement.animation } : { motion, named: true };
  }
  private prompt(t: Trip, actors: FieldActor[], leader: string): Field["prompt"] {
    const p = t.pending?.kind === "board" ? t.pending : t.prompt;
    if (!p || t.gesture || t.ladder.active) return;
    let target = leader,
      kind: number,
      icon: number | undefined;
    switch (p.kind) {
      case "talk": {
        kind = 0;
        if (p.icon === "talk" || p.icon === "visit") {
          target = `npc/${t.people.findIndex((a) => a.npc === p.npc)}`;
          if (!actors.some((a) => a.id === target)) return;
        }
        icon = p.icon === "read" ? 3 : p.icon === "inspect" ? 4 : p.icon === "visit" ? 15 : undefined;
        break;
      }
      case "container": {
        const c = t.loot[p.index];
        kind = c?.kind === "pot" || c?.kind === "barrel" ? 5 : 2;
        break;
      }
      case "door":
        kind = 4;
        break;
      case "board":
        kind = 11;
        break;
      case "travel":
        kind = 8;
        break;
      default:
        return;
    }
    icon ??= this.data.icons[kind];
    if (icon === undefined || icon >= 17) return;
    const times = this.data.promptDurations(icon);
    const clock = this.#clocks.get(icon) ?? { start: this.#origin, phase: 0 };
    if (times.length && t.tick - clock.start > (times[clock.phase] ?? 0)) {
      clock.phase = (clock.phase + 1) % times.length;
      clock.start = t.tick;
    }
    this.#clocks.set(icon, clock);
    return { target, kind, icon, ...clock };
  }
  layout(id: number) {
    if (this.#layout?.id !== id) {
      this.#layout = area(this.data, id);
      this.#previous = [];
      this.#prompt = undefined;
      this.#clocks.clear();
      this.#wake = [];
      this.#wakeTick = -1;
      this.#strokes = 0;
      this.#props = placements(this.data, this.#layout);
      // Some interiors have a floor of their own. Others share the
      // surrounding town map and use its entrance marker.
      const outside = inInn(id) ? this.#layout.layout.exits[0]?.destination.map : undefined;
      const name = this.data.list.maps.get(outside ?? id) ?? this.#layout.layout.map;
      this.#minimap = this.data.minimap(`${name}.bmmp`) ? name : name.slice(0, 3);
    }
    return this.#layout;
  }
  storyFollower(h: Hero, t: Trip): FieldActor | undefined {
    // The party prediction list only contains playable bodies. Object 0xce
    // uses the ordinary animated NPC model and its own authoritative pose.
    const style = this.data.storyCompanions.models.get(h.followerKind);
    if (!style || !t.follower?.alpha) return;
    const { pose, alpha } = t.follower;
    return {
      id: "follower",
      ...coordinates(pose),
      yaw: pose.yaw,
      height: 0x1800,
      ...(alpha !== 31 && { opacity: alpha }),
      body: { kind: "npc", style, scale: 266 },
      activity: {
        kind: pose.moving ? "run" : "idle",
        motion: Number(pose.moving),
        speed: pose.speed,
        start: 0,
      },
    };
  }
  project(
    h: Hero,
    t: Trip,
    accepted: number,
    mode: boolean | "stage",
    monsters = t.monsters,
    slot = 0,
    others: FieldActor[] = [],
  ): Field {
    const menu = mode === true;
    const { id, time } = t.place;
    const room = this.layout(id),
      map = t.place.map.slice(0, 6);
    const phase = phases[period(slot ? { dayTimer: time } : h, this.data.cycle)];
    const ship = this.ship(h, t, room);
    const parts = pieces(room.meshes, phase);
    for (const [i, mesh] of room.meshes.entries()) {
      const part = required(parts[i]);
      const visible = t.visibility[mesh.group]?.[mesh.entry];
      if (visible === false) part[6] |= 4;
      if (visible && mesh.mask & (1 << phase)) part[6] &= ~4;
      if (isOpen(t.doors, mesh)) part[6] |= 1;
    }
    // 02019568 reveals event backdrops and hides field-only pieces.
    // Later visibility commands take precedence over this setup.
    const scene =
      mode === "stage" && t.scene.type === "event" ? sceneLayout(this.data.rom, t.scene.id) : undefined;
    const props: Placement[] = [];
    for (const { prop, mask, parent } of this.#props) {
      if (!(mask & (1 << phase))) continue;
      if (t.doors.faded?.[`${prop.group}/${prop.entry}`]) continue;
      const visible = t.visibility[prop.group]?.[parent < 0 ? prop.entry : parent];
      if (!(visible ?? !(mask & (scene?.sceneProps ? 0x40 : 0x10))) || isOpen(t.doors, prop)) continue;
      props.push(prop);
    }
    if (!this.#previous.length) this.#origin = t.tick;
    const actors = party(h, t, slot);
    const leader = required(actors[0]).id;
    const followers = actors.slice(1).map((a) => a.id);
    actors.sort((a, b) => Number(a.id.slice(6)) - Number(b.id.slice(6)));
    const follower = this.storyFollower(h, t);
    if (follower) actors.push(follower);
    const residents = scene?.reloadPeople ? [] : t.people;
    for (const [i, { actor, type, resource, placement }] of residents.entries()) {
      if (!resource || type === 1 || type === 4 || actor.flags & 0x8000) continue;
      const model = type === 2 || type === 5;
      const walking = !!actor.target;
      actors.push({
        id: `npc/${i}`,
        ...coordinates(actor.point),
        yaw: actor.yaw,
        height: 0x1800 + placement.range,
        ...(actor.flags & 0x60 && { floating: true }),
        body: {
          kind: "npc",
          style: resource,
          ...(model && { scale: 266 }),
          ...(model && placement.color && { tint: placement.color & 0x7fff }),
        },
        activity: {
          kind: walking ? "walk" : "idle",
          start: 0,
          speed: 0,
          ...(model
            ? this.modelMotion(resource, placement)
            : { rate: walking ? placement.speed / 122.88 : 1 }),
        },
      });
    }
    for (const m of monsters) {
      const species = this.data.species.get(m.monster);
      if (!species || !m.alpha || !m.state) continue;
      actors.push({
        id: `monster/${m.slot}`,
        ...coordinates(m.point),
        yaw: m.facing,
        height: species.body.height,
        ...(m.alpha !== 31 && { opacity: m.alpha }),
        body: { kind: "monster", species: m.monster, scale: mul(m.scale, 266) },
        activity: { kind: m.speed ? "run" : "idle", motion: m.speed ? 1 : 0, speed: m.speed, start: 0 },
      });
    }
    actors.push(...others);
    // A changed pose or speed does not restart an uninterrupted clip.
    for (const a of actors) {
      const prior = this.#previous.find((p) => p.id === a.id)?.activity;
      const clip = a.activity;
      if (clip.kind === "gesture") continue;
      clip.start = prior && prior.kind === clip.kind && prior.motion === clip.motion ? prior.start : t.tick;
    }
    this.#previous = actors;
    this.#prompt = menu || t.pending?.kind === "board" ? this.prompt(t, actors, leader) : undefined;
    const spots =
      h.spotSet < 8
        ? markers(h, this.data.spots(h.spotSet), t.place.map).map(({ point }, order) => ({
            ...coordinates(point),
            order,
          }))
        : [];
    const containers: NonNullable<Field["place"]["containers"]> = [],
      chests: Field["place"]["chests"] = [];
    for (const c of t.loot) {
      if (c.kind === "pot" || c.kind === "barrel") {
        if (!t.broken.includes(c.id))
          containers.push({ ...coordinates(c.point), barrel: c.kind === "barrel" });
      } else if (c.kind !== "cupboard") {
        const closed = lidClosed(h, c, t.lids);
        chests.push({
          ...coordinates(c.point),
          id: c.id,
          yaw: c.orientation,
          blue: c.kind === "blue",
          lid: closed ? 0 : 6434,
          closed,
        });
      }
    }
    return {
      tick: t.tick,
      actors,
      leader,
      ...(ship && { ship }),
      steering: this.data.steering.get(id) ?? 0,
      ...(t.closeup && !this.data.list.fixedZoom.has(id) && { closeup: t.closeup }),
      ...(gestureReady(t) && { tricks: Array.from(h.tricks, (id) => Math.max(0, id)) }),
      ...(this.#prompt && { prompt: this.#prompt }),
      menu,
      place: {
        id,
        map,
        minimap: this.#minimap,
        ...(spots.length && { gathering: { spots, updates: t.tick - this.#origin, irregular: [] } }),
        time,
        sky: this.data.exteriors.has(id),
        shadowAlpha: 21,
        ...(id >= 0x170c && id <= 0x170f && { swayTicks: t.tick * 2 }),
        elapsed: (t.tick - this.#origin) * 2 * Q,
        props,
        chests,
        ...(containers.length && { containers }),
      },
      contacts: {
        followers,
        pose: walkingPose(t.leader),
        blockers: blockers(h, t).map((b) => {
          const point = coordinates(b);
          if ("pot" in b) return { ...point, pot: b.pot };
          if ("chest" in b) return { ...point, chest: b.chest, closed: b.closed };
          if ("boss" in b) return { ...point, boss: b.boss };
          return { ...point, radius: b.radius };
        }),
        pieces: parts,
        accepted,
        step: true,
        paused: !menu || !!t.ship,
      },
    };
  }
}
