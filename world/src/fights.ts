import { type Point, Q } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import type { FightRequest, FightView } from "@dqix/wire/room";
import {
  advance,
  type Battle,
  changeWeapon,
  choose,
  configure,
  flee,
  joint,
  resolve,
  start,
  suspend,
  vitals,
  wait,
} from "./battle/battle.ts";
import { battleSeed, encounter } from "./battle/encounter.ts";
import { examine } from "./battle/examine.ts";
import { enemyTargets, jointMoves, jointOptions } from "./battle/options.ts";
import { type Spending, settle } from "./battle/rewards.ts";
import type { Rules } from "./battle/tables.ts";
import { calendar, type counters } from "./counters.ts";
import { expeditions } from "./expedition.ts";
import { eventBattle } from "./field/encounters.ts";
import { beginFight, leaveFight } from "./field/fight.ts";
import { sceneStep } from "./field/scene.ts";
import { area, arrive, ground, type Places } from "./field/trip.ts";
import { finishBoss } from "./grotto/visit.ts";
import { Hero, readName } from "./hero.ts";
import { roster } from "./party.ts";
import { required } from "./records.ts";
import type { Room, Seat } from "./room.ts";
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
  // Seat indexes in Battle are local to this ordered list, independent of Visit departures.
  heroes: string[];
  map: number;
  monster?: { slot: number; generation: number; point: Point };
  returned?: Record<number, string>;
  arriving?: number;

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
export function fightFor(room: Room, hero: string) {
  return room.fights.find((f) => f.heroes.includes(hero) && !f.returned?.[f.heroes.indexOf(hero)]);
}

// Only the transition into a scripted fight holds the audience. Once a
// participant has returned, the remaining result pages belong to their owners.
export function watching(room: Room, hero: string) {
  const host = room.seats[0];
  if (!host?.audience?.includes(hero) || room.seats.find((s) => s.hero === hero)?.map !== host.map)
    return false;
  const fight = fightFor(room, host.hero);
  return !fight || !!fight.arriving;
}

// A participant who has finished may still continue a disconnected ally's results.
export function offerFight(room: Room, hero: string) {
  return fightFor(room, hero) ?? room.fights.find((f) => f.returned?.[f.heroes.indexOf(hero)]);
}
export function participants(room: Room, f: Fight): Seat[] {
  return f.heroes.map((hero, i) => {
    const original = f.returned?.[i];
    if (!original) return required(room.seats.find((s) => s.hero === hero));
    // Keep only the pre-award card while the other result pages are still open.
    return {
      hero,
      slot: new Uint8Array(Buffer.from(original, "base64")),
      home: null,
      trip: null,
      map: f.map,
      x: 0,
      walk: null,
    };
  });
}
export function nearby(p: Point, origin: Point) {
  return Math.abs(p.y - origin.y) <= 1.5 * Q && Math.hypot(p.x - origin.x, p.z - origin.z) <= 15 * Q;
}

