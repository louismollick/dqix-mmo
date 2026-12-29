import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Menu, MenuRefusal, Source, Use } from "@dqix/wire/menu";
import type { Hero, Member } from "./hero.ts";
import { room } from "./inventory.ts";
import { addStack, itemCount, itemFile, itemRow, removeHeld, removeStack } from "./items.ts";
import { availableSpells } from "./progression.ts";
import { type FieldRandom, next } from "./random.ts";
import { baseStats, type HeroRules, refreshStats } from "./stats.ts";
import { rows } from "./tables.ts";

type Damage = { low: number; high: number; spread: number };
type Action = {
  id: number;
  cost: number;
  ability: boolean;
  effect: number;
  added: number;
  party: boolean;
  damage: Damage | undefined;
  min: number;
  max: number;
  scales: boolean;
  chanceLow: number;
  chanceHigh: number;
};
export function readField(rom: Rom, rules: HeroRules) {
  const actions = new Map<number, Action>(),
    damage = new Map<number, Damage>();
  for (const letter of ["a", "b"]) {
    const archive = unfold(rom.file(`data/prm/actdt_${letter}.gp2`)),
      d = archive[0]?.()[0],
      a = archive[1]?.()[0];
    if (!d || !a) throw Error("Missing field data");
    const amounts = view(d),
      data = view(a);
    for (let i = 0; i < (amounts.getUint32(0, true) & 4095); i++) {
      const row = 4 + i * 8,
        key = amounts.getUint8(row),
        word = amounts.getUint32(row + 4, true);
      if (!damage.has(key))
        damage.set(key, {
          low: (word >>> 10) & 1023,
          high: (word >>> 20) & 1023,
          spread: (amounts.getUint32(row, true) >>> 8) & 1023,
        });
    }
    for (let i = 0; i < (data.getUint32(0, true) & 4095); i++) {
      const row = 4 + i * 60,
        word = data.getUint32(row + 4, true),
        id = word & 4095;
      if (!(data.getUint8(row + 9) & 4) || actions.has(id)) continue;
      const target = data.getUint32(row + 20, true),
        flags = data.getUint32(row + 24, true);
      actions.set(id, {
        id,
        cost: data.getUint8(row + 8),
        ability: ((flags >>> 12) & 15) === 1,
        effect: (flags >>> 5) & 127,
        added: flags & 31,
        party: target >>> 28 === 3,
        damage: damage.get((data.getUint32(row + 8, true) >>> 14) & 255),
        min: (word >>> 12) & 1023,
        max: word >>> 22,
        scales: !!(data.getUint32(row + 16, true) & 0x8000),
        chanceLow: (target >>> 7) & 127,
        chanceHigh: (target >>> 14) & 127,
      });
    }
  }
  const items = new Map<number, Action>(),
    file = itemFile(rom);
  for (let i = 0; i < file.getUint16(0, true); i++) {
    const item = itemRow(file, i),
      a = actions.get(file.getInt16(12 + 32 * i + 20, true));
    if (a && item.category === 8 && ((item.flags >>> 4) & 31) !== 31) items.set(item.id, a);
  }
  const spells = new Map<number, number>();
  for (const { op, arg } of rows(rom.file("data/prm/spelltable.bin")))
    if (op === 102) spells.set(arg(0), arg(1));
  return {
    rules,
    actions,
    items,
    spells,
    skills: rules.skills.filter((s) => s.field).sort((a, b) => a.id - b.id),
  };
}
export type Field = ReturnType<typeof readField>;

const f = Math.fround;
function scale(a: Action, stat: number, low: number, high: number) {
  if (stat <= a.min) return low;
  if (stat >= a.max) return high;
  return low + Math.trunc(f(f((high - low) / (a.max - a.min)) * (stat - a.min)));
}
// RollFieldRestoreAmount rounds at each single-precision operation. Even
// a constant range consumes a draw, as does a target already at full HP.
export function restoreAmount(a: Action, caster: Member, r: FieldRandom) {
  if (a.id === 0x21 || a.id === 411) return 999;
  if (!a.damage) return 0;
  const { low, high, spread } = a.damage;
  const base = a.scales
    ? scale(a, caster.stat("magicalMending"), low, high)
    : f(low + f(next(r) * (high - low)));
  return Math.trunc(f(0.5 + f(base + f(f(next(r) * spread * 2) - spread))));
}
export type FieldEvent =
  | { kind: "refused"; reason: MenuRefusal }
  | { kind: "restored"; member: number; stat: "hp" | "mp"; amount: number }
  | { kind: "cured"; member: number; status: "poison" | "curse" }
  | { kind: "revival"; member: number; hp: number }
  | { kind: "seed"; member: number; action: number; gain: number }
  | { kind: "spent"; member: number; mp: number }
  | { kind: "consumed"; member: number | "bag"; item: number };
