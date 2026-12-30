import type { MenuRefusal, MenuRequest } from "@dqix/wire/menu";
import type { Examination, FieldAction, FightRequest, PartyChoice } from "@dqix/wire/room";
import type { Effect } from "@dqix/wire/stream";
import type { Showing } from "./chapters.ts";
import type { ServiceWait } from "./counters.ts";
import type { Challenge, Journey } from "./expedition.ts";
import { boundary, quickSave } from "./field/trip.ts";
import { type Field, position, ready, running } from "./fields.ts";
import {
  decideFight,
  enterFight,
  type Fight,
  fightFor,
  joinFight,
  nearby,
  releaseMonster,
  type Skip,
  startFight,
  watching,
} from "./fights.ts";
import { Hero } from "./hero.ts";
import { dismiss, inInn } from "./inn.ts";
import type { Items } from "./items.ts";
import { type Music, music } from "./music.ts";
import { type Seat as Companion, releaseVisit, reserveVisit, visitWings } from "./party.ts";
import { required } from "./records.ts";
import { exportCard } from "./save.ts";
import { applyTreatment } from "./services.ts";
import { type Buy, roomPurchase, type Shop } from "./shop.ts";
import type { HeroRules } from "./stats.ts";
import { finishAbbeyChange } from "./vocations.ts";

export const walkMs = 33;
type Place = { map: number; x: number; trip: Journey | null };
export type Seat = Place & {
  hero: string;
  slot: Uint8Array;
  choice?: number;
  departing?: boolean;
  touching?: number;
  contact?: true;
  spent?: number[];
  challenge?: Challenge;
  pendingMap?: number[];
  examine?: boolean;
  // B is down (null) or has a direction waiting for the next field update.
  gesture?: number | null;
  menu?: true;
  lastItems?: "everyday" | "important";
  serviceWait?: ServiceWait;
  music?: Music;
  showing?: Showing;
  audience?: string[];
  // Fractions of play time survive changes of map and party.
  frames?: number;
  visiting?: number;
  home: (Place & { party: number; companions: Companion[]; leader: number; world: string }) | null;
  walk: { direction: number; left: number; due: number } | null;
};
export type Room = { seats: Seat[]; fights: Fight[] };
export type Choice = { hero: string } & (
  | { kind: "field"; action: FieldAction }
  | { kind: "save" | "confirmMix"; previous: Uint8Array; items: Items }
  | { kind: "menu"; action: MenuRequest["action"]; language?: number | undefined }
  | { kind: "fight"; request: FightRequest | Skip }
  | { kind: "buy"; shop: Shop; order: Buy }
  | { kind: "dismissGuest"; number: number; equipment: Uint8Array }
  | { kind: "walk"; direction: number; steps: number }
);
export type RoomEvent = { hero: string } & (
  | { kind: "purchase"; result: ReturnType<typeof roomPurchase> }
  | { kind: "dismissed"; number: number }
  | { kind: "refusedGuest" }
  | { kind: "walking" }
  | ({ kind: "moved"; map?: number; changed?: boolean } & ReturnType<typeof position>)
  | { kind: "answered"; examination?: Examination }
  | { kind: "refused"; reason?: MenuRefusal }
);

export function alone(hero: string, slot: Uint8Array, trip: Journey | null = null): Room {
  const h = Hero.read(slot);
  return {
    fights: [],
    seats: [
      { hero, slot, trip, map: h.map, x: trip?.leader.x ?? h.position?.x ?? 0, home: null, walk: null },
    ],
  };
}

export class VisitRefusal extends Error {}

function unlocked(h: Hero) {
  // Main story record zero unlocks the inn even during a regional chapter.
  const [chapter = 0, step = 0] = h.storyRecords;
  return chapter > 3 || (chapter === 3 && step >= 1);
}

export function join(room: Room, guest: Room, bothHaveLogs: boolean, items: Items, field?: Field): Room {
  const host = room.seats[0],
    visitor = guest.seats[0];
  if (
    !host ||
    host.home ||
    !visitor ||
    guest.seats.length !== 1 ||
    visitor.home ||
    room.seats.some((s) => s.hero === visitor.hero)
  )
    throw new VisitRefusal("Finish the current Visit first.");
  if (host.trip?.grotto || visitor.trip?.grotto) throw new VisitRefusal("Leave the grotto first.");
  if (room.seats.length >= 4) throw new VisitRefusal("This Visit is full.");
  if (![...room.seats, visitor].every((s) => ready(s) && !s.departing))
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
  const home = {
    world: b.suspendWorld(),
    map: visitor.map,
    x: visitor.x,
    trip: visitor.trip,
    party,
    companions,
    leader,
  };
  b.visitWorld(a);
  const guestSeat = { ...visitor, slot: b.seal(), home, map: host.map, x: host.x, walk: null };
  if (host.trip) {
    if (!field || !visitor.trip) throw Error("Missing field");
    b.quick = true;
    b.map = host.map;
    guestSeat.trip = field.visit(b, host.trip, visitor.trip, party);
    guestSeat.slot = b.seal();
    guestSeat.x = guestSeat.trip.leader.x;
  }
  return { fights: [], seats: [...room.seats, guestSeat] };
}

