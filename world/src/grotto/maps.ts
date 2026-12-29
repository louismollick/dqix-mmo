import type { Point } from "@dqix/rom/walk";
import { mapKey, type TreasureMap } from "@dqix/wire/collection";
import { required } from "../battle/types.ts";
import type { Hero } from "../hero.ts";
import type { Generation, Reward } from "./generate.ts";

export function protagonist(hero: Hero) {
  return hero.party(hero.order.indexOf(0));
}
function text(glyphs: Uint8Array) {
  let name = "";
  for (const g of glyphs) {
    if (!g) break;
    name +=
      g >= 18 && g < 70
        ? String.fromCharCode(g + (g < 44 ? 47 : 53))
        : g >= 8 && g < 18
          ? String(g - 8)
          : "?";
  }
  return name || null;
}
export function count(hero: Hero) {
  const n = required(hero.treasureMaps[0]);
  if (n > 99) throw Error("Invalid map count");
  return n;
}
export function record(hero: Hero, index: number) {
  if (!Number.isInteger(index) || index < 0 || index >= count(hero)) throw RangeError("Map index");
  return hero.treasureMaps.subarray(2 + 28 * index, 30 + 28 * index);
}
export function readMap(hero: Hero, index: number) {
  const m = record(hero, index),
    flags = required(m[0]),
    id = required(m[23]),
    value = required(m[26]) + (required(m[27]) << 8);
  const state = ({ 1: "undiscovered", 2: "discovered", 4: "cleared" } as const)[(flags & 7) as 1 | 2 | 4];
  const location = required(m[21]);
  if (!state || location < 1 || location > 150) throw Error("Invalid treasure map");
  const common = {
    state,
    location,
    discoveredBy: text(m.subarray(1, 11)),
    clearedBy: text(m.subarray(11, 21)),
    following: !!(flags & 32),
    drops: required(m[22]),
  };
  if ((flags & 24) === 8 && id >= 2 && id <= 248)
    return { ...common, kind: "regular" as const, seed: value, quality: id, boss: 0, level: 0 };
  const level = required(m[24]);
  if ((flags & 24) === 16 && id >= 1 && id <= 13 && level >= 1 && level <= 99)
    return { ...common, kind: "legacy" as const, boss: id, level, turns: value, seed: null, quality: null };
  throw Error("Invalid map type");
}
export function following(hero: Hero) {
  for (let i = 0; i < count(hero); i++) if (required(record(hero, i)[0]) & 32) return i;
  return -1;
}
export function discard(hero: Hero, index: number) {
  const n = count(hero),
    bytes = hero.treasureMaps;
  if (required(record(hero, index)[0]) & 32) throw Error("Map in use");
  bytes.copyWithin(2 + 28 * index, 30 + 28 * index, 2 + 28 * n);
  bytes.fill(0, 2 + 28 * (n - 1));
  bytes[0] = n - 1;
  return { kind: "discarded" as const, index };
}
function append(hero: Hero, bytes: ArrayLike<number>) {
  const index = count(hero);
  if (index === 99) return { kind: "full" as const, pending: Array.from(bytes) };
  hero.treasureMaps.set(bytes, 2 + 28 * index);
  hero.treasureMaps[0] = index + 1;
  return { kind: "receivedMap" as const, index };
}
export function award(lib: Generation, hero: Hero, cycles: bigint, request: Reward, level?: number) {
  const { bytes, random } = lib.reward(protagonist(hero), cycles, request, level);
  return { ...append(hero, bytes), random };
}
// Trigger 178 packs map type and quality (or legacy boss) into one word.
// The optional fixed location replaces the location rolled by the generator.
export function awardQuestMap(lib: Generation, hero: Hero, cycles: bigint, args: number[]) {
  const packed = required(args[1]),
    id = packed & 255,
    value = required(args[2]) & 65535,
    location = (required(args[3]) >>> 16) & 255;
  const { bytes, random } = lib.reward(
    protagonist(hero),
    cycles,
    ((packed >>> 16) & 255) === 2
      ? { kind: "legacy", id, level: value & 255 }
      : { kind: "regular", quality: id, seed: value },
  );
  if (location) bytes[21] = location;
  return { ...append(hero, bytes), random };
}
// The server keeps this pending result across the discard prompt. The
// player's choice is the slot to discard, never the reward bytes.
export function replace(
  hero: Hero,
  full: Extract<ReturnType<typeof append>, { kind: "full" }>,
  index: number,
) {
  if (count(hero) !== 99 || full.pending.length !== 28) throw Error("No replacement pending");
  return [discard(hero, index), append(hero, full.pending)] as const;
}
export function share(from: Hero, index: number, to: Hero) {
  if (from === to || readMap(from, index).state !== "cleared") throw Error("Cannot share this map");
  const copy = record(from, index).slice();
  copy[0] = (required(copy[0]) & 0xd8) | 1;
  return append(to, copy);
}
export function bury(hero: Hero) {
  const index = following(hero);
  if (index >= 0) {
    const m = record(hero, index);
    m[0] = required(m[0]) & ~32;
  }
  return { kind: "buried" as const, index };
}
export function follow(hero: Hero, index: number) {
  const m = record(hero, index);
  if (required(m[0]) & 32) throw Error("Already following this map");
  bury(hero);
  hero.grottoResume.fill(0, 512);
  m[0] = required(m[0]) | 32;
  return { kind: "following" as const, index };
}
export function atEntrance(lib: Generation, hero: Hero, map: number, point: Point) {
  const index = following(hero);
  if (index < 0) return false;
  const e = lib.entrance(readMap(hero, index).location);
  return (
    map === e.map &&
    Math.abs(point.x - e.point.x) < 0x2666 &&
    Math.abs(point.y - e.point.y) < 0x1000 &&
    Math.abs(point.z - e.point.z) < 0x2666
  );
}
export function find(lib: Generation, hero: Hero, map: number, point: Point) {
  const index = following(hero);
  if (!atEntrance(lib, hero, map, point) || readMap(hero, index).state !== "undiscovered")
    throw Error("No hidden entrance here");
  const m = record(hero, index);
  if (!m[1]) m.set(protagonist(hero).nameGlyphs.subarray(0, 10), 1);
  m[0] = (required(m[0]) & ~7) | 2;
  return { kind: "found" as const, index };
}

