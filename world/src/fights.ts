import { view } from "@dqix/rom/rom";
import type { FightRequest, FightView } from "@dqix/wire/room";
import { panelItems } from "./battle/arena.ts";
import { advance, type Battle, choose, flee, joint, resolve, start, suspend, wait } from "./battle/battle.ts";
import { battleSeed, encounter } from "./battle/encounter.ts";
import { type Spending, settle } from "./battle/rewards.ts";
import type { Rules } from "./battle/tables.ts";
import { calendar, type counters } from "./counters.ts";
import { expeditions } from "./expedition.ts";
import { eventBattle } from "./field/encounters.ts";
import { beginFight, leaveFight } from "./field/fight.ts";
import { sceneStep } from "./field/scene.ts";
import { area, arrive, ground, type Places } from "./field/trip.ts";
import { finishBoss } from "./grotto/visit.ts";
import { Hero } from "./hero.ts";
import { roster } from "./party.ts";
import { required } from "./records.ts";
import type { Room } from "./room.ts";
import { battleQuests } from "./script.ts";

export function combat(data: Places, rules: Rules, desks: ReturnType<typeof counters>) {
  return {
    data,
    rules,
    desks,
    caves: expeditions(data, rules.code),
    quests: battleQuests((n) => view(data.rom.file(`data/scenario/quest_btl_${n}.stb`))),
  };
}
type Combat = ReturnType<typeof combat>;
type Answer = {
  seat: number;
  tick: number;
  offer?: boolean;
  flee: boolean;
  joint?: { id: number; target?: number };
};
export type Fight = {
  battle: Battle;
  prompt: number;
  phase: FightView["phase"];
  answers: Answer[];
  rewards?: { tick: number; votes: Answer[]; skills: number[][]; choices: Spending["choices"] };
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
export function startFight(room: Room, { rules, data, desks }: Combat, cycles: bigint, prompt: number) {
  const host = required(room.seats[0]),
    trip = required(host.trip ?? undefined);
  const heroes = room.seats.map((s) => Hero.read(s.slot));
  const owner = room.seats.findIndex((s) => s.hero === host.contactBy);
  const caller = required(heroes[owner]);
  let formation: Battle["encounter"];
  const scene = room.seats[owner]?.trip?.scene;
  if (scene?.type === "battle") {
    formation = eventBattle(data.encounters, scene.script, {
      public: ((BigInt(trip.field.hi) << 32n) | BigInt(trip.field.lo)).toString(16),
      field: trip.random.seed,
      cycles,
    });
    trip.pending = { kind: "battle", slot: null };
  } else if (host.challenge) {
    const { monster, boss } = host.challenge;
    formation = {
      script: boss ? 1 : null,
      lead: monster,
      ...(boss && { boss }),
      groups: [{ monster, count: 1 }],
      surprise: 0 as const,
      seeds: {
        public: ((BigInt(trip.field.hi) << 32n) | BigInt(trip.field.lo)).toString(16),
        field: trip.random.seed,
        battle: battleSeed(cycles),
      },
    };
    trip.pending = { kind: "battle", slot: null };
    delete host.challenge;
  } else {
    const { hit, seeds } = beginFight(required(heroes[0]), data, trip, cycles);
    formation = encounter(rules, rules.party([caller]), hit, seeds);
  }
  // 02163db4 supplies a temporary ally only when object 1 is free.
  if (formation.script === 0x1a && !caller.order.includes(1) && room.seats.length === 1) {
    const { waiting, active } = roster(caller);
    active.push({ id: 1, member: desks.openingCompanion(), held: new Int16Array(8).fill(-1) });
    caller.replaceRoster(waiting, active);
    host.slot = caller.seal();
  }
  const slots = room.seats.slice(1).map((s) => required(s.home?.party));
  const battle = start(rules, heroes, { ...formation, owner }, undefined, slots);
  const fight: Fight = { battle, prompt, phase: "command", answers: [] };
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
    !f.answers.some((a) => a.seat === i) && (f.phase !== "command" || members(f, i).length) ? [i] : [],
  );
}

// As on the running server, a companion or scripted encounter blocks
// skipping a command. Passive results may still be acknowledged.
export function canSkip(f: Fight) {
  const b = f.battle;
  return (
    f.phase === "rewards" ||
    f.phase === "recap" ||
    (f.phase === "command" &&
      b.party.members.length === b.party.wallets.length &&
      (b.encounter.script === null || b.encounter.boss?.kind === "legacy"))
  );
}

// BattleCoOpOptions lists unique actions in vocation order, then the
// option to keep each member's individual move.
function jointOptions(b: Battle) {
  const options = new Set<number>();
  for (const m of b.party.members.toSorted((a, b) => a.job - b.job))
    if (m.joint && (b.encounter.script === null || m.joint !== 0x20a)) options.add(m.joint);
  return [...options, 0];
}
function validVote(b: Battle, vote: NonNullable<Answer["joint"]>) {
  const { id, target = 0 } = vote;
  return (
    jointOptions(b).includes(id) &&
    (target === 0 || (!!id && target >= 192 && !!b.round.actors[4 + target - 192]?.enemy))
  );
}

