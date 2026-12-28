import { add, atan2, div, mul, normalize, type Point, Q, scale, sub } from "@dqix/rom/contact";
import type { Rom } from "@dqix/rom/rom";
import { signed } from "@dqix/rom/walk";
import { commands } from "./archive.ts";
import { draw, type LootRandom } from "./loot.ts";
import { reduce, rotate } from "./map.ts";
import type { Spawn } from "./spawn.ts";

export type Species = {
  move: number;
  speed: number;
  sight: number;
  strong: number;
  weak: number;
  level: number;
  effect: number;
  size: number;
  attack: number;
  defense: number;
};
export function readSpecies(rom: Rom) {
  const monsters = new Map<number, Species>();
  for (const r of commands(rom.file("data/prm/fld_mondata.bin"))) {
    if (r.op !== 101) continue;
    const n = r.number,
      bits = n(3),
      speed = (bits >>> 3) & 7;
    monsters.set(n(0), {
      level: n(1) & 255,
      effect: (n(2) << 24) >> 24,
      move: speed ? bits & 7 : 0,
      speed,
      sight: (bits >>> 6) & 7,
      strong: (bits >>> 9) & 7,
      weak: (bits >>> 12) & 7,
      size: r.fixed(4),
      attack: n(5),
      defense: n(6),
    });
  }
  return monsters;
}
export type Target = Point & {
  yaw: number;
  moving: boolean;
  hidden: boolean;
  fallen: boolean;
  cooldown: number;
  climbing: boolean;
  power: number;
};
export function appear(s: Spawn) {
  return {
    ...s,
    point: { ...s.point },
    yaw: reduce(s.yaw),
    facing: reduce(s.yaw),
    time: 0,
    search: 0,
    state: 0,
    previous: 0,
    lost: false,
    blocked: false,
    entered: false,
    speed: 0,
    turn: 808,
    goal: { ...s.point },
  };
}
export type Monster = ReturnType<typeof appear>;
const distance = (p: Point) => Math.round(Math.hypot(p.x, p.y, p.z));
function direction(from: Point, to: Point) {
  const d = sub(to, from);
  return normalize(d.x, d.y, d.z);
}
function facing(from: Point, to: Point) {
  const d = direction(from, to);
  return reduce(atan2(d.x, d.z));
}
function change(m: Monster, state: number) {
  if (state === m.state) return;
  m.previous = m.state;
  m.state = state;
  m.time = 0;
}
export function search(m: Monster, s: Species, hero: Target) {
  if (
    (m.state !== 1 && m.state !== 2) ||
    m.search < 2000 ||
    m.lost ||
    !hero.moving ||
    hero.hidden ||
    hero.fallen ||
    hero.cooldown ||
    hero.climbing
  )
    return;
  const d = sub(hero, m.point),
    length = distance(d);
  const range = s.sight & 1 ? 0x3800 : 0x7800;
  if (s.sight === 1 || s.sight === 2) {
    if (length > range) return;
    const v = rotate({ x: 0, y: 0, z: Q }, m.facing);
    if (div(Math.round((v.x * d.x + v.z * d.z) / Q), length) <= 0xb50) return;
  } else if ((s.sight !== 3 && s.sight !== 4) || length >= range) return;
  m.facing = facing(m.point, hero);
  m.speed = 0;
  m.blocked = false;
  change(m, 10);
}

// Chase keeps tracking the Hero. Charge and the two escapes pick a destination
// just once, including the vertical component only for charge.
export function react(m: Monster, s: Species, hero: Target, random: LootRandom) {
  if (m.state !== 10 || m.time <= 225) return;
  let next: number;
  if ((hero.power > 3 * (s.attack + s.defense) || s.level === -99) && s.level !== 99) {
    next = s.strong === 0 ? 12 : s.strong === 1 ? 6 : s.strong === 2 ? 7 : 6 + (draw(random) % 2);
  } else next = s.weak === 0 ? 5 : s.weak === 1 ? 4 : 6 + (draw(random) % 2);
  change(m, next);
  const d = direction(m.point, hero);
  if (next === 6 || next === 7) {
    d.x = -d.x;
    d.y = 0;
    d.z = -d.z;
  }
  m.facing = reduce(atan2(d.x, d.z));
  if (next === 12) {
    m.turn = 808;
    return;
  }
  if (next !== 7) m.entered = true;
  if (next === 4) m.turn = 151;
  else m.goal = add(m.point, scale(d, next === 7 ? 5 * Q : 10 * Q));
  m.speed = 450;
}

export function reach(m: Monster, s: Species) {
  return Q / 2 + mul(s.size >> 1, 15 * mul(m.scale, 266));
}
export function touching(m: Monster, s: Species, hero: Point) {
  const d = distance(sub(hero, m.point));
  return d > 0 && d <= reach(m, s);
}
export function bias(m: Monster, hero: Point & { yaw: number }) {
  if (Math.abs(signed(m.yaw - facing(m.point, hero))) > 9007) return 1;
  return Math.abs(signed(hero.yaw - facing(hero, m.point))) > 9007 ? 2 : 0;
}