type Owner = { id: string; name: string };
type Entry = {
  map: TreasureMap;
  found: string | null;
  fresh: string[];
  discoverer: Owner | null;
  clears: Owner[];
};
export type Registry = Record<string, Entry>;
export function register(registry: Registry, id: string, hero: Hero) {
  const name = text(protagonist(hero).nameGlyphs);
  if (!name) throw Error("Missing Hero name");
  const owner = { id, name };
  const firsts = new Map<string, { key: string; owner: Owner; discovery: boolean; clear: boolean }>();
  const maps = Array.from({ length: count(hero) }, (_, i) => readMap(hero, i));
  for (const map of maps) {
    const key = mapKey(map);
    registry[key] ??= { map, found: null, fresh: [], discoverer: null, clears: [] };
    const entry = registry[key];
    entry.found ??= map.discoveredBy;
    const discovery =
      map.kind === "regular" &&
      map.state !== "undiscovered" &&
      map.discoveredBy === name &&
      !entry.discoverer &&
      entry.fresh.includes(id);
    if (discovery) entry.discoverer = owner;
    const clear = map.state === "cleared" && !entry.clears.length;
    if (map.state === "cleared" && !entry.clears.some((c) => c.id === id)) entry.clears.push(owner);
    if (discovery || clear) {
      const first = firsts.get(key) ?? { key, owner, discovery: false, clear: false };
      first.discovery ||= discovery;
      first.clear ||= clear;
      firsts.set(key, first);
    }
  }
  // A copied namesake needs an earlier, unnamed copy in a previous save.
  for (const map of maps)
    if (!map.discoveredBy) {
      const entry = required(registry[mapKey(map)]);
      if (!entry.fresh.includes(id)) entry.fresh.push(id);
    }
  return [...firsts.values()];
}
