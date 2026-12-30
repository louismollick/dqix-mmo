import type { BattleSetup } from "@dqix/wire/battle";
import { type MenuAction, tactics } from "@dqix/wire/menu";
import { Hero } from "../hero.ts";
import { addStack, itemCount, removeStack, restrictions, storage } from "../items.ts";
import { refreshStats } from "../stats.ts";
import { arena, B, member, type Observe, panelItems } from "./arena.ts";
import { type BattleAction, readTurn } from "./events.ts";
import { enemyTargets, options, resolveTarget } from "./options.ts";
import { placeRound, type RoundPlacement } from "./placement.ts";
import { type Round, restore, snapshot } from "./record.ts";
import type { Party, Rules } from "./tables.ts";
import type { BattleResult, Choice, Encounter } from "./types.ts";
import { required } from "./types.ts";

export type Battle = {
  encounter: Encounter;
  party: Party;
  revisions: string[];
  weapons: Record<number, { ids: number[]; counts: number[] }>;
  round: Round;
  alive: number[];
  // The gold counter advances once per console with a living member,
  // even when different companions keep the same party alive each turn.
  localTurns: number[];
  owner: number;
  guestFleeAttempts: number[];
  guests: { records: number[]; monsters: number[] }[];
  fleeResult: "split" | "failed" | "escaped" | null;
  suspended: number[];
  choices: Choice[];
  // A reconnect during the recap must start before the first hit.
  before?: ReturnType<typeof vitals>[];
  viewSeed?: number;
  placement?: RoundPlacement;
  events: BattleAction[];
  cursor: number;
  result: BattleResult | null;
};

export function vitals({ hp, mp, maxHp, maxMp, status }: Round["actors"][number]) {
  return { hp, mp, maxHp, maxMp, status };
}

export function increment(
  records: Uint8Array,
  offset: number,
  size: number,
  amount = 1,
  cap = 2 ** (8 * size) - 1,
) {
  const bytes = Buffer.from(records.buffer, records.byteOffset, records.length);
  bytes.writeUIntLE(Math.min(cap, bytes.readUIntLE(offset, size) + amount), offset, size);
}

export function start(
  rules: Rules,
  heroes: readonly Hero[],
  encounter: Encounter,
  observe?: Observe,
  guestSlots?: readonly number[],
  firstSlot = 0,
): Battle {
  const party = rules.party(heroes, guestSlots, firstSlot);
  const owner = encounter.owner ?? 0;
  if (!Number.isInteger(owner) || owner < 0 || owner >= heroes.length) throw Error("Invalid battle owner");
  const guests = heroes
    .slice(1)
    .map((h) => ({ records: Array.from(h.records.subarray(60)), monsters: Array.from(h.monsters) }));
  for (const local of [party, ...guests]) {
    const records = Uint8Array.from(local.records);
    increment(records, 0x3c, 3);
    increment(records, 0x78, 2);
    local.records = Array.from(records);
  }
  const z = arena(rules, party, encounter, observe);
  return {
    encounter,
    party,
    guests,
    revisions: heroes.map((h) => h.revision),
    weapons: {},
    round: snapshot(z, party.members.length),
    alive: party.members.map(() => 0),
    localTurns: heroes.map(() => 0),
    owner,
    guestFleeAttempts: heroes.map(() => 0),
    fleeResult: null,
    suspended: [],
    choices: [],
    events: [],
    cursor: 0,
    result: null,
  };
}

// Only the protagonist participates in the two forced story losses.
export function unwinnable(b: Battle) {
  const first = b.round.kinds[0]?.monster;
  return first === 0x320 || first === 0x321;
}
export function wait(b: Battle) {
  if (b.cursor < b.events.length) return { kind: "action", event: b.events[b.cursor] } as const;
  if (b.result) return { kind: "result", result: b.result } as const;
  if (b.encounter.surprise === 2 && !b.round.turns)
    return { kind: "choose", members: [] as number[] } as const;
  const members = b.party.members.filter(
    (m, i) =>
      m.tactic === 5 &&
      (!unwinnable(b) || m.id === 0) &&
      !b.suspended.includes(m.id) &&
      b.round.actors[i]?.hp &&
      !(required(b.round.actors[i]).status & 0x80019) &&
      !b.choices.some((c) => c.member === m.id),
  );
  return { kind: "choose", members: members.map((m) => m.id) } as const;
}

