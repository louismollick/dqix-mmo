import { atan2, mul, normalize, type Point, Q, scale } from "@dqix/rom/contact";
import { signed } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import { type gathering, nearby } from "./gather.ts";
import type { Container } from "./loot.ts";
import { closed } from "./loot.ts";
import { type Arrival, contains, reduce, type Zone } from "./map.ts";
import type { Trip } from "./trip.ts";

type Facing = Point & { yaw: number };
function angle(from: Facing, to: Point) {
  const d = normalize(to.x - from.x, to.y - from.y, to.z - from.z);
  return signed(reduce(atan2(d.x, d.z)) - from.yaw);
}

// The nearest facing wins before the lid state is tested. An open chest
// can therefore obscure a closed chest rather than passing the prompt on.
export function chestPrompt(hero: Hero, loot: Container[], at: Facing, lids?: number[]) {
  let best = 12868,
    chosen: Container | undefined;
  for (const c of loot) {
    if (c.kind !== "chest" && c.kind !== "blue") continue;
    const { x, y, z } = c.point,
      dx = x - at.x,
      dz = z - at.z;
    if (Math.abs(y - at.y) > Q || mul(dx, dx) + mul(dz, dz) > 6144) continue;
    const diff = Math.abs(angle(at, { x, y: 0, z }));
    if (diff >= best) continue;
    best = diff;
    chosen = c;
  }
  if (!chosen || !closed(hero, chosen, lids)) return;
  const offset = Math.abs(angle(at, chosen.point));
  if (offset < 3217) return { container: chosen, offset };
}
export function breakablePrompt(loot: Container[], broken: number[], at: Facing) {
  let best = 3217,
    chosen: Container | undefined;
  const p = { ...at };
  for (const c of loot) {
    if ((c.kind !== "pot" && c.kind !== "barrel") || broken.includes(c.id)) continue;
    const { x, y, z } = c.point,
      dx = p.x - x,
      dz = p.z - z;
    if (Math.abs(y - p.y) >= Q) continue;
    const d = Math.round(Math.hypot(dx, dz));
    if (d >= 5120) continue;
    if (d < Q) {
      const push = scale(normalize(dx, 0, dz), Q);
      p.x = x + push.x;
      p.z = z + push.z;
    }
    const diff = Math.abs(angle(p, { x, y: 0, z }));
    if (diff >= best) continue;
    best = diff;
    chosen = c;
  }
  if (chosen) return { container: chosen, offset: best };
}
export function furniture(zone: Zone, at: Facing) {
  const cupboard = zone.features.findLast((f) => f.kind === 5 && contains(f, at));
  // Cupboards submit a signed angle and books retain the default offset.
  // Later prompts win ties, so a book can replace only an exactly rearward one.
  const offset = cupboard ? angle(at, cupboard.center) : 12868;
  if (cupboard && offset < 12868) return { feature: cupboard, offset };
  let best = 8365,
    choice = cupboard;
  for (let i = zone.features.length - 1; i >= 0; i--) {
    const f = zone.features[i];
    if (f?.kind !== 8 || !contains(f, at)) continue;
    const diff = Math.abs(signed(f.facing - at.yaw));
    if (diff < best) {
      best = diff;
      choice = f;
    }
  }
  if (choice) return { feature: choice, offset };
}

// A talk area can target an actor on the other side of a counter. Its
// script key need not be the same as the actor's ordinary conversation.
export function talkTarget(people: Trip["people"], at: Facing, optional = true) {
  let best = 12868,
    outside = 12868,
    limit = 7168;
  let found: { index: number; npc: number; key: number; offset: number } | undefined;
  for (const [index, { actor, placement: p, type }] of people.entries()) {
    if (index >= 32) break;
    if (actor.flags & 0x8000) continue;
    const disabled = actor.flags & 0x40000;
    actor.flags &= ~0x40001;
    const [x = 0, y = 0, z = 0, radius] = p.offset;
    const dx = actor.point.x + x - at.x,
      dy = actor.point.y + y - at.y,
      dz = actor.point.z + z - at.z;
    if (radius !== undefined) limit = radius + 5120;
    const range = radius === undefined ? 6144 : radius + Q;
    const area = p.trigger.find(
      ([x1 = 0, z1 = 0, x2 = 0, z2 = 0]) => at.x < x1 && at.x > x2 && at.z < z1 && at.z > z2,
    );
    if (!area && (Math.abs(dx) > range || Math.abs(dz) > range)) continue;
    actor.flags |= disabled | 1;
    actor.target = null;
    if (p.option) {
      const linked = people.find((other) => other.npc === p.option && !(other.actor.flags & 0x8000));
      if (linked) {
        linked.actor.flags |= 0x20001;
        linked.actor.target = null;
      }
    }
    if (actor.flags & 0x200) continue;
    const offset = Math.abs(angle(at, actor.point));
    if (offset > best) continue;
    if (!area) {
      if (!optional || type === 1 || Math.round(Math.hypot(dx, dy, dz)) >= limit || offset >= outside)
        continue;
      outside = offset;
    }
    best = offset;
    found = { index, npc: p.npc, key: (area?.[4] ?? 0) & 65535, offset };
  }
  return found;
}

