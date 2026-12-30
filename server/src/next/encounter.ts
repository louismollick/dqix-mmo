import { cellPosition } from "@dqix/rom/battle-placement";
import { type Rom, view } from "@dqix/rom/rom";
import { string } from "@dqix/rom/strings";
import { indexedArchive, unfold } from "@dqix/rom/unfold";
import type { BattleEvent, BattleFact, Combatant } from "@dqix/wire/battle-events";
import { FRAME_MS } from "@dqix/wire/messages";
import { period } from "@dqix/world/clock";
import { battleZone } from "@dqix/world/field/encounters";
import { phases } from "@dqix/world/field/trip";
import { type Fight, fightFor, participants } from "@dqix/world/fights";
import { Hero, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Room } from "@dqix/world/room";
import { localized } from "@dqix/world/tables";
import { battleLines } from "./battle-lines.ts";
import { look } from "./field.ts";
import type { World } from "./load.ts";
import { Rewards } from "./rewards.ts";

// Models are identified by their position in the player's archive. The
// field directory can name a different (roaming) model for the same species.
export function battleDirectory(rom: Rom) {
  const file = required(rom.paths.get("data/pack_lv5/enemy.gp2"));
  const directory = indexedArchive(rom.file(file));
  const rigs = new Map<number, { file: number; member: number; part: number }>();
  function catalog(language: number) {
    const bytes = localized(rom, "data/prm/mon_data", language, "nat"),
      table = view(bytes);
    const pool = 4 + 28 * (table.getUint16(0, true) & 4095);
    const species = new Map<number, { name: string; path: string; grammar: number }>();
    for (let at = 4; at < pool; at += 28) {
      const text = (offset: number) => string(bytes, pool + table.getUint32(at + offset, true));
      species.set(table.getUint16(at + 8, true), {
        name: text(0),
        path: `${text(4)}.mon`,
        grammar: table.getUint32(at + 24, true),
      });
    }
    return (monster: number) => {
      const { name, path, grammar } = required(species.get(monster));
      let rig = rigs.get(monster);
      if (!rig) {
        const member = required(directory.index(path));
        const part = unfold(required(directory.open(path)))
          .flatMap((open) => open())
          .findIndex((p) => p.length >= 4 && view(p).getUint32(0, true) === 0x30444d42);
        if (part < 0) throw Error("Missing battle model");
        rig = { file, member, part };
        rigs.set(monster, rig);
      }
      return { name, rig, grammar };
    };
  }
  const languages = new Map<number, ReturnType<typeof catalog>>();
  return (language: number, monster: number, letter: number) => {
    let read = languages.get(language);
    if (!read) {
      read = catalog(language);
      languages.set(language, read);
    }
    const { name, rig, grammar } = read(monster);
    return { grammar, name: letter ? `${name} ${String.fromCharCode(64 + letter)}` : name, rig };
  };
}

