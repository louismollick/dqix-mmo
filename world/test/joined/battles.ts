import { type Rom, view } from "@dqix/rom/rom";
import { step, terrain } from "@dqix/rom/walk";
import { advance, choose, resolve, start, wait } from "../../src/battle/battle.ts";
import { type Contact, encounter } from "../../src/battle/encounter.ts";
import { settle } from "../../src/battle/rewards.ts";
import type { Rules } from "../../src/battle/tables.ts";
import type { Choice } from "../../src/battle/types.ts";
import { addPlayTime, day, type readDay } from "../../src/clock.ts";
import { collision, pieces } from "../../src/field/collision.ts";
import { battleZone } from "../../src/field/encounters.ts";
import { groundContact, leaveFight } from "../../src/field/fight.ts";
import { tickSpots } from "../../src/field/gather.ts";
import { draw } from "../../src/field/loot.ts";
import { zone } from "../../src/field/map.ts";
import { approachVisitor, touchVisitors, visitTarget, walkingPoison } from "../../src/field/stride.ts";
import { advanceTime, boundary, readPlaces, type Trip } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { alone, join, leave } from "../../src/room.ts";
import { exportCard, importCard } from "../../src/save.ts";
import { battleQuests } from "../../src/script.ts";
import { next, type probe, recordedEvents } from "../battle/probe.ts";

import { approach } from "./field.ts";

export type Clock = { day: number[]; gather: number[] };
export type Run = {
  name: string;
  seats: { start: string; elapsed: number; visit: number; boot: number; reload: Clock }[];
  buttons: number[];
  prior: number[];
  time: Clock;
  seeds: { public: string; field: number; cycles: string };
  commands: Choice[][];
  choices: { seat: number; member: number; tree: number; points: number }[];
  ambient: number[];
  lineup: number;
  camera: number[];
  final: number;
} & ({ spawnMs: number } | { contact: Pick<Contact, "lead" | "origin" | "bias"> });

export const copy = <T>(value: T): T => JSON.parse(JSON.stringify(value));
export const seconds = (frame: number) => Math.floor(((frame - 1) * 560190) / 0x1ff6210);
type Ground = ReturnType<typeof terrain>;
export function walk(h: Hero, g: Ground, buttons: number[]) {
  const p = required(h.position ?? undefined);
  let pose: ReturnType<typeof step> = { ...p, speed: 0, yaw: p.facing, target: p.facing, moving: false };
  const timers = Array.from(h.order, () => 0);
  for (const button of buttons) {
    if (pose.speed) walkingPoison(h, timers);
    pose = step(pose, button, g, []);
  }
  h.setPosition({ ...pose, facing: pose.yaw });
  return pose;
}

// Three consoles advance on even ticks. The fourth is a tick behind.
function visit(host: Hero, g: Ground, buttons: number[]) {
  const p = required(host.position ?? undefined);
  const starts: ReturnType<typeof step>[] = (
    [
      [0, 0],
      [4096, 0],
      [-4096, 0],
      [0, 4096],
    ] as const
  ).map(([x, z]) => ({
    x: p.x + x,
    y: p.y,
    z: p.z + z,
    yaw: p.facing,
    target: p.facing,
    moving: false,
    speed: 0,
  }));
  const peers = starts.map((_, i) =>
    starts.map((t, j) => (i === j ? null : { ...visitTarget(t), speed: 0 })),
  );
  const states = [starts],
    masks = starts.map((a, i) => touchVisitors(a, required(peers[i]), 0));
  for (let t = 1; t <= buttons.length + 2; t++) {
    const now = required(states[t - 1]).map((a, i) => {
      if ((t & 1) !== Number(i === 3) || t === 1) return a;
      const dest = step(a, buttons[t - 1] ?? 0, g, []);
      const friends = required(peers[i]).map((peer, j) => {
        if (!peer) return null;
        const past = required(states[Math.max(0, t - (i === 3 || j === 3 ? 3 : 4))]);
        return approachVisitor(peer, visitTarget(required(past[j])), 2);
      });
      masks[i] = touchVisitors(dest, friends, required(masks[i]));
      peers[i] = friends;
      return dest;
    });
    states.push(now);
  }
  const pose = required(states.at(-1)?.[0]);
  host.setPosition({ ...pose, facing: pose.yaw });
  // The visiting player who initiated battle chooses the formation on their own ground.
  return required(states.at(-1)?.[1]);
}
export function card(hero: Hero, source: Uint8Array, trip?: Trip) {
  const saved = exportCard(
    source,
    hero,
    trip
      ? boundary(trip, "solo")
      : {
          map: hero.map,
          scene: { type: "field" },
          controlled: true,
          fight: false,
          visit: "solo",
          visible: hero.order.length,
        },
    { kind: "quick", spot: { ...required(hero.position ?? undefined), map: hero.map } },
  );
  if (saved.kind !== "saved") throw Error(saved.reason);
  return saved.card;
}

