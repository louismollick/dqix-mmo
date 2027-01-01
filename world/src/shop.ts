import type { Rom } from "@dqix/rom/rom";
import { type MenuRefusal, slots, type Trade } from "@dqix/wire/menu";
import type { Hero, Member } from "./hero.ts";
import { type InventoryEvent, owner, room } from "./inventory.ts";
import {
  addStack,
  type Delivery,
  giveItem,
  type Item,
  type Items,
  itemCount,
  recordObtained,
  removeHeld,
  removeStack,
  restrictions,
} from "./items.ts";
import { type HeroRules, readHeroRules, refreshStats } from "./stats.ts";
import { rows } from "./tables.ts";

type Offer = { item: Item; price: number };
// A room can supply a consumables counter without the equipment catalogue.
export type Shop = {
  id: number;
  stock: ReadonlyMap<number, { price: number; obtained: number; item?: Item }>;
};
export type Merchant = {
  id: number;
  script: number;
  kind: number;
  percent: number;
  rules: HeroRules;
  stock: ReadonlyMap<number, Offer & { obtained: number }>;
};
export type Buy = Omit<Extract<Trade, { kind: "buy" }>, "kind" | "equip"> & { equip?: readonly number[] };
export type PurchaseEvent =
  | { kind: "refused"; reason: MenuRefusal }
  | { kind: "paid"; gold: number }
  | Extract<InventoryEvent, { kind: "equipped" }>
  | Delivery<"received">;
export type SaleEvent =
  | { kind: "refused"; reason: MenuRefusal }
  | { kind: "credited"; gold: number }
  | Delivery<"lost">;

// The shop script's row opcode (02072398) has 18 item arguments followed
// by optional price and kind. Price rounding happens before multiplication.
export function readShops(rom: Rom, rules = readHeroRules(rom)) {
  const shops = new Map<number, Merchant>();
  for (const { op, args, arg } of rows(rom.file("data/bin/menu/shopdata1.bin"))) {
    if (op !== 103) continue;
    const id = arg(0),
      percent = args[20] ?? 100;
    const stock = new Map<number, Offer & { obtained: number }>();
    for (const key of args.slice(2, 20)) {
      if (key <= 0) continue;
      const item = rules.items.get(key);
      if (!item || item.category > 8) throw Error("Invalid shop stock");
      stock.set(key, { item, obtained: item.obtained, price: Math.floor((item.price * percent) / 100) });
    }
    shops.set(id, { id, script: arg(1) - 1, kind: args[21] ?? 0, percent, stock, rules });
  }
  return shops;
}
export function readShop(rom: Rom, id: number): Merchant {
  const shop = readShops(rom).get(id);
  if (!shop) throw Error("Unknown shop");
  return shop;
}

export function capacity(h: Hero, item: Parameters<typeof giveItem>[1]) {
  let n = room(h, item);
  // 021784bc grants eight slots per eligible owner, then subtracts the
  // occupied hands of the entire party, including temporary companions.
  if (item.category === 8)
    for (const i of h.order.keys()) {
      for (const held of h.held(i)) if (held > 0) n--;
      if (!h.party(i).npcKind) n += 8;
    }
  return n;
}

function incompatible(m: Member, items: Items) {
  const pieces: Item[] = [];
  if (m.equipment[9] === 0x4680)
    for (const id of m.equipment) {
      const piece = items.get(id);
      if (!piece?.gear || piece.category === 7) continue;
      const flags = piece.gear.data.getUint32(4, true);
      if (!(flags & ((1 << 29) | (1 << (27 + m.sex))))) pieces.push(piece);
    }
  return pieces.sort((a, b) => a.category - b.category);
}
export function wearChoice(h: Hero, items: Items, item: Item, id: number) {
  const m = owner(h, id)?.member;
  if (!m || !item.gear) return { refusal: "member", award: false } as const;
  const old = items.get(m.equipment[item.gear.slot] ?? -1);
  const refusal = restrictions(m, id, item) ? "vocation" : old && old.flags & (1 << 18) ? "cursed" : null;
  return { refusal, award: item.category === 7 && incompatible(m, items).length > 0 } as const;
}

