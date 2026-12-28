import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import {
  type InventoryAction,
  type MenuAction,
  type MenuRefusal,
  type Slot,
  slots,
  tactics,
} from "@dqix/wire/menu";
import type { Hero } from "./hero.ts";
import {
  addStack,
  type Item,
  type Items,
  itemCount,
  removeHeld,
  removeStack,
  restrictions,
  storage,
} from "./items.ts";
import { type HeroRules, refreshStats } from "./stats.ts";

type GearAction = Extract<MenuAction, { kind: "equip" | "unequip" }>;
type Arrange = Extract<MenuAction, { kind: "moveGear" | "discardGear" | "sortGear" | "sortBag" }>;
type Action =
  | InventoryAction
  | GearAction
  | Arrange
  | Extract<MenuAction, { kind: "setLineup" | "setTactics" }>;
export type InventoryEvent =
  | { kind: "refused"; reason: MenuRefusal }
  | { kind: "moved"; item: number; count: number; from: number | "bag"; to: number | "bag" | null }
  | { kind: "equipped"; member: number; slot: Slot; item: number | null; previous: number | null }
  | { kind: "arranged"; action: Arrange }
  | Extract<Action, { kind: "setLineup" | "setTactics" }>;
const refuse = (reason: MenuRefusal): InventoryEvent[] => [{ kind: "refused", reason }];
export function owner(h: Hero, id: number) {
  const i = h.order.indexOf(id);
  return i < 0 || h.party(i).npcKind ? undefined : { member: h.party(i), held: h.held(i) };
}
export function room(h: Hero, item: Item) {
  const { ids, counts } = storage(h, item),
    i = ids.indexOf(item.id);
  return i < 0 ? (ids.some((id) => id < 0) ? 99 : 0) : 99 - (counts[i] ?? 0);
}

function organise(h: Hero, items: Items, member: number | "all"): InventoryEvent[] {
  const events: InventoryEvent[] = [];
  const moves = [];
  const counts = new Map<number, number>();
  let free = h.bag.ids.filter((id) => id < 0).length;
  let selected = 0;
  for (const id of h.order) {
    if (member !== "all" && id !== member) continue;
    const actor = owner(h, id);
    if (!actor) continue;
    selected++;
    for (const [index, n] of actor.held.entries()) {
      if (n <= 0) continue;
      const item = items.get(n);
      if (item?.category !== 8) return refuse("choice");
      if (item.flags & (1 << 20)) continue;
      const have = counts.get(n) ?? itemCount(h, item);
      if (have >= 99 || (!have && --free < 0)) return refuse("full");
      counts.set(n, have + 1);
      moves.push({ id, item, held: actor.held, index });
    }
  }
  if (!selected) return refuse("member");
  for (const { item, id, held, index } of moves) {
    addStack(h, item, 1);
    held[index] = -1;
    events.push({ kind: "moved", item: item.id, count: 1, from: id, to: "bag" });
  }
  for (const held of new Set(moves.map((m) => m.held))) {
    const keep = held.filter((n) => n > 0);
    held.fill(-1);
    held.set(keep);
  }
  return events;
}
function transfer(
  h: Hero,
  items: Items,
  a: Exclude<InventoryAction, { kind: "organise" }>,
): InventoryEvent[] {
  const { from } = a,
    item = items.get(from.item);
  if (item?.category !== 8) return refuse("choice");
  const source = from.member === "bag" ? undefined : owner(h, from.member)?.held;
  if (from.member === "bag" ? !itemCount(h, item) : source?.[from.index] !== from.item)
    return refuse("choice");
  const index = from.member === "bag" ? 0 : from.index;
  const to = a.kind === "discard" ? null : a.to;
  const moved = (count: number, target: number | "bag" | null): InventoryEvent => ({
    kind: "moved",
    item: item.id,
    count,
    from: from.member,
    to: target,
  });
  const remove = () => (source ? removeHeld(source, index) : removeStack(h, item, 1));
  if (to === null) {
    if (!((item.flags >>> 14) & 3)) return refuse("protected");
    remove();
    return [moved(1, null)];
  }
  if (to === "bag") {
    if (source && !room(h, item)) return refuse("full");
    const count = source ? 1 : itemCount(h, item);
    if (source) removeHeld(source, index);
    else removeStack(h, item, count);
    addStack(h, item, count);
    return [moved(count, "bag")];
  }
  const target = owner(h, to.member)?.held;
  if (!target) return refuse("member");
  const old = target[to.index];
  if (old === undefined || (old > 0 ? old : null) !== to.item) return refuse("choice");
  if (from.member === to.member && index === to.index) return refuse("unchanged");
  if (old > 0) {
    const swapped = items.get(old);
    if (swapped?.category !== 8) return refuse("choice");
    if (source) source[index] = old;
    else {
      if (old !== from.item && !room(h, swapped) && (itemCount(h, item) > 1 || itemCount(h, swapped)))
        return refuse("full");
      removeStack(h, item, 1);
      addStack(h, swapped, 1);
    }
    target[to.index] = item.id;
    return [moved(1, to.member), { kind: "moved", item: old, count: 1, from: to.member, to: from.member }];
  }
  remove();
  target[target.findIndex((id) => id < 0)] = item.id;
  return [moved(1, to.member)];
}