export function returnHome(guest: Seat, items: Items, rules?: HeroRules): Seat {
  const { home } = guest;
  if (!home) throw Error("Not a guest");
  const h = Hero.read(guest.slot);
  // The church collected payment at confirmation. Finish the treatment before
  // the travelling roster is replaced and the remaining animation discarded.
  if (guest.serviceWait && "treatment" in guest.serviceWait)
    applyTreatment(h, required(rules), guest.serviceWait.treatment);
  if (guest.serviceWait && "request" in guest.serviceWait)
    finishAbbeyChange(h, required(rules), guest.serviceWait);
  h.resumeWorld(home.world);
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
  const seat = {
    ...guest,
    slot: h.seal(),
    map: home.map,
    x: home.x,
    trip: home.trip,
    home: null,
    walk: null,
  };
  // Unfinished personal prompts belong to the Visit, never the home field.
  delete seat.serviceWait;
  delete seat.showing;
  // A full map book leaves an earned reward pending even after returning home.
  delete seat.examine;
  delete seat.gesture;
  delete seat.menu;
  delete seat.departing;
  delete seat.touching;
  delete seat.contact;
  delete seat.challenge;
  return seat;
}

// Keep the live slots on the map if its first free seat transfers, leaves
// or starts fighting. The new owner keeps its own field and spawn clocks.
function rosters(room: Room) {
  const maps = new Map<number, { owner: string; monsters: Journey["monsters"] }>();
  for (const s of room.seats)
    if (s.trip && !maps.has(s.map) && !fightFor(room, s.hero))
      maps.set(s.map, { owner: s.hero, monsters: s.trip.monsters });
  return (next: Room) => {
    for (const [map, { owner, monsters }] of maps) {
      const actor = next.seats.find((s) => s.map === map && !fightFor(next, s.hero));
      if (actor?.trip && actor.hero !== owner) actor.trip.monsters = structuredClone(monsters);
    }
  };
}

export function leave(room: Room, hero: string, items: Items, rules?: HeroRules): [Room, Room] {
  const guest = room.seats.find((s) => s.hero === hero);
  if (!guest?.home) throw Error("Not a guest");
  if (fightFor(room, hero)) throw Error("Still in battle");
  const seats = room.seats.filter((s) => s !== guest);
  const host = seats[0];
  if (host?.audience) {
    host.audience = host.audience.filter((id) => id !== hero);
    const f = fightFor(room, host.hero);
    if (f?.arriving && !host.audience.length) delete f.arriving;
  }
  const remaining = { fights: room.fights, seats };
  rosters(room)(remaining);
  return [remaining, { fights: [], seats: [returnHome(guest, items, rules)] }];
}

// A room made entirely of visitors lasts only for the pending fight.
// Finished participants keep their results and resume their own world.
export function endVisit(room: Room, items: Items, rules?: HeroRules): Room[] {
  const groups: Room[] = [];
  for (const seat of room.seats) {
    const fight = fightFor(room, seat.hero);
    if (fight) {
      if (!seat.home) throw Error("Host still in battle");
      let group = groups.find((r) => r.fights[0] === fight);
      if (!group) {
        group = { seats: [], fights: [fight] };
        groups.push(group);
      }
      group.seats.push(seat);
    } else {
      const home = seat.home ? returnHome(seat, items, rules) : seat;
      if (!seat.home) for (const f of room.fights) releaseMonster(home, f);
      delete home.audience;
      delete home.touching;
      delete home.departing;
      groups.push({ seats: [home], fights: [] });
    }
  }
  return groups;
}

// A portable card and the live room have different purposes. Keep the
// in-progress scene, clocks and field rolls untouched when writing the card.
function saveAt(seat: Seat, multi: boolean, card: Uint8Array, items: Items) {
  const t = seat.trip;
  if (!t || seat.serviceWait || seat.examine || seat.gesture !== undefined || seat.pendingMap || seat.walk)
    return;
  const visit = seat.home ? "guest" : multi ? "host" : "solo";
  const h = Hero.read(seat.home ? returnHome(seat, items).slot : seat.slot);
  if (t.scene.type === "service") {
    const state = boundary(t, visit);
    if (t.scene.name === "church") return exportCard(card, h, state, { kind: "church", map: seat.map });
    return;
  }
  return quickSave(card, h, t, visit, "menu");
}

