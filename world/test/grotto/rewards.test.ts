import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import { start } from "../../src/battle/battle.ts";
import type { Round } from "../../src/battle/record.ts";
import { rules } from "../../src/battle/tables.ts";
import { required } from "../../src/battle/types.ts";
import { addPlayTime } from "../../src/clock.ts";
import { type GatherClock, tickSpots } from "../../src/field/gather.ts";
import { generation } from "../../src/grotto/generate.ts";
import { count, find, follow, readMap, record } from "../../src/grotto/maps.ts";
import { bossPosition, enter, finishBoss, resume } from "../../src/grotto/visit.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { importCard } from "../../src/save.ts";
import { restore } from "../restore.ts";

type Input = {
  before: string;
  round: Pick<
    Round,
    | "publicSeed"
    | "turns"
    | "experience"
    | "gold"
    | "experienceMultiplier"
    | "goldMultiplier"
    | "records"
    | "defeated"
  >;
  actors: { hp: number; mp: number; status: number; alive: number }[];
  cycles: string;
  whole: number;
  clock: GatherClock;
  gather: number[];
  boss: Parameters<typeof bossPosition>[0];
  offer: boolean;
  seats: string[];
};
type Observation = {
  card: string;
  pose: NonNullable<Hero["position"]>;
  order: string[];
  shared: { accolades: number[]; legacyLevel: number; grottos: number; changed: boolean }[];
};
const root = process.env.DQIX_GROTTO;
if (!root) test.skip("recorded boss rewards", () => {});
else {
  const data = read(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => data.subarray(i, i + n));
  const code = new WebAssembly.Module(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = generation(rom, code),
    table = rules(rom, code, JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")));
  const dir = join(root, "../joined-boss-2");
  const inputs: Input[] = JSON.parse(read(join(dir, "inputs.json"), "utf8"));
  const observed: Observation[] = JSON.parse(read(join(dir, "observed.json"), "utf8"));
  if (inputs.length !== 4 || observed.length !== 4) throw Error("Incomplete boss recordings");
  function victory(
    heroes: Hero[],
    trip: NonNullable<ReturnType<typeof resume>>,
    input: Pick<Input, "round" | "actors">,
  ) {
    if (trip.area.kind !== "boss") throw Error("Expected boss");
    const { boss, monster } = trip.area;
    const b = start(table, heroes, {
      script: 1,
      lead: monster,
      boss,
      groups: [{ monster, count: 1 }],
      surprise: 0,
      seeds: { public: input.round.publicSeed, battle: "abcdef", field: 2032183 },
    });
    // The reward phase starts with a finished turn. Actor numbers in the
    // original are object IDs, which need not follow the party order.
    if (heroes.length === 1 || input.actors.length === heroes.length) {
      Object.assign(b.round, input.round);
      const ids = heroes.length === 1 ? Array.from(required(heroes[0]).order) : heroes.map((_, i) => i);
      b.alive = ids.map((id, i) => {
        const { alive, ...stats } = required(input.actors[id]);
        Object.assign(required(b.round.actors[i]), stats);
        return alive;
      });
    } else {
      b.round.turns = 1;
      b.alive = heroes.map(() => 1);
      b.round.defeated = [{ ...required(input.round.defeated[0]), monster }];
      b.round.experience = input.round.experience;
    }
    // Each recorded party had a survivor on every turn before this snapshot.
    expect(b.alive).toContain(b.round.turns);
    b.localTurns.fill(b.round.turns);
    b.result = { turns: b.round.turns, outcome: "victory", script: 1, lead: monster };
    return b;
  }
  function sharedVictory(input: Pick<Input, "round" | "actors" | "seats">) {
    const heroes = input.seats.map((s) => importCard(Buffer.from(s, "base64")).hero),
      host = required(heroes[0]);
    const map = readMap(host, 0);
    if (!map.following) follow(host, 0);
    const e = lib.entrance(map.location);
    if (map.state === "undiscovered") find(lib, host, e.map, e.point);
    const trip = enter(lib, host, e.map, e.point, 0, 9);
    return { heroes, trip, b: victory(heroes, trip, input) };
  }
  test("a host offer leaves guest XP and each eligible player receives a separate map", () => {
    const input: Pick<Input, "round" | "actors" | "seats" | "offer"> & { cycles: string[] } = JSON.parse(
      read(join(dir, "visit.json"), "utf8"),
    );
    const expected: { xp: number[]; maps: { delta: number; played: number; newMap: number[] }[] } =
      JSON.parse(read(join(dir, "result.json"), "utf8"));
    const { heroes, trip, b } = sharedVictory(input);
    const settle = (reload: boolean) =>
      finishBoss(
        lib,
        table,
        reload ? heroes.map((h) => Hero.read(h.seal())) : heroes,
        reload ? restore(trip.visit) : trip.visit,
        reload ? restore(b) : b,
        () => {},
        input.offer,
        input.cycles.map(BigInt),
      );
    for (const reload of [false, true]) {
      const { result, rewards } = settle(reload);
      const xp = result.participants.map(
        ({ events }) => events.find((e) => e.kind === "experience")?.xp ?? 0,
      );
      expect(Bun.deepEquals(xp, expected.xp)).toBeTrue();
      const maps = result.participants.map(({ hero }, seat) => {
        const previous = count(required(heroes[seat]));
        expect(rewards[seat]?.kind).toBe("receivedMap");
        return {
          delta: count(hero) - previous,
          played: hero.treasureMaps[26],
          newMap: Array.from(record(hero, previous)),
        };
      });
      expect(Bun.deepEquals(maps, expected.maps)).toBeTrue();
    }
    const guest = required(b.alive[1]);
    b.alive[1] = 0;
    const excluded = settle(true);
    expect(excluded.rewards[1]).toBeNull();
    expect(count(required(excluded.result.participants[1]).hero)).toBe(count(required(heroes[1])));

    b.alive[1] = guest;
    b.alive[0] = 0;
    for (const reload of [false, true]) {
      const { result, rewards } = settle(reload);
      expect(rewards[0]).toBeNull();
      expect(count(required(result.participants[0]).hero)).toBe(count(required(heroes[0])));
      expect(rewards[1]?.kind).toBe("receivedMap");
      const visitor = required(result.participants[1]).hero;
      const previous = count(required(heroes[1]));
      expect(count(visitor)).toBe(previous + 1);
      expect(
        Bun.deepEquals(Array.from(record(visitor, previous)), required(expected.maps[1]).newMap),
      ).toBeTrue();
    }
  });
  function play(input: Input, reload: boolean) {
    const card = Buffer.from(input.before, "base64"),
      h = importCard(card).hero;
    const trip = required(resume(lib, h) ?? undefined);
    const b = victory([h], trip, input);
    const { result } = finishBoss(
      lib,
      table,
      [reload ? Hero.read(h.seal()) : h],
      reload ? restore(trip.visit) : trip.visit,
      reload ? restore(b) : b,
      () => {},
      input.offer,
      BigInt(input.cycles),
    );
    const { hero, events } = required(result.participants[0]);
    // Field supplies the boss position and elapsed clock samples. The native
    // records in the arena omit unflushed play time from before the fight.
    addPlayTime(hero, h.playTime + input.whole - hero.playTime);
    const clock = { ...input.clock };
    for (const ms of input.gather)
      tickSpots(
        hero,
        clock,
        {
          get seed(): number {
            throw Error("Unexpected gathering roll");
          },
        },
        ms,
        0,
      );
    hero.setPosition(bossPosition(input.boss));
    card.set(hero.seal(), slotSize);
    return { card: card.toString("base64"), events, pose: hero.position };
  }
  test("the boss reward accepts earned points and rejects overspending atomically", () => {
    const input = required(inputs[0]),
      hero = importCard(Buffer.from(input.before, "base64")).hero;
    const trip = required(resume(lib, hero) ?? undefined);
    const m = hero.party(0),
      tree = required(required(table.vocations[m.vocation])[0]);
    m.levels[m.vocation] = 1;
    m.xp[m.vocation] = 0;
    m.skillPoints[tree] = 0;
    m.remainingSkillPoints = 1;
    const before = hero.seal();
    const b = victory([hero], trip, input);
    const spend = (points: number) =>
      finishBoss(lib, table, [hero], trip.visit, b, () => {}, false, BigInt(input.cycles), {
        month: 1,
        day: 1,
        choices: [{ seat: 0, member: required(hero.order[0]), tree, points }],
      });
    expect(() => spend(101)).toThrow("Invalid skill allocation");
    expect(hero.seal()).toEqual(before);
    expect(required(spend(1).result.participants[0]).hero.party(0).skillPoints[tree]).toBe(1);
  });
  for (const [i, input] of inputs.entries()) {
    test(`recorded boss rewards and entire return card ${i + 1}`, () => {
      const expected = required(observed[i]),
        actual = play(input, false);
      expect(Bun.deepEquals(play(input, true), actual)).toBeTrue();
      expect(actual.card === expected.card).toBeTrue();
      expect(Bun.deepEquals(actual.pose, expected.pose)).toBeTrue();
      const events = actual.events.map((e) => {
        switch (e.kind) {
          case "monster":
            return `monster:${e.id}`;
          case "experience":
            return `experience:${e.member}`;
          case "received":
            return `received:${e.item}`;
          case "accolade":
            return `accolade:${e.id}`;
          default:
            return e.kind;
        }
      });
      expect(Bun.deepEquals(events, expected.order)).toBeTrue();
    });
    if (!input.seats.length) continue;
    test(`shared boss records and map ownership ${i + 1}`, () => {
      const { heroes, trip, b } = sharedVictory(input);
      const finish = (offer: boolean) =>
        finishBoss(
          lib,
          table,
          heroes.map((h) => Hero.read(h.seal())),
          restore(trip.visit),
          restore(b),
          () => {},
          offer,
          0n,
        ).result.participants;
      const actual = finish(false).map(({ hero }, seat) => {
        const bits = new DataView(hero.records.buffer, hero.records.byteOffset).getUint32(72, true);
        return {
          accolades: Array.from(hero.records.subarray(0, 60)),
          legacyLevel: (bits >>> 7) & 127,
          grottos: (bits >>> 14) & 16383,
          changed: !Bun.deepEquals(hero.treasureMaps, required(heroes[seat]).treasureMaps),
        };
      });
      expect(Bun.deepEquals(actual, required(observed[i]).shared)).toBeTrue();
    });
  }
}
