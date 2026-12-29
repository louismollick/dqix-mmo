import type { RoomRequest } from "@dqix/wire/room";
import { Hero, slotSize } from "@dqix/world/hero";
import { returnHome, type Seat } from "@dqix/world/room";
import type { Accounts } from "../../src/accounts.ts";
import type { RoomRules } from "../../src/next/store.ts";

export const loan = 0x5612;
export const rules: RoomRules = {
  // Storage and process-kill tests use synthetic map numbers without a ROM.
  field: {
    combat: null,
    open: () => null,
    visit() {
      throw Error("No field");
    },
    advance(room, tick) {
      for (const seat of room.seats)
        if (seat.walk && seat.walk.due <= tick) seat.x += seat.walk.direction === 1 ? 1 : -1;
    },
  },
  letters: [],
  equipment: new Uint8Array(20),
  items: new Map([[loan, { id: loan, category: 8, obtained: 0, flags: 0, model: 0, price: 0, sale: 0 }]]),
  shop: { id: 1, stock: new Map([[7, { price: 3, obtained: 0 }]]) },
};

// A synthetic card. Different logs and quick saves make a wrong return point visible.
export function card(x: number, bought = 0, quick = true, visiting = false, loanLast = false) {
  const bytes = new Uint8Array(slotSize);
  bytes[21] = bytes[7577] = 1;
  bytes[136 + 320] = 18;
  bytes[slotSize - 1] = x;
  const view = new DataView(bytes.buffer);
  for (const [at, start, end] of [
    [16, 20, 36],
    [36, 40, 132],
    [132, 136, 28644],
  ] as const)
    view.setUint32(at, Bun.hash.crc32(bytes.subarray(start, end)), true);
  const h = Hero.read(bytes);
  h.story = { chapter: 3, step: 1, subStep: 2, progress: 5 };
  h.map = x + 2;
  h.gold = 10 + x;
  h.bag.ids.fill(-1);
  h.held(0).fill(-1);
  const save = new Uint8Array(2 * slotSize);
  save.set(h.seal());
  if (!quick) {
    save.set(h.seal(), slotSize);
    return save;
  }
  const slot = h.seal();
  slot[20] = 1;
  new DataView(slot.buffer).setUint32(16, Bun.hash.crc32(slot.subarray(20, 36)), true);
  const latest = Hero.read(slot);
  latest.map = x;
  latest.setPosition({ x, y: 1, z: 2, facing: 0 });
  latest.gold = 100 + x - bought * 3;
  if (visiting) {
    latest.bag.ids[+loanLast] = loan;
    latest.bag.counts[+loanLast] = 1;
  }
  if (bought) {
    latest.bag.ids[+(visiting && !loanLast)] = 7;
    latest.bag.counts[+(visiting && !loanLast)] = bought;
  }
  save.set(latest.seal(), slotSize);
  return save;
}

export function preview(accounts: Accounts, hero: string, x: number, quick = true) {
  const { id, code } = accounts.provision();
  accounts.db
    .query("INSERT INTO heroes(id,account,updated,save) VALUES (?,?,0,?)")
    .run(hero, id, card(x, 0, quick));
  const token = accounts.signIn(code);
  if (!token) throw Error("Sign-in");
  return { hero, token, code };
}

export function portable(seat: Seat, save: Uint8Array) {
  save.set(seat.home ? returnHome(seat, rules.items).slot : seat.slot, slotSize);
  return save;
}

export function buy(revision: string, id: string, count = 1): RoomRequest {
  return { type: "menu", revision, id, action: { kind: "buy", item: 7, count, recipient: "bag", equip: [] } };
}

export async function signIn(origin: string, { hero, code }: { hero: string; code: string }) {
  const response = await fetch(new URL("/api/session", origin), {
    method: "POST",
    headers: { origin },
    body: code,
  });
  if (response.status !== 204) throw Error("Sign-in failed");
  const cookie = response.headers.get("set-cookie")?.split(";")[0] ?? "";
  return new WebSocket(`${origin.replace("http", "ws")}/game?hero=${hero}`, { headers: { origin, cookie } });
}