export function readSort(rom: Rom, language: number) {
  const index = [3, 2, 0, 4, 1][language - 1];
  const file = unfold(rom.file("data/prm/itemsort.gp2"))[index ?? 3]?.()[0];
  if (!file) throw Error("Missing sort order");
  const data = view(file),
    result = new Map<number, { name: number; type: number }>();
  for (let at = 48; at + 20 <= data.getUint32(4, true); at += 28) {
    const rank = (n: number) => data.getUint16(at + n, true) * 65536 - at;
    result.set(data.getUint16(at, true), { name: rank(8), type: rank(4) });
  }
  return result;
}
type Sort = ReturnType<typeof readSort>;

function arrange(h: Hero, rules: HeroRules, a: Arrange, order?: Sort): InventoryEvent[] {
  const { items } = rules;
  const sample = a.kind === "sortBag" ? undefined : rules.wardrobe[slots.indexOf(a.slot)];
  if (a.kind !== "sortBag" && !sample) return refuse("choice");
  const { ids, counts } = sample ? storage(h, sample) : h.bag;
  if (a.kind === "moveGear" || a.kind === "discardGear") {
    const from = ids.indexOf(a.item),
      item = items.get(a.item);
    if (!item || from < 0) return refuse("choice");
    if (a.kind === "discardGear") {
      if (![1, 2].includes((item.flags >>> 14) & 3)) return refuse("protected");
      removeStack(h, item, 1);
    } else {
      const dest = ids[a.cell];
      if (dest === undefined || a.cell === from || a.to !== (dest > 0 ? dest : null)) return refuse("choice");
      ids[from] = dest;
      ids[a.cell] = a.item;
      const count = counts[from] ?? 0;
      counts[from] = counts[a.cell] ?? 0;
      counts[a.cell] = count;
    }
  } else {
    const member = a.kind === "sortGear" ? owner(h, a.member)?.member : undefined;
    if (a.kind === "sortGear" && !member) return refuse("member");
    if (!order && a.by !== "equippable") throw Error("Sorting needs the language's item order");
    const list = [];
    for (const [i, id] of ids.entries())
      if (id > 0) {
        const item = items.get(id);
        if (!item) return refuse("choice");
        const rank =
          a.by === "equippable" && member && a.kind === "sortGear"
            ? Number(!!restrictions(member, a.member, item))
            : a.by === "equippable"
              ? Infinity
              : (order?.get(id)?.[a.by] ?? Infinity);
        list.push({ id, count: counts[i] ?? 0, rank });
      }
    list.sort((a, b) => a.rank - b.rank);
    ids.fill(-1);
    counts.fill(0);
    for (const [i, s] of list.entries()) {
      ids[i] = s.id;
      counts[i] = s.count;
    }
  }
  return [{ kind: "arranged", action: a }];
}