export type Focus =
  | { kind: "talk"; npc: number; key: number; icon: "read" | "inspect" | "visit" | "talk" }
  | { kind: "book"; id: number; facing: number }
  | { kind: "container"; index: number; facing?: number }
  | { kind: "cupboard"; id: number }
  | { kind: "board"; index: number }
  | { kind: "gather" };
// A sign has a talk script, but its prompt omits the pointer to a speaker.
export function talkPrompt(
  people: Trip["people"],
  map: number,
  talk: ReturnType<typeof talkTarget>,
): Extract<Focus, { kind: "talk" }> | undefined {
  if (!talk || talk.offset >= (map === 0x1901 && talk.npc === 0x6a ? 0x25b3 : 0x1922)) return;
  const local = people[talk.index];
  if (!local) return;
  const { mode } = local.placement;
  if (mode === 4) return;
  const icon =
    mode === 1 || (mode === 0 && local.type === 1)
      ? "read"
      : mode === 2
        ? "inspect"
        : mode === 3
          ? "visit"
          : "talk";
  return { kind: "talk", npc: talk.npc, key: talk.key, icon };
}
export function focus(
  hero: Hero,
  trip: Trip,
  zone: Zone,
  talk: ReturnType<typeof talkTarget>,
  doors: number[],
  spots?: ReturnType<typeof gathering>,
  after = trip.leader,
  stride = after,
) {
  const at = trip.leader;
  if (spots && nearby(hero, spots, trip.place.map, at)) return { kind: "gather" as const };
  let best = 12868,
    choice: Focus | { kind: "travel"; arrival: Arrival } | undefined;
  const target = talkPrompt(trip.people, trip.place.id, talk);
  if (target && talk) {
    best = talk.offset;
    choice = target;
  }
  const chest = chestPrompt(hero, trip.loot, at, trip.lids);
  if (chest && chest.offset <= best) {
    best = chest.offset;
    const point = chest.container.point;
    choice = {
      kind: "container",
      index: trip.loot.indexOf(chest.container),
      facing: reduce(atan2(at.x - point.x, at.z - point.z) + 12868),
    };
  }
  if (doors.length) {
    const sum = { x: 0, y: 0, z: 0 };
    for (const i of doors) {
      const c = zone.features[i]?.center;
      if (!c) throw Error("Invalid door");
      sum.x += c.x;
      sum.y += c.y;
      sum.z += c.z;
    }
    const offset = Math.abs(angle(at, scale(sum, Q / doors.length)));
    if (offset <= best) {
      best = offset;
      choice = undefined;
    }
  }
  const fixture = furniture(zone, at);
  if (fixture && fixture.offset <= best) {
    best = fixture.offset;
    const data = fixture.feature.data;
    if (data.type === "cupboard") choice = { kind: "cupboard", id: data.id };
    if (data.type === "marker") choice = { kind: "book", id: data.id, facing: fixture.feature.facing };
  }
  if (best === 12868) {
    const ship = hero.ship;
    if (ship.map === trip.place.id) {
      const index = zone.features.findLastIndex(
        (f) => f.data.type === "mooring" && f.data.id === ship.feature && contains(f, at),
      );
      if (index !== -1) choice = { kind: "board", index };
    }
  }
  // In the translucent wings mode the leader still collides with
  // breakables but cannot examine them (0218dfd8).
  const pot = trip.wings !== 1 && breakablePrompt(trip.loot, trip.broken, stride);
  if (pot && pot.offset <= best) {
    best = pot.offset;
    choice = { kind: "container", index: trip.loot.indexOf(pot.container) };
  }
  if (!after.fall)
    for (const exit of zone.exits) {
      if (exit.kind !== 1 || !contains(exit, after)) continue;
      const offset = Math.abs(angle(after, exit.center));
      if (offset <= best) {
        best = offset;
        choice = { kind: "travel", arrival: exit.destination };
      }
    }
  return choice;
}
