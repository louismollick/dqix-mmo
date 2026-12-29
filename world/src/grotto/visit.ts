import { angle, div, mul, type Point } from "@dqix/rom/contact";
import { type Blocker, type Pose, step, type Terrain } from "@dqix/rom/walk";
import { mapKey } from "@dqix/wire/collection";
import type { Battle } from "../battle/battle.ts";
import type { Boss } from "../battle/grotto.ts";
import type { QuestGrotto, QuestScript } from "../battle/quests.ts";
import { eligibleForDrops, recordGrotto, type Spending, settle } from "../battle/rewards.ts";
import type { Rules } from "../battle/tables.ts";
import { required } from "../battle/types.ts";
import { placeLeader } from "../field/collision.ts";
import { receive } from "../field/loot.ts";
import { type Exit, type Place, zoneBox } from "../field/map.ts";
import { Bits, type Hero } from "../hero.ts";
import type { Items } from "../items.ts";
import type { Generation } from "./generate.ts";
import { atEntrance, award, following, protagonist, readMap, record } from "./maps.ts";

// The Hero holds the quick-save bitmaps. Retain the time of floor entry
// separately so a reconnect cannot reroll a box.
export type Visit = { key: string; number: number; seconds: number };
type Floor = ReturnType<Generation["populate"]>;
function active(lib: Generation, hero: Hero, visit: Visit) {
  const map = readMap(hero, following(hero));
  if (mapKey(map) !== visit.key || map.state === "undiscovered") throw Error("Inactive grotto");
  const regular = map.kind === "regular" ? lib.regular(map.seed, map.quality) : null;
  const last = (regular?.floors ?? 0) + 1;
  if (!Number.isInteger(visit.number) || visit.number < 1 || visit.number > last)
    throw Error("Invalid floor");
  return { map, regular, last };
}
export function questGrotto(lib: Generation, hero: Hero, visit: Visit): QuestGrotto {
  const { map } = active(lib, hero, visit);
  const floor = visit.number;
  return map.kind === "legacy"
    ? { kind: "legacy", floor }
    : { kind: "regular", floor, ...lib.questDetails(map.seed, map.quality) };
}
function explored(hero: Hero, n: number) {
  return new Bits(hero.grottoResume.subarray(32 * (n - 1), 32 * n));
}
function boxes(hero: Hero) {
  return new Bits(hero.grottoResume.subarray(0x204));
}
function box(n: number, index: number) {
  return (n - 1) * 5 + index;
}
export function blockers(hero: Hero, floor: Floor): Blocker[] {
  const opened = boxes(hero);
  return floor.chests.map((c, i) => ({
    ...c.point,
    chest: c.yaw,
    closed: !opened.has(box(floor.number, i)),
  }));
}
export function reveal(lib: Generation, hero: Hero, floor: Floor, pose: Pick<Pose, "x" | "z" | "yaw">) {
  const seen = explored(hero, floor.number);
  // Minimap also marks a cell six units ahead, rounded by facing sector.
  let a = div(mul(pose.yaw, 0xb4000), 0x3243);
  if (a > 0xb4000) a -= 0x168000;
  a >>= 12;
  const offset = lib.ahead.find((d) => a <= d.hi && a > d.lo) ?? { x: 4, z: -2 };
  for (const { x, z } of [{ x: 4, z: 4 }, offset]) {
    const col = Math.trunc((pose.x + 4096 * x) / 32768),
      row = Math.trunc((pose.z + 4096 * z) / 32768);
    if (col >= 0 && col < 16 && row >= 0 && row < 16) seen.set(col + 16 * row);
  }
}
// The field owns the leader and rebuilds collision from the floor's pieces.
// Tick at the same cadence as an authored area and return the touched exit.
export function walk(
  lib: Generation,
  hero: Hero,
  floor: Floor,
  ground: Terrain,
  leader: Pose,
  yaw: number | null,
) {
  if (yaw !== null && (!Number.isInteger(yaw) || yaw < 0 || yaw > 25736))
    throw RangeError("Invalid direction");
  const pose = step(leader, yaw === null ? 0 : 128, ground, blockers(hero, floor), yaw ?? 0, 0);
  reveal(lib, hero, floor, pose);
  const { up, down } = floor;
  const within = (p: Point, x: number, z: number) =>
    Math.abs(pose.x - p.x) <= x && Math.abs(pose.z - p.z) <= z;
  const exit =
    within(up.point, 2048, 1024) && Math.abs(pose.y - 6144) <= 6144
      ? ("up" as const)
      : within(down.point, 3072, 3072) && Math.abs(pose.y - 2048) <= 6144
        ? ("down" as const)
        : null;
  return { pose, exit };
}

