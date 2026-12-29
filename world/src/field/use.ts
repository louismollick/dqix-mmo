import type { MenuRefusal, NativeChoice } from "@dqix/wire/menu";
import { type Field, type FieldEvent, prepareUse } from "../field.ts";
import type { Hero } from "../hero.ts";
import { itemCount } from "../items.ts";
import { takeOff } from "./flight.ts";
import { canHide } from "./repel.ts";
import { evac, temple, zoom, zoomList } from "./travel.ts";
import type { Places, Trip } from "./trip.ts";

export type PlaceChoice = Extract<NativeChoice, { kind: "nativeItem" | "nativeSpell" }>;
type Effect =
  | FieldEvent
  | { kind: "hidden" | "ceiling" | "safePassage" }
  | Extract<NonNullable<Trip["pending"]>, { kind: "travel" | "zoom" }>;
const refused = (reason: MenuRefusal): Effect[] => [{ kind: "refused", reason }];

function prepare(hero: Hero, field: Field, choice: PlaceChoice, effects: number[]) {
  return prepareUse(
    hero,
    field,
    choice.kind === "nativeItem"
      ? { kind: "use", from: choice.from }
      : { kind: "cast", member: choice.member, action: choice.action },
    effects,
  );
}

function travel(trip: Trip, landing: NonNullable<ReturnType<typeof evac>>) {
  const request = { kind: "travel" as const, arrival: { ...landing, entry: 0, option: 0, companions: [] } };
  trip.pending = request;
  return request;
}

export function usePlace(
  hero: Hero,
  field: Field,
  data: Places,
  trip: Trip,
  choice: PlaceChoice,
  stamp: number,
): Effect[] {
  if (trip.scene.type !== "field" || trip.pending || trip.ladder.active || trip.leader.fall)
    return refused("busy");
  if (choice.kind === "nativeItem" && choice.from.item === 0x56f0) {
    const from = choice.from,
      item = data.items.get(from.item);
    const i = from.member === "bag" ? 0 : hero.order.indexOf(from.member);
    if (
      !item ||
      i < 0 ||
      hero.party(i).npcKind ||
      (from.member === "bag" ? !itemCount(hero, item) : hero.held(i)[from.index] !== from.item)
    )
      return refused("choice");
    const landing = takeOff(data, trip);
    return landing ? [travel(trip, landing)] : refused("noEffect");
  }
  const prepared = prepare(hero, field, choice, [54, 82, 84, 85]);
  if (typeof prepared === "string") return refused(prepared);
  const events: FieldEvent[] = [];
  if (prepared.a.effect === 82) {
    // The spell tests the realm before opening the list. The item skips this check.
    const forced = choice.kind === "nativeSpell" && temple(hero);
    if (forced) return [travel(trip, forced)];
    if (!zoomList(hero, data.travel).length) return refused("noEffect");
    trip.pending = { kind: "zoom", choice };
    return [trip.pending];
  }
  if (prepared.a.effect === 84) {
    const exit = evac(hero, data.travel, data.list, trip.place.id, trip.enteredFrom);
    if (!exit) return refused("noEffect");
    const landing = temple(hero) ?? exit;
    prepared.pay(events);
    return [travel(trip, landing), ...events];
  }
  if (prepared.a.effect === 85) {
    trip.steps.protectedMap = trip.place.id;
    prepared.pay(events);
    return [{ kind: "safePassage" }, ...events];
  }
  if (!canHide(data.list, trip.place.id)) return refused("noEffect");
  trip.repel = { source: choice.kind === "nativeItem" ? "item" : "skill", since: stamp };
  prepared.pay(events);
  return [{ kind: "hidden" }, ...events];
}

// Recheck both the source and destination after a restore. Cancellation,
// hitting a ceiling and forbidden travel all leave the item in place.
export function chooseZoom(hero: Hero, field: Field, data: Places, trip: Trip, id: number | null): Effect[] {
  if (trip.pending?.kind !== "zoom") return refused("busy");
  const { choice } = trip.pending;
  trip.pending = null;
  if (id === null) return [];
  const prepared = prepare(hero, field, choice, [82]);
  if (typeof prepared === "string") return refused(prepared);
  const dest = zoom(hero, data.travel, id);
  if (!dest) return refused("choice");
  const mode = hero.flags.has(0x113a) ? 0 : data.list.teleport.get(trip.place.id);
  if (mode === 1) return [{ kind: "ceiling" }];
  if (mode !== 2) return refused("noEffect");
  const events: FieldEvent[] = [];
  prepared.pay(events);
  if (dest.ship) hero.moveShip(dest.ship);
  return [travel(trip, dest.landing), ...events];
}
