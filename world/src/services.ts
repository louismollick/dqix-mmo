import type { Rom } from "@dqix/rom/rom";
import { strings } from "@dqix/rom/strings";
import { day, period, type readDay } from "./clock.ts";
import type { Hero, Member } from "./hero.ts";
import { addStack } from "./items.ts";
import { jingleDelay } from "./music.ts";
import { exportCard } from "./save.ts";
import { type HeroRules, levelEntry, refreshStats } from "./stats.ts";
import { localized } from "./tables.ts";
import { abbeyAction } from "./vocations.ts";

type Refusal = { kind: "refused"; reason: "choice" | "member" | "gold" | "limit" | "noEffect" | "balance" };
type Paid = { kind: "paid"; gold: number };
type Funds = Pick<Hero, "bank" | "gold">;
type Transfer = { kind: "deposit" | "withdraw"; amount: number };
// Opening refusals take priority over the amount checks.
function unavailable(h: Funds, kind: Transfer["kind"]) {
  if (kind === "deposit") return h.bank >= 999999000 ? "limit" : h.gold < 1000 ? "gold" : null;
  return !h.bank ? "balance" : h.gold >= 9999000 ? "limit" : null;
}
export function bank(
  h: Funds,
  { kind, amount }: Transfer,
): (Refusal | { kind: Transfer["kind"]; amount: number; gold: number; balance: number })[] {
  if (!Number.isSafeInteger(amount) || amount <= 0 || amount % 1000)
    return [{ kind: "refused", reason: "choice" }];
  const reason = unavailable(h, kind);
  if (reason) return [{ kind: "refused", reason }];
  const delta = kind === "deposit" ? amount : -amount;
  if (delta > h.gold) return [{ kind: "refused", reason: "gold" }];
  if (-delta > h.bank) return [{ kind: "refused", reason: "balance" }];
  if (h.gold - delta > 9999999 || h.bank + delta > 999999000) return [{ kind: "refused", reason: "limit" }];
  h.gold -= delta;
  h.bank += delta;
  return [{ kind, amount, gold: h.gold, balance: h.bank }];
}

type TellerAction =
  | { kind: "greet" | "leave" | "cancel" }
  | { kind: "choose"; transfer: Transfer["kind"] }
  | { kind: "receipt"; transfer: Transfer }
  | Transfer;
type TellerEvent =
  | { kind: "message"; key: number; value?: number | "hero" }
  | { kind: "purse"; gold: number }
  | { kind: "menu" }
  | { kind: "amount"; transfer: Transfer["kind"]; maximum: number }
  | { kind: "close" }
  | ReturnType<typeof bank>[number];

// A teller page can contain several localized messages. A new menu, amount
// request or close follows the page after the player advances it.
export function teller(h: Funds, action: TellerAction): TellerEvent[] {
  const events: TellerEvent[] = [];
  function message(key: number, value?: number | "hero") {
    events.push(value === undefined ? { kind: "message", key } : { kind: "message", key, value });
  }
  function balance() {
    if (h.bank) message(1091, h.bank);
    else message(1090, "hero");
  }
  function receipt(transfer: Transfer) {
    message(transfer.kind === "deposit" ? 1011 : 1021, transfer.amount);
    balance();
    events.push({ kind: "purse", gold: h.gold });
  }
  if (action.kind === "greet") {
    message(1000, "hero");
    if (h.bank) message(1002, h.bank);
    else message(1001);
    events.push({ kind: "purse", gold: h.gold }, { kind: "menu" });
    return events;
  }
  if (action.kind === "receipt") receipt(action.transfer);
  else if (action.kind === "leave" || action.kind === "cancel") {
    if (action.kind === "cancel") message(1030);
    balance();
  } else if (action.kind === "choose") {
    const kind = action.transfer;
    const prompt = kind === "deposit" ? 1010 : 1020;
    const reason = unavailable(h, kind);
    if (!reason) {
      const thousands = Math.floor(h.gold / 1000);
      const maximum = kind === "deposit" ? thousands : Math.min(Math.floor(h.bank / 1000), 9999 - thousands);
      message(prompt, kind === "withdraw" ? h.bank : undefined);
      events.push({ kind: "amount", transfer: kind, maximum: maximum * 1000 });
      return events;
    }
    events.push({ kind: "refused", reason });
    message(prompt + (reason === "limit" ? (kind === "deposit" ? 5 : 4) : 3));
    balance();
  } else if ("amount" in action) {
    const result = bank(h, action)[0];
    if (!result) throw Error("Missing bank result");
    events.push(result);
    const prompt = action.kind === "deposit" ? 1010 : 1020;
    if (result.kind === "refused") {
      if (result.reason !== "limit") {
        message(prompt + 2);
        return [...events, ...teller(h, { kind: "choose", transfer: action.kind })];
      }
      message(prompt + 4, 999999000 - h.bank);
      balance();
    } else receipt(action);
  }
  events.push({ kind: "close" });
  return events;
}