function menuMember(b: Battle, seat: number, id: number) {
  const m = b.party.members.find((m) => m.id === id);
  if (
    !m ||
    m.seat !== seat ||
    m.npc ||
    wait(b).kind !== "choose" ||
    b.suspended.includes(id) ||
    b.choices.some((c) => b.party.members.some((a) => a.seat === seat && a.id === c.member)) ||
    (!b.round.turns && b.encounter.surprise === 2)
  )
    throw Error("Unexpected battle menu change");
  return m;
}

// The party menu precedes individual orders. Neither change uses a turn.
export function configure(
  b: Battle,
  seat: number,
  action: Extract<MenuAction, { kind: "setLineup" | "setTactics" }>,
): Battle {
  const m = menuMember(b, seat, action.member);
  if (action.kind === "setTactics") {
    // A guest who starts the fight owns seat zero, but keeps their Visit
    // slot as their protagonist id. Only the host has companions.
    if (
      seat ||
      !m.id ||
      !b.party.local.includes(0) ||
      !b.party.local.includes(m.id) ||
      !tactics.includes(action.tactic)
    )
      throw Error("Invalid tactic");
  } else if (action.row !== "front" && action.row !== "back") throw Error("Invalid row");
  const change =
    action.kind === "setTactics" ? { tactic: action.tactic } : { backRow: action.row === "back" };
  return {
    ...b,
    party: { ...b.party, members: b.party.members.map((a) => (a === m ? { ...a, ...change } : a)) },
  };
}

export function restoreWeapons(rules: Rules, b: Battle, seat: number, hero: Hero) {
  const weapons = b.weapons[seat];
  if (!weapons) return;
  const bag = storage(hero, required(rules.hero.wardrobe[0]));
  bag.ids.set(weapons.ids);
  bag.counts.set(weapons.counts);
}

// A battle has its own equipment bag until settlement. Never expose a
// partner's weapons, including on the panel restored after a disconnect.
export function setupOptions(rules: Rules, b: Battle, seat: number, source: Hero, id: number): BattleSetup {
  const m = menuMember(b, seat, id);
  const local = seat || !source.order.includes(id) ? 0 : id;
  const person = source.party(source.order.indexOf(local));
  const weapon = rules.hero.items.get(required(m.equipment[7]).item);
  const bag = b.weapons[seat] ?? storage(source, required(rules.hero.wardrobe[0]));
  const weapons: number[] = [];
  const at = weapon ? bag.ids.indexOf(weapon.id) : -1;
  const fits = at < 0 ? bag.ids.some((id) => id < 0) : required(bag.counts[at]) < 99;
  if (!weapon || (fits && !(weapon.flags & (1 << 18)))) {
    if (weapon) weapons.push(weapon.id);
    for (const [i, item] of bag.ids.entries()) {
      if (item <= 0 || !bag.counts[i] || item === weapon?.id) continue;
      const next = rules.hero.items.get(item);
      if (next?.gear && !next.category && !restrictions(person, local, next)) weapons.push(item);
    }
  }
  return {
    row: m.backRow ? "back" : "front",
    tactic: local ? (tactics.find((x) => x === m.tactic) ?? null) : null,
    weapon: weapon?.id ?? null,
    weapons,
  };
}