export function update(
  cycle: ReturnType<typeof readDay>,
  hero: Hero,
  time: Clock,
  prior: number[],
  random: { seed: number },
) {
  const temp = Hero.read(hero.seal()),
    ignored = { seed: 0 },
    clock = { index: 0, seconds: 60 };
  for (const ms of prior) tickSpots(temp, clock, ignored, ms, 0);
  for (const ms of time.gather) tickSpots(hero, clock, random, ms, 0);
  for (const ticks of time.day) day(hero, cycle, { kind: "tick", ticks, running: true });
}

export type Combat = Pick<Run, "lineup" | "camera" | "commands" | "choices" | "final">;

// Both joined routes and quests replay player decisions through the same settlement.
// The reference consumes additional field draws while loading and animating the battle.
export function battleReplay(lib: Rules, p: ReturnType<typeof probe>) {
  return function play(
    heroes: Hero[],
    hit: Contact,
    seeds: Parameters<typeof encounter>[3],
    run: Combat,
    quests: Parameters<typeof settle>[3],
    afterDraw: (seed: number) => number,
  ) {
    let fieldSeed = seeds.field;
    const picker: [number | string, string][] = [];
    const selected = encounter(
      lib,
      lib.party([required(heroes[1] ?? heroes[0])]),
      hit,
      seeds,
      p.attach,
      (role, seed) => {
        picker.push([
          seed,
          role === "surprise" ? "RollSurpriseSide_ov017_021970a0" : "RollScriptedBattleId_ov017_021b8a34",
        ]);
        fieldSeed = afterDraw(seed);
      },
    );
    picker.push(...p.draws);
    const formation = {
      groups: selected.groups,
      surprise: selected.surprise,
      public: selected.seeds.public,
      lead: selected.script === null ? selected.lead : 0,
    };
    let fight = copy(start(lib, heroes, selected, p.attach));
    const setup = p.draws.slice(),
      lineup: string[] = [],
      camera: string[] = [],
      final: string[] = [];
    for (let i = 0; i < run.lineup; i++) {
      fight.round.publicSeed = next(fight.round.publicSeed);
      lineup.push(fight.round.publicSeed);
    }
    const turns = [],
      actions = [];
    for (const [i, commands] of run.commands.entries()) {
      for (const command of commands) {
        const owner = required(fight.party.members.find((m) => m.id === command.member)).seat;
        fight = copy(choose(lib, fight, owner, command));
      }
      fight = copy(resolve(lib, fight, p.attach));
      turns.push(p.draws.slice());
      const events = [];
      for (let at = wait(fight); at.kind === "action"; at = wait(fight)) {
        events.push(required(at.event));
        fight = copy(advance(fight));
      }
      actions.push(recordedEvents(events, p.mem));
      for (let n = required(run.camera[i]); n > 0; n--) {
        fight.round.battleSeed = next(fight.round.battleSeed);
        camera.push(fight.round.battleSeed);
      }
    }
    fight.encounter.seeds.field = fieldSeed;
    const result = settle(lib, fight, heroes, quests, {
      month: 1,
      day: 1,
      choices: run.choices,
    });
    for (const seed of result.rolls) fieldSeed = afterDraw(seed);
    for (let i = 0; i < run.final; i++) {
      fight.round.battleSeed = next(fight.round.battleSeed);
      final.push(fight.round.battleSeed);
    }
    return { result, fieldSeed, formation, picker, setup, lineup, camera, final, turns, actions };
  };
}

