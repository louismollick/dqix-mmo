import { resultWait } from "@dqix/rom/battle-motion";
import { cellPosition } from "@dqix/rom/battle-placement";
import { type BattleEvent, type BattleFact, type Combatant, commandTick } from "@dqix/wire/battle-events";
import { FRAME_MS } from "@dqix/wire/messages";
import { period } from "@dqix/world/clock";
import { battleZone } from "@dqix/world/field/encounters";
import { phases } from "@dqix/world/field/trip";
import { type Fight, fightFor, participants } from "@dqix/world/fights";
import { Hero, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Room } from "@dqix/world/room";
import { battleLines, experienceLine, introduction, victoryLine } from "./battle-lines.ts";
import { look } from "./field.ts";
import type { World } from "./load.ts";
import { Rewards } from "./rewards.ts";

export function formation(world: World, room: Room, language: number, fight: Fight) {
  const seats = participants(room, fight);
  const { party, round, encounter } = fight.battle;
  const before = fight.phase === "recap" ? fight.battle.before : undefined;
  const host = required(seats[0]);
  const script =
    encounter.script === null ? undefined : world.places.encounters.scripts.get(encounter.script);
  const owner = required(seats[encounter.owner ?? 0]);
  const trip = owner.trip;
  // Sailing resolves ground contact on the hull, not the party riding it.
  const pose = encounter.script === null && trip?.ship ? trip.ship.pose : trip?.leader;
  const zone = script?.zone || battleZone(pose?.surface?.[0] ?? 0);
  // LoadBattleZone uses the default field when the terrain has no battle map.
  const maps = world.places.list.maps;
  const map = required(maps.get(zone === 30000 || !maps.has(zone) ? 0x75a4 : zone));
  const actors: Combatant[] = [];
  const cells: { id: number; cell: number }[] = [];
  const leaving = new Map<number, number>();
  const arriving = fight.phase === "command" && round.turns === 0 && !encounter.boss;
  const foes = round.actors.filter((a) => a.enemy);
  for (const [i, a] of round.actors.entries()) {
    const m = party.members[i];
    const display = before?.[i] ?? a;
    const status = display.status & 0x3b; // Visible poison and confusion markers.
    if (m) {
      const seat = required(seats[m.seat]);
      const h = Hero.read(seat.slot);
      // A new game starts with the wings and halo equipped before the
      // first script. Later scenes can change the appearance explicitly.
      const winged = m.id === 0 && (seat.trip?.wings || encounter.script === 0x1a);
      const person = h.party(h.order.indexOf(h.order.includes(m.id) ? m.id : 0));
      const cell = required(world.cells[4 * (party.members.length - 1) + i]);
      cells.push({ id: m.id, cell });
      const { x, z } = cellPosition(cell);
      actors.push({
        hp: display.hp,
        mp: display.mp,
        maxHp: display.maxHp,
        maxMp: display.maxMp,
        status,
        id: m.id,
        slot: m.id,
        group: 0,
        monster: 0,
        name: readName(person.nameGlyphs) ?? "",
        backRow: m.backRow,
        ...((world.battle.param[m.params[0] ?? -1] ?? 0) & 4 && { doubleStrike: true }),
        rig: person.npcKind
          ? required(world.guests.get(person.npcKind))
          : { look: look(person), ...(winged && { winged: true as const }) },
        x,
        z,
      });
    } else if (a.enemy) {
      const j = i - party.members.length,
        slot = 192 + j;
      // A fresh recap still needs the combatant who escaped this round.
      // Later lineups and restored prompts must leave that slot empty.
      if (a.enemy.fled) {
        if (fight.phase !== "recap") continue;
        const last = fight.battle.events.findLastIndex((event) =>
          event.actors.some((actor) => actor.id === slot),
        );
        if (last < 0) continue;
        leaving.set(slot, last);
      }
      const cell = required(world.cells[16 + 8 * (foes.length - 1) + j]);
      cells.push({ id: slot, cell });
      const { x, z } = cellPosition(cell),
        { monster, group } = a.enemy;
      const { name, rig } = world.enemies(language, monster, a.letter);
      actors.push({
        alive: display.hp > 0,
        ...(arriving && { appear: true }),
        status,
        name,
        rig,
        id: slot,
        slot,
        group,
        monster,
        x,
        z,
      });
    }
  }
  const begin: BattleEvent = {
    kind: "begin",
    actors,
    place: host.map,
    map,
    // The opening event explicitly sets the battle lighting to evening
    // after reading the field clock (021643d4).
    period:
      encounter.script === 0x1a
        ? phases.evening
        : phases[
            period(
              owner.home && trip ? { dayTimer: trip.place.time } : Hero.read(owner.slot),
              world.places.cycle,
            )
          ],
    ground: { color: 0, alpha: 21 },
    language,
    // Camera and idle animation randomness must be independent of rule rolls.
    seed: fight.battle.viewSeed ?? encounter.lead,
    spawnMs: 33,
  };
  return { begin, cells, leaving };
}

