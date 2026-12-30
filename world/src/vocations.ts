import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { award, readAccolades } from "./collection.ts";
import { type Hero, type Member, revocationFlag } from "./hero.ts";
import { owner } from "./inventory.ts";
import { addStack, giveItem, type ItemEvent, itemCount, removeStack } from "./items.ts";
import { type HeroRules, refreshStats } from "./stats.ts";

export function readAbbey(rom: Rom, modules = readProgram(rom)) {
  const data = modules.find((m) => m.name === "ov003");
  if (!data) throw Error("Missing abbey overlay");
  const v = view(data.bytes);
  const advanced = [];
  for (let at = 0x0217f304 - data.base; v.getUint32(at, true); at += 4) advanced.push(v.getUint32(at, true));
  const start = 0x0217f2bc - data.base;
  const slots = data.bytes.slice(start, start + 8);
  const rewards = Array.from({ length: 13 }, (_, i) => v.getInt16(0x0217f2e8 - data.base + 2 * i, true));
  const titles = Array.from({ length: 13 }, (_, i) => v.getInt16(0x0217f2ce - data.base + 2 * i, true));
  return { slots, rewards, advanced, titles, accolades: readAccolades(rom) };
}
type Abbey = ReturnType<typeof readAbbey>;
export function vocations(h: Hero, data: Abbey) {
  return [1, 2, 3, 4, 5, 6, ...data.advanced.filter((job) => h.flags.has(0x113f + job))];
}
type Request =
  | { kind: "change"; member: number; job: number; portable: boolean }
  | { kind: "revocate"; member: number };
type Event =
  | ItemEvent
  | ReturnType<typeof award>[number]
  | { kind: "refused"; reason: "dead" | "level" | "cursed" | "vocation" | "unchanged" }
  | { kind: "changed"; member: number; job: number }
  | { kind: "revoked"; member: number; job: number; count: number }
  | { kind: "learnedSpell"; member: number; spell: number };

function outfit(m: Member, job: number) {
  return m.vocationEquipment.subarray((job - 1) * 8, job * 8);
}
function change(h: Hero, m: Member, rules: HeroRules, abbey: Abbey, job: number) {
  const old = outfit(m, m.vocation),
    next = outfit(m, job);
  for (const [i, slot] of abbey.slots.entries()) {
    const id = m.equipment[slot] ?? -1;
    old[i] = id;
    const piece = rules.items.get(id);
    if (piece?.gear) addStack(h, piece, 1);
  }
  m.vocation = job;
  m.takenVocations.set(job);
  const award = rules.items.get(0x4680);
  const missing = next[7] === award?.id && award && !itemCount(h, award);
  for (const [i, slot] of abbey.slots.entries()) {
    let piece = rules.items.get(next[i] ?? -1);
    if (missing && i < 7 && piece?.gear) {
      const flags = piece.gear.data.getUint32(4, true);
      if (!(flags & (1 << (27 + m.sex))) && !(flags & (1 << 29))) {
        next[i] = -1;
        piece = undefined;
      }
    }
    const id = piece?.gear && piece.gear.slot === slot && removeStack(h, piece, 1) ? piece.id : -1;
    if (id > 0 && id !== m.equipment[slot] && slot !== 7 && slot !== 8) h.flags.set(0x113f);
    m.equipment[slot] = id;
  }
  const helmet = m.equipment[0] ?? -1;
  new DataView(m.appearance.buffer, m.appearance.byteOffset).setInt16(
    22,
    helmet > 0 ? 14000 + (helmet % 1000) : -1,
    true,
  );
}
function changed(h: Hero, m: Member) {
  if (h.title >= 700 && h.title < 800) h.title = 700 + 50 * m.sex + m.vocation;
  const records = new DataView(h.records.buffer, h.records.byteOffset);
  for (const [offset, shift] of [
    [0x64, 22],
    [0xc0, 0],
  ] as const) {
    const value = records.getUint32(offset, true);
    if (((value >>> shift) & 1023) < 1023) records.setUint32(offset, value + (1 << shift), true);
  }
}
function trackChange(h: Hero) {
  for (let i = 0; i < (h.questState[0] ?? 0); i++) {
    const at = 6 + 16 * i,
      b = h.questState[at] ?? 0;
    if (b & 2) h.questState[at] = b | 4;
  }
}

