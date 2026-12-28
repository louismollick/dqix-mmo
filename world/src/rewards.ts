import type { Hero } from "./hero.ts";
import { required } from "./records.ts";

export type RewardData = { items: DataView; capacities: Int16Array };
function itemInfo(file: DataView, id: number) {
  for (let i = 0; i < file.getUint16(0, true); i++) {
    const at = 12 + 32 * i;
    if (file.getInt16(at + 24, true) !== id) continue;
    return {
      category: file.getUint8(at + 8) & 15,
      bag: !!(file.getUint8(at + 11) & 2),
      obtained: (file.getUint32(at + 12, true) >>> 12) & 2047,
    };
  }
  throw Error(`Missing item ${id}`);
}
function inventory(hero: Hero, category: number, capacities: Int16Array) {
  if (category === 9) return hero.importantBag;
  if (category > 7) return hero.bag;
  // The slot flattens the equipment categories in capacity order.
  const { ids, counts } = hero.equipmentBag;
  let start = 0;
  for (let i = 0; i < category; i++) start += required(capacities[i]);
  const end = start + required(capacities[category]);
  return { ids: ids.subarray(start, end), counts: counts.subarray(start, end) };
}
export function reward(hero: Hero, data: RewardData, id: number, count: number) {
  const info = itemInfo(data.items, id);
  const { ids, counts } = inventory(hero, info.category, data.capacities);
  let left = count;
  if (info.category === 8 && !info.bag) {
    for (let i = 0; i < hero.order.length && left; i++) {
      if (hero.party(i).npcKind) continue;
      const held = hero.held(i);
      for (let j = 0; j < held.length && left; j++)
        if (required(held[j]) < 0) {
          held[j] = id;
          left--;
        }
    }
  }
  const found = ids.indexOf(id);
  const slot = found < 0 ? ids.findIndex((n) => n < 0) : found;
  if (left && slot >= 0) {
    const before = required(counts[slot]);
    ids[slot] = id;
    counts[slot] = Math.min(99, before + left);
    left -= required(counts[slot]) - before;
  }
  // An existing stack counts as success even when full.
  const flag = 0xc76 + info.obtained;
  if (info.obtained && (left < count || found >= 0) && !hero.flags.has(flag)) {
    hero.flags.set(flag);
    if (info.category <= 7) {
      const records = hero.records;
      const v = new DataView(records.buffer, records.byteOffset);
      const word = v.getUint16(0x52, true);
      v.setUint16(0x52, (word & ~0x1ffc) | (Math.min(1500, ((word >>> 2) & 2047) + 1) << 2), true);
    } else if (info.category <= 9) hero.itemCount = Math.min(500, hero.itemCount + 1);
  }
  return count - left;
}
function remove(hero: Hero, id: number) {
  for (const [index, { ids, counts }] of [hero.bag, hero.equipmentBag, hero.importantBag].entries()) {
    const slot = ids.indexOf(id);
    if (slot < 0) continue;
    counts[slot] = Math.max(0, required(counts[slot]) - 1);
    if (!counts[slot]) {
      ids[slot] = -1;
      if (index !== 1) {
        let at = slot;
        for (let i = slot + 1; i < ids.length; i++) {
          if (!counts[i]) continue;
          ids[at] = required(ids[i]);
          counts[at++] = required(counts[i]);
          ids[i] = -1;
          counts[i] = 0;
        }
      }
    }
    return true;
  }
  for (let i = 0; i < hero.order.length; i++) {
    const held = hero.held(i),
      slot = held.indexOf(id);
    if (slot < 0) continue;
    held.copyWithin(slot, slot + 1);
    held[held.length - 1] = -1;
    return true;
  }
  return false;
}
export function surrender(hero: Hero, id: number, count: number) {
  let removed = 0;
  while (removed < count && remove(hero, id)) removed++;
  for (let i = 0; i < hero.order.length && removed < count; i++) {
    const eq = hero.party(i).equipment,
      index = eq.indexOf(id);
    if (index < 0) continue;
    eq[index] = -1;
    removed++;
  }
  return removed;
}