export function battlePlayer(rom: Rom, lib: Rules, p: ReturnType<typeof probe>) {
  const replay = battleReplay(lib, p);
  const data = readPlaces(rom);
  const { list: maps, items, cycle } = data;
  const quests = battleQuests((n) => view(rom.file(`data/scenario/quest_btl_${n}.stb`)));
  return function play(run: Run) {
    const starts = run.seats.map((s) => Buffer.from(s.start, "base64"));
    const seat = (i: number) => alone(String(i), required(starts[i]).subarray(slotSize));
    let room = seat(0);
    for (let i = 1; i < starts.length; i++)
      room = join(
        room,
        seat(i),
        !!importCard(required(starts[0])).log && !!importCard(required(starts[i])).log,
        items,
      );
    const heroes = room.seats.map((s) => Hero.read(s.slot)),
      host = required(heroes[0]),
      multi = heroes.length > 1;
    const map = required(maps.maps.get(host.map));
    const ground = terrain(rom, map, pieces(collision(rom, zone(rom, maps, map)), 0));
    const field: number[] = [],
      random = { seed: run.seeds.field };
    let index = 0;
    function ambient() {
      for (let n = required(run.ambient[index++]); n > 0; n--) {
        draw(random);
        field.push(random.seed);
      }
    }
    const solo = "spawnMs" in run ? approach(host, data, run, field) : null;
    if (multi === !!solo) throw Error("Invalid approach");
    if (solo) random.seed = solo.seeds.field;
    ambient();
    function visitFight(contact: Pick<Contact, "lead" | "origin" | "bias">) {
      const pose = visit(host, ground, run.buttons);
      update(cycle, host, run.time, run.prior, {
        get seed() {
          return random.seed;
        },
        set seed(value: number) {
          random.seed = value;
          field.push(value);
          ambient();
        },
      });
      const { lead, origin, bias } = contact;
      return {
        hit: groundContact(host, data, host.map, battleZone(pose.surface?.[0] ?? 0), lead, origin, bias),
        seeds: { public: run.seeds.public, field: random.seed, cycles: BigInt(run.seeds.cycles) },
      };
    }
    const { hit, seeds } = "contact" in run ? visitFight(run.contact) : required(solo ?? undefined);
    const { result, fieldSeed, ...observed } = replay(heroes, hit, seeds, run, quests, (seed) => {
      random.seed = seed;
      field.push(seed);
      ambient();
      return random.seed;
    });
    if (index !== run.ambient.length) throw Error("Unused field clock");
    if (solo)
      leaveFight(solo.trip, result.publicSeed, {
        kind: "cleared",
        seed: fieldSeed,
        elapsedTicks: 0,
        geom: solo.geom,
      });
    const settlement = result.participants.map(({ events, gold }) => ({ events, gold }));
    const cards = result.participants.map((participant, i) => {
      const start = required(starts[i]),
        input = required(run.seats[i]);
      let hero = participant.hero;
      addPlayTime(hero, input.elapsed);
      if (input.visit) addPlayTime(hero, input.visit, true);
      required(room.seats[i ? 1 : 0]).slot = hero.seal();
      if (i) {
        const [remaining, home] = leave(room, String(i), items);
        room = remaining;
        hero = Hero.read(required(home.seats[0]).slot);
      }
      if (solo) {
        const { trip } = solo;
        for (let i = solo.clockIndex; i < run.time.day.length; i++)
          advanceTime(hero, data, trip, required(run.time.day[i]), required(run.time.gather[i]), true, 0);
      }
      const saved = card(hero, start, solo?.trip),
        loaded = importCard(saved).hero;
      const first = input.boot - (loaded.map === 4403 ? 39 : 41);
      addPlayTime(loaded, seconds(input.boot + 42) - seconds(first + 1));
      update(cycle, loaded, input.reload, [], {
        get seed(): number {
          throw Error("Unexpected gathering roll");
        },
      });
      walk(loaded, ground, [128, 128, 128, 128, 0, 0, 0, 0, 0]);
      return [saved, card(loaded, saved)].map((bytes) => Buffer.from(bytes).toString("base64"));
    });
    return {
      strides: solo?.strides ?? [],
      contact: { lead: hit.lead, origin: hit.origin, bias: hit.bias },
      group: hit.group,
      cards,
      field,
      ...observed,
      settlement,
    };
  };
}
