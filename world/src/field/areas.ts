import { mul, type Point, sub } from "@dqix/rom/contact";
import { required } from "../records.ts";
import type { Effect } from "../story.ts";
import { contains, reduce, rotate, type Zone } from "./map.ts";
import type { Trip } from "./trip.ts";

export function triggerArea({ id, angle, bounds }: Extract<Effect, { type: "triggerArea" }>) {
  const point = (i: number) => ({
    x: required(bounds[i]),
    y: required(bounds[i + 1]),
    z: required(bounds[i + 2]),
  });
  const max = point(0),
    min = point(3);
  const pivot = { x: (max.x + min.x) >> 1, y: (max.y + min.y) >> 1, z: (max.z + min.z) >> 1 };
  const x = Math.trunc((max.x - min.x) / 2),
    y = Math.trunc((max.y - min.y) / 2);
  // The script's early XZ distance check uses the half-height, even for long boxes.
  const a = (Math.trunc(4096 * Math.fround(Math.fround(Math.fround(Math.PI) * angle) / 180)) << 16) >> 16;
  return { id, max, min, pivot, angle: reduce(a), limit: mul(x, x) + mul(y, y) };
}
export function inside({ max, min, pivot, angle, limit }: ReturnType<typeof triggerArea>, p: Point) {
  if (angle) {
    const v = sub(p, pivot);
    if (mul(v.x, v.x) + mul(v.z, v.z) > limit) return false;
    const r = rotate(v, -angle);
    p = { x: r.x + pivot.x, y: r.y + pivot.y, z: r.z + pivot.z };
  }
  return p.x <= max.x && p.y <= max.y && p.z <= max.z && p.x >= min.x && p.y >= min.y && p.z >= min.z;
}
export function crossings(trip: Trip, zone: Zone) {
  const events: { kind: "leave" | "enter"; area: number }[] = [];
  const index = zone.features.findLastIndex(
    (f, i) => f.data.type === "trigger" && !trip.disabled[i] && contains(f, trip.leader),
  );
  function id(i: number) {
    const d = zone.features[i]?.data;
    if (d?.type !== "trigger") throw Error("Invalid area");
    return d.id;
  }
  // Authored features compare by address. Scripted areas compare by id.
  if (index !== trip.occupied) {
    if (trip.occupied !== -1) events.push({ kind: "leave", area: id(trip.occupied) });
    if (index !== -1) events.push({ kind: "enter", area: id(index) });
    trip.occupied = index;
  }
  const current = trip.areas.find((a) => inside(a, trip.leader))?.id ?? -1;
  if (current !== trip.currentArea) {
    if (trip.currentArea !== -1) events.push({ kind: "leave", area: trip.currentArea });
    if (current !== -1) events.push({ kind: "enter", area: current });
    trip.currentArea = current;
  }
  return events;
}
