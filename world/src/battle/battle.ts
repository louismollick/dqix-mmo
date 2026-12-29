import type { Hero } from "../hero.ts";
import { arena, B, member, type Observe } from "./arena.ts";
import { actions, type BattleAction } from "./events.ts";
import { type Round, restore, snapshot } from "./record.ts";
import type { Party, Rules } from "./tables.ts";
import type { BattleResult, Choice, Encounter } from "./types.ts";
import { required } from "./types.ts";

export type Battle = {
  encounter: Encounter;
  party: Party;
  revisions: string[];
  round: Round;
  alive: number[];
  suspended: number[];
  escapeAttempts?: number;
  choices: Choice[];
  events: BattleAction[];
  cursor: number;
  result: BattleResult | null;
};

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
): Battle {
  const party = rules.party(heroes, guestSlots);
  const records = Uint8Array.from(party.records);
  increment(records, 0x3c, 3);
  increment(records, 0x78, 2);
  party.records = Array.from(records);
  const z = arena(rules, party, encounter, observe);
  return {
    encounter,
    party,
    revisions: heroes.map((h) => h.revision),
    round: snapshot(z, party.members.length),
    alive: party.members.map(() => 0),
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
      !b.choices.some((c) => c.member === m.id),
  );
  return { kind: "choose", members: members.map((m) => m.id) } as const;
}

export function choose(b: Battle, owner: number, c: Choice): Battle {
  const prompt = wait(b);
  const m = b.party.members.find((m) => m.id === c.member);
  if (!m || prompt.kind !== "choose" || !prompt.members.includes(m.id) || owner !== m.seat)
    throw Error("Unexpected command");
  if (c.kind !== "defend") {
    const enemy = c.target >= 192 && c.target < 192 + b.round.actors.length - b.party.members.length;
    if (!Number.isInteger(c.target) || (!enemy && !b.party.members.some((m) => m.id === c.target)))
      throw Error("Invalid target");
    switch (c.kind) {
      case "attack":
        if (!enemy) throw Error("Invalid attack");
        break;
      case "item":
        if (!Number.isInteger(c.slot) || (m.held[c.slot] ?? -1) < 0) throw Error("Missing item");
        break;
      case "coup": {
        const actor = required(b.round.actors[b.party.members.indexOf(m)]);
        if (!(actor.actionFlags & (1 << 27)) || c.id !== m.coup) throw Error("Unavailable coup");
        break;
      }
      case "spell":
        if (!m.magic.includes(c.id)) throw Error("Unknown spell");
        break;
      case "ability":
        if (!m.abilities.some((a) => a.id === c.id && a.usable)) throw Error("Unavailable ability");
        break;
      default:
        throw Error("Unknown command");
    }
  }
  return { ...b, choices: [...b.choices, c] };
}

// Called after the room has agreed on the missing commands. Suspended
// players remain targets and participate in end-of-round effects.
export function suspend(b: Battle): Battle {
  const prompt = wait(b);
  if (
    b.party.wallets.length < 2 ||
    (b.encounter.script !== null && b.encounter.boss?.kind !== "legacy") ||
    prompt.kind !== "choose" ||
    !prompt.members.length
  )
    throw Error("Cannot suspend");
  return { ...b, suspended: [...prompt.members] };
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
    (target !== 0 && (target < 192 || target >= 192 + b.round.actors.length - 4))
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
  return run(b, rebuild(rules, b, observe), false);
}
function run(b: Battle, z: ReturnType<typeof arena>, flee: boolean): Battle {
  z.turn(b.choices, flee, b.suspended);
  const events = actions(z.mem);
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
        return z.mem.readUInt32LE(B + 0x8e84 + actor.id * 4);
      }),
      records: round.records,
      monsters: Array.from(z.mem.subarray(z.G + 0x75f0, z.G + 0x7ac0)),
      steals: [...b.party.steals, ...z.steals],
    },
    alive,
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
  if (b.party.wallets.length !== 1) throw Error("Unexpected flee attempt");
  return attemptEscape(rules, b, observe);
}

// The room checks Visit votes before calling the same roll as a solo escape.
export function attemptEscape(rules: Rules, b: Battle, observe?: Observe): Battle {
  if (wait(b).kind !== "choose" || b.choices.length || (b.encounter.surprise === 2 && !b.round.turns))
    throw Error("Unexpected flee attempt");
  const z = rebuild(rules, b, observe);
  const able = b.party.members.filter((_, i) => !(required(b.round.actors[i]).status & 0x80009));
  const escaped = z.rollEscape(able.map((m) => m.id));
  b = { ...b, escapeAttempts: (b.escapeAttempts ?? 0) + 1 };
  const records = z.mem.subarray(z.G + 0x7540, z.G + 0x75f0);
  increment(records, 0x34, 3);
  increment(records, 0x74, 2);
  if (!escaped) return run(b, z, true);
  if (b.party.members.every((_, i) => b.round.actors[i]?.hp)) {
    increment(records, 0x38, 3);
    increment(records, 0x76, 2);
  }
  return { ...b, round: snapshot(z, b.party.members.length), result: result(b, b.round.turns, "escaped") };
}
