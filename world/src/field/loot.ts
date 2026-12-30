import type { Rom } from "@dqix/rom/rom";
import type { Point } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import { giveItem, type Items } from "../items.ts";
import { archive, commands } from "./archive.ts";

export type LootRandom = { seed: number };
// Containers, gathering, NPCs and roaming monsters share the C library generator.
export function draw(random: LootRandom) {
  random.seed = (Math.imul(random.seed, 0x41c64e6d) + 0x3039) >>> 0;
  return (random.seed >>> 16) & 0x7fff;
}

const kinds = ["chest", "pot", "barrel", "cupboard", "blue"] as const;
type Outcome = { type: number; value: number };
export type Container = {
  kind: (typeof kinds)[number];
  id: number;
  lock: number;
  point: Point;
  orientation: number;
  loot: Outcome;
};
type Distribution = Map<number, (Outcome & { weight: number })[]>;
export function distribution(data: Uint8Array) {
  const ranks: Distribution = new Map();
  for (const row of commands(data)) {
    if (row.op !== 105) continue;
    const packed = row.number(0),
      rank = (packed >>> 26) & 31;
    const outcomes = ranks.get(rank) ?? [];
    if (outcomes.length < 32)
      outcomes.push({ type: (packed >>> 23) & 7, value: (packed >>> 7) & 65535, weight: packed & 127 });
    ranks.set(rank, outcomes);
  }
  return ranks;
}
export function sample(ranks: Distribution, rank: number, random: LootRandom): Outcome {
  const outcomes = ranks.get(rank);
  if (outcomes) {
    // func_02032370 uses division on (rand() - 1), including a zero draw.
    let roll = Math.trunc(100 * ((draw(random) - 1) / 32767));
    for (const { weight, type, value } of outcomes) {
      roll -= weight;
      if (roll < 0) return { type: type & 3, value };
    }
  }
  return { type: 0, value: 0 };
}

export function treasure(rom: Rom) {
  const files = archive(rom, "data/scenario/treasure.nsarc");
  const table = (name: string) => {
    const file = files.find((f) => f.name === name);
    if (!file) throw Error(`Missing loot distribution ${name}`);
    return distribution(file.read());
  };
  const maps = new Map<string, Container[]>();
  for (const f of files) {
    if (f.name.startsWith("rand")) continue;
    const containers: Container[] = [];
    for (const row of commands(f.read())) {
      if (row.op !== 103) continue;
      const packed = row.number(0),
        flags = row.number(1),
        kind = kinds[(flags >>> 4) & 7];
      if (!kind) throw Error(`Unknown container in ${f.name}`);
      containers.push({
        kind,
        id: packed >>> 16,
        lock: flags & 3,
        point: kind === "cupboard" ? { x: 0, y: 0, z: 0 } : row.point(2),
        // Cupboards reference a feature by ID in the chest yaw field.
        orientation:
          kind === "cupboard" ? row.number(2) : kind === "chest" || kind === "blue" ? row.fixed(5) : 0,
        loot: { type: (flags >>> 2) & 3, value: packed & 65535 },
      });
    }
    maps.set(f.name.slice(0, -4), containers);
  }
  return { maps, blue: table("randTBox.bin"), other: table("randTTT.bin") };
}
export function containers(tables: ReturnType<typeof treasure>, name: string, random: LootRandom) {
  const result = structuredClone(tables.maps.get(name) ?? []);
  // Roll the whole room on entry, including previously looted containers.
  for (const c of result) if (c.kind === "blue") c.loot = sample(tables.blue, c.loot.value, random);
  for (const c of result)
    if (c.kind !== "chest" && c.kind !== "blue") c.loot = sample(tables.other, c.loot.value, random);
  return result;
}

export function keyLevel(hero: Hero) {
  const { ids, counts } = hero.importantBag;
  for (let level = 3; level > 0; level--) {
    const i = ids.indexOf(0x5619 + level);
    if (i >= 0 && counts[i]) return level;
  }
  return 0;
}
export const lootFlag = (c: Container) => c.id + (c.kind === "chest" ? 0x212 : 0x79e);
export function looted(hero: Hero, c: Container) {
  return hero.flags.has(lootFlag(c));
}

// A visiting player can lift a blue lid on the host's map without
// spending the host's personal reward. The lid resets on re-entry.
export function closed(hero: Hero, c: Container, lids?: number[]) {
  return !looted(hero, c) && !(c.kind === "blue" && lids?.includes(c.id));
}

// AddItem checks held space in party order for consumables without the bag bit.
export function receive(hero: Hero, items: Items, id: number) {
  const item = items.get(id);
  if (!item) throw Error("Unknown field item");
  if (item.category === 8 && !(item.flags & (1 << 25))) {
    for (const [index, member] of hero.order.entries())
      if (!hero.party(index).npcKind && hero.held(index).some((slot) => slot <= 0))
        return giveItem(hero, item, 1, member);
  }
  return giveItem(hero, item, 1);
}

export function collect(hero: Hero, c: Container, items: Items) {
  if (looted(hero, c)) return [{ kind: "searched" as const, id: c.id }];
  if (c.lock > keyLevel(hero)) return [{ kind: "locked" as const, id: c.id, level: c.lock }];
  const { type, value } = c.loot;
  const opened = { kind: "opened" as const, id: c.id, container: c.kind };
  let events: (
    | ReturnType<typeof receive>[number]
    | { kind: "gold"; amount: number }
    | { kind: "ambush"; monster: number }
    | { kind: "empty" }
  )[];
  if (type === 1) {
    const before = hero.gold;
    hero.gold = Math.min(9999999, hero.gold + value);
    events = [{ kind: "gold" as const, amount: hero.gold - before }];
  } else if (type === 2) events = receive(hero, items, value);
  else if (type === 3) events = [{ kind: "ambush" as const, monster: value }];
  else events = [{ kind: "empty" as const }];
  hero.flags.set(lootFlag(c));
  return [opened, ...events];
}
