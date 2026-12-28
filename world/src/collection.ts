import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { Bits, type Hero } from "./hero.ts";
import type { Items } from "./items.ts";
import { rows } from "./tables.ts";

export function readAccolades(rom: Rom, language = 0) {
  const bytes = unfold(rom.file("data/bin/ttldata.gp2"))[language]?.()[0];
  if (!bytes) throw Error("Missing accolade catalogue");
  const result = new Map<number, { male: number; female: number; category: number; plate: number }>();
  for (const { op, arg } of rows(bytes))
    if (op === 103) result.set(arg(0), { male: arg(1), female: arg(2), category: arg(3), plate: arg(4) });
  return result;
}
type Accolades = ReturnType<typeof readAccolades>;
export function earned(h: Hero) {
  return new Bits(h.records.subarray(0, 0x3c));
}
export function obtained(h: Hero, items: Items) {
  const wardrobe: number[] = [],
    inventory: number[] = [];
  for (const item of items.values()) {
    if (!item.obtained || !h.flags.has(0xc76 + item.obtained)) continue;
    if (item.category < 8) wardrobe.push(item.id);
    else if (item.category <= 9) inventory.push(item.id);
  }
  return { wardrobe, inventory };
}

type Entry = { defeats: number; complete: boolean; first: number; second: number };
function offset(h: Hero, id: number) {
  if (!Number.isInteger(id) || id < 1 || id > h.monsters.length / 4) throw RangeError("Monster list index");
  return (id - 1) * 4;
}
export function monster(h: Hero, id: number): Entry {
  const word = view(h.monsters).getUint32(offset(h, id), true);
  return {
    defeats: word & 1023,
    complete: !!(word & 1024),
    first: (word >>> 11) & 127,
    second: (word >>> 18) & 127,
  };
}
function addRecord(h: Hero, at: number, delta: number) {
  const data = view(h.records),
    word = data.getUint16(at, true);
  data.setUint16(at, (word & ~511) | Math.min(500, (word & 511) + delta), true);
}
// List IDs start at one. Multiple defeats of the same species only
// advance the discovery counter on the first zero-to-positive transition.
export function setMonster(h: Hero, id: number, entry: Entry) {
  const data = view(h.monsters),
    at = offset(h, id),
    old = data.getUint32(at, true);
  for (const [n, max] of [
    [entry.defeats, 1023],
    [entry.first, 127],
    [entry.second, 127],
  ] as const)
    if (!Number.isInteger(n) || n < 0 || n > max) throw RangeError("Monster list count");
  const first = !(old & 1023) && !!entry.defeats;
  const word =
    (old & 0xfe000000) | entry.defeats | (+entry.complete << 10) | (entry.first << 11) | (entry.second << 18);
  data.setUint32(at, word, true);
  if (first) addRecord(h, 0x50, 1);
  return { kind: "monster" as const, id, discovered: first, ...entry };
}
export function award(h: Hero, table: Accolades, ids: number[]) {
  const flags = earned(h),
    events = [];
  for (const id of ids) {
    if (!table.has(id) || id <= 0 || flags.has(id)) continue;
    const first = (view(h.records).getUint16(0x4c, true) & 511) === 0;
    flags.set(id);
    addRecord(h, 0x4c, 1);
    events.push({ kind: "accolade" as const, id, first });
  }
  return events;
}
export function chooseTitle(h: Hero, table: Accolades, id: number) {
  if (!table.has(id) || !earned(h).has(id)) return { kind: "refused" as const, reason: "title" as const };
  h.title = id;
  h.profile[3] = ((h.profile[3] ?? 0) & ~64) | 32;
  return { kind: "title" as const, id };
}
