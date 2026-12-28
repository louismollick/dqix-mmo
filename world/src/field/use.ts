import type { MenuRefusal, NativeChoice } from "@dqix/wire/menu";
import { type Field, type FieldEvent, prepareUse } from "../field.ts";
import type { Hero } from "../hero.ts";
import { canHide } from "./repel.ts";
import { evac, temple } from "./travel.ts";
import type { Places, Trip } from "./trip.ts";

type Choice = Extract<NativeChoice, { kind: "nativeItem" | "nativeSpell" }>;
type Effect = FieldEvent | { kind: "hidden" } | Extract<NonNullable<Trip["pending"]>, { kind: "travel" }>;
const refused = (reason: MenuRefusal): Effect[] => [{ kind: "refused", reason }];

export function usePlace(
  hero: Hero,
  field: Field,
  data: Places,
  trip: Trip,
  choice: Choice,
  stamp: number,
): Effect[] {
  if (trip.pending || trip.ladder.active || trip.leader.fall) return refused("busy");
  const prepared = prepareUse(
    hero,
    field,
    choice.kind === "nativeItem"
      ? { kind: "use", from: choice.from }
      : { kind: "cast", member: choice.member, action: choice.action },
    [54, 84],
  );
  if (typeof prepared === "string") return refused(prepared);
  const events: FieldEvent[] = [];
  if (prepared.a.effect === 84) {
    const exit = evac(hero, data.travel, data.list, trip.place.id, trip.enteredFrom);
    if (!exit) return refused("noEffect");
    const landing = temple(hero) ?? exit;
    trip.pending = { kind: "travel", arrival: { ...landing, entry: 0, option: 0, companions: [] } };
    prepared.pay(events);
    return [trip.pending, ...events];
  }
  if (!canHide(data.list, trip.place.id)) return refused("noEffect");
  trip.repel = { source: choice.kind === "nativeItem" ? "item" : "skill", since: stamp };
  prepared.pay(events);
  return [{ kind: "hidden" }, ...events];
}
