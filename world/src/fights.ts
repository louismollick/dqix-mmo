import { view } from "@dqix/rom/rom";
import type { FightRequest, FightView } from "@dqix/wire/room";
import {
  advance,
  attemptEscape,
  type Battle,
  choose,
  joint,
  resolve,
  start,
  suspend,
  wait,
} from "./battle/battle.ts";
import { encounter } from "./battle/encounter.ts";
import { settle } from "./battle/rewards.ts";
import type { Rules } from "./battle/tables.ts";
import { beginFight, leaveFight } from "./field/fight.ts";
import { area, arrive, type Places } from "./field/trip.ts";
import { Hero } from "./hero.ts";
import { required } from "./records.ts";
import type { Room } from "./room.ts";
import { battleQuests } from "./script.ts";

export function combat(data: Places, rules: Rules) {
  return {
    data,
    rules,
    quests: battleQuests((n) => view(data.rom.file(`data/scenario/quest_btl_${n}.stb`))),
  };
}
type Combat = ReturnType<typeof combat>;
type Answer = { seat: number; flee: boolean; joint?: { id: number; target?: number } };
export type Fight = {
  battle: Battle;
  prompt: number;
  phase: "command" | "recap";
  answers: Answer[];
  split: boolean;
};
// Only the server can supply the absent seats. A browser gets an opaque offer id.
export type Skip = { type: "skip"; prompt: number; absent: string[] };

function command(f: Fight, rules: Rules) {
  const w = wait(f.battle);
  if (w.kind !== "choose") throw Error("Expected commands");
  f.phase = "command";
  if (!w.members.length) {
    f.battle = resolve(rules, f.battle);
    f.phase = "recap";
  }
}
export function startFight(room: Room, { rules, data }: Combat, cycles: bigint, prompt: number) {
  const host = required(room.seats[0]),
    trip = required(host.trip ?? undefined);
  const heroes = room.seats.map((s) => Hero.read(s.slot));
  const caller = required(heroes[room.seats.findIndex((s) => s.hero === host.contactBy)]);
  const { hit, seeds } = beginFight(required(heroes[0]), data, trip, cycles);
  const formation = encounter(rules, rules.party([caller]), hit, seeds);
  const slots = room.seats.slice(1).map((s) => required(s.home?.party));
  const battle = start(rules, heroes, formation, undefined, slots);
  const fight: Fight = { battle, prompt, phase: "command", answers: [], split: false };
  command(fight, rules);
  return fight;
}

function members(f: Fight, seat: number) {
  const w = wait(f.battle);
  if (w.kind !== "choose" || f.phase !== "command") return [];
  return f.battle.party.members.filter((m) => m.seat === seat && w.members.includes(m.id)).map((m) => m.id);
}

export function waiting(f: Fight) {
  return f.battle.party.wallets.flatMap((_, i) =>
    !f.answers.some((a) => a.seat === i) && (f.phase === "recap" || members(f, i).length) ? [i] : [],
  );
}

// As on the running server, a companion or scripted encounter blocks
// skipping a command. Passive results may still be acknowledged.
export function canSkip(f: Fight) {
  const b = f.battle;
  return (
    f.phase === "recap" ||
    (b.party.members.length === b.party.wallets.length &&
      (b.encounter.script === null || b.encounter.boss?.kind === "legacy"))
  );
}

export function fightView(f: Fight, seat: number): FightView {
  const b = f.battle,
    pending = waiting(f).includes(seat);
  return {
    phase: f.phase,
    prompt: f.prompt,
    round: b.round.turns,
    waiting: pending,
    members: pending ? members(f, seat) : [],
    enemies: b.round.actors.slice(b.party.members.length).flatMap((a, i) => (a.hp ? [192 + i] : [])),
    split: f.split,
    ...(b.result && { outcome: b.result.outcome }),
    actions:
      f.phase === "recap"
        ? b.events.map((e) => ({
            action: e.action,
            actors: e.actors.map((a) => a.id),
            targets: e.targets.map((t) => ({ id: t.id, amounts: t.results.map((r) => r.amount) })),
          }))
        : [],
  };
}

