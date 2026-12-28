import { Hero } from "./hero.ts";
import { type Buy, roomPurchase, type Shop } from "./shop.ts";

export const walkMs = 100;
type Place = { map: number; x: number };
export type Seat = Place & {
  hero: string;
  slot: Uint8Array;
  home: Place | null;
  walk: { direction: -1 | 1; left: number; due: number } | null;
};
export type Room = { seats: Seat[] };
export type Choice = { hero: string } & (
  | { kind: "buy"; shop: Shop; order: Buy }
  | { kind: "walk"; direction: -1 | 1; steps: number }
);
export type RoomEvent = { hero: string } & (
  | { kind: "purchase"; result: ReturnType<typeof roomPurchase> }
  | { kind: "walking" }
  | { kind: "moved"; x: number }
);

export function alone(hero: string, slot: Uint8Array): Room {
  const h = Hero.read(slot);
  return { seats: [{ hero, slot, map: h.map, x: h.position?.x ?? 0, home: null, walk: null }] };
}

// The guest keeps their own inventory. Only the place is borrowed for this Visit.
export function join(room: Room, guest: Room): Room {
  const host = room.seats[0],
    visitor = guest.seats[0];
  if (
    !host ||
    !visitor ||
    guest.seats.length !== 1 ||
    visitor.home ||
    room.seats.length >= 4 ||
    room.seats.some((s) => s.hero === visitor.hero)
  )
    throw Error("Invalid Visit");
  const home = { map: visitor.map, x: visitor.x };
  return { seats: [...room.seats, { ...visitor, home, map: host.map, x: host.x, walk: null }] };
}

export function leave(room: Room, hero: string): [Room, Room] {
  const guest = room.seats.find((s) => s.hero === hero);
  if (!guest?.home) throw Error("Not a guest");
  return [
    { seats: room.seats.filter((s) => s !== guest) },
    { seats: [{ ...guest, ...guest.home, home: null, walk: null }] },
  ];
}

// One result per choice in order, then any movement due on the server clock.
export function step(room: Room, actions: readonly Choice[], tick: number) {
  const seats = room.seats.map((s) => ({ ...s }));
  const events: RoomEvent[] = [];
  for (const action of actions) {
    const { hero } = action;
    const seat = seats.find((s) => s.hero === hero);
    if (!seat) throw Error("No seat");
    if (action.kind === "walk") {
      // Changing direction cannot bring a step forward or postpone one indefinitely.
      seat.walk = { direction: action.direction, left: action.steps, due: seat.walk?.due ?? tick + walkMs };
      events.push({ kind: "walking", hero });
    } else {
      const h = Hero.read(seat.slot);
      const result = roomPurchase(h, action.shop, action.order);
      if (result[0]?.kind === "paid") seat.slot = h.seal();
      events.push({ kind: "purchase", hero, result });
    }
  }
  for (const seat of seats) {
    const walk = seat.walk;
    if (!walk || walk.due > tick) continue;
    seat.x += walk.direction;
    seat.walk = walk.left > 1 ? { ...walk, left: walk.left - 1, due: tick + walkMs } : null;
    events.push({ kind: "moved", hero: seat.hero, x: seat.x });
  }
  return { room: { seats }, events };
}
