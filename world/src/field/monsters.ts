import { add, atan2, div, mul, normalize, type Point, Q, scale, sub } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { signed } from "@dqix/rom/walk";
import { commands } from "./archive.ts";
import { draw, type LootRandom } from "./loot.ts";
import { reduce, rotate } from "./map.ts";
import { type graph, nearest, type Spawn } from "./spawn.ts";

export type Species = {
  move: number;
  speed: number;
  sight: number;
  strong: number;
  weak: number;
  level: number;
  effect: number;
  size: number;
  body: { radius: number; height: number };
  attack: number;
  defense: number;
};
export function readSpecies(rom: Rom) {
  // The field script controls reach and behaviour. The collision volume
  // comes from the common monster definition, independent of spawn scale.
  const table = unfold(rom.file("data/prm/mon_data.gp2"))[1]?.()[0];
  if (!table) throw Error("Missing monster definitions");
  const rows = view(table),
    bodies = new Map<number, Species["body"]>();
  for (let i = 0; i < (rows.getUint16(0, true) & 4095); i++) {
    const at = 4 + 28 * i;
    bodies.set(rows.getInt16(at + 8, true), {
      radius: rows.getInt16(at + 12, true) << 2,
      height: rows.getInt16(at + 14, true),
    });
  }
  const monsters = new Map<number, Species>();
  for (const r of commands(rom.file("data/prm/fld_mondata.bin"))) {
    if (r.op !== 101) continue;
    const n = r.number,
      bits = n(3),
      speed = (bits >>> 3) & 7;
    const body = bodies.get(n(0));
    if (!body) throw Error("Missing monster body");
    monsters.set(n(0), {
      body,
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
    previous: 1,
    fade: 0,
    alpha: 31,
    fall: 0,
    lost: false,
    blocked: false,
    patrolWalls: false,
    entered: false,
    speed: 0,
    turn: 804,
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
export function engage(m: Monster) {
  if (m.state !== 9) change(m, 8);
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

type Graph = ReturnType<typeof graph>;
function patrol(m: Monster, s: Species, path: Graph) {
  const node = path.byId.get(m.node);
  if (!node) return false;
  m.goal = { ...node.point };
  if (s.move === 2) {
    m.speed = 0;
    m.fade = -250;
    change(m, 3);
  } else {
    if (distance(sub(m.goal, m.point)) < Q) return false;
    m.facing = facing(m.point, m.goal);
    m.entered = true;
    m.speed = s.speed === 3 ? 450 : s.speed === 2 ? 230 : s.speed === 1 ? 154 : 0;
    // State entry sees the previous state before change() replaces it with idle.
    m.patrolWalls = [4, 5, 6].includes(m.previous);
    change(m, 2);
  }
  return true;
}
function rest(m: Monster, reset = false) {
  change(m, 1);
  m.turn = 808;
  m.speed = 0;
  if (reset) m.search = 0;
}
function chooseNode(
  m: Monster,
  s: Species,
  path: Graph,
  mask: number,
  others: Monster[],
  random: LootRandom,
) {
  const current = path.byId.get(m.node);
  if (!current?.links.length) return;
  const fresh = !m.entered;
  const free = (id: number) => !others.some((other) => other !== m && other.node === id);
  if (s.move === 2 && m.state === 1) m.entered = true;
  if (s.move !== 2 && [4, 5, 6].includes(m.previous)) {
    // 02028638 initializes the result to zero, even when the first
    // node is closest and its authored id is nonzero.
    const index = nearest(path, m.point);
    m.node = index ? (path.nodes[index]?.id ?? 0) : 0;
  } else if (!m.entered) {
    if (!free(m.node)) return;
    m.entered = true;
  } else {
    const options = current.links.filter((id) => {
      const node = path.byId.get(id);
      return node && (!node.area || !!(mask & node.area)) && free(id);
    });
    if (options.length) m.node = options[draw(random) % options.length] ?? m.node;
  }
  if (s.move === 2 && !fresh && current.id === m.node && m.state !== 12) return;
  patrol(m, s, path);
}

// The inherited alpha is converted back to a byte at each step. Discarding
// its fractional part makes a fade-in last longer than the matching fade-out.
function fade(m: Monster, ms: number) {
  const f = Math.fround;
  const initial = Math.trunc(f(65535 * f(m.alpha / 31)));
  m.alpha = Math.max(0, Math.min(31, Math.trunc(f(f((initial * 31) / 65535) + f(ms * f(31 / m.fade))))));
}
export function moveMonster(m: Monster, ticks: number) {
  const turn = signed(m.facing - m.yaw),
    limit = m.turn * ticks;
  if (turn) m.yaw = reduce(Math.abs(turn) < limit ? m.facing : m.yaw + Math.sign(turn) * limit);
  const speed = Math.min(
    m.speed,
    mul(m.fade === -125 ? 450 : m.speed, Q - div(Math.abs(signed(m.facing - m.yaw)), 12868)),
  );
  if (m.fade === -125) m.speed += 40 * ticks;
  const step = scale(rotate({ x: 0, y: 0, z: Q }, m.yaw), speed * ticks);
  m.point = add(m.point, step);
  m.point.y -= m.fall;
  if (m.point.y < -204800) m.point.y = 204800;
}

// Move, then decide. A monster that first notices a Hero during this update
// starts its alert clock at zero and takes no chase step until after reacting.
export function updateMonster(
  m: Monster,
  s: Species,
  hero: Target,
  path: Graph,
  mask: number,
  others: Monster[],
  random: LootRandom,
  ms: number,
  wall?: Point,
) {
  m.time += ms;
  if (m.state) m.search += ms;
  search(m, s, hero);
  const flat = { ...m.point, y: 0 },
    goal = { ...m.goal, y: 0 };
  function stopped() {
    if (!wall) return false;
    const f = rotate({ x: 0, y: 0, z: Q }, m.facing),
      dir = normalize(f.x, 0, f.z),
      n = normalize(wall.x, wall.y, wall.z);
    return Math.round((dir.x * n.x + dir.z * n.z) / Q) < 409;
  }
  switch (m.state) {
    case 0:
      if (m.time > 1000) rest(m);
      break;
    case 1:
      if (m.time <= 4000 || m.blocked || (m.lost && !hero.moving)) break;
      m.lost = false;
      if (s.move) chooseNode(m, s, path, mask, others, random);
      break;
    case 2:
      if (stopped()) {
        rest(m, true);
        m.blocked = true;
        break;
      }
      if (!wall) m.facing = facing(flat, m.goal);
      if (distance(sub(goal, flat)) < Q) {
        m.point.y = m.goal.y;
        rest(m);
      }
      break;
    case 3:
      fade(m, ms);
      if (!m.alpha) {
        m.point = { ...m.goal };
        m.fade = 250;
      } else if (m.alpha === 31) {
        m.fade = 0;
        rest(m);
      }
      break;
    case 4:
    case 5:
    case 6: {
      if (m.state === 6 && wall) {
        rest(m, true);
        break;
      }
      m.facing = m.state === 4 ? facing(m.point, hero) : facing(flat, goal);
      if (stopped()) {
        rest(m, true);
        break;
      }
      const d = distance(sub(hero, m.point));
      if ((m.state !== 6 && d > 0 && d < reach(m, s)) || (m.state === 4 && d > 0x7800)) {
        m.lost = true;
        rest(m, true);
      } else if (m.state === 4 ? hero.climbing : distance(sub(goal, flat)) < 0x1800) rest(m, true);
      break;
    }
    case 7:
      if (m.fade) {
        fade(m, ms);
        if (!m.alpha) return false;
      } else if (wall || distance(sub(flat, m.goal)) < 2 * Q) {
        m.speed = 0;
        m.fade = -125;
      }
      break;
    case 10:
      react(m, s, hero, random);
      break;
    case 12:
      if (m.time > 3000) {
        if (!s.move) rest(m);
        else if (s.move === 2 || !patrol(m, s, path)) chooseNode(m, s, path, mask, others, random);
      }
      break;
  }
  return true;
}
