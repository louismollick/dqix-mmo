import { readProgram } from "@dqix/rom/program";
import { latin1, type Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Point } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import type { Items } from "../items.ts";
import { type FieldRandom, next } from "../random.ts";
import { archive, type Command, commands } from "./archive.ts";
import { draw, type LootRandom, receive } from "./loot.ts";

type Settings = { period: number; minimum: number; capacity: number };
type Spot = Settings & { id: number; item: number; condition: number; points: Point[] };
type Gather = ReturnType<typeof gathering>;
function settings(row: Command, i: number): Settings {
  return { period: Math.trunc(row.number(i) / 30), minimum: row.number(i + 1), capacity: row.number(i + 2) };
}

export function gathering(rom: Rom, set: number, modules = readProgram(rom)) {
  if (!Number.isInteger(set) || set < 0 || set > 7) throw RangeError("spot set");
  const files = archive(rom, "data/scenario/flditem.pac");
  const bias = files.find((f) => f.name === "fldbias.bin");
  const main = modules.find((m) => m.name === "main");
  const special = unfold(rom.file("data/bin/izmitm.bin"))[0]?.()[0];
  if (!bias || !main || !special) throw Error("Missing gathering data");
  const offset = 0x20f12b8 - main.base;
  const fountain = latin1(main.bytes.subarray(offset, offset + 6));
  const options = new Map<number, Settings>();
  for (const row of commands(bias.read()))
    if (row.op === 103) options.set(row.number(0), settings(row, 1 + 3 * set));
  const maps = new Map<string, Spot[]>();
  for (const file of files) {
    if (!file.name.endsWith("flditem.bin")) continue;
    const spots: Spot[] = [];
    for (const row of commands(file.read())) {
      if (row.op !== 102) continue;
      const rank = row.number(4),
        config = rank === 8 ? settings(row, 5) : options.get(rank);
      if (!config) throw Error("Unknown gathering rank");
      spots.push({
        ...config,
        id: row.number(0),
        item: row.number(1),
        condition: row.number(2),
        points: Array.from({ length: 8 }, (_, i) => row.point(8 + 3 * i)),
      });
    }
    maps.set(file.name.slice(0, 3), spots);
  }
  const specialSpots: Spot[] = [];
  let prizes: number[] = [];
  for (const row of commands(special)) {
    if (row.op === 102)
      specialSpots.push({
        id: row.number(0),
        item: 0,
        condition: 1,
        period: 2,
        minimum: 1,
        capacity: 1,
        points: Array.from({ length: 7 }, (_, i) => row.point(1 + 3 * i)),
      });
    if (row.op === 104 && row.number(0) === set)
      prizes = Array.from({ length: 16 }, (_, i) => row.number(i + 1));
  }
  maps.set(fountain, specialSpots);
  return { set, maps, prizes, fountain };
}

const active = (word: number) => (word >>> 17) & 255;
const period = (word: number) => (word >>> 25) & 15;
const countdown = (word: number, time: number) => (word & ~511) | (time & 511);
const populated = (word: number, mask: number) => (word & ~(255 << 17)) | ((mask & 255) << 17);

export function initSpots(hero: Hero, data: Gather) {
  if (hero.spotSet === 8) {
    hero.spotSet = data.set;
    for (const spots of data.maps.values())
      for (const s of spots) {
        hero.spots[s.id] =
          0x80000000 | (s.condition << 29) | (s.period << 25) | (s.minimum << 13) | (s.capacity << 9);
      }
  } else {
    if (hero.spotSet !== data.set) throw Error("Wrong gathering set");
    // Reloading a world clears existing sparkles and gives them a shorter first wait.
    const words = hero.spots;
    for (const [id, word] of words.entries())
      if (word >>> 31 && active(word)) words[id] = countdown(populated(word, 0), period(word) * 3);
  }
}
export type GatherClock = { index: number; seconds: number };
const f = Math.fround;
// UpdateFieldItemSpots visits one record per frame during each minute's pass.
export function tickSpots(
  hero: Hero,
  clock: GatherClock,
  random: LootRandom,
  elapsedMs: number,
  guests: number,
) {
  clock.seconds = f(clock.seconds + f(elapsedMs / 1000));
  if (clock.seconds < 60 && !clock.index) return;
  if (clock.seconds >= 60) clock.seconds = 0;
  const id = clock.index;
  clock.index = (id + 1) % 100;
  const words = hero.spots,
    word = words[id] ?? 0,
    condition = (word >>> 29) & 3;
  if (
    !(word >>> 31) ||
    (condition === 2 && !hero.flags.has(1944)) ||
    (condition === 3 && !hero.flags.has(1942))
  )
    return;
  const capacity = (word >>> 9) & 15,
    minimum = (word >>> 13) & 15;
  if (!capacity || capacity > 8 || minimum > capacity) throw Error("Invalid gathering spot");
  let time = word & 511,
    mask = active(word),
    count = 0;
  for (let bits = mask; bits; bits >>>= 1) count += bits & 1;
  if (time === 0) {
    let add =
      count === 0
        ? Math.max(minimum, draw(random) % (capacity + 1))
        : count < capacity
          ? draw(random) % (capacity - count + 1)
          : 0;
    if (id < 98) {
      count += add;
      let pos = draw(random) % capacity;
      for (let i = 0; i < capacity && add; i++) {
        if (!(mask & (1 << pos))) {
          mask |= 1 << pos;
          add--;
        }
        pos = (pos + 1) % capacity;
      }
    } else if (id === 98) {
      const total = Math.min(14, 4 + Math.trunc(guests / 100));
      mask |= (1 << Math.min(7, total)) - 1;
      if (total > 7) words[99] = (words[99] ?? 0) | (((1 << (total - 7)) - 1) << 17);
    }
    time = period(word) * 30;
  }
  if (count !== capacity || id >= 98) time--;
  words[id] = countdown(populated(word, mask), time);
}

export function markers(hero: Hero, data: Gather, map: string) {
  const visible: { spot: number; position: number; point: Point }[] = [];
  for (const s of data.maps.get(map) ?? []) {
    const mask = active(hero.spots[s.id] ?? 0);
    for (const [position, point] of s.points.entries())
      if (mask & (1 << position)) visible.push({ spot: s.id, position, point });
  }
  return visible;
}

export function nearby(hero: Hero, data: Gather, map: string, at: Point) {
  return markers(hero, data, map).find(
    ({ point }) => Math.abs(at.x - point.x) < 2867 && Math.abs(at.z - point.z) < 2867,
  );
}
export function gather(hero: Hero, data: Gather, map: string, at: Point, random: FieldRandom, items: Items) {
  const marker = nearby(hero, data, map, at);
  if (!marker) return [];
  const { spot, position } = marker;
  const s = data.maps.get(map)?.find((s) => s.id === spot);
  if (!s) throw Error("Unknown gathering spot");
  const word = hero.spots[spot] ?? 0;
  hero.spots[spot] = countdown(word & ~(1 << (17 + position)), period(word) * 30);
  hero.flags.set(spot + 0xc12);
  const max = hero.story.chapter >= 19 ? 16 : 8;
  const item = spot < 98 ? s.item : data.prizes[Math.min(max - 1, Math.trunc(f(next(random) * max)))];
  if (item === undefined) throw Error("Missing fountain reward");
  return [{ kind: "gathered" as const, spot, position, item }, ...receive(hero, items, item)];
}
