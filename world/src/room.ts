import { Hero } from "./hero.ts";
import { dismiss, inInn } from "./inn.ts";
import type { Items } from "./items.ts";
import { type Seat as Companion, releaseVisit, reserveVisit, visitWings } from "./party.ts";
import { type Buy, roomPurchase, type Shop } from "./shop.ts";

export const walkMs = 100;
type Place = { map: number; x: number };
export type Seat = Place & {
  hero: string;
  slot: Uint8Array;
  home: (Place & { party: number; companions: Companion[]; leader: number }) | null;
  walk: { direction: -1 | 1; left: number; due: number } | null;
};
export type Room = { seats: Seat[] };
export type Choice = { hero: string } & (
  | { kind: "buy"; shop: Shop; order: Buy }
  | { kind: "dismissGuest"; number: number; equipment: Uint8Array }
  | { kind: "walk"; direction: -1 | 1; steps: number }
);
export type RoomEvent = { hero: string } & (
  | { kind: "purchase"; result: ReturnType<typeof roomPurchase> }
  | { kind: "dismissed"; number: number }
  | { kind: "refusedGuest" }
  | { kind: "walking" }
  | { kind: "moved"; x: number }
);

export function alone(hero: string, slot: Uint8Array): Room {
  const h = Hero.read(slot);
  return { seats: [{ hero, slot, map: h.map, x: h.position?.x ?? 0, home: null, walk: null }] };
}

export class VisitRefusal extends Error {}

function unlocked(h: Hero) {
  // Main story record zero unlocks the inn even during a regional chapter.
  const [chapter = 0, step = 0] = h.storyRecords;
  return chapter > 3 || (chapter === 3 && step >= 1);
}

export function join(room: Room, guest: Room, bothHaveLogs: boolean, items: Items): Room {
  const host = room.seats[0],
    visitor = guest.seats[0];
  if (
    !host ||
    !visitor ||
    guest.seats.length !== 1 ||
    visitor.home ||
    room.seats.some((s) => s.hero === visitor.hero)
  )
    throw new VisitRefusal("Finish the current Visit first.");
  if (room.seats.length >= 4) throw new VisitRefusal("This Visit is full.");
  if (![...room.seats, visitor].every((s) => s.map))
    throw new VisitRefusal("Finish any conversations, menus and battles first.");
  if (!bothHaveLogs) throw new VisitRefusal("Both Heroes need a church save first.");
  const a = Hero.read(host.slot),
    b = Hero.read(visitor.slot);
  if (!unlocked(a) || !unlocked(b))
    throw new VisitRefusal("Both Heroes need access to Pavo in Stornway first.");
  if (!a.story.chapter || a.story.chapter !== b.story.chapter)
    throw new VisitRefusal("These Heroes are at different points in the story.");
  // Visitors leave companions at home. A departing guest frees their own
  // party slot without renumbering anyone who is still here.
  const party = [1, 2, 3].find(
    (id) => !a.order.includes(id) && room.seats.every((s) => s.home?.party !== id),
  );
  if (!party || !a.order.includes(0) || !b.order.includes(0))
    throw new VisitRefusal("Leave a free party slot and finish any pending actions first.");
  const leader = b.order.indexOf(0);
  const companions = reserveVisit(b);
  visitWings(b, items, "arrive");
  const home = { map: visitor.map, x: visitor.x, party, companions, leader };
  return {
    seats: [...room.seats, { ...visitor, slot: b.seal(), home, map: host.map, x: host.x, walk: null }],
  };
}

export function returnHome(guest: Seat, items: Items): Seat {
  const { home } = guest;
  if (!home) throw Error("Not a guest");
  const h = Hero.read(guest.slot);
  visitWings(h, items, "leave");
  if (home.companions.length) {
    releaseVisit(h, home.companions);
    if (home.leader) {
      const active = Array.from(h.order, (id, i) => ({ id, member: h.party(i), held: h.held(i) }));
      const hero = active.shift();
      if (!hero) throw Error("No Hero");
      active.splice(home.leader, 0, hero);
      h.replaceRoster(
        Array.from({ length: h.standbyCount }, (_, i) => h.standby(i)),
        active,
      );
    }
  }
  return { ...guest, slot: h.seal(), map: home.map, x: home.x, home: null, walk: null };
}

export function leave(room: Room, hero: string, items: Items): [Room, Room] {
  const guest = room.seats.find((s) => s.hero === hero);
  if (!guest?.home) throw Error("Not a guest");
  return [{ seats: room.seats.filter((s) => s !== guest) }, { seats: [returnHome(guest, items)] }];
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
    } else if (action.kind === "dismissGuest") {
      const h = Hero.read(seat.slot);
      if (seats.length === 1 && inInn(seat.map) && dismiss(h, action.number, action.equipment)) {
        seat.slot = h.seal();
        events.push({ kind: "dismissed", hero, number: action.number });
      } else events.push({ kind: "refusedGuest", hero });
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