export function formation(world: World, room: Room, language: number, fight: Fight) {
  const seats = participants(room, fight);
  const { party, round, encounter } = fight.battle;
  const before = fight.phase === "recap" ? fight.battle.before : undefined;
  const host = required(seats[0]);
  const script =
    encounter.script === null ? undefined : world.places.encounters.scripts.get(encounter.script);
  const owner = required(seats[encounter.owner ?? 0]);
  const trip = owner.trip;
  const leader = trip?.leader;
  const zone = script?.zone || battleZone(leader?.surface?.[0] ?? 0);
  // LoadBattleZone uses the default field when the terrain has no battle map.
  const maps = world.places.list.maps;
  const map = required(maps.get(zone === 30000 || !maps.has(zone) ? 0x75a4 : zone));
  const actors: Combatant[] = [];
  const cells: { id: number; cell: number }[] = [];
  const foes = round.actors.filter((a) => a.enemy);
  for (const [i, a] of round.actors.entries()) {
    const m = party.members[i];
    const display = before?.[i] ?? a;
    const status = display.status & 0x3b; // Visible poison and confusion markers.
    if (m) {
      const h = Hero.read(required(seats[m.seat]).slot);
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
        rig: person.npcKind ? required(world.guests.get(person.npcKind)) : { look: look(person) },
        x,
        z,
      });
    } else if (a.enemy) {
      const j = i - party.members.length,
        slot = 192 + j;
      const cell = required(world.cells[16 + 8 * (foes.length - 1) + j]);
      cells.push({ id: slot, cell });
      const { x, z } = cellPosition(cell),
        { monster, group } = a.enemy;
      const { name, rig } = world.enemies(language, monster, a.letter);
      actors.push({
        alive: display.hp > 0,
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
    period:
      phases[
        period(owner.home && trip ? { dayTimer: trip.place.time } : Hero.read(owner.slot), world.places.cycle)
      ],
    language,
    // Camera and idle animation randomness must be independent of rule rolls.
    seed: required(crypto.getRandomValues(new Uint32Array(1))[0]),
    spawnMs: 33,
  };
  return { begin, cells };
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
    return performance.now() >= this.#until;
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
    const flush = () => {
      for (const { event, after } of this.#rewards?.drain(room) ?? []) {
        tick += after;
        emit(event);
      }
      if (facts.length) this.#until = this.#start + tick * FRAME_MS;
      return facts;
    };
    if (duplicate) return flush();
    const { begin, cells } = formation(this.world, room, this.language, fight);
    const { round, events } = fight.battle;
    const enemies = begin.actors.filter((a) => a.slot >= 192 && a.alive).map((a) => a.id);
    if (!this.#next) {
      this.#actors = begin.actors;
      emit(begin);
      emit({ kind: "tempo", milliseconds: 33 });
      emit({ kind: "reveal" });
    } else {
      for (const a of begin.actors)
        if (!this.#actors.some((old) => old.id === a.id)) emit({ kind: "summon", actor: a });
      this.#actors = begin.actors;
    }
    // A join changes the prompt and lineup without resolving another turn.
    const replayed = fight.phase === "recap" && this.#recap === round.turns;
    this.#recap = fight.phase === "recap" ? round.turns : undefined;
    if (fight.phase === "command") {
      emit({ kind: "lineup", turn: round.turns, enemies });
    } else if (fight.phase === "rewards") {
      this.#rewards = new Rewards(this.world, room, viewer, this.language);
      emit({ kind: "results", cells: cells.filter(({ id }) => id < 4) });
      return flush();
    } else if (fight.phase === "recap" && !replayed) {
      const line = battleLines(this.world, this.language, this.#actors);
      const points = new Map(this.#actors.filter((a) => a.alive === undefined).map((a) => [a.id, a.mp]));
      const known = (id: number) => this.#actors.some((a) => a.id === id);
      for (const event of events) {
        const actors = event.actors.map((a) => a.id).filter(known),
          targets = event.targets.map((t) => t.id).filter(known);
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
        emit({ kind: "motion", entry: 1, cells });
        const opening = line(
          event.messages[0] ?? 0,
          event.action,
          source,
          targets[0],
          event.targets[0]?.results[0]?.amount ?? 0,
        );
        if (opening) emit(opening);
        tick += 20;
        for (const a of event.actors) {
          if (a.mp === null || !points.has(a.id) || a.mp === points.get(a.id)) continue;
          emit({ kind: "mp", member: a.id, mp: a.mp });
          points.set(a.id, a.mp);
        }
        let announced = !!opening;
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
            const messages = value.messages.length
              ? value.messages
              : amount > 0 && flags & 2
                ? [event.messages[1] ?? 0]
                : [];
            for (const key of messages) {
              const message = line(key, event.action, source, target, amount);
              if (!message) continue;
              tick += 2;
              emit(message);
              announced = true;
              tick += 24;
            }
            tick += 6;
          }
        }
        if (announced) emit({ kind: "clear" });
        tick += 14;
      }
      emit({ kind: "roundEnd" });
    }
    this.#until = this.#start + tick * FRAME_MS;
    return facts;
  }
}
