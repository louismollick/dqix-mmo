import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Hero } from "./hero.ts";

type Item = { price: number; obtained: number };
export type Shop = { id: number; stock: ReadonlyMap<number, Item> };
export type Buy = { item: number; count: number; recipient: number | "bag" };
export type PurchaseEvent =
  | { kind: "refused"; reason: "choice" | "full" | "gold" | "member" }
  | { kind: "paid"; gold: number }
  | { kind: "received"; item: number; count: number; recipient: number | "bag" };

function view(bytes: Uint8Array) {
  return new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
}

// The shop script's row opcode (02072398) has 18 item arguments followed
// by optional price and kind. This slice handles ordinary consumables only.
export function readShop(rom: Rom, id: number): Shop {
  const script = view(rom.file("data/bin/menu/shopdata1.bin"));
  let at = 16;
  for (let rows = script.getUint32(0, true); rows > 0; rows--) {
    const op = script.getUint16(at, true),
      n = script.getUint8(at + 2);
    const start = at + ((6 + Math.ceil(n / 4)) & ~3);
    const arg = (i: number) => script.getInt32(start + i * 4, true);
    at = start + 4 * n;
    if (op !== 103 || arg(0) !== id) continue;
    if (n < 20 || (n > 20 && arg(20) !== 100) || (n > 21 && arg(21) > 5)) throw Error("Unsupported shop");
    const ids = Array.from({ length: 18 }, (_, i) => arg(i + 2));
    const entries = new Map<number, Item>();
    const bytes = unfold(rom.file("data/prm/itemdt.gp2"))[0]?.()[0];
    if (!bytes) throw Error("Missing item table");
    const data = view(bytes);
    for (let i = 0; i < data.getUint16(0, true); i++) {
      const row = 12 + i * 32,
        item = data.getInt16(row + 24, true);
      if (!ids.includes(item) || (data.getUint8(row + 8) & 15) !== 8) continue;
      const sale = data.getUint16(row + 26, true),
        code = data.getUint16(row + 28, true);
      // GetItemBuyPrice_020de194 uses five indirect price functions.
      const price = [sale * 2, sale * 2 + 1, sale * 2 - 1, sale * 10, sale * 100][0xffff - code] ?? code;
      entries.set(item, { price, obtained: (data.getUint32(row + 12, true) >>> 12) & 2047 });
    }
    const stock = new Map<number, Item>();
    for (const id of ids) {
      const entry = entries.get(id);
      if (entry) stock.set(id, entry);
    }
    return { id, stock };
  }
  throw Error("Unknown shop");
}

export function buy(hero: Hero, shop: Shop, { item, count, recipient }: Buy): PurchaseEvent[] {
  const row = shop.stock.get(item);
  if (!row || !Number.isInteger(count) || count <= 0) return [{ kind: "refused", reason: "choice" }];
  const { ids, counts } = hero.bag;
  const existing = ids.indexOf(item);
  const slot = existing < 0 ? ids.findIndex((id) => id < 0) : existing;
  const have = counts[existing] ?? 0;
  // The shop grants eight slots per eligible owner, then subtracts the
  // occupied hands of the entire party (021784bc, 02086d20).
  let room = slot < 0 ? 0 : 99 - have;
  const held = Array.from(hero.order, (_, i) => {
    const items = hero.held(i);
    for (const id of items) if (id > 0) room--;
    if (hero.party(i).npcKind) return undefined;
    room += items.length;
    return items;
  });
  if (count > room) return [{ kind: "refused", reason: "full" }];
  const price = row.price * count;
  if (price > hero.gold) return [{ kind: "refused", reason: "gold" }];
  const first = recipient === "bag" ? undefined : held[hero.order.indexOf(recipient)];
  if (recipient !== "bag" && !first) return [{ kind: "refused", reason: "member" }];

  hero.gold -= price;
  if (shop.id === 0x20 && item === 0x55f0) hero.flags.set(0x1139);
  const events: PurchaseEvent[] = [{ kind: "paid", gold: hero.gold }];
  let left = count;
  function give(items: Int16Array, id: number) {
    const before = left;
    for (let i = 0; i < items.length && left; i++)
      if ((items[i] ?? 0) <= 0) {
        items[i] = item;
        left--;
      }
    if (left !== before) events.push({ kind: "received", item, count: before - left, recipient: id });
  }
  if (first && recipient !== "bag") give(first, recipient);
  const bag = slot < 0 ? 0 : Math.min(left, 99 - have);
  if (bag) {
    ids[slot] = item;
    counts[slot] = have + bag;
    left -= bag;
    events.push({ kind: "received", item, count: bag, recipient: "bag" });
  }
  for (const [i, id] of hero.order.entries()) {
    const slots = held[i];
    if (left && slots) give(slots, id);
  }
  const flag = 0xc76 + row.obtained;
  if (row.obtained && !hero.flags.has(flag)) {
    hero.flags.set(flag);
    hero.itemCount = Math.min(500, hero.itemCount + 1);
  }
  return events;
}
