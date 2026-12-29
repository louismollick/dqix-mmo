import { type Hero, Member } from "./hero.ts";
import { addStack, giveItem, type Items, recordObtained, takeItem } from "./items.ts";
import { type HeroRules, refreshStats } from "./stats.ts";

export function roster(h: Hero) {
  const waiting = Array.from({ length: h.standbyCount }, (_, i) => h.standby(i));
  const active = Array.from(h.order, (id, i) => ({ id, member: h.party(i), held: h.held(i) }));
  return { waiting, active };
}
export function register(h: Hero, m: Member, guest = false) {
  const { waiting, active } = roster(h);
  if (waiting.length + active.length >= 13) return -1;
  let id = 0;
  while (waiting.some((x) => x.standbyId === id)) id++;
  const copy = new Member(m.record.slice());
  copy.record[0] = id | (guest ? 128 : 0);
  h.replaceRoster([...waiting, copy], active);
  return id;
}
export type Seat = { seat: number; standby: number; held: number[] };
type PartyAction =
  | { kind: "order"; ids: number[] }
  | { kind: "standBy"; member: number }
  | { kind: "call"; standby: number }
  | { kind: "dismiss"; standby: number };
type PartyEvent =
  | { kind: "refused"; reason: "member" | "hero" | "protected" | "full" | "order" }
  | { kind: "ordered"; ids: number[] }
  | { kind: "called" | "waiting"; standby: number; member: number }
  | { kind: "dismissed"; standby: number }
  | { kind: "returned" | "lost"; item: number };
function bench(h: Hero, member: number, guest: boolean) {
  const { waiting, active } = roster(h);
  const entry = active.find((x) => x.id === member);
  if (!entry) throw RangeError("Unknown seat");
  let standby = 0;
  while (waiting.some((x) => x.standbyId === standby)) standby++;
  entry.member.record[0] = standby | (guest ? 128 : 0);
  const held = Array.from(entry.held);
  h.replaceRoster(
    [...waiting, entry.member],
    active.filter((x) => x !== entry),
  );
  return { seat: member, standby, held };
}
// Guests borrow Wings for the Visit. The discovery survives the trip home.
export function visitWings(h: Hero, items: Items, phase: "arrive" | "leave") {
  const wings = items.get(0x5612);
  if (!wings) throw Error("Missing Visit item");
  if (phase === "leave") return takeItem(h, wings, 1, true);
  // The original records discovery even if there is no room in the bag.
  recordObtained(h, wings);
  return giveItem(h, wings, 1);
}

export function reserveVisit(h: Hero): Seat[] {
  const companions = Array.from(h.order).filter((id) => id !== 0);
  return companions.map((id) => bench(h, id, true));
}
export function releaseVisit(h: Hero, seats: Seat[]) {
  const { active, waiting } = roster(h);
  for (const seat of seats) {
    const i = waiting.findIndex((x) => x.standbyId === seat.standby);
    const m = waiting[i];
    if (!m || !((m.record[0] ?? 0) & 128) || seat.held.length !== 8 || active.some((x) => x.id === seat.seat))
      throw Error("Invalid reserved seat");
    const member = new Member(m.record.slice());
    member.record[0] = 0;
    active.push({ id: seat.seat, member, held: Int16Array.from(seat.held) });
    waiting.splice(i, 1);
  }
  h.replaceRoster(waiting, active);
}

export function partyAction(h: Hero, rules: HeroRules, a: PartyAction): PartyEvent[] {
  const { active, waiting } = roster(h);
  const events: PartyEvent[] = [];
  function give(id: number) {
    const item = rules.items.get(id);
    if (item && (item.gear || item.category === 8))
      events.push({ kind: addStack(h, item, 1) ? "returned" : "lost", item: id });
  }
  if (a.kind === "order") {
    if (
      a.ids.length !== active.length ||
      new Set(a.ids).size !== active.length ||
      active.some((x) => !a.ids.includes(x.id))
    )
      return [{ kind: "refused", reason: "order" }];
    active.sort((x, y) => a.ids.indexOf(x.id) - a.ids.indexOf(y.id));
    h.replaceRoster(waiting, active);
    return [{ kind: "ordered", ids: a.ids.slice() }];
  }
  if (a.kind === "standBy") {
    if (a.member === 0) return [{ kind: "refused", reason: "hero" }];
    const entry = active.find((x) => x.id === a.member);
    if (!entry || entry.member.npcKind) return [{ kind: "refused", reason: "member" }];
    if (waiting.length >= 8 + h.extraStandbySlots) return [{ kind: "refused", reason: "full" }];
    for (const item of entry.held) if (item > 0) give(item);
    const { standby } = bench(h, a.member, false);
    events.push({ kind: "waiting", member: a.member, standby });
    return events;
  }
  const standby = a.standby,
    i = waiting.findIndex((x) => x.standbyId === standby);
  const m = waiting[i];
  if (!m) return [{ kind: "refused", reason: "member" }];
  const flags = m.record[0] ?? 0;
  if (flags & 128) return [{ kind: "refused", reason: "protected" }];
  if (a.kind === "dismiss") {
    if (flags & 64 || m.preset) return [{ kind: "refused", reason: "protected" }];
    for (const slot of rules.menuOrder) give(m.equipment[slot] ?? -1);
    events.push({ kind: "dismissed", standby });
  } else {
    const id = [3, 2, 1].find((id) => !h.order.includes(id));
    if (id === undefined) return [{ kind: "refused", reason: "full" }];
    m.record[0] = 0;
    m.takenVocations.set(m.vocation);
    refreshStats(m, rules);
    for (const worn of m.equipment) {
      const piece = rules.items.get(worn);
      if (piece?.gear) recordObtained(h, piece);
    }
    active.push({ id, member: m, held: new Int16Array(8).fill(-1) });
    h.flags.set(0x784);
    events.push({ kind: "called", member: id, standby });
  }
  waiting.splice(i, 1);
  h.replaceRoster(waiting, active);
  return events;
}
