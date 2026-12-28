import { day, period, type readDay } from "./clock.ts";
import type { Hero, Member } from "./hero.ts";
import { addStack } from "./items.ts";
import { exportCard } from "./save.ts";
import { type HeroRules, levelEntry } from "./stats.ts";
import { abbeyAction } from "./vocations.ts";

type Refusal = { kind: "refused"; reason: "choice" | "member" | "gold" | "limit" | "noEffect" | "balance" };
type Paid = { kind: "paid"; gold: number };
type Transfer = { kind: "deposit" | "withdraw"; amount: number };
export function bank(
  h: Hero,
  { kind, amount }: Transfer,
): (Refusal | { kind: Transfer["kind"]; amount: number; gold: number; balance: number })[] {
  if (!Number.isSafeInteger(amount) || amount <= 0 || amount % 1000)
    return [{ kind: "refused", reason: "choice" }];
  // The teller checks whether the counter can open before accepting digits (02168d3c).
  if (kind === "deposit" && h.bank >= 999999000) return [{ kind: "refused", reason: "limit" }];
  if (kind === "withdraw" && h.bank && h.gold >= 9999000) return [{ kind: "refused", reason: "limit" }];
  const delta = kind === "deposit" ? amount : -amount;
  if (delta > h.gold) return [{ kind: "refused", reason: "gold" }];
  if (-delta > h.bank) return [{ kind: "refused", reason: "balance" }];
  if (h.gold - delta > 9999999 || h.bank + delta > 999999000) return [{ kind: "refused", reason: "limit" }];
  h.gold -= delta;
  h.bank += delta;
  return [{ kind, amount, gold: h.gold, balance: h.bank }];
}

type Cycle = ReturnType<typeof readDay>;
type Rest = { kind: "rest"; until: "day" | "night" };
type InnEvent =
  | Refusal
  | Paid
  | ReturnType<typeof day>[number]
  | { kind: "rested"; member: number; hp: number; mp: number };
export function inn(h: Hero, cycle: Cycle, pricePerGuest: number) {
  if (!Number.isSafeInteger(pricePerGuest) || pricePerGuest < 0 || pricePerGuest > 0x1fffffff)
    throw RangeError("Invalid inn price");
  const guests = Array.from(h.order).filter((_, i) => !h.party(i).npcKind && h.party(i).stat("hp") > 0);
  return { guests, price: guests.length * pricePerGuest, canStayUntilNight: period(h, cycle) !== "night" };
}
export function rest(h: Hero, cycle: Cycle, pricePerGuest: number, { until }: Rest): InnEvent[] {
  const { guests, price, canStayUntilNight } = inn(h, cycle, pricePerGuest);
  if (!guests.length || (!canStayUntilNight && until === "night"))
    return [{ kind: "refused", reason: "choice" }];
  if (price > h.gold) return [{ kind: "refused", reason: "gold" }];
  h.gold -= price;
  const events: InnEvent[] = [{ kind: "paid", gold: h.gold }];
  for (const member of guests) {
    const m = h.party(h.order.indexOf(member)),
      hp = m.stat("maxHp"),
      mp = m.stat("maxMp");
    m.setStat("hp", hp);
    m.setStat("mp", mp);
    events.push({ kind: "rested", member, hp, mp });
  }
  events.push(...day(h, cycle, { kind: "setTime", time: until }));
  return events;
}

const conditions = { resurrect: 0, purify: 1, uncurse: 2 };
type Treatment = { kind: keyof typeof conditions; member: number };
export function churchFee(m: Member, kind: Treatment["kind"]) {
  if (!m.status.has(conditions[kind])) return null;
  const level = m.levels[m.vocation] ?? 0;
  if (kind === "resurrect") return Math.floor((level * level + 20) / 20) * 10;
  return kind === "purify" ? 5 : level * 30;
}
type Prayer =
  | Treatment
  | { kind: "divination" }
  | { kind: "church"; map: number; card: Uint8Array; boundary: Parameters<typeof exportCard>[2] }
  | { kind: "abbey"; data: Parameters<typeof abbeyAction>[2]; action: Parameters<typeof abbeyAction>[3] };
type ChurchEvent =
  | Refusal
  | Paid
  | ReturnType<typeof exportCard>
  | ReturnType<typeof abbeyAction>[number]
  | { kind: "divined"; member: number; job: number; level: number; remaining: number | null }
  | { kind: "revived"; member: number; hp: number }
  | { kind: "cured"; member: number; status: "curse" | "poison" }
  | { kind: "removed"; member: number; item: number; returned: boolean };
export function church(h: Hero, rules: HeroRules, a: Prayer): ChurchEvent[] {
  if (a.kind === "church") return [exportCard(a.card, h, a.boundary, a)];
  if (a.kind === "abbey") return abbeyAction(h, rules, a.data, a.action);
  const events: ChurchEvent[] = [];
  if (a.kind === "divination") {
    for (const [i, member] of h.order.entries()) {
      const m = h.party(i);
      if (m.npcKind) continue;
      const job = m.vocation,
        level = m.levels[job] ?? 0;
      const remaining =
        level === 99 ? null : Math.max(0, levelEntry(rules, job, level + 1).xp - (m.xp[job] ?? 0));
      events.push({ kind: "divined", member, job, level, remaining });
    }
    return events;
  }
  const { member, kind } = a,
    i = h.order.indexOf(member);
  if (i < 0 || h.party(i).npcKind) return [{ kind: "refused", reason: "member" }];
  const m = h.party(i),
    cost = churchFee(m, kind);
  if (cost === null) return [{ kind: "refused", reason: "noEffect" }];
  if (cost > h.gold) return [{ kind: "refused", reason: "gold" }];
  h.gold -= cost;
  events.push({ kind: "paid", gold: h.gold });
  if (kind === "resurrect") {
    if (!m.stat("hp")) m.setStat("hp", m.stat("maxHp"));
    m.status.bytes[0] = (m.status.bytes[0] ?? 0) & 4;
    events.push({ kind: "revived", member, hp: m.stat("hp") });
  } else {
    m.status.set(conditions[kind], false);
    if (kind === "uncurse") {
      // 0215a740 walks the live equipment records. The save has two
      // appearance slots where the live records have three.
      for (const [slot, id] of m.equipment.entries()) {
        const item = rules.items.get(id);
        if (!item?.gear || !(item.flags & (1 << 18))) continue;
        const returned = addStack(h, item, 1) === 1;
        m.equipment[slot] = -1;
        if (slot !== 7 && slot !== 8) h.flags.set(0x113f);
        events.push({ kind: "removed", member, item: id, returned });
      }
    }
    events.push({ kind: "cured", member, status: kind === "purify" ? "poison" : "curse" });
  }
  return events;
}