type Cycle = ReturnType<typeof readDay>;
type Rest = { kind: "rest"; until: "day" | "night" };
type InnEvent =
  | Refusal
  | Paid
  | ReturnType<typeof day>[number]
  | { kind: "rested"; member: number; hp: number; mp: number };
// UpdateInnLoad selects a localized rate by the one-based counter tag.
// Reception starts its own inn task and does not consult the rate table.
export function readInn(rom: Rom, argument: number | "reception", language = 1) {
  if (argument === "reception") return { variant: argument, pricePerGuest: 3, unattended: false };
  const variant = Math.max(0, argument - 1);
  const rate = strings(localized(rom, `data/scenario/str_in${variant}`, language, "nat"))(10000);
  return { variant, pricePerGuest: rate ? Number.parseInt(rate, 10) : 1, unattended: variant === 14 };
}

export function inn(h: Hero, cycle: Cycle, pricePerGuest: number) {
  if (!Number.isSafeInteger(pricePerGuest) || pricePerGuest < 0 || pricePerGuest > 0x1fffffff)
    throw RangeError("Invalid inn price");
  const guests = Array.from(h.order).filter((_, i) => !h.party(i).npcKind && h.party(i).stat("hp") > 0);
  return { guests, price: guests.length * pricePerGuest, canStayUntilNight: period(h, cycle) !== "night" };
}
// A staffed town inn offers the two wake-up times during the day.
// Payment and recovery happen only after the fade, sleep wait and lock.
export function bookRoom(h: Hero, cycle: Cycle, pricePerGuest: number, until: Rest["until"] | "leave") {
  const quote = inn(h, cycle, pricePerGuest);
  const greeting = {
    key: quote.canStayUntilNight ? 1000 : 1001,
    guests: quote.guests.length,
    price: quote.price,
  };
  if (until === "leave") return { kind: "leave" as const, greeting, key: 1090 };
  if (!quote.guests.length || (!quote.canStayUntilNight && until === "night"))
    return { kind: "refused" as const, greeting, reason: "choice", key: null };
  if (h.gold < quote.price) return { kind: "refused" as const, greeting, reason: "gold", key: 1020 };
  return {
    kind: "sleep" as const,
    greeting,
    key: 1010,
    pricePerGuest,
    until,
    cue: 55,
    ticks: 180,
    finished: false,
  };
}
type Stay = Extract<ReturnType<typeof bookRoom>, { kind: "sleep" }>;