// EquipBoughtItem puts each replaced piece straight into the wardrobe.
// Passing through the inventory's equip action would change bag order,
// refresh stats too soon, and incorrectly reject repeat recipients.
function wear(h: Hero, items: Items, item: Item, id: number, events: PurchaseEvent[]) {
  const m = owner(h, id)?.member,
    slot = slots[item.category];
  if (!m || !item.gear || !slot) throw Error("Invalid shop recipient");
  const at = item.gear.slot,
    old = items.get(m.equipment[at] ?? -1);
  if (old) addStack(h, old, 1);
  if (old === item) {
    events.push({ kind: "received", item: item.id, count: 1, recipient: "bag" });
    return;
  }
  const forced = item.category === 7 ? incompatible(m, items) : [];
  m.equipment[at] = item.id;
  if (at !== 7 && at !== 8) h.flags.set(0x113f);
  events.push({ kind: "equipped", member: id, slot, item: item.id, previous: old?.id ?? null });
  for (const piece of forced) {
    const key = slots[piece.category];
    if (!piece.gear || !key) throw Error("Invalid worn item");
    m.equipment[piece.gear.slot] = -1;
    addStack(h, piece, 1);
    events.push({ kind: "equipped", member: id, slot: key, item: null, previous: piece.id });
  }
}
function check(
  h: Hero,
  item: Parameters<typeof giveItem>[1],
  price: number,
  { count, recipient, equip = [] }: Buy,
) {
  if (!Number.isInteger(count) || count <= 0) return "choice";
  if (count > capacity(h, item)) return "full";
  if (price * count > h.gold) return "gold";
  if ((item.gear ? recipient !== "bag" : equip.length !== 0) || equip.length > count) return "choice";
  if (recipient !== "bag" && !owner(h, recipient)) return "member";
  return null;
}
export function roomPurchase(h: Hero, shop: Shop, action: Buy) {
  const row = shop.stock.get(action.item);
  if (!row || action.equip?.length) return [{ kind: "refused", reason: "choice" } as const];
  const item = row.item ?? { id: action.item, category: 8, obtained: row.obtained };
  const reason = check(h, item, row.price, action);
  if (reason) return [{ kind: "refused", reason } as const];
  h.gold -= row.price * action.count;
  if (shop.id === 0x20 && action.item === 0x55f0) h.flags.set(0x1139);
  return [
    { kind: "paid" as const, gold: h.gold },
    ...giveItem(h, item, action.count, action.recipient, true),
  ];
}
// The host's shop_buy ends after delivery, before the menu updates stats.
export function buyAtCounter(h: Hero, shop: Merchant, action: Buy): PurchaseEvent[] {
  if (!action.equip?.length) return roomPurchase(h, shop, action);
  const offer = shop.stock.get(action.item);
  return offer ? purchase(h, shop.rules.items, offer, action) : [{ kind: "refused", reason: "choice" }];
}
// Settle the whole choice before saving, including any forced removals.
// Only the new piece produces a non-null equip event for its wearer.
function finishPurchase(h: Hero, rules: HeroRules, events: PurchaseEvent[]) {
  for (const e of events)
    if (e.kind === "equipped" && e.item !== null) refreshStats(h.party(h.order.indexOf(e.member)), rules);
  return events;
}
export function buy(h: Hero, shop: Merchant, action: Buy) {
  return finishPurchase(h, shop.rules, buyAtCounter(h, shop, action));
}
function purchase(h: Hero, items: Items, { item, price }: Offer, action: Buy): PurchaseEvent[] {
  const reason = check(h, item, price, action);
  if (reason) return [{ kind: "refused", reason }];
  const { count, recipient, equip = [] } = action;
  for (const id of equip) {
    const { refusal } = wearChoice(h, items, item, id);
    if (refusal) return [{ kind: "refused", reason: refusal }];
  }
  h.gold -= price * count;
  const events: PurchaseEvent[] = [{ kind: "paid", gold: h.gold }];
  if (equip.length) recordObtained(h, item);
  for (const id of equip) wear(h, items, item, id, events);
  if (count > equip.length) events.push(...giveItem(h, item, count - equip.length, recipient, true));
  return events;
}

export function sale(item: Item) {
  const flag = (item.flags >>> 12) & 3;
  return item.category <= 8 && (flag === 1 || flag === 2) ? { price: item.sale, warning: flag === 2 } : null;
}
export function sell(
  h: Hero,
  shop: Merchant,
  { from, count }: Extract<Trade, { kind: "sell" }>,
): SaleEvent[] {
  if (!Number.isInteger(count) || count <= 0) return [{ kind: "refused", reason: "choice" }];
  const item = shop.rules.items.get(from.item),
    quote = item && sale(item);
  if (
    !item ||
    !quote ||
    (!itemCount(h, item) &&
      !(item.category === 8 && h.order.some((id) => owner(h, id)?.held.includes(item.id))))
  )
    return [{ kind: "refused", reason: "protected" }];
  const held = typeof from.member === "number" ? owner(h, from.member)?.held : undefined;
  if (
    typeof from.member === "number"
      ? count !== 1 || item.category !== 8 || held?.[from.index] !== item.id
      : from.member !== (item.gear ? "wardrobe" : "bag") || itemCount(h, item) < count
  )
    return [{ kind: "refused", reason: "choice" }];
  const total = count * quote.price;
  if (h.gold + total > 9999999) return [{ kind: "refused", reason: "limit" }];
  h.gold += total;
  if (held && "index" in from) removeHeld(held, from.index);
  else removeStack(h, item, count);
  return [
    { kind: "credited", gold: h.gold },
    { kind: "lost", item: item.id, count, recipient: typeof from.member === "number" ? from.member : "bag" },
  ];
}