export function startFight(
  seats: Seat[],
  initiator: Seat,
  { rules, data, desks }: Combat,
  cycles: bigint,
  prompt: number,
) {
  const host = required(seats[0]),
    trip = required(initiator.trip ?? undefined);
  const heroes = seats.map((s) => Hero.read(s.slot));
  const owner = seats.indexOf(initiator);
  const caller = required(heroes[owner]);
  let formation: Battle["encounter"];
  const scene = seats[owner]?.trip?.scene;
  if (scene?.type === "battle") {
    formation = eventBattle(data.encounters, scene.script, {
      public: ((BigInt(trip.field.hi) << 32n) | BigInt(trip.field.lo)).toString(16),
      field: trip.random.seed,
      cycles,
    });
    trip.pending = { kind: "battle", slot: null };
  } else if (initiator.challenge) {
    const { monster, boss } = initiator.challenge;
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
    delete initiator.challenge;
  } else {
    // A visitor’s save keeps home time. Solo scripts can update the
    // Hero’s daylight independently of the last rendered field frame.
    const source = initiator.home ? { story: caller.story, dayTimer: trip.place.time } : caller;
    const { hit, seeds } = beginFight(source, data, trip, cycles);
    formation = encounter(rules, rules.party([caller]), hit, seeds);
  }
  // 02163db4 supplies a temporary ally only when object 1 is free.
  if (formation.script === 0x1a && !caller.order.includes(1) && seats.length === 1) {
    const { waiting, active } = roster(caller);
    active.push({ id: 1, member: desks.openingCompanion(), held: new Int16Array(8).fill(-1) });
    caller.replaceRoster(waiting, active);
    initiator.slot = caller.seal();
  }
  const slots = seats.slice(1).map((s) => required(s.home?.party));
  const battle = start(rules, heroes, { ...formation, owner }, undefined, slots, host.home?.party);
  // Keep the presentation independent of all three gameplay generators.
  battle.viewSeed = Math.imul(prompt ^ formation.lead, 0x9e3779b1) >>> 0;
  const slot = trip.pending?.kind === "battle" ? trip.pending.slot : null;
  const occupied = trip.monsters.find((m) => m.slot === slot);
  for (const s of seats) {
    const t = required(s.trip ?? undefined);
    if (t.pending?.kind !== "travel") t.pending = { kind: "battle", slot };
    s.walk = null;
    delete s.contact;
  }
  const fight: Fight = {
    heroes: seats.map((s) => s.hero),
    map: initiator.map,
    ...(occupied && {
      monster: { slot: occupied.slot, generation: occupied.generation ?? 0, point: { ...occupied.point } },
    }),
    battle,
    prompt,
    phase: "command",
    answers: [],
  };
  command(fight, rules);
  return fight;
}

// A late arrival supplies fresh allies. Preserve every existing actor, submitted
// order, spent item and random stream. A host arriving last also brings companions.
export function joinFight(room: Room, s: Seat, rules: Rules, next: number) {
  const t = s.trip;
  if (!t || t.cooldown || t.ladder.active || t.leader.fall || s.departing) return false;
  const f = room.fights.find(
    (f) => f.map === s.map && f.monster && nearby(t.leader, f.monster.point) && !f.battle.result,
  );
  if (!f || f.phase === "joint" || f.heroes.includes(s.hero)) return false;
  enterFight(room, f, s, rules, next);
  return true;
}

export function enterFight(room: Room, f: Fight, s: Seat, rules: Rules, next: number) {
  const t = required(s.trip ?? undefined);
  const b = f.battle;
  const seats = room.seats.filter((p) => p === s || f.heroes.includes(p.hero));
  const indices = seats.map((p) => f.heroes.indexOf(p.hero));
  const owner = indices.indexOf(b.owner);
  const expanded = start(
    rules,
    seats.map((p) => Hero.read(p.slot)),
    { ...b.encounter, owner },
    undefined,
    seats.slice(1).map((p) => required(p.home?.party)),
    seats[0]?.home?.party,
  );
  const oldSeat = (n: number) => indices.indexOf(n);
  const allies = expanded.party.members.map((member, i) => {
    const prior = b.party.members.findIndex((m) => m.id === member.id);
    if (prior < 0) return required(expanded.round.actors[i]);
    expanded.party.members[i] = { ...required(b.party.members[prior]), seat: member.seat };
    expanded.alive[i] = required(b.alive[prior]);
    return required(b.round.actors[prior]);
  });
  for (const [seat, old] of indices.entries())
    if (old >= 0) {
      if (seat)
        expanded.guests[seat - 1] = old
          ? required(b.guests[old - 1])
          : { records: b.round.records, monsters: b.party.monsters };
      expanded.party.wallets[seat] = required(b.party.wallets[old]);
      expanded.localTurns[seat] = required(b.localTurns[old]);
      expanded.guestFleeAttempts[seat] = required(b.guestFleeAttempts[old]);
      const weapons = b.weapons[old];
      if (weapons) expanded.weapons[seat] = weapons;
    }
  if (indices[0] === 0) {
    expanded.party.inventory = b.party.inventory;
    expanded.party.records = b.round.records;
    expanded.party.monsters = b.party.monsters;
  }
  expanded.party.steals = b.party.steals;
  expanded.round = {
    ...b.round,
    records: indices[0] === 0 ? b.round.records : expanded.round.records,
    actors: [...allies, ...b.round.actors.slice(b.party.members.length)],
  };
  // Returning actors keep their pre-hit values even if a new host moves them down the lineup.
  const before = b.before;
  if (f.phase === "recap" && before)
    expanded.before = expanded.round.actors.map((a) => before[b.round.actors.indexOf(a)] ?? vitals(a));
  f.battle = {
    ...expanded,
    choices: b.choices,
    suspended: b.suspended,
    ...(b.viewSeed !== undefined && { viewSeed: b.viewSeed }),
    ...(b.placement && { placement: b.placement }),
    events: b.events,
    cursor: b.cursor,
    fleeResult: b.fleeResult,
  };
  f.answers = f.answers.map((a) => ({ ...a, seat: oldSeat(a.seat) }));
  f.heroes = seats.map((p) => p.hero);
  f.prompt = next;
  t.pending = { kind: "battle", slot: f.monster?.slot ?? null };
  s.walk = null;
}