const refuse = (reason: MenuRefusal): FieldEvent[] => [{ kind: "refused", reason }];
function seed(m: Member, rules: HeroRules, id: number) {
  if (id === 427) {
    const gain = Math.min(2, 2600 - m.remainingSkillPoints);
    m.remainingSkillPoints += gain;
    return gain;
  }
  const keys = [
    "strength",
    "agility",
    "resilience",
    "deftness",
    "charm",
    "magicalMending",
    "magicalMight",
    "maxHp",
    "maxMp",
  ] as const;
  const index = [421, 423, 424, 422, 428, 426, 425, 262, 263].indexOf(id),
    key = keys[index];
  if (!key) throw Error("Unknown seed");
  const v = new DataView(m.seedBonuses.buffer, m.seedBonuses.byteOffset + 12 * m.vocation, 12),
    off = 4 * Math.floor(index / 3);
  const gain = Math.min(index >= 7 ? 3 : 2, 999 - baseStats(m, rules)[key]);
  v.setUint32(off, v.getUint32(off, true) + (gain << (10 * (index % 3))), true);
  refreshStats(m, rules);
  return gain;
}
export function fieldActions(m: Member, field: Field) {
  const ids = new Set<number>();
  // The menu singles out the learned travel spell before looking at
  // vocation spells. Its action list is compacted separately from the IDs.
  const learned = Array.from({ length: 66 }, (_, i) => i).filter((i) => m.spells.has(i));
  function append(spells: number[], travel: boolean) {
    let i = 0;
    for (const spell of spells) {
      const id = field.spells.get(spell);
      if (id === undefined) continue;
      if ((spells[i++] === 0x3c) === travel && field.actions.has(id)) ids.add(id);
    }
  }
  append(learned, true);
  append(m.vocation ? availableSpells(m, field.rules) : learned, false);
  for (const s of field.skills)
    if (field.actions.get(s.field)?.ability && m.skills.has(s.id)) ids.add(s.field);
  return ids;
}
export function menuAccess(h: Hero, visit: "solo" | "host" | "guest" = "solo") {
  return {
    records: h.flags.has(0x119a),
    skills: h.flags.has(0x119c),
    maps: !!h.treasureMaps[0],
    callToArms: visit === "host" && h.order.includes(0),
    medals: h.medals,
  };
}
type Request = { kind: "use"; from: Source } | { kind: "cast"; member: number; action: number };
function scope(a: Action) {
  if (a.party) return "party";
  if (a.id === 0xa2 || a.id === 0xa4) return "self";
  return a.effect === 18 ? "fallen" : "living";
}
function costFor(action: Action, caster: Member) {
  return caster.skills.has(0x106) ? Math.ceil(action.cost * 0.75) : action.cost;
}
function effects(request: Request) {
  return request.kind === "use" ? [2, 7, 18, 26, 29, 79, 80] : [2, 7, 18, 43, 87];
}
// The field menu checks ownership and available MP before asking for a
// target or destination. Pay only once the chosen effect succeeds.
function prepare(h: Hero, field: Field, request: Request, effects: readonly number[]) {
  const { rules } = field,
    from = request.kind === "use" ? request.from : undefined;
  const holder = request.kind === "use" ? request.from.member : request.member;
  const i = h.order.indexOf(holder === "bag" ? 0 : holder);
  if (i < 0 || h.party(i).npcKind) return "member" as const;
  const caster = h.party(i);
  const a = request.kind === "use" ? field.items.get(request.from.item) : field.actions.get(request.action);
  const item = from && rules.items.get(from.item);
  if (from) {
    if (
      item?.category !== 8 ||
      (from.member === "bag" ? !itemCount(h, item) : h.held(i)[from.index] !== from.item)
    )
      return "choice" as const;
    if (!a || !effects.includes(a.effect)) return "native" as const;
  } else {
    if (!a || !fieldActions(caster, field).has(a.id)) return "choice" as const;
    if (!effects.includes(a.effect)) return "native" as const;
  }
  const cost = costFor(a, caster);
  const disabled: MenuRefusal | null =
    holder !== "bag" && caster.status.has(0) ? "dead" : caster.stat("mp") < cost ? "mp" : null;
  function pay(events: FieldEvent[]) {
    if (item && from && item.flags & (1 << 19)) {
      if (from.member === "bag") removeStack(h, item, 1);
      else removeHeld(h.held(i), from.index);
      if (item.flags >>> 31) {
        const b = h.records[0x55] ?? 0;
        h.records[0x55] = (b & 1) | (Math.min(100, (b >>> 1) + 1) << 1);
      }
      events.push({ kind: "consumed", member: holder, item: item.id });
    } else if (holder !== "bag" && cost) {
      caster.setStat("mp", caster.stat("mp") - cost);
      events.push({ kind: "spent", member: holder, mp: cost });
    }
  }
  return { a, holder, caster, pay, cost, disabled };
}

