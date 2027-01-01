import { div, mul, type Point, Q, sub } from "@dqix/rom/contact";
import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { archive, type Command, commands } from "./archive.ts";

export type Place = {
  id: number;
  map: string;
  entry: number;
  time: number;
  floor?: { seed: number; quality: number; number: number };
};
export type Actor = { object: number; npc: number | null; point: Point; yaw: number };

export function mapList(rom: Rom) {
  const list = unfold(rom.file("data/map/maplist9.bin"))[0]?.()[0];
  if (!list) throw Error("Missing map list");
  const origins = new Map<number, { x: number; z: number }>();
  const fixedZoom = new Set<number>();
  const monsterZones = new Set<number>();
  const masks = new Map<number, number>();
  const types = new Map<number, number>();
  const music = new Map<number, number>();
  const teleport = new Map<number, number>();
  const groups = new Map<number, number>(),
    names = new Map<string, number>(),
    maps = new Map<number, string>();
  for (const row of commands(list)) {
    if (row.op !== 103) continue;
    const id = row.number(0),
      name = row.text(4);
    origins.set(id, { x: row.fixed(14), z: row.fixed(15) });
    const bit = row.number(18) & 15;
    if (!maps.has(id) && row.number(21) & 1) fixedZoom.add(id);
    if (!maps.has(id) && row.number(9) & 1) monsterZones.add(id);
    if (!teleport.has(id)) teleport.set(id, row.number(17) & 3);
    if (!music.has(id)) music.set(id, row.number(6) & 127);
    if (!types.has(id)) types.set(id, row.number(3) & 15);
    if (!masks.has(id)) masks.set(id, bit === 8 ? 0 : 1 << bit);
    if (!groups.has(id)) groups.set(id, row.number(1) & 0x7fff);
    if (!names.has(name)) names.set(name, id);
    if (!maps.has(id)) maps.set(id, name);
  }
  // The file system and the map table disagree on the case of some names.
  const authored = new Map<string, number>();
  for (const path of rom.paths.keys()) {
    if (!path.startsWith("data/map/") || !path.endsWith(".ambl")) continue;
    const stem = path.slice(9, -5),
      id = names.get(stem.toUpperCase());
    if (id === undefined) continue;
    authored.set(stem, id);
    maps.set(id, stem);
  }
  return { maps, origins, authored, names, groups, masks, types, music, teleport, monsterZones, fixedZoom };
}
type Maps = ReturnType<typeof mapList>;

const turn = 25736;
export function reduce(angle: number) {
  if (angle < 0) return angle + ((div(-angle, turn) >> 12) + 1) * turn;
  return angle > turn ? angle - (div(angle, turn) >> 12) * turn : angle;
}

export function rotate({ x, y, z }: Point, angle: number) {
  if (!angle) return { x, y, z };
  // Nitro's matrix multiplication drops the low 12 bits after adding products.
  const a = (Math.floor((reduce(angle) * Q) / turn) * 2 * Math.PI) / Q;
  const sin = Math.round(Math.sin(a) * Q),
    cos = Math.round(Math.cos(a) * Q);
  return { x: Math.floor((x * cos + z * sin) / Q), y, z: Math.floor((z * cos - x * sin) / Q) };
}
const distance = ({ x, z }: Point) => mul(x, x) + mul(z, z);
function bounds(row: Command, i: number) {
  const center = row.point(i),
    size = row.point(i + 3);
  const angle = row.fixed(i + 6);
  return zoneBox(center, size, i ? reduce(angle) : angle);
}
export function zoneBox(center: Point, size: Point, angle: number) {
  const half = { x: Math.trunc(size.x / 2), y: Math.trunc(size.y / 2), z: Math.trunc(size.z / 2) };
  return { center, size, half, angle, maxDistanceSq: distance(half) };
}
type Bounds = ReturnType<typeof bounds>;
export function contains(box: Feature | Exit, point: Point) {
  const v = sub(point, box.center);
  if ("data" in box && box.size.z <= 0)
    return v.y >= 0 && v.y <= box.size.y && distance(v) <= mul(box.size.x, box.size.x);
  if (box.angle && distance(v) > box.maxDistanceSq) return false;
  const { x, y, z } = rotate(v, -box.angle);
  return Math.abs(x) <= box.half.x && Math.abs(y) <= box.half.y && Math.abs(z) <= box.half.z;
}