// Resolve the confirmed selection. At the abbey both gauges refill.
// A portable change preserves their ratios with single precision rounding.
export function abbeyAction(h: Hero, rules: HeroRules, data: Abbey, a: Request): Event[] {
  return applySelection(h, rules, data, a, false);
}

function applySelection(h: Hero, rules: HeroRules, data: Abbey, a: Request, deferFinish: boolean): Event[] {
  const member = a.member,
    m = owner(h, member)?.member;
  if (!m) return [{ kind: "refused", reason: "member" }];
  const job = a.kind === "change" ? a.job : m.vocation;
  if (!m.vocation || !vocations(h, data).includes(job)) return [{ kind: "refused", reason: "vocation" }];
  if (a.kind === "revocate" && m.levels[job] !== 99) return [{ kind: "refused", reason: "level" }];
  if (m.status.has(0)) return [{ kind: "refused", reason: "dead" }];
  if (m.status.has(2)) return [{ kind: "refused", reason: "cursed" }];
  const events: Event[] = [];
  const ratio = (n: number, d: number) =>
    a.kind === "change" && a.portable ? Math.fround(n / Math.max(1, d)) : 1;
  const hp = ratio(m.stat("hp"), m.stat("maxHp")),
    mp = ratio(m.stat("mp"), m.stat("maxMp"));
  if (a.kind === "change") {
    if (job === m.vocation) return [{ kind: "refused", reason: "unchanged" }];
    change(h, m, rules, data, job);
    if (member === 0) changed(h, m);
    events.push({ kind: "changed", member, job });
    for (const spell of rules.spells)
      if (spell.job === job && spell.level === 1 && !m.spells.has(spell.id)) {
        m.spells.set(spell.id);
        events.push({ kind: "learnedSpell", member, spell: spell.id });
      }
    if (deferFinish) return events;
    trackChange(h);
  } else {
    m.levels[job] = 1;
    m.xp[job] = 0;
    const count = Math.min(10, (m.revocations[job] ?? 0) + 1);
    m.revocations[job] = count;
    events.push({ kind: "revoked", member, job, count });
    if (!h.flags.has(revocationFlag(job))) {
      h.flags.set(revocationFlag(job));
      const reward = rules.items.get(data.rewards[job] ?? -1);
      if (reward) events.push(...giveItem(h, reward, 1));
    }
    // After any revocation the abbey checks all of the protagonist's
    // vocations, even when a companion was at the counter (021575dc).
    const hero = h.party(h.order.indexOf(0));
    const ids = data.titles.filter((_, job) => job > 0 && (hero.revocations[job] ?? 0) >= 10);
    events.push(...award(h, data.accolades, ids));
  }
  refreshStats(m, rules);
  m.setStat("hp", Math.max(1, Math.trunc(Math.fround(hp * m.stat("maxHp")))));
  m.setStat("mp", Math.trunc(Math.fround(mp * m.stat("maxMp"))));
  return events;
}

type Selection = { member: number } & ({ kind: "change"; job: number } | { kind: "revocate" });
type AbbeyWait = { request: Request; elapsed: number; jingle: number };
type Retry = { member: number };
type Offer = { messages: number[]; selection: Selection | null; retry: Retry | null };

export function chooseVocation(h: Hero, data: Abbey, { member }: Retry, job: number | null): Offer {
  if (job === null) return { messages: [7], selection: null, retry: null };
  if (!vocations(h, data).includes(job)) throw Error("Unavailable vocation");
  const m = owner(h, member)?.member;
  if (!m || m.npcKind) throw Error("Invalid abbey member");
  if (job === m.vocation) return { messages: [48, 9], selection: null, retry: { member } };
  return { messages: [10], selection: { kind: "change", member, job }, retry: null };
}

export function revocationUnlocked(h: Hero) {
  return h.flags.has(0x796);
}

