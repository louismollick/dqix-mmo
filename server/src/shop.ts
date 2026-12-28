/** The original service's calendar: new stock daily at 08:00 UTC, a new sale each Friday. */
const epoch = Date.UTC(2010, 6, 16, 8);
const dayMs = 86400000;
export const shopDay = (now = Date.now()) => Math.floor((now - epoch) / dayMs);
export const restock = (day: number) => epoch + (day + 1) * dayMs;

type Item = [id: number, count: number, price: number];
export type Sales = Item[][];

/** Private, operator-provided numeric schedule. No catalog goes into a build. */
export function readSales(source: string): Sales {
  const sales: unknown = JSON.parse(source);
  const number = (n: unknown, max: number) =>
    typeof n === "number" && Number.isInteger(n) && n > 0 && n <= max;
  function item(row: unknown): row is Item {
    return (
      Array.isArray(row) &&
      row.length === 3 &&
      number(row[0], 32767) &&
      number(row[1], 99) &&
      number(row[2], 9999999)
    );
  }
  function sale(rows: unknown): rows is Item[] {
    return (
      Array.isArray(rows) && rows.length >= 6 && rows.every(item) && new Set(rows.map((r) => r[0])).size >= 6
    );
  }
  if (!Array.isArray(sales) || sales.length !== 52 || !sales.every(sale))
    throw new Error("Invalid weekly shop schedule");
  return sales.map((rows) => [...new Map(rows.map((row) => [row[0], row])).values()]);
}

export const SHOP = 0x020f33d8 + 0x5e6c;
export const SHOP_ROWS = SHOP + 4;
export const SHOP_END = SHOP + 0xf8;

function expiry(date: number) {
  if (!date) return 0;
  return Date.UTC(date & 4095, ((date >>> 12) & 15) - 1, (date >>> 16) & 31, (date >>> 21) & 31, date >>> 26);
}

/** Each player has their own order for a week's sale, the same whenever it is asked for. */
function shuffled(sale: Item[], week: number, player: Uint8Array) {
  const place = ([item]: Item) => Bun.hash.xxHash32(`${week} ${player.toHex()} ${item}`);
  return sale.toSorted((a, b) => place(a) - place(b));
}

/** Populate the six native rows. Keep purchases, pending sales and news intact.
 * The end date belongs to the portable save and survives leaving and rebooting. */
export function stock(view: DataView, block: number, sales: Sales, day: number, player: Uint8Array) {
  const week = Math.floor(day / 7);
  const sale = sales[week % sales.length];
  if (!sale) throw new Error("No stock for this week");
  // Compare calendar times, not packed words. Year is in the low bits.
  // A later date than tomorrow's is left from when the stock lasted a week.
  const ahead = expiry(view.getUint32(block + 0xf4, true)) - restock(day);
  if (ahead >= 0 && ahead <= dayMs) return false;
  const until = new Date(restock(day));
  const date =
    until.getUTCFullYear() |
    ((until.getUTCMonth() + 1) << 12) |
    (until.getUTCDate() << 16) |
    (until.getUTCHours() << 21);
  // Six new items a day show the whole sale within its week (the largest has
  // 37), without consuming game RNG or letting a reconnect reroll the stock.
  const items = shuffled(sale, week, player);
  for (let i = 0; i < 6; i++) {
    const row = items[((day % 7) * 6 + i) % items.length];
    if (!row) throw new Error("Missing sale item");
    const [item, count, price] = row;
    const at = block + 4 + 40 * i;
    new Uint8Array(view.buffer, view.byteOffset + at, 40).fill(0);
    view.setInt16(at, item, true);
    view.setUint32(at + 4, (price << 7) | count, true);
  }
  view.setUint32(block + 0xf4, date, true);
  return true;
}