export function room(lib: Generation, hero: Hero, visit: Visit, time: number) {
  const { map, regular, last } = active(lib, hero, visit);
  const number = visit.number;
  if (number === last) {
    const boss: Boss =
      map.kind === "legacy"
        ? { kind: "legacy", id: map.boss, level: map.level }
        : { kind: "regular", id: required(regular?.boss) };
    const environment = regular?.environment ?? 1,
      id = 41001 + environment * 100;
    const place: Place = { id, map: required(lib.maps.get(id)), entry: 0, time };
    const defeated = !!(required(hero.grottoResume[512]) & 1);
    return {
      kind: "boss" as const,
      place,
      asset: `Z0${environment}M99`,
      boss,
      level: regular?.level ?? map.level,
      monster: lib.boss(boss).monster,
      defeated,
    };
  }
  if (!regular) throw Error("No generated floor");
  const { seed, quality } = regular,
    id = 40000 + number;
  const place: Place = {
    id,
    map: required(lib.maps.get(id)),
    entry: 0,
    time,
    floor: { seed, quality, number },
  };
  return { kind: "floor" as const, place, floor: lib.populate(regular, number, visit.seconds) };
}
function arrive(lib: Generation, hero: Hero, visit: Visit, time: number, descending: boolean) {
  const area = room(lib, hero, visit, time);
  if (area.kind === "boss") return { visit, area, point: { x: 0, y: 0, z: 0xc000 }, yaw: 0x323d };
  const stair = descending ? area.floor.up : area.floor.down;
  const { x, z, yaw } = stair,
    // Ground lookup with no object ignores generated tiles. Raised
    // stair models still start the arriving Hero at zero height.
    point = { ...stair.point, y: 0 };
  explored(hero, visit.number).set(x + 16 * z);
  if (yaw === 0x3243) point.z -= 0x1800;
  else if (yaw === 0x1921) point.x += 0x1800;
  else if (yaw === 0) point.z += 0x1800;
  else point.x -= 0x1800;
  return { visit, area, point, yaw };
}
export function enter(
  lib: Generation,
  hero: Hero,
  zone: number,
  point: Point,
  time: number,
  seconds: number,
) {
  const map = readMap(hero, following(hero));
  if (map.state === "undiscovered" || !atEntrance(lib, hero, zone, point)) throw Error("Cannot enter here");
  const visit = { key: mapKey(map), number: 1, seconds };
  hero.grottoResume.fill(map.state === "cleared" ? 255 : 0, 0, 512);
  return arrive(lib, hero, visit, time, true);
}
// Unlike reconnecting to a running trip, a cold card only retains the
// current play clock. Loading rerolls unopened boxes and grounds the
// saved position before the field takes its first step.
export function resume(lib: Generation, hero: Hero) {
  const index = following(hero);
  if (!hero.quick || index < 0 || hero.map < 40001 || hero.map > 41505) return null;
  const map = readMap(hero, index);
  const number =
    hero.map < 41000
      ? hero.map - 40000
      : map.kind === "legacy"
        ? 1
        : lib.regular(map.seed, map.quality).floors + 1;
  const visit = { key: mapKey(map), number, seconds: hero.playTime };
  const area = room(lib, hero, visit, hero.dayTimer);
  if (area.place.id !== hero.map) throw Error("Wrong saved zone");
  const point = required(hero.position ?? undefined);
  const geom =
    area.kind === "floor" ? lib.ground(area.floor.asset, area.floor.pieces) : lib.ground(area.asset);
  const placed = placeLeader(geom, point, point.facing);
  if (placed) hero.setPosition({ ...placed, facing: point.facing });
  return { visit, area };
}
export function leave(lib: Generation, hero: Hero, visit: Visit) {
  const { map } = active(lib, hero, visit);
  const { map: id, point } = lib.entrance(map.location);
  hero.grottoResume.fill(0, 0, 512);
  return { kind: "left" as const, visit: null, map: id, point: { ...point, z: point.z + 8192 } };
}
// Boss rooms have one exit, attached at load time (0201a600).
export function bossStairs(visit: Visit): Exit {
  if (visit.number <= 1) throw Error("No preceding floor");
  return {
    ...zoneBox({ x: 0, y: 4096, z: 0x11000 }, { x: 16384, y: 16384, z: 16384 }, 0),
    kind: 0,
    option: 0,
    // The generated floor supplies the landing when the trip changes rooms.
    destination: {
      map: 40000 + visit.number - 1,
      entry: -1,
      option: 0,
      point: { x: 0, y: 0, z: 0 },
      yaw: 0,
      companions: [],
    },
  };
}