// At the staffed abbey, revocation only appears after its story flag.
// A portable vocation change has its own entry point and healing rule.
export function abbeyOffer(
  h: Hero,
  data: Abbey,
  choice: Selection | { kind: "cancelMember"; service: Selection["kind"] } | null,
): Offer {
  const unlocked = revocationUnlocked(h);
  const messages = [unlocked ? 4 : 2];
  const stop = (...keys: number[]) => ({ messages: [...messages, ...keys], selection: null, retry: null });
  if (!choice) return stop(unlocked ? 5 : 3);
  const service = choice.kind === "cancelMember" ? choice.service : choice.kind;
  if (service === "revocate") {
    if (!unlocked) throw Error("Revocation locked");
    messages.push(14);
    if (
      !h.order.some((_, i) => {
        const a = h.party(i);
        return a.levels[a.vocation] === 99;
      })
    )
      return stop(66);
    if (h.order.length > 1) messages.push(15);
  } else if (h.order.length > 1) messages.push(6);
  if (choice.kind === "cancelMember") {
    if (h.order.length === 1) throw Error("No member prompt");
    return stop(7);
  }
  const { member } = choice;
  const m = owner(h, member)?.member;
  if (!m || m.npcKind) throw Error("Invalid abbey member");
  if (choice.kind === "change") {
    if (m.status.has(0)) return stop(49);
    if (m.status.has(2)) return stop(8);
    const next = chooseVocation(h, data, { member }, choice.job);
    return { ...next, messages: [...messages, 9, ...next.messages] };
  } else {
    if (m.levels[m.vocation] !== 99) return stop(16);
    messages.push(17);
    if (m.status.has(0)) return stop(65);
    if (m.status.has(2)) return stop(18);
    messages.push(19);
  }
  return { messages, selection: choice, retry: null };
}
export function confirmAbbey(
  selection: Selection,
  yes: boolean,
): { messages: number[]; wait: AbbeyWait | null; retry: Retry | null } {
  const change = selection.kind === "change";
  if (!yes)
    return {
      messages: change ? [11] : [20],
      wait: null,
      retry: change ? { member: selection.member } : null,
    };
  return {
    messages: [change ? 12 : 21],
    retry: null,
    wait: {
      request: change ? { ...selection, portable: false } : selection,
      elapsed: 0,
      jingle: 52,
    },
  };
}

const jobWrite = 140;

// Leaving the counter can interrupt the animation after the outfit has
// changed. Only finish the gauges and quest credit, never replay the swap.
export function finishAbbeyChange(h: Hero, rules: HeroRules, { request, elapsed }: AbbeyWait) {
  if (request.kind !== "change" || elapsed <= jobWrite) return;
  const m = owner(h, request.member)?.member;
  if (!m || m.vocation !== request.job) throw Error("Stale abbey change");
  refreshStats(m, rules);
  m.setStat("hp", m.stat("maxHp"));
  m.setStat("mp", m.stat("maxMp"));
  trackChange(h);
}

// One staffed counter update spans two game ticks. The job changes
// after tick 140. Both effects finish on update 187, when the abbey
// restores the gauges and marks quests, or applies the revocation.
export function advanceAbbey(h: Hero, rules: HeroRules, data: Abbey, wait: AbbeyWait) {
  const { request } = wait;
  const elapsed = wait.elapsed + 2;
  let events: Event[] = [];
  if (request.kind === "change" && wait.elapsed <= jobWrite && elapsed > jobWrite)
    events = applySelection(h, rules, data, request, true);
  if (events[0]?.kind === "refused") throw Error("Stale abbey selection");
  if (elapsed < 374) return { wait: { ...wait, elapsed }, messages: [], events };
  if (request.kind === "change") {
    finishAbbeyChange(h, rules, wait);
    return { wait: null, messages: [13], events };
  }
  events = abbeyAction(h, rules, data, request);
  if (events[0]?.kind === "refused") throw Error("Stale abbey selection");
  return {
    wait: null,
    messages: events.some((e) => e.kind === "received") ? [22, 23, 24, 25] : [22, 25],
    events,
  };
}