function members(f: Fight, seat: number) {
  const w = wait(f.battle);
  if (w.kind !== "choose" || f.phase !== "command") return [];
  return f.battle.party.members.filter((m) => m.seat === seat && w.members.includes(m.id)).map((m) => m.id);
}

export function waiting(f: Fight) {
  if (f.arriving) return [];
  return f.battle.party.wallets.flatMap((_, i) =>
    !f.returned?.[i] &&
    !f.answers.some((a) => a.seat === i) &&
    (f.phase !== "command" || members(f, i).length)
      ? [i]
      : [],
  );
}

// A Visit can always continue once only absent owners owe answers.
// Companion commands belong to their owner even in a scripted encounter.
export function canSkip(f: Fight) {
  return f.battle.party.wallets.length > 1;
}

function validVote(rules: Rules, b: Battle, vote: NonNullable<Answer["joint"]>) {
  const move = jointMoves(rules, b).find((m) => m.id === vote.id);
  if (!move || move.disabled) return false;
  return vote.target === undefined ? !move.targets : !!move.targets?.includes(vote.target);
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
    enemies: enemyTargets(b),
    ...(pending && f.phase === "recap" && canOffer(b, seat) && { canOffer: true }),
    split: f.phase === "recap" && b.fleeResult === "split",
    ...(b.result && { outcome: b.result.outcome }),
    actions:
      f.phase === "recap"
        ? b.events.map((e) => ({
            action: e.action,
            actors: e.actors.map((a) => a.id),
            targets: e.targets.map((t) => ({ id: t.recipient, amounts: t.results.map((r) => r.amount) })),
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
    if (r.type !== "submitTurn" || r.commands.length || !r.coOp || !validVote(rules, f.battle, r.coOp))
      return false;
    vote.joint = r.coOp;
  } else if (f.phase !== "command") return false;
  else if (r.type === "flee" && f.battle.party.wallets.length > 1) {
    f.battle = choose(rules, f.battle, seat, { kind: "flee", member: required(members(f, seat)[0]) });
  } else if (r.type === "submitTurn") {
    if (r.commands.length !== members(f, seat).length) return false;
    let b = f.battle;
    try {
      for (const c of r.commands) b = choose(rules, b, seat, c);
      if (r.coOp) {
        if (
          b.party.wallets.length !== 1 ||
          r.commands.length !== 4 ||
          !r.commands.every((c) => c.kind === "coup") ||
          !validVote(rules, b, r.coOp)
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
  seats: Seat[],
  b: Battle,
  { rules, quests, caves }: Combat,
  votes: Answer[],
  tick: number,
  choices: Spending["choices"],
) {
  const heroes = seats.map((s) => Hero.read(s.slot));
  const { month, day } = calendar(tick);
  const spending = { month, day, choices };
  if (b.encounter.boss && b.result?.outcome === "victory") {
    const timers = heroes.map((_, seat) => BigInt(votes.find((v) => v.seat === seat)?.tick ?? tick) * 33514n);
    const boss = finishBoss(
      caves.lib,
      rules,
      heroes,
      required(seats[0]?.trip?.grotto),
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

export function previewRewards(room: Room, combat: Combat, f: Fight) {
  const r = required(f.rewards);
  return settlement(participants(room, f), f.battle, combat, r.votes, r.tick, r.choices);
}

// A new spawn may have reused the old slot while combat was running.
export function releaseMonster(seat: Seat, f: Fight) {
  const t = seat.trip,
    m = f.monster;
  if (t && m && seat.map === f.map)
    t.monsters = t.monsters.filter((a) => a.slot !== m.slot || (a.generation ?? 0) !== m.generation);
}

function finish(
  room: Room,
  f: Fight,
  { data, desks, caves }: Combat,
  tick: number,
  { result, boss }: ReturnType<typeof settlement>,
  only?: number,
) {
  const b = f.battle,
    seats = participants(room, f);
  const trip = seats[0]?.trip;
  if (boss && trip) {
    trip.grotto = boss.visit;
    for (const [i, reward] of boss.rewards.entries())
      if (reward?.kind === "full") required(seats[i]).pendingMap = reward.pending;
  }
  const outside = room.seats.filter((s) => s.map === f.map && !fightFor(room, s.hero));
  for (const seat of outside) releaseMonster(seat, f);
  const live = outside[0]?.trip;
  // Snapshot occupied maps before any return, as with simultaneous travel.
  // A guest returning locally never vacated the map, even if an ally leaves.
  const broken =
    result.result.outcome === "defeat" && (room.seats.length > 1 || room.seats[0]?.home)
      ? new Map(room.seats.map((s) => [s.map, s.trip?.broken]))
      : undefined;
  for (const [i, { hero, returnMap }] of result.participants.entries()) {
    if (f.returned?.[i] || (only !== undefined && i !== only)) continue;
    const s = required(seats[i]);
    const t = required(s.trip ?? undefined);
    if (only !== undefined) {
      f.returned ??= {};
      f.returned[i] = Buffer.from(s.slot).toString("base64");
    }
    const destination = returnMap ? area(data, returnMap) : null;
    const seed = live?.random.seed ?? result.seed;
    const delayed = t.pending?.kind === "travel" ? t.pending : null;
    if (delayed) t.pending = { kind: "battle", slot: null };
    leaveFight(
      t,
      result.publicSeed,
      destination
        ? { kind: "transfer", seed }
        : {
            ...(live ? { kind: "live", roster: structuredClone(live.monsters) } : { kind: "cleared" }),
            seed,
            elapsedTicks: 26,
            geom: trip?.grotto
              ? caves.level(required(result.participants[0]).hero, trip.grotto).geom
              : ground(hero, data, area(data, s.map), t),
          },
    );
    if (delayed) t.pending = delayed;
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
      const objects = broken?.get(destination.id);
      if (objects) s.trip.broken = [...objects];
      s.map = destination.id;
      s.x = s.trip.leader.x;
    }
    for (const flag of s.spent ?? []) hero.flags.set(flag);
    delete s.spent;
    s.slot = hero.seal();
  }
  if (only === undefined || !waiting(f).length) room.fights.splice(room.fights.indexOf(f), 1);
}

export function decideFight(
  room: Room,
  combat: Combat,
  hero: string,
  r: FightRequest | Skip,
  next: number,
  tick: number,
) {
  const f = r.type === "skip" ? offerFight(room, hero) : fightFor(room, hero);
  if (!f || f.arriving || r.prompt !== f.prompt) return false;
  const seats = participants(room, f),
    seat = f.heroes.indexOf(hero);
  const { rules } = combat;
  if (r.type === "skip") {
    const pending = waiting(f);
    if (
      !canSkip(f) ||
      !pending.length ||
      r.absent.includes(required(seats[seat]).hero) ||
      !pending.every((i) => r.absent.includes(required(seats[i]).hero))
    )
      return false;
  } else if (r.type === "examine") {
    if (f.phase !== "command" || !waiting(f).includes(seat)) return false;
    const result = examine(rules, f.battle, (id) => {
      const member = f.battle.party.members.find((m) => m.id === id);
      if (!member) return "";
      const h = Hero.read(required(seats[member.seat]).slot);
      const person = h.party(h.order.indexOf(h.order.includes(id) ? id : 0));
      return readName(person.nameGlyphs) ?? "";
    });
    if (!result) return false;
    f.battle = result.battle;
    return result.examination;
  } else if (r.type === "configure" || r.type === "changeWeapon" || r.type === "groupTactic") {
    if (f.phase !== "command" || !waiting(f).includes(seat)) return false;
    try {
      if (r.type === "groupTactic") {
        // Apply the whole choice before refreshing the prompt. Never change
        // another player's orders, including a guest in a companion slot.
        const companions = f.battle.party.members.filter(
          (m) => !m.seat && m.id && !m.npc && !f.battle.suspended.includes(m.id),
        );
        if (seat || seats[seat]?.home || !companions.length) return false;
        f.battle = companions.reduce(
          (b, m) => configure(b, seat, { kind: "setTactics", member: m.id, tactic: r.tactic }),
          f.battle,
        );
      } else {
        f.battle =
          r.type === "configure"
            ? configure(f.battle, seat, r.action)
            : changeWeapon(rules, f.battle, seat, Hero.read(required(seats[seat]).slot), r.member, r.item);
      }
    } catch {
      return false;
    }
    // A changed weapon or tactic can change the next set of legal orders.
    f.prompt = next;
    if (waiting(f).length) return true;
    // The last manual member switched to AI. Resolve with the orders already in.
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
          settlement(seats, f.battle, combat, f.rewards.votes, f.rewards.tick, choices);
        } catch (e) {
          if (e instanceof Error && e.message === "Invalid skill allocation") return false;
          throw e;
        }
        f.rewards.choices = choices;
      }
      pending.shift();
      return true;
    }
    if (!f.battle.encounter.boss && !seats[0]?.trip?.grotto) {
      finish(room, f, combat, f.rewards.tick, previewRewards(room, combat, f), seat);
      return true;
    }
    f.answers.push({ seat, tick, flee: false });
    if (waiting(f).length) return true;
  } else {
    if (r.type === "reward" || !answer(f, seat, r, tick, rules)) return false;
    if (waiting(f).length) return true;
  }
  if (f.rewards) {
    finish(room, f, combat, f.rewards.tick, previewRewards(room, combat, f));
    return true;
  }
  f.prompt = next;
  let b = f.battle;
  const votes = f.answers;
  f.answers = [];
  if (f.phase === "recap") {
    while (wait(b).kind === "action") b = advance(b);
    if (b.result) {
      f.battle = b;
      const proposed = settlement(seats, b, combat, votes, tick, []);
      if (b.result.outcome !== "victory") finish(room, f, combat, tick, proposed);
      else {
        const skills = proposed.result.participants.map(({ hero, events }) =>
          events.flatMap((e) =>
            e.kind === "level" && hero.party(hero.order.indexOf(e.member)).remainingSkillPoints
              ? [e.member]
              : [],
          ),
        );
        // 021f1234 unlocks the skill menu when allocation is offered,
        // even if the player leaves all points unspent.
        for (const [i, members] of skills.entries()) {
          if (!members.length) continue;
          const s = required(seats[i]);
          s.spent ??= [];
          s.spent.push(0x119c);
        }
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
    if (r.type === "skip" && f.phase === "command")
      b = suspend(
        b,
        seats.flatMap((s, i) => (r.absent.includes(s.hero) ? [i] : [])),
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