// The field supplies the exit touched by the authoritative walker.
export function stairs(
  lib: Generation,
  hero: Hero,
  visit: Visit,
  direction: "up" | "down",
  time: number,
  seconds: number,
) {
  if (direction === "up" && visit.number === 1) return leave(lib, hero, visit);
  const descending = direction === "down";
  return arrive(
    lib,
    hero,
    { ...visit, number: visit.number + (descending ? 1 : -1), seconds },
    time,
    descending,
  );
}
export function openChest(
  hero: Hero,
  floor: Floor,
  index: number,
  pose: Pick<Pose, "x" | "y" | "z" | "yaw">,
  items: Items,
) {
  const { point, loot } = required(floor.chests[index]);
  const opened = boxes(hero),
    bit = box(floor.number, index);
  if (opened.has(bit)) return [{ kind: "searched" as const, index }];
  const x = point.x - pose.x,
    z = point.z - pose.z;
  const delta = Math.abs(angle(x, z) - pose.yaw) % 25736;
  if (
    Math.abs(point.y - pose.y) > 4096 ||
    mul(x, x) + mul(z, z) > 6144 ||
    Math.min(delta, 25736 - delta) >= 3217
  )
    throw Error("Chest out of reach");
  const { type, value } = loot;
  const before = hero.gold;
  if (type === 1) hero.gold = Math.min(9999999, before + value);
  const events =
    type === 1
      ? [{ kind: "gold" as const, amount: hero.gold - before }]
      : type === 2
        ? receive(hero, items, value)
        : type === 3
          ? [{ kind: "ambush" as const, monster: value }]
          : [{ kind: "empty" as const }];
  opened.set(bit);
  return [{ kind: "opened" as const, index }, ...events];
}

// UpdateGrottoBossIntro places the party in front of the boss.
// The field resumes here even if the fight started from farther away.
export function bossPosition(boss: Point) {
  return { ...boss, z: boss.z + 0x3000, facing: angle(0, -0x3000) };
}

type Victory = { turns: number; discovered: number[]; map: number | null; offerExperience: boolean };
// Standalone map completion, without a battle to update the records.
export function clear(lib: Generation, hero: Hero, visit: Visit, victory: Victory, cycles: bigint) {
  const completion = clearMap(lib, hero, visit, victory, cycles);
  recordGrotto(hero, readMap(hero, following(hero)).kind, completion.level);
  return completion;
}

