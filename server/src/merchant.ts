import type { Menu, MenuRefusal, Merchant, Slot, Stock, Trade } from "@dqix/wire/menu";
import type { Console } from "./console.ts";

// Only the actors in the merchant's party list can receive or sell goods.
// A temporary story companion may be visible on the field but absent here.
export function merchant(
  c: Console,
  menu: Menu,
  categories: Slot[],
  preview: (c: Console, member: number, item: number) => Stock["choices"][number]["preview"],
): Merchant | null {
  const { game, view } = c,
    s = game.shop_root();
  if (!s || c.receiveParty) return null;
  const half = (at: number) => view.getUint16(at, true);
  const owners = Array.from({ length: view.getUint32(s + 0x1030, true) }, (_, i) =>
    view.getInt32(s + 0x101c + 4 * i, true),
  );
  menu.members = menu.members.filter((m) => m.selectable && owners.includes(m.id));
  if (!owners.length || menu.members.length !== owners.length) return null;
  const stock: Stock[] = [];
  for (let i = 0; i < view.getUint8(s + 0x835); i++) {
    const item = half(s + 0x848 + 2 * i),
      entry = game.shop_item(item);
    if (!entry) return null;
    const category = view.getUint8(entry + 8) & 15;
    if (category > 8) return null;
    const slot = categories[category] ?? null;
    const bag = slot ? menu.wardrobe[category]?.stacks : menu.bag;
    const count = bag?.find((v) => v.item === item)?.count ?? 0;
    const worn = menu.members.filter((m) => m.equipment.some((e) => e.item === item)).length;
    const choices = slot
      ? menu.members.map((m) => {
          const current = m.equipment.find((e) => e.slot === slot);
          const refusal =
            game.field_restrictions(m.id, item) & 0x3ff ? "vocation" : current?.cursed ? "cursed" : null;
          return {
            member: m.id,
            refusal,
            preview: refusal ? null : preview(c, m.id, item),
            award: !!game.shop_award(m.id, entry),
          } as const;
        })
      : [];
    stock.push({
      item,
      price: game.shop_price(entry),
      capacity: game.shop_capacity(entry),
      count,
      worn,
      slot,
      choices,
      vocations: slot ? game.field_vocations(item) : 0,
    });
  }
  const sales: Merchant["sales"] = {};
  for (const rows of [menu.bag, ...menu.wardrobe.map((g) => g.stacks), ...menu.members.map((m) => m.held)])
    for (const { item } of rows) {
      const entry = game.shop_item(item);
      if (!entry) continue;
      const flag = (view.getUint8(entry + 9) >> 4) & 3;
      if (flag === 1 || flag === 2) sales[item] = { price: half(entry + 26), warning: flag === 2 };
    }
  return { id: half(s + 0x1034), script: half(s + 0x86e) - 1, stock, sales };
}

export function trade(c: Console, menu: Menu | null, action: Trade): MenuRefusal | null {
  if (!menu?.shop || c.receiveParty || !c.game.shop_root()) return "closed";
  const { shop, members, gold } = menu;
  if (action.kind === "leaveShop") {
    c.game.shop_leave();
    return null;
  }
  const { count } = action;
  if (!Number.isInteger(count) || count <= 0) return "choice";
  if (action.kind === "sell") {
    const { from } = action,
      { item, member } = from;
    const sale = shop.sales[item];
    if (!sale) return "protected";
    const owned =
      member === "bag" ? menu.bag : member === "wardrobe" ? menu.wardrobe.flatMap((g) => g.stacks) : null;
    if (owned) {
      if ((owned.find((s) => s.item === item)?.count ?? 0) < count) return "choice";
    } else if (
      typeof member !== "number" ||
      count !== 1 ||
      !members.find((m) => m.id === member)?.held.some((h) => h.index === from.index && h.item === item)
    )
      return "choice";
    if (gold + count * sale.price > 9999999) return "limit";
    c.game.shop_sell(item, count, typeof member === "number" ? member : -1, "index" in from ? from.index : 0);
    return null;
  }
  const { item, recipient, equip } = action;
  const row = shop.stock.find((r) => r.item === item);
  if (!row) return "choice";
  if (count > row.capacity) return "full";
  if (count * row.price > gold) return "gold";
  if (row.slot ? recipient !== "bag" : equip.length !== 0) return "choice";
  if (recipient !== "bag" && !members.some((m) => m.id === recipient)) return "member";
  if (equip.length > count) return "choice";
  const worn = new Set<number>();
  let wear = 0,
    shift = 0,
    stacked = false;
  for (const member of equip) {
    const choice = row.choices.find((v) => v.member === member);
    if (!choice) return "member";
    if (choice.refusal) return choice.refusal;
    // Equipping the same member again puts that copy back in the bag.
    // Preserve the first repeat for bag order. Further copies join its stack
    // with the remainder, so at most four members and one repeat need packing.
    if (worn.has(member)) {
      if (stacked) continue;
      stacked = true;
    }
    worn.add(member);
    wear |= (member + 1) << shift;
    shift += 4;
  }
  return c.game.shop_buy(item, count, recipient === "bag" ? -1 : recipient, wear) ? null : "choice";
}
