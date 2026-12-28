import { type Rom, view } from "@dqix/rom/rom";
import type { Hero } from "./hero.ts";
import { giveItem, itemFile, itemRow } from "./items.ts";

type Item = { price: number; obtained: number };
export type Shop = { id: number; stock: ReadonlyMap<number, Item> };
export type Buy = { item: number; count: number; recipient: number | "bag" };
export type PurchaseEvent =
  | { kind: "refused"; reason: "choice" | "full" | "gold" | "member" }
  | { kind: "paid"; gold: number }
  | { kind: "received"; item: number; count: number; recipient: number | "bag" };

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
    const data = itemFile(rom);
    for (let i = 0; i < data.getUint16(0, true); i++) {
      const row = itemRow(data, i);
      if (row.category === 8 && ids.includes(row.id))
        entries.set(row.id, { price: row.price, obtained: row.obtained });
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
  for (const i of hero.order.keys()) {
    for (const id of hero.held(i)) if (id > 0) room--;
    if (!hero.party(i).npcKind) room += 8;
  }
  if (count > room) return [{ kind: "refused", reason: "full" }];
  const price = row.price * count;
  if (price > hero.gold) return [{ kind: "refused", reason: "gold" }];
  const delivery = giveItem(hero, { id: item, category: 8, obtained: row.obtained }, count, recipient, true);
  if (delivery[0]?.kind === "refused") return delivery;
  hero.gold -= price;
  if (shop.id === 0x20 && item === 0x55f0) hero.flags.set(0x1139);
  return [{ kind: "paid", gold: hero.gold }, ...delivery];
}