function arrival(list: Maps, row: Command, i: number) {
  const dest = row.args[i],
    map = typeof dest === "string" ? list.names.get(dest) : dest;
  if (map == null) return null;
  const companions = [row.point(i + 8), row.point(i + 11), row.point(i + 14)];
  return {
    map,
    entry: row.number(i + 1),
    option: row.number(i + 2),
    point: row.point(i + 3),
    yaw: row.fixed(i + 6),
    companions,
  };
}
export type Arrival = NonNullable<ReturnType<typeof arrival>> & { ladder?: { group: number; ratio: number } };
export type Exit = Bounds & { kind: number; destination: Arrival; option: number };

function details(list: Maps, kind: number, r: Command) {
  switch (kind) {
    case 2: {
      const flags = r.number(2) & 4095;
      const destination = flags & 8 ? arrival(list, r, 4) : null;
      return {
        type: "door",
        group: r.number(0) & 255,
        entry: r.number(1) & 255,
        flags,
        sound: r.args.length > 3 ? r.number(3) & 15 : 0,
        destination,
        angle: destination ? r.fixed(11) : 0,
        offset: flags & 32 ? r.fixed(destination ? 23 : 6) : 0,
      } as const;
    }
    case 3:
      return { type: "trigger", id: r.number(0) & 255 } as const;
    case 5:
      return { type: "cupboard", group: r.number(0), entry: r.number(1), id: r.number(2) } as const;
    case 9: {
      const flags = r.number(3),
        destination = flags & 2 ? arrival(list, r, 4) : null;
      return {
        type: "ladder",
        group: r.number(0),
        entry: r.number(1),
        direction: r.number(2),
        flags,
        destination,
        angle: destination ? r.fixed(11) : 0,
        facing: destination ? r.fixed(21) : 0,
        option: destination ? r.number(22) : 0,
      } as const;
    }
    case 10:
      return {
        type: "mooring",
        id: r.number(0),
        point: r.point(1),
        yaw: r.fixed(4),
        distance: r.fixed(5),
        landing: r.args.length > 6 ? { point: r.point(6), yaw: r.fixed(9) } : null,
      } as const;
    case 0:
    case 1:
    case 6:
    case 8:
      return { type: "marker", id: r.args.length ? r.number(0) : 0, alternate: kind === 6 } as const;
    default:
      return { type: "other", args: r.args } as const;
  }
}
export type Feature = Bounds & { kind: number; facing: number; data: ReturnType<typeof details> };

export function zone(rom: Rom, list: Maps, map: string) {
  const file = archive(rom, `data/map/${map}.ambl`).find((f) => f.name.endsWith(".bmbl"));
  if (!file) throw Error(`No feature script for ${map}`);
  const exits: Exit[] = [],
    features: Feature[] = [],
    groups: { id: number; point: Point; name: string }[] = [];
  let start: { point: Point; yaw: number } | undefined, feature: Command | undefined;
  for (const row of commands(file.read())) {
    switch (row.op) {
      case 101:
        groups.push({ id: row.number(0), point: row.point(1), name: row.text(4) });
        break;
      case 110:
        start = { point: row.point(0), yaw: reduce(row.fixed(3)) };
        break;
      case 114: {
        // The script interpreter skips an exit with an unresolved destination.
        const destination = arrival(list, row, 8);
        if (destination)
          exits.push({ ...bounds(row, 0), kind: row.number(7), destination, option: row.number(15) });
        break;
      }
      case 115:
        feature = row;
        break;
      case 116: {
        if (!feature) throw Error("Missing feature bounds");
        const kind = feature.number(0);
        features.push({
          ...bounds(feature, 1),
          kind: kind === 6 ? 0 : kind,
          facing: feature.fixed(8),
          data: details(list, kind, row),
        });
        feature = undefined;
        break;
      }
    }
  }
  if (!start || feature) throw Error(`Incomplete map ${map}`);
  return { map, start, groups, features, exits };
}
export type Zone = ReturnType<typeof zone>;