// Selecting the worn weapon takes it off. The old weapon goes into the
// first free bag slot before removing the new one (02176634, case 0x20).
export function changeWeapon(
  rules: Rules,
  b: Battle,
  seat: number,
  source: Hero,
  id: number,
  item: number,
  observe?: Observe,
): Battle {
  const m = menuMember(b, seat, id);
  if (source.revision !== b.revisions[seat]) throw Error("Hero changed during battle");
  const hero = Hero.read(source.seal());
  restoreWeapons(rules, b, seat, hero);
  const local = seat || !hero.order.includes(id) ? 0 : id;
  const i = b.party.members.indexOf(m);
  const person = hero.party(hero.order.indexOf(local));
  person.equipment.set(m.equipment.slice(0, person.equipment.length).map((e) => e.item));
  person.seedBonuses.set(m.seed, m.job * 12);
  hero.held(hero.order.indexOf(local)).set(m.held);
  const old = rules.hero.items.get(required(person.equipment[7]));
  const next = rules.hero.items.get(item);
  if (
    !next?.gear ||
    next.category !== 0 ||
    (old && old.flags & (1 << 18)) ||
    (next !== old && (!itemCount(hero, next) || restrictions(person, local, next)))
  )
    throw Error("Unavailable weapon");
  if (old && addStack(hero, old, 1) !== 1) throw Error("No room for the worn weapon");
  if (next !== old) removeStack(hero, next, 1);
  person.equipment[7] = next === old ? -1 : item;
  refreshStats(person, rules.hero);
  const updated = rules.party([hero]);
  const { equipment, params, abilities, attack, defense, agility, maxMp, magicAndCharm } = required(
    updated.members.find((a) => a.id === local),
  );
  const members = b.party.members.slice();
  // Dismissing the menu rebuilds the panel before the weapon reload.
  // Existing slots point to the new gear until next turn's panel fill.
  const weaponPanel = panelItems(m, b.party.itemOrder).map((v) =>
    v === old?.id ? required(person.equipment[7]) : v,
  );
  members[i] = {
    ...m,
    equipment,
    weaponPanel,
    params,
    abilities,
    attack,
    defense,
    agility,
    maxMp,
    magicAndCharm,
  };
  const bag = storage(hero, next);
  const weapons = { ...b.weapons, [seat]: { ids: Array.from(bag.ids), counts: Array.from(bag.counts) } };
  const party = { ...b.party, members, inventory: seat ? b.party.inventory : updated.inventory };
  const z = rebuild(rules, { ...b, party }, observe);
  z.refreshWeapon(i, !!(next.flags & (1 << 18)));
  const actors = b.round.actors.slice();
  actors[i] = required(snapshot(z, members.length).actors[i]);
  return { ...b, party, weapons, round: { ...b.round, actors } };
}

type Order = { member: number; target?: number } & (
  | { kind: "attack" | "defend" | "flee" }
  | { kind: "item"; slot: number; id?: number }
  | { kind: "coup"; id?: number }
  | { kind: "spell" | "ability"; id: number }
);

export function choose(rules: Rules, b: Battle, owner: number, c: Order): Battle {
  const prompt = wait(b);
  const m = b.party.members.find((m) => m.id === c.member);
  if (!m || prompt.kind !== "choose" || !prompt.members.includes(m.id) || owner !== m.seat)
    throw Error("Unexpected command");
  if (c.kind === "flee") {
    if (b.party.wallets.length === 1) throw Error("Not a Visit");
    // A console casts one vote for its Hero and all its companions.
    const group = b.party.members.filter((actor) => actor.seat === owner);
    const other = b.choices.filter((choice) => !group.some((actor) => actor.id === choice.member));
    return { ...b, choices: [...other, ...group.map(({ id }) => ({ kind: "flee" as const, member: id }))] };
  }
  const page = options(rules, b, c.member);
  const { member, kind } = c;
  let order: Choice;
  if (kind === "defend") {
    if (c.target !== undefined) throw Error("Invalid target");
    order = { kind, member };
  } else if (kind === "attack") {
    if (c.target !== undefined && b.party.members.some((a) => a.id === c.target))
      throw Error("Invalid attack");
    order = { kind, member, target: resolveTarget(b, member, page.attack, c.target) };
  } else if (kind === "item") {
    const move = page.items.find((a) => a.slot === c.slot);
    if (!move || (c.id !== undefined && move.id !== c.id)) throw Error("Missing item");
    order = { kind, member, slot: c.slot, target: resolveTarget(b, member, move, c.target) };
  } else if (kind === "coup") {
    if (c.id !== undefined && c.id !== m.coup) throw Error("Unavailable coup");
    order = { kind, member, id: m.coup, target: resolveTarget(b, member, page.coup, c.target) };
  } else if (kind === "spell" || kind === "ability") {
    const move = (kind === "spell" ? page.spells : page.abilities).find((a) => a.id === c.id);
    order = { kind, member, id: c.id, target: resolveTarget(b, member, move, c.target) };
  } else throw Error("Unknown command");
  return { ...b, choices: [...b.choices, order] };
}

