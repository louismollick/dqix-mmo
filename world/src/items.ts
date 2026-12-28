import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Hero, Member } from "./hero.ts";

export type Item = {
  id: number;
  category: number;
  flags: number;
  model: number;
  obtained: number;
  price: number;
  sale: number;
  gear?: {
    start: number;
    end: number;
    slot: number;
    position: number;
    vocations: number;
    skill: number | undefined;
    data: DataView;
  };
};
type StoredItem = Pick<Item, "id" | "category" | "obtained" | "gear">;
export type Items = ReadonlyMap<number, Item>;
export type Delivery<K extends "received" | "lost" = "received" | "lost"> = {
  kind: K;
  item: number;
  count: number;
  recipient: number | "bag";
};
type GiveEvent = Delivery<"received"> | { kind: "refused"; reason: "choice" | "full" | "member" };
export type ItemEvent = GiveEvent | Delivery<"lost"> | { kind: "refused"; reason: "missing" };

export function itemFile(rom: Rom) {
  const bytes = unfold(rom.file("data/prm/itemdt.gp2"))[0]?.()[0];
  if (!bytes) throw Error("Missing item table");
  return view(bytes);
}
export function itemRow(data: DataView, i: number) {
  const row = 12 + i * 32;
  const flags = data.getUint32(row + 8, true);
  const sale = data.getUint16(row + 26, true),
    code = data.getUint16(row + 28, true);
  // GetItemBuyPrice_020de194 uses five indirect price functions.
  const price = [sale * 2, sale * 2 + 1, sale * 2 - 1, sale * 10, sale * 100][0xffff - code] ?? code;
  return {
    id: data.getInt16(row + 24, true),
    category: flags & 15,
    flags,
    model: data.getUint32(row + 16, true),
    obtained: (data.getUint32(row + 12, true) >>> 12) & 2047,
    price,
    sale,
  };
}

export function readItems(rom: Rom, modules = readProgram(rom)): Items {
  const main = modules.find((m) => m.name === "main"),
    overlay = modules.find((m) => m.name === "ov005");
  if (!main || !overlay) throw Error("Missing equipment tables");
  const table = view(main.bytes),
    out = new Map<number, Item>();
  const data = itemFile(rom),
    n = data.getUint16(0, true);
  // The overlay lists menu positions, not inventory categories.
  const order = overlay.bytes.subarray(0x0215cd30 - overlay.base, 0x0215cd38 - overlay.base);
  let start = 0;
  const bags = Array.from({ length: 8 }, (_, category) => {
    const end = start + table.getUint16(0x020e8a14 - main.base + 2 * category, true);
    const position = order.indexOf(category);
    const slot = position < 0 ? undefined : overlay.bytes[0x0215cc0c - overlay.base + position];
    if (slot === undefined || slot >= 10) throw Error("Invalid equipment slot");
    const bag = { start, end, slot, position };
    start = end;
    return bag;
  });
  if (start !== 1008) throw Error("Invalid wardrobe capacity");
  const skills = new Map<number, number>();
  for (let at = 0x020ee710 - main.base; table.getUint16(at, true) !== 0xffff; at += 4)
    skills.set(table.getUint8(at + 2), table.getUint16(at, true));
  const allowed = new Map<number, number>();
  for (let job = 1; job <= 12; job++)
    for (let j = 0; j < 4; j++) {
      const skill = table.getUint8(0x020ee748 - main.base + 5 * job + j);
      if (skill && skill <= 14) {
        const type = table.getUint8(0x020ee700 - main.base + skill);
        allowed.set(type, (allowed.get(type) ?? 0) | (1 << (job - 1)));
      }
    }
  for (let i = 0; i < n; i++) {
    const item: Item = itemRow(data, i);
    const bag = bags[item.category],
      index = data.getInt32(12 + i * 32, true);
    if (bag && index >= 0) {
      const gear = new DataView(data.buffer, data.byteOffset + 12 + (n + index) * 32, 32);
      const type = (gear.getUint32(0, true) >>> 7) & 15;
      const vocations = item.category < 2 ? (allowed.get(type) ?? 0) : gear.getUint16(4, true) & 4095;
      item.gear = { ...bag, vocations, skill: skills.get(type), data: gear };
    }
    out.set(item.id, item);
  }
  return out;
}

// GetEquipRestrictions_020dd4c4 returns all failed tests together. The
// starting vocation bypasses them. The award changes only the sex check.
export function restrictions(member: Member, id: number, item: Item) {
  if (!member.vocation) return 0;
  const gear = item.gear;
  if (!gear) return 8;
  const a = gear.data.getUint32(0, true),
    b = gear.data.getUint32(4, true);
  let mask = id !== 0 && a & (1 << 29) ? 0x100 : 0;
  if (!(gear.vocations & (1 << (member.vocation - 1)))) {
    if (item.category >= 2) mask |= 2;
    else if (gear.skill === undefined || !member.skills.has(gear.skill)) mask |= 1;
  }
  if (a >>> 30 > (member.revocations[member.vocation] ?? 0)) mask |= 16;
  if (member.equipment[9] !== 0x4680 || b & (1 << 29)) {
    if (!(b & (1 << (27 + member.sex)))) mask |= 128;
  }
  return mask;
}