// A room commits a whole round in one transaction. Give its visible effects
// distinct presentation ticks, keeping the simulation's order and hit values.
export class Encounter {
  #start = 0;
  #next = 0;
  #prompt = 0;
  #recap: number | undefined;
  #until = 0;
  #actors: Combatant[] = [];
  #rewards: Rewards | undefined;
  reward(edge: number) {
    return this.#rewards?.press(edge);
  }
  get ready() {
    return !this.remaining;
  }
  get remaining() {
    return Math.max(0, this.#until - performance.now());
  }
  constructor(
    private world: World,
    private language: number,
  ) {}
  update(room: Room, seat = 0) {
    const viewer = required(room.seats[seat]);
    const fight = fightFor(room, viewer.hero);
    if (!fight) {
      this.#until = 0;
      this.#next = 0;
      this.#prompt = 0;
      this.#recap = undefined;
      this.#rewards = undefined;
      return null;
    }
    const duplicate = this.#next && this.#prompt === fight.prompt;
    if (duplicate && !this.#rewards) return [];
    this.#prompt = fight.prompt;
    const now = performance.now(),
      facts: BattleFact[] = [];
    if (!this.#next) this.#start = now;
    let tick = Math.max(
      Math.floor((now - this.#start) / FRAME_MS),
      Math.round((this.#until - this.#start) / FRAME_MS),
    );
    const emit = (event: BattleEvent) => facts.push({ ...event, tick, seq: this.#next++ });
    const page = ({ text, duration }: { text: string; duration: number }) => {
      emit({ kind: "message", key: null, text });
      tick += duration;
      emit({ kind: "awaitAdvance" });
    };
    const flush = () => {
      const earners: string[] = [];
      for (const { event, after } of this.#rewards?.drain(room) ?? []) {
        if (event.kind === "award" && event.reward === "xp" && event.amount) {
          if (!earners.length) tick += 2;
          earners.push(required(this.#actors.find((a) => a.id === event.recipient)).name);
        }
        tick += after;
        emit(event);
      }
      if (earners.length) page(experienceLine(this.world, this.language, earners));
      if (facts.length) this.#until = this.#start + tick * FRAME_MS;
      return facts;
    };
    if (duplicate) return flush();
    const { begin, cells, leaving } = formation(this.world, room, this.language, fight);
    const { round, events } = fight.battle;
    const enemies = begin.actors.filter((a) => a.slot >= 192 && a.alive).map((a) => a.id);
    const fresh = !this.#next;
    const announce = fresh && fight.phase === "command" && round.turns === 0;
    if (!this.#next) {
      this.#actors = begin.actors;
      emit(begin);
      if (announce) {
        tick += 3;
        emit({ kind: "tempo", milliseconds: 50 });
        tick += 2;
      }
      emit({ kind: "tempo", milliseconds: 33 });
      if (announce) tick += 2;
      else emit({ kind: "reveal" });
    } else {
      for (const a of begin.actors)
        if (!this.#actors.some((old) => old.id === a.id)) emit({ kind: "summon", actor: a });
      this.#actors = begin.actors;
    }
    // A join changes the prompt and lineup without resolving another turn.
    const afterRound = this.#recap !== undefined;
    const replayed = fight.phase === "recap" && this.#recap === round.turns;
    this.#recap = fight.phase === "recap" ? round.turns : undefined;
    if (fight.phase === "command") {
      if (afterRound) tick += 6;
      // A setup change only revises the existing menu. Reopening the
      // lineup would restart its clock and dismiss the selected submenu.
      if (fresh || afterRound) emit({ kind: "lineup", turn: round.turns, enemies });
      if (announce) {
        const { text, duration } = introduction(this.world, this.language, begin.actors);
        tick += 2;
        emit({ kind: "message", key: null, text });
        emit({ kind: "reveal" });
        tick += duration;
        emit({ kind: "clear" });
      }
    } else if (fight.phase === "rewards") {
      this.#rewards = new Rewards(this.world, room, viewer, this.language);
      // Confirm on a battle update, then allow two updates for the result panel.
      if (afterRound) tick += 5 - (tick % 2);
      emit({ kind: "results", cells: cells.filter(({ id }) => id < 4) });
      return flush();
    } else if (fight.phase === "recap" && !replayed) {
      // The battle updates every other display tick. Commands submitted
      // on either half of an update start acting on the same frame.
      if (!fresh) tick += 11 - (tick % 2);
      const line = battleLines(this.world, this.language, this.#actors);
      const points = new Map(this.#actors.filter((a) => a.alive === undefined).map((a) => [a.id, a.mp]));
      const known = (id: number) => this.#actors.some((a) => a.id === id);
      for (const [index, event] of events.entries()) {
        const actors = event.actors.map((a) => a.id).filter(known),
          targets = event.targets.map((t) => t.id).filter(known);
        // Periodic effects can carry a recipient without a live caster.
        if (!actors.length && targets[0] !== undefined) actors.push(targets[0]);
        const source = actors[0];
        if (source === undefined) continue;
        emit({
          kind: "act",
          action: event.action,
          item: event.item,
          chain: event.flags >>> 5,
          actors,
          targets,
        });
        // Unsupported moves get one visible gesture and an ordered result
        // per recipient. They never wait for an animation callback.
        const simple = event.action !== 1 && event.action !== 3 && event.action !== 30;
        const path = fight.battle.placement?.[index];
        const timing = event.action === 1 ? path?.windup : undefined;
        emit({
          kind: "motion",
          entry: event.action,
          cells: path?.cells.filter((c) => known(c.id)) ?? cells,
          ...(timing && { lead: timing.opening }),
          ...(simple && { simple: true as const }),
        });
        if (timing) tick += timing.opening;
        const opening = line(
          event.messages[0] ?? 0,
          event.action,
          source,
          targets[0],
          event.targets[0]?.results[0]?.amount ?? 0,
        );
        emit(opening ?? required(line(null, event.action, source, targets[0], 0)));
        tick += timing?.impact ?? 20;
        for (const a of event.actors) {
          if (a.mp === null || !points.has(a.id) || a.mp === points.get(a.id)) continue;
          emit({ kind: "mp", member: a.id, mp: a.mp });
          points.set(a.id, a.mp);
        }
        for (const result of [...event.actors, ...event.targets]) {
          const intended = result.id;
          // Actor results belong to the actor. Each target list, including
          // counters and extra effects, belongs to the final redirect slot.
          const target = "drained" in result ? intended : result.recipient;
          const recipient = this.#actors.find((a) => a.id === target);
          if (!recipient) continue;
          for (const [index, value] of [
            ...result.results,
            ...result.extra,
            ...("counter" in result ? result.counter : []),
          ].entries()) {
            const { hp, mp, maxHp, maxMp, amount, flags, status } = value;
            emit({
              kind: "hit",
              source,
              intended,
              target,
              index,
              impact: index,
              flags: flags & (2 | 8 | 16 | 32 | 64 | (1 << 13) | (1 << 21)),
              status: status & 0x3b,
              amount,
              ...(recipient.alive !== undefined ? { alive: hp > 0 } : { hp, mp, maxHp, maxMp }),
            });
            if (amount)
              emit({
                kind: "popup",
                target,
                value: Math.abs(amount),
                style: amount < 0 ? 2 : 0,
                index,
              });
            if (recipient.alive === undefined) points.set(target, mp);
            const side = recipient.alive === undefined ? 1 : 2;
            const messages = value.messages.slice();
            if (!messages.length && (flags & 2 || flags & (16 | 32)))
              messages.push(event.messages[side] ?? 0);
            if (flags & 4 && !hp && event.messages[side + 2])
              messages.push(required(event.messages[side + 2]));
            const contact = tick;
            let lines = 0;
            for (const key of messages) {
              const message = line(key, event.action, source, target, amount);
              if (!message) continue;
              tick += 2;
              lines++;
              emit(message);
              tick += timing ? 50 : 24;
            }
            if (timing) {
              tick = contact + resultWait(amount, lines) + timing.recover;
            } else tick += 6;
          }
        }
        for (const id of actors) if (leaving.get(id) === index) emit({ kind: "withdraw", id });
        emit({ kind: "clear" });
        if (timing) {
          emit({ kind: "lighting", level: 4096, duration: 1000 });
          if (index + 1 < events.length) tick += 2;
        } else tick += 14;
      }
      emit({ kind: "roundEnd" });
      if (fight.battle.result?.outcome === "victory") {
        tick += 16;
        page(victoryLine(this.world, this.language, round.defeated));
      }
    }
    this.#until = this.#start + Math.max(tick, commandTick(facts)) * FRAME_MS;
    return facts;
  }
}