// The original counts one ballot per console, including one for a host
// with companions. A unique plurality wins. Ties leave four separate moves.
function winningVote(votes: Answer[]) {
  const groups = new Map<number, { count: number; id: number; target: number }>();
  for (const { joint } of votes) {
    if (!joint) continue;
    const { id, target = 0 } = joint;
    const key = id * 256 + target;
    const entry = groups.get(key) ?? { count: 0, id, target };
    entry.count++;
    groups.set(key, entry);
  }
  const [first, second] = [...groups.values()].sort((a, b) => b.count - a.count);
  return first && first.count !== second?.count ? first : undefined;
}

function canOffer(b: Battle, seat: number) {
  const boss = b.encounter.boss;
  return seat === 0 && boss?.kind === "legacy" && boss.level < 99 && b.result?.outcome === "victory";
}

export function fightView(f: Fight, seat: number): FightView {
  const b = f.battle,
    pending = waiting(f).includes(seat);
  return {
    phase: f.phase,
    ...(pending && f.rewards?.skills[seat]?.length && { skillMember: f.rewards.skills[seat]?.[0] }),
    ...(pending && f.phase === "joint" && { options: jointOptions(b) }),
    prompt: f.prompt,
    round: b.round.turns,
    waiting: pending,
    members: pending ? members(f, seat) : [],
    enemies: b.round.actors.slice(b.party.members.length).flatMap((a, i) => (a.hp ? [192 + i] : [])),
    ...(pending && f.phase === "recap" && canOffer(b, seat) && { canOffer: true }),
    split: f.phase === "recap" && b.fleeResult === "split",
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
function answer(f: Fight, seat: number, r: FightRequest, tick: number, rules: Rules) {
  if (!waiting(f).includes(seat)) return false;
  const vote: Answer = { seat, tick, flee: r.type === "flee" };
  if (r.type === "recap") {
    if (f.phase !== "recap" || (r.offer !== undefined && !canOffer(f.battle, seat))) return false;
    if (r.offer) vote.offer = true;
  } else if (f.phase === "joint") {
    if (r.type !== "submitTurn" || r.commands.length || !r.coOp || !validVote(f.battle, r.coOp)) return false;
    vote.joint = r.coOp;
  } else if (f.phase !== "command") return false;
  else if (r.type === "flee" && f.battle.party.wallets.length > 1) {
    f.battle = choose(f.battle, seat, { kind: "flee", member: required(members(f, seat)[0]) });
  } else if (r.type === "submitTurn") {
    if (r.commands.length !== members(f, seat).length) return false;
    let b = f.battle;
    try {
      for (const c of r.commands) {
        const { member, kind, target } = c;
        const actor = required(b.party.members.find((m) => m.id === member));
        if (kind === "defend") {
          if (target !== undefined) return false;
          b = choose(b, seat, { member, kind });
        } else if (kind === "coup") {
          b = choose(b, seat, { member, kind, target: target ?? 0, id: actor.coup });
        } else {
          if (target === undefined) return false;
          if (kind === "item") {
            if (
              panelItems(actor, b.party.itemOrder)[c.slot] !== c.id ||
              !rules.itemRow(c.id)?.readUInt16LE(22)
            )
              return false;
            b = choose(b, seat, { member, kind, slot: c.slot, target });
          } else if (kind === "attack") b = choose(b, seat, { member, kind, target });
          else if (kind === "ability" || kind === "spell")
            b = choose(b, seat, { member, kind, target, id: c.id });
        }
      }
      if (r.coOp) {
        if (
          b.party.wallets.length !== 1 ||
          r.commands.length !== 4 ||
          !r.commands.every((c) => c.kind === "coup") ||
          !validVote(b, r.coOp)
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

// Replay settlement on copies with the original timers. The held choice list
// is enough to reconstruct every private page without publishing a partial award.
function settlement(
  room: Room,
  b: Battle,
  { rules, quests, caves }: Combat,
  votes: Answer[],
  tick: number,
  choices: Spending["choices"],
) {
  const heroes = room.seats.map((s) => Hero.read(s.slot));
  const { month, day } = calendar(tick);
  const spending = { month, day, choices };
  if (b.encounter.boss && b.result?.outcome === "victory") {
    const timers = heroes.map((_, seat) => BigInt(votes.find((v) => v.seat === seat)?.tick ?? tick) * 33514n);
    const boss = finishBoss(
      caves.lib,
      rules,
      heroes,
      required(room.seats[0]?.trip?.grotto),
      b,
      quests,
      votes.some((v) => v.offer),
      timers,
      spending,
    );
    return { result: boss.result, boss };
  }
  return { result: settle(rules, b, heroes, quests, spending) };
}

export function previewRewards(room: Room, combat: Combat) {
  const f = required(room.fight),
    r = required(f.rewards);
  return settlement(room, f.battle, combat, r.votes, r.tick, r.choices);
}

function finish(
  room: Room,
  b: Battle,
  { data, desks, caves }: Combat,
  tick: number,
  { result, boss }: ReturnType<typeof settlement>,
) {
  const host = required(room.seats[0]),
    trip = required(host.trip ?? undefined);
  if (boss) {
    trip.grotto = boss.visit;
    for (const [i, reward] of boss.rewards.entries())
      if (reward?.kind === "full") required(room.seats[i]).pendingMap = reward.pending;
  }
  delete host.contactBy;
  const home = required(result.participants[0]).returnMap;
  const destination = home ? area(data, home) : null;
  const leader = required(result.participants[0]).hero;
  // Thirteen two-tick updates elapse during the field reload. All seats
  // currently join combat, so there is no active field roster to preserve.
  leaveFight(
    trip,
    result.publicSeed,
    destination
      ? { kind: "transfer", seed: result.seed }
      : {
          kind: "cleared",
          seed: result.seed,
          elapsedTicks: 26,
          geom: trip.grotto
            ? caves.level(leader, trip.grotto).geom
            : ground(leader, data, area(data, host.map), trip),
        },
  );
  for (const [i, { hero }] of result.participants.entries()) {
    const s = required(room.seats[i]);
    const t = required(s.trip ?? undefined);
    if (b.encounter.script === 0x1a && !i && b.party.members.some((m) => m.id === 1 && m.npc === 1)) {
      const { waiting, active } = roster(hero);
      hero.replaceRoster(
        waiting,
        active.filter((m) => m.id !== 1),
      );
    }
    if (t.scene.type === "battle" && i === b.encounter.owner) {
      const a = area(data, s.map);
      const group = { size: b.party.members.length, visiting: room.seats.length > 1 };
      sceneStep(
        hero,
        data,
        a,
        t,
        desks.script(a, s, group),
        { type: "battleResult", result: result.result },
        calendar(tick),
      );
    }
    if (destination) {
      if (hero.quick) hero.map = destination.id;
      s.trip = arrive(hero, data, destination, t);
      s.map = destination.id;
      s.x = s.trip.leader.x;
    } else t.cooldown = trip.cooldown;
    s.slot = hero.seal();
  }
  delete room.fight;
}

export function decideFight(
  room: Room,
  combat: Combat,
  seat: number,
  r: FightRequest | Skip,
  next: number,
  tick: number,
) {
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
  } else if (f.rewards) {
    if (r.type !== "reward" || !waiting(f).includes(seat)) return false;
    const action = r.action,
      pending = required(f.rewards.skills[seat]);
    if (action.kind !== "defer") {
      if (action.member !== pending[0]) return false;
      if (action.kind === "allocate") {
        if (!action.choices.length) return false;
        const choices = [
          ...f.rewards.choices,
          ...action.choices.map((c) => ({ ...c, seat, member: action.member })),
        ];
        try {
          settlement(room, f.battle, combat, f.rewards.votes, f.rewards.tick, choices);
        } catch (e) {
          if (e instanceof Error && e.message === "Invalid skill allocation") return false;
          throw e;
        }
        f.rewards.choices = choices;
      }
      pending.shift();
      return true;
    }
    f.answers.push({ seat, tick, flee: false });
    if (waiting(f).length) return true;
  } else {
    if (r.type === "reward" || !answer(f, seat, r, tick, rules)) return false;
    if (waiting(f).length) return true;
  }
  if (f.rewards) {
    finish(room, f.battle, combat, f.rewards.tick, previewRewards(room, combat));
    return true;
  }
  f.prompt = next;
  let b = f.battle;
  const votes = f.answers;
  f.answers = [];
  if (f.phase === "recap") {
    while (wait(b).kind === "action") b = advance(b);
    if (b.result) {
      const proposed = settlement(room, b, combat, votes, tick, []);
      if (b.result.outcome !== "victory") finish(room, b, combat, tick, proposed);
      else {
        const skills = proposed.result.participants.map(({ hero, events }) =>
          events.flatMap((e) =>
            e.kind === "level" && hero.party(hero.order.indexOf(e.member)).remainingSkillPoints
              ? [e.member]
              : [],
          ),
        );
        f.phase = "rewards";
        f.battle = b;
        f.rewards = { tick, votes, skills, choices: [] };
      }
    } else {
      f.battle = b;
      command(f, rules);
    }
    return true;
  }
  if (b.party.wallets.length === 1 && votes[0]?.flee) f.battle = flee(rules, b);
  else {
    if (r.type === "skip")
      b = suspend(
        b,
        room.seats.flatMap((s, i) => (r.absent.includes(s.hero) ? [i] : [])),
      );
    if (
      f.phase === "command" &&
      b.party.wallets.length > 1 &&
      b.choices.length === 4 &&
      b.choices.every((c) => c.kind === "coup") &&
      jointOptions(b).length > 1
    ) {
      f.phase = "joint";
      return true;
    }
    const choice = winningVote(votes);
    if (choice?.id) b = joint(b, 0, choice.id, choice.target);
    f.battle = resolve(rules, b);
  }
  f.phase = "recap";
  return true;
}