// UpdateInnSleep shuts the windows and starts a 60-tick blackout. The next
// polling update plays the jingle. The 180-tick wait precedes the lock.
// A local reload reaches zone music after queueing and nine loader updates.
// That reload cuts off the jingle before its natural end.
export const innFade = 60 + 2;
export const innReload = 2 + 9 * 2;
export const innReturn = 3 * 2 + 60 + 2 * 2;
export type Sleeping = Stay & { fade: number; reload: number; returning: number };
export function checkIn(stay: Stay): Sleeping {
  return { ...stay, fade: innFade, reload: innReload, returning: innReturn };
}
export function advanceStay(stay: Stay, ticks: number) {
  if (!Number.isSafeInteger(ticks) || ticks < 0) throw RangeError("Invalid inn ticks");
  stay.ticks = Math.max(0, stay.ticks - ticks);
  return stay.ticks === 0;
}
export function wake(h: Hero, cycle: Cycle, stay: Stay) {
  if (stay.finished) throw Error("Stay already settled");
  if (stay.ticks) throw Error("Still asleep");
  const events = rest(h, cycle, stay.pricePerGuest, { kind: "rest", until: stay.until });
  stay.finished = true;
  return { events, key: events[0]?.kind === "paid" ? 1011 : null };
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
export const churchFarewell = 1090;

export function divination(h: Hero, rules: HeroRules) {
  const events: Extract<ChurchEvent, { kind: "divined" }>[] = [];
  const messages = [1020];
  for (const [i, member] of h.order.entries()) {
    const m = h.party(i);
    if (m.npcKind) continue;
    const job = m.vocation,
      level = m.levels[job] ?? 0;
    const remaining =
      level === 99 ? null : Math.max(0, levelEntry(rules, job, level + 1).xp - (m.xp[job] ?? 0));
    messages.push(remaining === null ? 1022 : remaining ? 1021 : 1023);
    events.push({ kind: "divined", member, job, level, remaining });
  }
  messages.push(1070);
  return { messages, events };
}

export function church(h: Hero, rules: HeroRules, a: Prayer): ChurchEvent[] {
  if (a.kind === "church") return [exportCard(a.card, h, a.boundary, a)];
  if (a.kind === "abbey") return abbeyAction(h, rules, a.data, a.action);
  if (a.kind === "divination") return divination(h, rules).events;
  const result = pay(h, a);
  if (result.kind === "refused") return [result];
  return [result, ...applyTreatment(h, rules, a)];
}

function pay(h: Hero, a: Treatment): Paid | Refusal {
  const { member, kind } = a,
    i = h.order.indexOf(member);
  if (i < 0 || h.party(i).npcKind) return { kind: "refused", reason: "member" };
  const cost = churchFee(h.party(i), kind);
  if (cost === null) return { kind: "refused", reason: "noEffect" };
  if (cost > h.gold) return { kind: "refused", reason: "gold" };
  h.gold -= cost;
  return { kind: "paid", gold: h.gold };
}

const prayers = { resurrect: 1030, purify: 1040, uncurse: 1050 };
export function churchOffer(h: Hero, kind: Treatment["kind"], member: number | null) {
  const first = prayers[kind];
  if (member === null) return { messages: [first, 1060, 1070], request: null };
  const i = h.order.indexOf(member);
  if (i < 0 || h.party(i).npcKind) throw Error("Invalid church member");
  const fee = churchFee(h.party(i), kind);
  if (fee === null) return { messages: [first, first + 2, 1070], request: null };
  return { messages: [first, 1061, 1070], request: { kind, member, fee } };
}

type Blessing = { treatment: Treatment; jingle: number; remaining: number };
// The fee is taken on acceptance. The status survives until the
// blessing finishes, including a reconnect between these two steps.
export function confirmPrayer(
  h: Hero,
  request: Treatment & { fee: number },
  yes: boolean,
  playing = true,
): { messages: number[]; wait: Blessing | null } {
  if (!yes) return { messages: [1062, 1070], wait: null };
  const { kind, member, fee } = request;
  const i = h.order.indexOf(member);
  if (i < 0 || churchFee(h.party(i), kind) !== fee) throw Error("Stale church fee");
  const event = pay(h, request);
  if (event.kind === "refused") {
    if (event.reason !== "gold") throw Error("Stale prayer");
    return { messages: [1063, 1070], wait: null };
  }
  return {
    messages: [prayers[kind] + 1],
    wait: { treatment: { kind, member }, jingle: 59, remaining: 198 + jingleDelay(playing) },
  };
}
// One update per church frame after the jingle is queued. The original
// waits through the fade, playback and trailing delay before treating.
export function advancePrayer(h: Hero, rules: HeroRules, wait: Blessing) {
  if (wait.remaining > 1)
    return { wait: { ...wait, remaining: wait.remaining - 1 }, messages: [], events: [] };
  return { wait: null, messages: [1070], events: applyTreatment(h, rules, wait.treatment) };
}
export function applyTreatment(h: Hero, rules: HeroRules, { member, kind }: Treatment) {
  const events: ChurchEvent[] = [],
    m = h.party(h.order.indexOf(member));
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
      if (events.length) refreshStats(m, rules);
    }
    events.push({ kind: "cured", member, status: kind === "purify" ? "poison" : "curse" });
  }
  return events;
}

// The ordinary solo confession ends at the farewell on either answer.
// At the write cue the caller supplies the card and current play time to church().
export function confession(confirm: boolean) {
  return confirm
    ? ([1010, 100, { jingle: 60 }, "write", "stopJingle", 1011, churchFarewell] as const)
    : ([1010, 1012, churchFarewell] as const);
}