export function prepareUse(h: Hero, field: Field, request: Request, allowed = effects(request)) {
  const offer = prepare(h, field, request, allowed);
  return typeof offer === "string" ? offer : (offer.disabled ?? offer);
}

type Options = Pick<Menu["members"][number]["actions"][number], "scope" | "targets" | "disabled" | "cost">;
export function fieldOptions(h: Hero, field: Field, request: Request, visiting = false): Options {
  const prepared = prepare(h, field, request, effects(request));
  if (typeof prepared === "string") {
    const action = request.kind === "cast" ? field.actions.get(request.action) : undefined;
    const i = request.kind === "cast" ? h.order.indexOf(request.member) : -1;
    return {
      scope: "native",
      targets: [],
      disabled: prepared,
      cost: action && i >= 0 ? costFor(action, h.party(i)) : 0,
    };
  }
  const { a, holder, cost } = prepared;
  const kind = scope(a);
  const targets = Array.from(h.order).filter((id, i) => {
    const m = h.party(i);
    if (m.npcKind || kind === "party") return false;
    return kind === "self" ? id === holder : m.status.has(0) === (kind === "fallen");
  });
  const disabled =
    prepared.disabled ??
    (kind === "party" ? (visiting ? "anotherSeat" : null) : !targets.length ? "target" : null);
  return { scope: kind, targets, disabled, cost };
}

export function fieldUse(
  h: Hero,
  field: Field,
  r: FieldRandom,
  request: Exclude<Use, { kind: "healAll" }>,
): FieldEvent[] {
  const prepared = prepareUse(h, field, request);
  if (typeof prepared === "string") return refuse(prepared);
  const { a, holder, caster, pay } = prepared;
  const { rules } = field;
  const target = request.target;
  if (a.party !== (target === "party")) return refuse("target");
  if (scope(a) === "self" && target !== holder) return refuse("target");
  const events: FieldEvent[] = [];
  for (const member of target === "party" ? h.order : [target]) {
    const j = h.order.indexOf(member);
    if (j < 0) return refuse("target");
    const m = h.party(j);
    if (m.status.has(0) !== (a.effect === 18)) {
      if (a.party) continue;
      return refuse("target");
    }
    if (a.effect === 29) {
      const gain = seed(m, rules, a.id);
      if (gain) events.push({ kind: "seed", member, action: a.id, gain });
    } else if (a.effect === 18) {
      let hp = m.stat("maxHp");
      if (a.id === 0x27) hp = Math.ceil(hp / 2);
      if (a.id === 0x26) {
        const chance = scale(a, caster.stat("magicalMending"), a.chanceLow, a.chanceHigh);
        hp = Math.min(99, Math.trunc(f(next(r) * 100))) < chance ? Math.ceil((hp * (chance - 25)) / 100) : 0;
      }
      if (hp) {
        m.status.bytes[0] = (m.status.bytes[0] ?? 0) & 4;
        m.setStat("hp", hp);
      }
      events.push({ kind: "revival", member, hp });
    } else if (a.effect === 87) {
      const gear = Array.from(m.equipment, (id) => rules.items.get(id)).filter(
        (piece) => piece && piece.flags & (1 << 18),
      );
      for (const piece of gear) if (piece && !room(h, piece)) return refuse("full");
      if (m.status.has(2)) {
        m.status.set(2, false);
        for (const piece of gear)
          if (piece?.gear) {
            addStack(h, piece, 1);
            m.equipment[piece.gear.slot] = -1;
          }
        // Removing curses returns the gear but leaves cached stats until the next refresh.
        events.push({ kind: "cured", member, status: "curse" });
      }
    } else {
      if ([2, 26, 79, 80].includes(a.effect)) {
        const stat = a.effect === 26 ? "mp" : "hp",
          old = m.stat(stat);
        const gain = Math.min(restoreAmount(a, caster, r), m.stat(stat === "mp" ? "maxMp" : "maxHp") - old);
        if (gain) {
          m.setStat(stat, old + gain);
          events.push({ kind: "restored", member, stat, amount: gain });
        }
      }
      if (([7, 43, 79, 80].includes(a.effect) || a.added === 5) && m.status.has(1)) {
        m.status.set(1, false);
        events.push({ kind: "cured", member, status: "poison" });
      }
    }
  }
  if (!events.length) return refuse("noEffect");
  pay(events);
  return events;
}