// Called after the room has agreed on the missing commands. Suspended
// players remain targets and participate in end-of-round effects.
export function suspend(b: Battle, absent: readonly number[]): Battle {
  const prompt = wait(b);
  const present = b.party.members.find((m) => !absent.includes(m.seat));
  if (
    b.party.wallets.length < 2 ||
    prompt.kind !== "choose" ||
    !present ||
    absent.some((seat) => !b.party.members.some((m) => m.seat === seat)) ||
    !prompt.members.length ||
    !prompt.members.every((id) => b.party.members.some((m) => m.id === id && absent.includes(m.seat)))
  )
    throw Error("Cannot suspend");
  return { ...b, owner: absent.includes(b.owner) ? present.seat : b.owner, suspended: prompt.members };
}

export function joint(b: Battle, owner: number, id: number, target: number): Battle {
  if (
    owner !== 0 ||
    wait(b).kind !== "choose" ||
    b.choices.length !== 4 ||
    !b.choices.every(
      (c) => c.kind === "coup" && c.id === b.party.members.find((m) => m.id === c.member)?.coup,
    ) ||
    !b.party.members.some((m) => m.joint === id) ||
    (b.encounter.script !== null && id === 0x20a) ||
    !Number.isInteger(target) ||
    (target !== 0 && !enemyTargets(b).includes(target))
  )
    throw Error("Unavailable joint action");
  return { ...b, choices: b.choices.map(({ member }) => ({ kind: "coup", member, id, target })) };
}

function rebuild(rules: Rules, b: Battle, observe?: Observe) {
  const { round, encounter } = b;
  const seeds = { ...encounter.seeds, public: round.publicSeed, battle: round.battleSeed };
  const z = arena(rules, b.party, { ...encounter, seeds }, observe, true);
  restore(z, round);
  return z;
}
function result(b: Battle, turns: number, outcome: BattleResult["outcome"]): BattleResult {
  return { turns, outcome, lead: b.encounter.lead, script: b.encounter.script };
}

export function resolve(rules: Rules, b: Battle, observe?: Observe): Battle {
  const prompt = wait(b);
  if (prompt.kind !== "choose" || prompt.members.length) throw Error("Not ready");
  const z = rebuild(rules, b, observe);
  if (!b.choices.some((c) => c.kind === "flee")) return run(rules, { ...b, fleeResult: null }, z, false);
  // A submitted vote still counts after a drop. A split consumes the round
  // with only the non-fleeing commands and never rolls for escape.
  const split = b.party.members.some(
    (m, i) =>
      !b.suspended.includes(m.id) &&
      !(required(b.round.actors[i]).status & 0x80019) &&
      !b.choices.some((c) => c.member === m.id && c.kind === "flee"),
  );
  return split ? run(rules, { ...b, fleeResult: "split" }, z, false) : attemptEscape(rules, b, z);
}
function run(rules: Rules, b: Battle, z: ReturnType<typeof arena>, flee: boolean): Battle {
  // Each console runs the same turn with a different local protagonist.
  // Read only its private records. The last visible target cannot tell us
  // how many times a monster was enraged or who caused each change.
  const guests = b.guests.map((book, i) => {
    const actor = required(b.party.members.find((m) => m.seat === i + 1));
    const local = rebuild(rules, { ...b, party: { ...b.party, ...book, local: [actor.id] } });
    // An unsuccessful escape already consumed draws before this turn.
    if (flee) local.mem.writeBigUInt64LE(z.mem.readBigUInt64LE(B), B);
    local.turn(b.choices, flee, b.suspended);
    return {
      records: Array.from(local.mem.subarray(local.G + 0x7540, local.G + 0x75f0)),
      monsters: Array.from(local.mem.subarray(local.G + 0x75f0, local.G + 0x7ac0)),
    };
  });
  z.turn(b.choices, flee, b.suspended);
  const { events, coins } = readTurn(z.mem);
  // The original credits a steal on the thief's console. A single shared
  // calculation runs on the host, so award guest steals from the action.
  for (const event of events) {
    if (!event.stolenItem) continue;
    const thief = required(event.actors[0]).id;
    if (!b.party.local.includes(thief)) z.takeItem(thief, event.stolenItem);
  }
  const round = snapshot(z, b.party.members.length);
  // The scene reports success to the script without running victory rewards.
  if (unwinnable(b) && (round.outcome || round.turns === 2)) {
    const actor = required(round.actors[b.party.members.findIndex((m) => m.id === 0)]);
    if (!actor.hp) {
      actor.hp = 1;
      actor.status &= 4;
    }
    round.outcome = 1;
  }
  if (round.outcome > 2) throw Error("Unsupported battle outcome");
  const alive = b.alive.map((v, i) => v + Number(!!b.round.actors[i]?.hp));
  const members = b.party.members.map((m, i) => {
    const at = member(i) + 0x850 + 12 * m.job;
    return {
      ...m,
      held: required(round.actors[i]).held,
      weaponPanel: null,
      equipment: m.equipment.map((_, j) => ({
        item: z.mem.readInt16LE(member(i) + 0x488 + 2 * j),
        active: z.mem.readInt16LE(member(i) + 0x1ac + 32 * j),
      })),
      remainingSkillPoints: z.mem.readUInt16LE(member(i) + 0x564),
      seed: m.job ? Array.from(z.mem.subarray(at, at + 12)) : m.seed,
    };
  });
  return {
    ...b,
    party: {
      ...b.party,
      members,
      wallets: b.party.wallets.map((_, seat) => {
        if (!seat) return z.mem.readUInt32LE(z.G + 0x2a04 + 0xf6c);
        const actor = required(members.find((m) => m.seat === seat));
        // 021e5c7c credits only the acting Hero's console. The host already
        // received its local awards. Guest spending is in the remote wallet.
        const gold = z.mem.readUInt32LE(B + 0x8e84 + actor.id * 4);
        return Math.min(9999999, gold + (coins.get(actor.id) ?? 0));
      }),
      records: round.records,
      monsters: Array.from(z.mem.subarray(z.G + 0x75f0, z.G + 0x7ac0)),
      steals: [...b.party.steals, ...z.steals],
    },
    guests,
    alive,
    localTurns: b.localTurns.map((n, seat) =>
      b.party.members.some((m, i) => m.seat === seat && b.round.actors[i]?.hp) ? n + 1 : n,
    ),
    before: b.round.actors.map(vitals),
    placement: placeRound(rules, b, events),
    round,
    suspended: [],
    choices: [],
    events,
    cursor: 0,
    result: round.outcome ? result(b, round.turns, round.outcome === 1 ? "victory" : "defeat") : null,
  };
}