// The operator supplies a validated schedule. The six saved rows survive
// reconnects, including sold-out rows, until the 08:00 UTC rollover.
type Schedule = readonly (readonly (readonly [id: number, count: number, price: number])[])[];
const epoch = Date.UTC(2010, 6, 16, 8),
  dayMs = 86400000;
function expiry(v: DataView) {
  const d = v.getUint32(0xf4, true);
  return d ? Date.UTC(d & 4095, ((d >>> 12) & 15) - 1, (d >>> 16) & 31, (d >>> 21) & 31, d >>> 26) : 0;
}
export function onlineStock(h: Hero) {
  const v = h.onlineShop;
  return Array.from({ length: 6 }, (_, index) => {
    const at = 4 + 40 * index,
      bits = v.getUint32(at + 4, true);
    return { item: v.getInt16(at, true), count: bits & 127, price: bits >>> 7 };
  });
}
export function restock(h: Hero, sales: Schedule, now: number, player: Uint8Array) {
  const day = Math.floor((now - epoch) / dayMs),
    week = Math.floor(day / 7),
    sale = sales[week % sales.length];
  if (!sale || sale.length < 6) throw Error("Missing sale");
  const v = h.onlineShop,
    until = epoch + (day + 1) * dayMs,
    ahead = expiry(v) - until;
  if (ahead >= 0 && ahead <= dayMs) return [];
  const key = player.toHex();
  const rank = (item: number) => Bun.hash.xxHash32(`${week} ${key} ${item}`);
  const ordered = sale.toSorted(([a], [b]) => rank(a) - rank(b));
  for (let i = 0; i < 6; i++) {
    const row = ordered[((day % 7) * 6 + i) % ordered.length];
    if (!row) throw Error("Missing sale item");
    const [id, count, price] = row,
      at = 4 + 40 * i;
    new Uint8Array(v.buffer, v.byteOffset + at, 40).fill(0);
    v.setInt16(at, id, true);
    v.setUint32(at + 4, (price << 7) | count, true);
  }
  const date = new Date(until);
  v.setUint32(
    0xf4,
    date.getUTCFullYear() |
      ((date.getUTCMonth() + 1) << 12) |
      (date.getUTCDate() << 16) |
      (date.getUTCHours() << 21),
    true,
  );
  return [{ kind: "restocked" as const, until, stock: onlineStock(h) }];
}
// The original checks the screen's opening time, even if the player
// confirms after rollover. Keep this with the scene, never in the request.
export function onlineMenu(h: Hero, openedAt: number) {
  const members = Array.from(h.order).filter((_, i) => !h.party(i).npcKind);
  return { openedAt, until: expiry(h.onlineShop), members };
}
export function buyOnline(
  h: Hero,
  rules: HeroRules,
  menu: ReturnType<typeof onlineMenu>,
  action: Buy,
): (PurchaseEvent | { kind: "stock"; item: number; remaining: number; message: number })[] {
  const v = h.onlineShop,
    rows = onlineStock(h),
    i = rows.findIndex((r) => r.item === action.item),
    row = rows[i],
    item = rules.items.get(action.item);
  if (!Number.isFinite(menu.openedAt) || menu.openedAt >= menu.until || menu.until !== expiry(v))
    return [{ kind: "refused", reason: "closed" }];
  if (!item || item.category > 8 || !row || action.count > row.count)
    return [{ kind: "refused", reason: "choice" }];
  const events = finishPurchase(h, rules, purchase(h, rules.items, { item, price: row.price }, action));
  if (events[0]?.kind !== "paid") return events;
  const remaining = row.count - action.count;
  v.setUint32(8 + 40 * i, (row.price << 7) | remaining, true);
  return [
    { kind: "stock", item: item.id, remaining, message: row.price * action.count >= 50000 ? 0x2366 : 0x2364 },
    ...events,
  ];
}