// Validate the whole owner's batch against an immutable battle before accepting
// any command. A bad second member must not use the first member's turn.
function answer(f: Fight, seat: number, r: FightRequest) {
  if (!waiting(f).includes(seat)) return false;
  const vote: Answer = { seat, flee: r.type === "flee" };
  if (r.type === "recap") {
    if (f.phase !== "recap") return false;
  } else if (f.phase !== "command") return false;
  else if (r.type === "submitTurn") {
    if (r.commands.length !== members(f, seat).length) return false;
    let b = f.battle;
    try {
      for (const c of r.commands) {
        const { member, kind, target } = c;
        const actor = required(b.party.members.find((m) => m.id === member));
        if (kind === "defend") {
          if (target !== undefined) return false;
          b = choose(b, seat, { member, kind });
        } else {
          if (target === undefined) return false;
          if (kind === "item") {
            if (actor.held[c.slot] !== c.id) return false;
            b = choose(b, seat, { member, kind, slot: c.slot, target });
          } else if (kind === "attack") b = choose(b, seat, { member, kind, target });
          else if (kind === "coup") b = choose(b, seat, { member, kind, target, id: actor.coup });
          else if (kind === "ability" || kind === "spell")
            b = choose(b, seat, { member, kind, target, id: c.id });
        }
      }
      if (r.coOp) {
        const { id, target = 0 } = r.coOp;
        if (
          !r.commands.every((c) => c.kind === "coup") ||
          b.party.members.length !== 4 ||
          (id && !b.party.members.some((m) => m.joint === id)) ||
          (id === 0x20a && b.encounter.script !== null) ||
          (target !== 0 && (target < 192 || target >= 192 + b.round.actors.length - 4))
        )
          return false;
        vote.joint = r.coOp;
      }
    } catch {
      return false;
    }
    f.battle = b;
  }
  f.answers.push(vote);
  return true;
}

function finish(room: Room, b: Battle, { rules, data, quests }: Combat) {
  const host = required(room.seats[0]),
    trip = required(host.trip ?? undefined);
  const result = settle(
    rules,
    b,
    room.seats.map((s) => Hero.read(s.slot)),
    quests,
  );
  leaveFight(trip, result.publicSeed, result.seed);
  delete host.contactBy;
  const home = required(result.participants[0]).returnMap;
  const destination = home ? area(data, home) : null;
  for (const [i, { hero }] of result.participants.entries()) {
    const s = required(room.seats[i]);
    const t = required(s.trip ?? undefined);
    if (destination) {
      if (!i && hero.quick) hero.map = destination.id;
      s.trip = arrive(hero, data, destination, t);
      s.map = destination.id;
      s.x = s.trip.leader.x;
    } else t.cooldown = trip.cooldown;
    s.slot = hero.seal();
  }
  delete room.fight;
}

export function decideFight(room: Room, combat: Combat, seat: number, r: FightRequest | Skip, next: number) {
  const f = room.fight;
  if (!f || r.prompt !== f.prompt) return false;
  const { rules } = combat;
  if (r.type === "skip") {
    const pending = waiting(f);
    if (
      !canSkip(f) ||
      !pending.length ||
      r.absent.includes(required(room.seats[seat]).hero) ||
      !pending.every((i) => r.absent.includes(required(room.seats[i]).hero))
    )
      return false;
  } else {
    if (!answer(f, seat, r)) return false;
    if (waiting(f).length) return true;
  }
  f.prompt = next;
  f.split = false;
  let b = f.battle;
  const votes = f.answers;
  f.answers = [];
  if (f.phase === "recap") {
    while (wait(b).kind === "action") b = advance(b);
    if (b.result) finish(room, b, combat);
    else {
      f.battle = b;
      command(f, rules);
    }
    return true;
  }
  if (votes.some((a) => a.flee)) {
    const stay = votes.some(
      (a) =>
        !a.flee &&
        b.party.members.some((m, i) => m.seat === a.seat && !(required(b.round.actors[i]).status & 0x80019)),
    );
    if (stay) {
      f.split = true;
      f.battle = { ...b, choices: [] };
      return true;
    }
    f.battle = attemptEscape(rules, { ...b, choices: [] });
  } else {
    if (r.type === "skip") b = suspend(b);
    const choice = votes[0]?.joint;
    if (
      choice?.id &&
      b.choices.length === 4 &&
      votes.every((v) => v.joint?.id === choice.id && v.joint.target === choice.target)
    )
      b = joint(b, 0, choice.id, choice.target ?? 0);
    f.battle = resolve(rules, b);
  }
  f.phase = "recap";
  return true;
}