export function advance(b: Battle): Battle {
  if (wait(b).kind !== "action") throw Error("No action pending");
  return { ...b, cursor: b.cursor + 1 };
}

// A failed attempt consumes the party's commands for this round.
export function flee(rules: Rules, b: Battle, observe?: Observe): Battle {
  if (
    wait(b).kind !== "choose" ||
    b.choices.length ||
    b.party.wallets.length !== 1 ||
    (b.encounter.surprise === 2 && !b.round.turns)
  )
    throw Error("Unexpected flee attempt");
  return attemptEscape(rules, b, rebuild(rules, b, observe));
}

function attemptEscape(rules: Rules, b: Battle, z: ReturnType<typeof arena>): Battle {
  const able = b.party.members.filter((_, i) => !(required(b.round.actors[i]).status & 0x80019));
  const escaped = z.rollEscape(able.map((m) => m.id));
  // Only the console resolving the vote records the attempt. Guest records
  // are applied to that Hero at settlement, including after an owner change.
  if (b.owner === 0) {
    const records = z.mem.subarray(z.G + 0x7540, z.G + 0x75f0);
    recordEscape(records, 1, escaped && partySurvived(b));
  } else {
    const attempts = b.guestFleeAttempts.slice();
    attempts[b.owner] = required(attempts[b.owner]) + 1;
    b = { ...b, guestFleeAttempts: attempts };
  }
  if (!escaped) return run(rules, { ...b, fleeResult: "failed" }, z, true);
  return {
    ...b,
    choices: [],
    suspended: [],
    fleeResult: "escaped",
    round: snapshot(z, b.party.members.length),
    result: result(b, b.round.turns, "escaped"),
  };
}

export function partySurvived(b: Battle) {
  return b.party.members.every((_, i) => !(required(b.round.actors[i]).status & 1));
}

export function recordEscape(records: Uint8Array, attempts: number, success: boolean) {
  increment(records, 0x34, 3, attempts);
  increment(records, 0x74, 2, attempts);
  if (success) {
    increment(records, 0x38, 3);
    increment(records, 0x76, 2);
  }
}