function clearMap(lib: Generation, hero: Hero, visit: Visit, victory: Victory, cycles: bigint) {
  const { map, regular, last } = active(lib, hero, visit);
  const { turns, offerExperience, discovered } = victory;
  if (visit.number !== last || required(hero.grottoResume[512]) & 1) throw Error("No boss to clear");
  if (offerExperience && (map.kind !== "legacy" || map.level === 99)) throw Error("Cannot raise boss level");
  if (!Number.isInteger(turns) || turns < 1 || discovered.some((k) => !Number.isInteger(k) || k < 0 || k > 2))
    throw Error("Invalid victory");
  const level = regular?.level ?? map.level;
  const m = record(hero, following(hero));
  let best = false;
  const boss: Boss =
    map.kind === "legacy"
      ? { kind: "legacy", id: map.boss, level }
      : { kind: "regular", id: required(regular?.boss) };
  const details = lib.boss(boss);
  for (const [k, drop] of details.treasures.entries())
    if (drop.rate === 100) m[22] = required(m[22]) | (1 << k);
  for (const k of discovered) m[22] = required(m[22]) | (1 << k);
  if (map.kind === "legacy") {
    if (offerExperience) {
      if (details.newDrops) m[22] = 1;
      m[24] = level + 1;
      m.fill(0, 26);
    } else if (turns < 1000 && (!map.turns || turns < map.turns)) {
      best = true;
      m[26] = turns & 255;
      m[27] = turns >> 8;
    }
  }
  m[0] = (required(m[0]) & ~7) | 4;
  m.set(protagonist(hero).nameGlyphs.subarray(0, 10), 11);
  hero.grottoResume[512] = required(hero.grottoResume[512]) | 1;
  visit.key = mapKey(readMap(hero, following(hero)));
  return {
    kind: "cleared" as const,
    level,
    best,
    offerExperience,
    reward: dropMap(lib, hero, victory.map, level, cycles),
  };
}

function dropMap(lib: Generation, hero: Hero, item: number | null, level: number, cycles: bigint) {
  if (item === null) return null;
  return award(
    lib,
    hero,
    cycles,
    item === 1000 ? { kind: "regular" } : { kind: "legacy", id: item - 1000, level: 1 },
    level,
  );
}

// Settle on the same copy as the battle services. The Hero and visit supplied
// by the caller stay unchanged on a rejected choice or quest failure.
export function finishBoss(
  lib: Generation,
  rules: Rules,
  heroes: readonly Hero[],
  visit: Visit,
  battle: Battle,
  run: QuestScript,
  offerExperience: boolean,
  cycles: bigint | readonly bigint[],
  spending?: Spending,
) {
  const hero = required(heroes[0]);
  const area = room(lib, hero, visit, hero.dayTimer);
  const boss = battle.encounter.boss;
  if (
    area.kind !== "boss" ||
    area.defeated ||
    !boss ||
    boss.kind !== area.boss.kind ||
    boss.id !== area.boss.id ||
    (boss.kind === "legacy" && area.boss.kind === "legacy" && boss.level !== area.boss.level) ||
    battle.result?.outcome !== "victory" ||
    !battle.round.defeated.some((d) => d.monster === area.monster)
  )
    throw Error("Wrong grotto victory");
  const result = settle(rules, battle, heroes, run, spending, {
    ...questGrotto(lib, hero, visit),
    clear: { level: area.level, offerExperience },
  });
  const host = required(result.participants[0]),
    next = { ...visit };
  const timer = (seat: number) => (typeof cycles === "bigint" ? cycles : required(cycles[seat]));
  const completion = clearMap(
    lib,
    host.hero,
    next,
    {
      turns: battle.result.turns,
      discovered: result.discovered,
      map: eligibleForDrops(battle, 0) ? result.map : null,
      offerExperience,
    },
    timer(0),
  );
  // Only the host clears the played map. Each eligible visitor generates
  // a new map locally, including their own discard prompt if full.
  const rewards = result.participants.map(({ hero }, seat) => {
    if (!seat) return completion.reward;
    if (result.map === null || !eligibleForDrops(battle, seat)) return null;
    return dropMap(lib, hero, result.map, completion.level, timer(seat));
  });
  return { result, visit: next, completion, rewards };
}