export function inventory(h: Hero, rules: HeroRules, a: Action, order?: Sort): InventoryEvent[] {
  switch (a.kind) {
    case "organise":
      return organise(h, rules.items, a.member);
    case "discard":
    case "transfer":
      return transfer(h, rules.items, a);
    case "moveGear":
    case "discardGear":
    case "sortBag":
    case "sortGear":
      return arrange(h, rules, a, order);
    case "equip":
    case "unequip":
      return equip(h, rules, a);
    case "setLineup":
    case "setTactics": {
      const m = owner(h, a.member)?.member;
      if (!m) return refuse("member");
      if (a.kind === "setLineup") {
        if (m.backRow === (a.row === "back")) return refuse("unchanged");
        m.backRow = a.row === "back";
      } else {
        if (!a.member) return refuse("hero");
        if (!tactics.includes(a.tactic)) return refuse("choice");
        if (m.tactic === a.tactic) return refuse("unchanged");
        m.tactic = a.tactic;
      }
      return [a];
    }
  }
}

function equip(h: Hero, rules: HeroRules, a: GearAction): InventoryEvent[] {
  const m = owner(h, a.member)?.member;
  if (!m) return refuse("member");
  const category = slots.indexOf(a.slot),
    items = rules.items;
  const next = a.kind === "equip" ? items.get(a.item) : undefined;
  if (a.kind === "equip" && (!next?.gear || next.category !== category || !itemCount(h, next)))
    return refuse("choice");
  const slot = rules.wardrobe[category]?.gear?.slot;
  if (slot === undefined) return refuse("choice");
  const old = items.get(m.equipment[slot] ?? -1);
  if (next) {
    const mask = restrictions(m, a.member, next);
    if (mask & 256) return refuse("heroOnly");
    if (mask & 128) return refuse("gender");
    if (mask & 16) return refuse("revocations");
    if (mask & 2) return refuse("vocation");
    if (mask & 1) return refuse("skill");
    if (mask) return refuse("choice");
  }
  if (old && old.flags & (1 << 18)) return refuse("cursed");
  if (old === next) return refuse("unchanged");
  const exchange = next && old && itemCount(h, next) === 1 && !itemCount(h, old);
  if (old && !room(h, old) && !exchange) return refuse("full");

  // Losing the award removes incompatible pieces. Check every return
  // before changing anything, in the same order as the equipment menu.
  const forced: Item[] = [];
  if (old?.id === 0x4680) {
    for (const candidate of rules.menuOrder) {
      const piece = items.get(m.equipment[candidate] ?? -1);
      if (!piece?.gear || piece.category === 7 || piece.gear.data.getUint32(4, true) & (1 << (27 + m.sex)))
        continue;
      if (!room(h, piece)) return refuse("full");
      forced.push(piece);
    }
  }
  const events: InventoryEvent[] = [];
  for (const piece of forced) {
    const key = slots[piece.category];
    if (!piece.gear || !key) throw Error("Invalid worn item");
    m.equipment[piece.gear.slot] = -1;
    addStack(h, piece, 1);
    events.push({ kind: "equipped", member: a.member, slot: key, item: null, previous: piece.id });
  }
  if (exchange && next && old) {
    const { ids } = storage(h, next);
    ids[ids.indexOf(next.id)] = old.id;
  } else {
    if (next) removeStack(h, next, 1);
    if (old) addStack(h, old, 1);
  }
  m.equipment[slot] = next?.id ?? -1;
  if (slot !== 7 && slot !== 8) h.flags.set(0x113f);
  if (slot === 0) {
    const look = new DataView(m.appearance.buffer, m.appearance.byteOffset);
    if (!next) look.setInt16(22, -1, true);
    else {
      const x = next.model & 1023,
        y = (next.model >>> 10) & 1023;
      if (x !== 999 || y !== 999)
        for (const item of items.values()) {
          if (((item.model >>> 20) & 255) !== 0x61) continue;
          if (x !== 999 && (item.model & 1023) !== x) continue;
          if (y !== 999 && ((item.model >>> 10) & 1023) !== y) continue;
          look.setInt16(22, item.id, true);
          break;
        }
    }
  }
  if (next && next.flags & (1 << 18)) m.status.set(2);
  refreshStats(m, rules);
  events.push({
    kind: "equipped",
    member: a.member,
    slot: a.slot,
    item: next?.id ?? null,
    previous: old?.id ?? null,
  });
  return events;
}