export function storage(h: Hero, item: StoredItem) {
  if (item.category === 8) return h.bag;
  if (item.category === 9) return h.importantBag;
  if (!item.gear) throw Error("Item cannot be stored");
  const { start, end } = item.gear;
  const { ids, counts } = h.equipmentBag;
  return { ids: ids.subarray(start, end), counts: counts.subarray(start, end) };
}
export function itemCount(h: Hero, item: StoredItem, includeHeld = false) {
  const { ids, counts } = storage(h, item);
  let n = counts[ids.indexOf(item.id)] ?? 0;
  if (includeHeld && item.category === 8)
    for (const i of h.order.keys()) for (const held of h.held(i)) if (held === item.id) n++;
  return n;
}
export function recordObtained(hero: Hero, item: Pick<Item, "category" | "obtained">) {
  const flag = 0xc76 + item.obtained;
  if (!item.obtained || hero.flags.has(flag)) return;
  hero.flags.set(flag);
  if (item.category < 8) hero.wardrobeCount = Math.min(1500, hero.wardrobeCount + 1);
  else if (item.category <= 9) hero.itemCount = Math.min(500, hero.itemCount + 1);
}

export function addStack(h: Hero, item: StoredItem, count: number) {
  if (!Number.isSafeInteger(count) || count <= 0) return 0;
  const { ids, counts } = storage(h, item);
  const found = ids.indexOf(item.id),
    i = found < 0 ? ids.findIndex((id) => id < 0) : found;
  if (i < 0) return 0;
  const before = found < 0 ? 0 : (counts[i] ?? 0);
  const added = Math.min(count, 99 - before);
  if (added > 0) {
    ids[i] = item.id;
    counts[i] = before + added;
  }
  return added;
}

export function giveItem(
  h: Hero,
  item: StoredItem,
  count: number,
  recipient: number | "bag" = "bag",
  overflow = false,
): GiveEvent[] {
  if (item.category > 9 || !Number.isInteger(count) || count <= 0)
    return [{ kind: "refused", reason: "choice" }];
  const events: GiveEvent[] = [];
  let left = count;
  function fill(i: number, id: number) {
    const held = h.held(i),
      before = left;
    for (let j = 0; j < held.length && left; j++)
      if ((held[j] ?? 0) <= 0) {
        held[j] = item.id;
        left--;
      }
    if (left !== before)
      events.push({ kind: "received", item: item.id, count: before - left, recipient: id });
  }
  if (recipient !== "bag") {
    const i = h.order.indexOf(recipient);
    if (i < 0 || h.party(i).npcKind) return [{ kind: "refused", reason: "member" }];
    if (item.category === 8) fill(i, recipient);
  }
  if (left) {
    const n = addStack(h, item, left);
    if (n) events.push({ kind: "received", item: item.id, count: n, recipient: "bag" });
    left -= n;
  }
  if (left && overflow && item.category === 8)
    for (const [i, id] of h.order.entries()) if (left && !h.party(i).npcKind) fill(i, id);
  if (!events.length) return [{ kind: "refused", reason: "full" }];
  recordObtained(h, item);
  return events;
}

// Removal compacts ordinary and important bags from the emptied cell.
// Equipment retains the hole until the player explicitly sorts that category.
export function removeStack(h: Hero, item: StoredItem, count: number) {
  if (!Number.isSafeInteger(count) || count <= 0) return 0;
  const { ids, counts } = storage(h, item),
    i = ids.indexOf(item.id);
  if (i < 0) return 0;
  const before = counts[i] ?? 0,
    n = Math.min(count, before);
  counts[i] = before - n;
  if (!counts[i]) {
    ids[i] = -1;
    if (!item.gear) {
      let dest = i;
      for (let j = i + 1; j < ids.length; j++)
        if (counts[j]) {
          ids[dest] = ids[j] ?? -1;
          counts[dest++] = counts[j] ?? 0;
          ids[j] = -1;
          counts[j] = 0;
        }
    }
  }
  return n;
}
export function removeHeld(held: Int16Array, index: number) {
  held.copyWithin(index, index + 1);
  held[held.length - 1] = -1;
}
export function takeItem(h: Hero, item: StoredItem, count: number, includeHeld = false): ItemEvent[] {
  if (item.category > 9 || !Number.isInteger(count) || count <= 0)
    return [{ kind: "refused", reason: "choice" }];
  if (itemCount(h, item, includeHeld) < count) return [{ kind: "refused", reason: "missing" }];
  const events: ItemEvent[] = [];
  const bag = removeStack(h, item, count);
  if (bag) events.push({ kind: "lost", item: item.id, count: bag, recipient: "bag" });
  let left = count - bag;
  for (const [i, id] of h.order.entries()) {
    if (!left) break;
    const held = h.held(i),
      before = left;
    while (left && held.includes(item.id)) {
      removeHeld(held, held.indexOf(item.id));
      left--;
    }
    if (before !== left) events.push({ kind: "lost", item: item.id, count: before - left, recipient: id });
  }
  return events;
}