function partyChoice(a: FieldAction): a is PartyChoice {
  return (
    a.kind === "order" ||
    a.kind === "allocate" ||
    a.kind === "standBy" ||
    a.kind === "call" ||
    a.kind === "dismiss" ||
    a.kind === "zoom"
  );
}

// One result per choice in order, then any movement due on the server clock.
export function step(
  room: Room,
  actions: readonly Choice[],
  tick: number,
  field: Field,
  frame = !actions.length,
  cursor = 0,
) {
  const seats = room.seats.map((s) => ({ ...s }));
  const events: RoomEvent[] = [];
  const sounds: { seat: Seat; effect: Effect }[] = [];
  const saves = new Map<string, Uint8Array>();
  const next: Room = { seats, fights: room.fights.slice() };
  const transfer =
    seats.length > 1 && (frame || actions.some((a) => a.kind === "field" && a.action.kind === "examine"))
      ? rosters(room)
      : undefined;
  for (const action of actions) {
    const { hero } = action;
    const seat = seats.find((s) => s.hero === hero);
    if (!seat) throw Error("No seat");
    if (fightFor(next, hero) || action.kind === "fight") {
      const ok =
        action.kind === "fight" &&
        field.combat &&
        decideFight(next, field.combat, hero, action.request, cursor + events.length + 1, tick);
      events.push(
        ok
          ? { kind: "answered", hero, ...(typeof ok === "object" && { examination: ok }) }
          : { kind: "refused", hero },
      );
      continue;
    }
    if (watching(next, hero)) {
      events.push({ kind: "refused", hero });
      continue;
    }
    if ("previous" in action) {
      let result =
        action.kind === "save"
          ? saveAt(seat, seats.length > 1, action.previous, action.items)
          : field.desks?.confirmMix(seat, action.previous, seats.length > 1);
      // The guest mixes with the travelling roster but saves the home roster.
      if (action.kind === "confirmMix" && result?.kind === "saved" && seat.home && seat.trip) {
        result = exportCard(
          action.previous,
          Hero.read(returnHome(seat, action.items).slot),
          boundary(seat.trip, "guest"),
          { kind: "alchemy" },
        );
        if (result.kind !== "saved") throw Error("Failed to save the guest mixture");
      }
      if (result?.kind === "saved") saves.set(hero, result.card);
      events.push({ kind: result?.kind === "saved" ? "answered" : "refused", hero });
      continue;
    }
    if (action.kind === "field") {
      if (partyChoice(action.action)) {
        const reason = field.desks ? field.desks.apply(seat, action.action, seats.length > 1) : "closed";
        events.push(reason ? { kind: "refused", hero, reason } : { kind: "answered", hero });
        continue;
      }
      if (
        action.action.kind === "examine" &&
        field.combat &&
        ready(seat) &&
        joinFight(next, seat, field.combat.rules, cursor + events.length + 1)
      ) {
        events.push({ kind: "answered", hero });
        continue;
      }
      const stop = action.action.kind === "stop";
      if (stop) {
        seat.walk = null;
        if (seat.gesture === null) delete seat.gesture;
      }
      const ok = stop || (!seat.menu && field.act?.(next, seat, action.action, tick));
      events.push({ kind: ok ? "answered" : "refused", hero });
      continue;
    }
    if (action.kind === "menu") {
      const a = action.action;
      let reason: MenuRefusal | undefined;
      if (a.kind === "openMenu") {
        if (seat.trip && ready(seat)) {
          seat.walk = null;
          seat.menu = true;
        } else reason = "busy";
      } else if (a.kind === "closeMenu") {
        if (seat.menu) delete seat.menu;
        else reason = "closed";
      } else if (a.kind === "leaveShop") {
        const scene = seat.trip?.scene;
        if (
          scene?.type !== "service" ||
          scene.name !== "shop" ||
          !field.act?.(next, seat, { kind: "close" }, tick)
        )
          reason = "closed";
      } else
        reason = field.desks ? field.desks.apply(seat, a, seats.length > 1, action.language, tick) : "closed";
      events.push(reason ? { kind: "refused", hero, reason } : { kind: "answered", hero });
      continue;
    }
    const scene = seat.trip?.scene;
    const service = scene?.type === "service" ? scene : null;
    const shop = service?.name === "shop" ? field.desks?.shops.get(service.args[0] ?? -1) : undefined;
    if (
      seat.trip &&
      (action.kind === "walk"
        ? !running(seat)
        : action.kind === "buy"
          ? !shop
          : service?.name !== "reception")
    ) {
      events.push({ kind: "refused", hero });
      continue;
    }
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
      const result = roomPurchase(h, shop ?? action.shop, action.order);
      if (result[0]?.kind === "paid") seat.slot = h.seal();
      events.push({ kind: "purchase", hero, result });
    }
  }
  if (frame && seats.some((s) => !fightFor(next, s.hero) && (s.trip || (s.walk && s.walk.due <= tick)))) {
    const previous = seats.map((s) => ({
      scene: s.trip?.scene,
      map: s.map,
      wait: !!s.serviceWait,
      line: s.showing?.state.message,
      page: s.showing?.page?.index,
      save: s.showing?.state.saveRemaining,
      closing: !!s.showing?.state.closing,
      task: s.trip?.pending?.kind,
      gesture: s.gesture,
    }));
    field.advance(next, tick, (seat, effect) => sounds.push({ seat, effect }));
    for (const [i, seat] of seats.entries()) {
      if (fightFor(next, seat.hero)) continue;
      const walk = seat.walk;
      if (!seat.trip && (!walk || walk.due > tick)) continue;
      seat.walk =
        walk && walk.left > 1 && (!seat.trip || running(seat))
          ? { ...walk, left: walk.left - 1, due: tick + walkMs }
          : null;
      const was = previous[i];
      const changed =
        was?.scene !== seat.trip?.scene ||
        was?.map !== seat.map ||
        was?.wait !== !!seat.serviceWait ||
        was?.line !== seat.showing?.state.message ||
        was?.page !== seat.showing?.page?.index ||
        was?.save !== seat.showing?.state.saveRemaining ||
        was?.closing !== !!seat.showing?.state.closing ||
        was?.gesture !== seat.gesture ||
        was?.task !== seat.trip?.pending?.kind;
      events.push({
        kind: "moved",
        ...(changed && { changed: true }),
        hero: seat.hero,
        ...position(seat),
        ...(seat.trip && { map: seat.map }),
      });
    }
  }
  const host = seats[0];
  const shared = host && fightFor(next, host.hero);
  if (frame && shared?.arriving && --shared.arriving === 0) {
    if (!field.combat) throw Error("Missing battle rules");
    delete shared.arriving;
    for (const s of seats) {
      if (!host?.audience?.includes(s.hero) || s.map !== host.map || fightFor(next, s.hero)) continue;
      enterFight(next, shared, s, field.combat.rules, cursor + events.length);
      const event = events.find((e) => e.hero === s.hero && e.kind === "moved");
      if (event?.kind === "moved") event.changed = true;
    }
  }
  for (const seat of seats) {
    if (!seat.contact || fightFor(next, seat.hero)) continue;
    if (!field.combat) throw Error("Missing battle rules");
    const trip = seat.trip;
    if (!trip) throw Error("Missing contact");
    const pending = trip.pending;
    const origin =
      (pending?.kind === "contact" ? trip.monsters.find((m) => m.slot === pending.slot)?.point : null) ??
      trip.leader;
    const group = seats.filter((s) => {
      if (s === seat) return true;
      if (s.map !== seat.map || fightFor(next, s.hero) || s.contact || !s.trip || s.departing) return false;
      if (trip.scene.type === "battle" && seat.audience) return seat.audience.includes(s.hero);
      if (!ready(s)) return false;
      if (trip.grotto || trip.scene.type === "battle") return true;
      return !s.trip.cooldown && !s.trip.ladder.active && nearby(s.trip.leader, origin);
    });
    // Shared chapters launch the local party first. The other consoles
    // enter after the 18-tick transition, before command selection.
    const audience = trip.scene.type === "battle" && seat.audience && group.length > 1;
    const f = startFight(
      audience ? [seat] : group,
      seat,
      field.combat,
      BigInt(tick) * 33514n,
      cursor + events.length,
    );
    if (audience) f.arriving = 9;
    next.fights.push(f);
    for (const s of group) {
      const event = events.find((e) => e.hero === s.hero && e.kind === "moved");
      if (event?.kind === "moved") event.changed = true;
    }
  }
  transfer?.(next);
  for (const event of events) {
    // Cursor advances for every movement. A prompt instead survives
    // unrelated ticks and other seats' choices, until its own page changes.
    if (
      event.kind === "answered" ||
      event.kind === "dismissed" ||
      (event.kind === "purchase" && event.result[0]?.kind !== "refused") ||
      (event.kind === "moved" && event.changed)
    ) {
      const seat = next.seats.find((s) => s.hero === event.hero);
      if (seat?.trip) seat.choice = (seat.choice ?? 0) + 1;
    }
  }
  if (field.combat && events.some((e) => e.kind === "moved" || e.kind === "answered"))
    for (const seat of seats)
      if (seat.trip)
        seat.music = music(
          field.combat.data,
          seat,
          seats.length > 1,
          !!fightFor(next, seat.hero),
          tick,
          frame,
          host?.showing?.shared && watching(next, seat.hero) ? host : seat,
          fightFor(next, seat.hero)?.rewards?.tick,
        );
  for (const { seat, effect } of sounds)
    if (seat.music) {
      seat.music.effects ??= [];
      seat.music.effects.push(effect);
    }
  return { room: next, events, saves };
}
