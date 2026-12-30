import { add, div, mul, type Point, scale, sub } from "./contact.ts";

export function cellPosition(cell: number): Point {
  const row = Math.floor(cell / 9);
  const x = Math.fround(-42566.87890625 + Math.fround(10641.7197265625 * (cell % 9)));
  return { x: Math.trunc(Math.fround(x + 5320.85986328125 * (row % 2))), y: 0xcc, z: (row - 4) * 0x2400 };
}

/** A formation is ordered as in the battle. A replacement has its own ID.
 * Points and widths use 12 fractional bits. A fighter can still be between cells. */
export type PlacementMember = {
  id: number;
  cell: number;
  reserved?: number;
  destination?: number;
  point?: Point;
  /** A walk may start at a previous reservation while the logical cell has advanced. */
  origin?: number;
  width: number;
  extraRings?: number;
  enemy?: boolean;
  // A defeated monster can be off the field but still occupies a group
  // slot until it leaves. The snap resets the cells of both live and fallen.
  absent?: boolean;
  left?: boolean;
  immobile?: boolean;
  incapacitated?: boolean;
  target?: number;
};

type Order = {
  actors: readonly number[];
  target?: number;
  redirected?: number;
};

export type PlacementAction = {
  orders: readonly Order[];
  index: number;
  reach: "stay" | "close" | "outer";
  clearLine?: boolean;
  scripted?: boolean;
  skipReposition?: boolean;
};

const none = 255;
const occupied = 242;
const valid = (cell: number) => cell >= 0 && cell < 81 && cell % 18 !== 17;
const cells = Array.from({ length: 81 }, (_, i) => i).filter(valid);
const distance = (a: Point, b: Point) => Math.round(Math.hypot(a.x - b.x, a.y - b.y, a.z - b.z));

// Staggered rows alternate between nine and eight cells. Neighbour order
// breaks ties both when reserving an approach and when walking a path.
const neighbours = Array.from({ length: 81 }, (_, cell) => {
  if (!valid(cell)) return [];
  const row = Math.floor(cell / 9),
    column = cell % 9,
    left = cell - 1 + (row % 2);
  return [
    column || row % 2 ? left + 9 : none,
    left + 10,
    column ? cell - 1 : none,
    column < 8 ? cell + 1 : none,
    column || row % 2 ? left - 9 : none,
    left - 8,
  ].filter(valid);
});
const around = (cell: number) => neighbours[cell] ?? [];
function closest(cell: number, list: number[]) {
  const { x, z } = cellPosition(cell);
  let nearest = cell,
    best = Infinity;
  for (const candidate of list) {
    const p = cellPosition(candidate);
    const d = mul(x - p.x, x - p.x) + mul(z - p.z, z - p.z);
    if (d < best) {
      best = d;
      nearest = candidate;
    }
  }
  return nearest;
}

function nearest(point: Point) {
  let nearest = 0,
    best = Infinity;
  for (const candidate of cells) {
    const p = cellPosition(candidate);
    const d = Math.round(Math.hypot(p.x - point.x, p.z - point.z));
    if (d < best) {
      nearest = candidate;
      best = d;
    }
  }
  return nearest;
}

function intersects(start: Point, end: Point, cell: number, radius = 0x1800) {
  const point = { ...cellPosition(cell), y: 0 };
  const length = distance(start, end),
    from = distance(start, point);
  if (!length || !from) return from < radius;
  const axis = scale(sub(end, start), div(4096, length));
  const unit = scale(sub(point, start), div(4096, from));
  const cosine = Math.round((axis.x * unit.x + axis.y * unit.y + axis.z * unit.z) / 4096);
  const projected = mul(from, cosine);
  const foot = cosine <= 0 ? start : projected > length ? end : add(start, scale(axis, projected));
  return distance(foot, point) < radius;
}

// The original visits neighbours before marking their distance. In particular
// the centre itself can be reached again on the second ring.
function fill(map: Uint8Array, cell: number, rings: number, skip = 0, mark?: number, depth = 0) {
  if (depth === rings) return;
  if (skip > 0) skip--;
  if (!skip) depth++;
  for (const next of around(cell)) {
    if (!skip && (map[next] ?? 0) >= occupied) continue;
    if (depth < rings) fill(map, next, rings, skip, mark, depth);
    if (!skip && (mark !== undefined || !map[next] || depth < (map[next] ?? 0))) map[next] = mark ?? depth;
  }
}

function member(input: PlacementMember, index: number) {
  return {
    ...input,
    point: input.point ?? cellPosition(input.cell),
    mark: occupied + index,
    extra: input.extraRings ?? 0,
    reserved: input.reserved ?? none,
    destination: input.destination ?? none,
    displaced: false,
    extension: none,
    path: [] as number[],
    target: input.target,
  };
}
type Member = ReturnType<typeof member>;

function clear(map: Uint8Array, who: Member) {
  for (const i of cells) if (map[i] === who.mark) map[i] = 0;
}
function mark(map: Uint8Array, who: Member, cell: number) {
  if (valid(cell)) map[cell] = who.mark;
  if (valid(who.reserved)) map[who.reserved] = who.mark;
  fill(map, cell, who.extra, 0, who.mark);
}
function moveAside(map: Uint8Array, who: Member) {
  const free = (cell: number) => (map[cell] ?? 0) < occupied;
  const count = around(who.cell).filter(free).length;
  if (!who.displaced && count >= 4) return;
  let best = 0,
    destination = none;
  // The chosen cell is the last free neighbour of the best candidate.
  for (const near of around(who.cell)) {
    let n = 0;
    for (const next of around(near))
      if (free(next) && ++n > best) {
        best = n;
        destination = next;
      }
  }
  if (destination !== none && (who.displaced || count < best)) {
    clear(map, who);
    mark(map, who, who.cell);
    who.destination = destination;
  }
}
function displace(map: Uint8Array, blocked: number[], formation: Member[], actor: Member, target?: Member) {
  for (const cell of blocked) {
    map[cell] = none;
    for (const other of formation) {
      if (other === actor || other === target) continue;
      if ((valid(other.reserved) ? other.reserved : other.cell) === cell) {
        other.displaced = true;
        other.reserved = none;
      }
    }
  }
}

// The retail ARM code scans cells in ascending order into adjoining lists.
// The thirteenth inner candidate replaces the first outer one, and so on.
// A large target can use both lists beyond their nominal ring sizes.
function candidates(ranges: Uint8Array, wanted: number) {
  const list: number[] = [];
  let inner = 0,
    outer = 0;
  for (const cell of cells) {
    if (ranges[cell] === wanted - 1) list[inner++] = cell;
    else if (ranges[cell] === wanted) list[12 + outer++] = cell;
  }
  return outer ? list.slice(12, 12 + outer) : list.slice(0, inner);
}

function approach(
  map: Uint8Array,
  formation: Member[],
  who: Member,
  target: Member,
  active: boolean,
  outer: boolean,
) {
  clear(map, who);
  const ranges = map.slice();
  const goal = active ? target.cell : valid(target.reserved) ? target.reserved : target.destination;
  if (active) displace(map, around(nearest(target.point)), formation, who, target);
  const wanted = 2 + target.extra;
  fill(ranges, goal, wanted, wanted - 1);
  fill(ranges, goal, target.extra, 0, who.mark);
  const range = ranges[who.cell] ?? 0;
  const inReach = range === wanted || (active && !outer && range > 0 && range < wanted);
  if (inReach) mark(map, who, who.cell);
  else {
    let next = closest(who.cell, candidates(ranges, wanted));
    if (active && !outer) {
      const near = new Uint8Array(81);
      fill(near, goal, 1, wanted - 1);
      if (goal === who.cell || near[who.cell] === 1) next = who.cell;
    }
    who.destination = next;
    map[next] = who.mark;
    who.target = target.id;
  }
  if (!active) return;
  const chosen = inReach ? who.cell : who.destination;
  who.reserved = around(chosen).find((i) => ranges[i] === wanted) ?? chosen;
  map[who.reserved] = who.mark;
  const all = new Uint8Array(81);
  fill(all, goal, wanted, wanted - 1);
  all[goal] = target.mark;
  fill(all, goal, target.extra, wanted - 1, target.mark);
  displace(
    map,
    around(chosen).filter((i) => all[i] === wanted - 1),
    formation,
    who,
  );
}

function destinations(formation: Member[], action: PlacementAction, actor: Member, target: Member) {
  const { index, orders, reach } = action;
  const current = orders[index];
  if (!current || reach === "stay") return;
  for (const m of formation) {
    m.destination = m.cell;
    if (m.cell === m.reserved) m.cell = nearest(m.point);
  }
  if (actor === target) return;
  const map = new Uint8Array(81);
  const seen = new Set<number>();
  const byId = (id?: number) => formation.find((m) => m.id === id);
  const next = (id: number) => {
    if (seen.has(id)) return;
    seen.add(id);
    return byId(id);
  };
  const eligible = (m: Member) =>
    m !== target && !m.absent && !m.immobile && !m.incapacitated && valid(m.cell);
  // Preserve the blocked corridor while rebuilding the occupancy map for
  // each order. Later movers are planned against the earlier destinations.
  function refresh() {
    for (const i of cells) if (map[i] !== none) map[i] = 0;
    for (const who of formation) mark(map, who, who.destination);
  }
  for (const order of orders.slice(index)) {
    refresh();
    const id = order.actors[0];
    if (id === undefined || order.target === undefined) continue;
    const who = next(id);
    if (!who) continue;
    if (order === current && who.immobile && action.clearLine)
      displace(
        map,
        cells.filter((c) => intersects(who.point, target.point, c)),
        formation,
        who,
        target,
      );
    if (!eligible(who)) continue;
    if (order !== current && who.displaced) {
      moveAside(map, who);
      continue;
    }
    const focus = order === current ? target : byId(who.target ?? order.target);
    if (focus) {
      approach(map, formation, who, focus, current.actors.includes(id), reach === "outer");
      // A later order can move the same target. Keep the bend that
      // was selected when this fighter planned its own path.
      who.extension = focus.destination;
    }
  }
  for (const order of orders.slice(0, index)) {
    refresh();
    if (order.target === undefined) continue;
    for (const id of order.actors) {
      const who = next(id);
      if (!who || !eligible(who)) continue;
      const mark = map[who.reserved] ?? none;
      if (mark < occupied || mark === who.mark) who.destination = who.reserved;
      else moveAside(map, who);
      who.reserved = none;
      who.extension = byId(who.target ?? order.target)?.destination ?? none;
    }
  }
}

// Unit-cost search. Within a distance level the newest entry is taken first.
// Reversing the next level instead of the neighbour list preserves those ties.
function firstStep(start: number, goal: number, taken: number[]) {
  const seen = new Set(taken);
  seen.add(start);
  let fringe = [start];
  const first = new Map<number, number>();
  while (fringe.length) {
    const following: number[] = [];
    for (const here of fringe) {
      for (const next of around(here)) {
        if (seen.has(next)) continue;
        const step = first.get(here) ?? next;
        if (next === goal) return step;
        first.set(next, step);
        seen.add(next);
        following.push(next);
      }
    }
    fringe = following.reverse();
  }
}

function walk(formation: Member[], action: PlacementAction) {
  const { orders, index } = action;
  const moving = [...orders.slice(index), ...orders.slice(0, index)].map((order) =>
    formation.findIndex((m) => m.id === order.actors[0]),
  );
  const skipped = formation.map(() => new Set<number>());
  let positions = formation.map((m) => m.cell);
  let previous: number[] | undefined;
  for (;;) {
    let moved = false;
    for (const [turn, i] of moving.entries()) {
      const who = formation[i];
      if (!who || who.path.length >= 16) continue;
      const start = who.path.at(-1) ?? who.cell;
      if (start === who.destination) continue;
      const next = firstStep(
        start,
        who.destination,
        positions.filter((x) => x !== who.destination),
      );
      if (next === undefined) continue;
      const path = who.path;
      if (!path.length) path.push(start);
      path.push(next);
      positions[i] = next;
      const earlier = path.at(-3);
      if (earlier !== undefined && previous) {
        const shared = around(earlier).filter((c) => around(next).includes(c));
        // The exclusion uses action order, even when it differs from party order.
        if (shared.length && !previous.some((c, j) => j !== turn && shared.includes(c)))
          skipped[i]?.add(path.length - 2);
      }
      moved = true;
    }
    if (!moved) break;
    previous = positions;
    positions = positions.slice();
  }
  for (const [i, who] of formation.entries()) {
    who.path = who.path.filter((_, j) => !skipped[i]?.has(j));
    if (who.path.length >= 16) who.path = [];
  }
}

/** Plan one action from the ordered turn. Only the current action chooses
 * reach. The remaining orders decide who needs room and whose path goes first. */
export function planBattlePlacement(input: readonly PlacementMember[], action: PlacementAction) {
  const formation = input.map(member);
  const { orders, index } = action;
  const order = orders[index];
  if (!order) throw Error("Missing battle order");
  const actor = formation.find((m) => m.id === order.actors[0]);
  const target = formation.find((m) => m.id === order.target);
  for (const who of formation) {
    if (formation.some((m) => m.id === who.target && !m.absent)) continue;
    const turn = orders.findIndex((o) => o.actors.includes(who.id));
    const own = turn >= index ? orders[turn] : undefined;
    who.target = own?.redirected ?? own?.target;
    if (who.target === undefined) {
      let best = Infinity;
      for (const enemy of formation) {
        if (!!enemy.enemy === !!who.enemy || enemy.absent) continue;
        const d = distance(who.point, enemy.point);
        if (d < best) {
          best = d;
          who.target = enemy.id;
        }
      }
    }
  }
  if (actor && target && action.reach !== "stay") {
    destinations(formation, action, actor, target);
    walk(formation, action);
  }
  const framing = !action.skipReposition && (!action.scripted || !!actor?.path.length);
  const returning = target && valid(target.reserved) && target.id === orders[index - 1]?.actors[0];
  const overlap = actor && target && distance(actor.point, target.point) < (actor.width + target.width) >> 1;
  const snap =
    framing &&
    (index === 0 || !!returning || !!overlap || formation.some((m) => !m.left && m.path.length >= 5));
  const result = formation.map((who) => {
    let { cell, reserved, destination, path } = who;
    if (snap && !who.left) {
      if (who !== target) {
        if (who === actor && valid(reserved) && valid(destination)) cell = destination;
        else if (valid(reserved)) cell = reserved;
        else if (valid(destination)) cell = destination;
        if (who !== actor) reserved = none;
      }
      path = [];
      destination = none;
    } else if (framing && !who.left) {
      // The first step can already be underfoot. Keep the unshortened length
      // for the five-cell staging decision above.
      const origin = who.origin ?? who.cell;
      while (path[1] === origin) path.splice(1, 1);
      if (path.length <= 1) path = [];
    }
    const { extension } = who;
    return {
      id: who.id,
      cell,
      ...(valid(reserved) && { reserved }),
      ...(valid(destination) && { destination }),
      ...(path.length && { path, ...(valid(extension) && { extension }) }),
    };
  });
  return { cells: result, snap, delay: snap && action.scripted ? 500 : 0 };
}

export function enemyLineup(order: readonly number[], widths: readonly number[]) {
  const places = new Map<number, number>();
  let width = widths.reduce((sum, w) => sum + w, 0);
  const gaps = order.length - 1;
  const available = 0x4000 + gaps * 0x199 - width;
  const gap = gaps <= 0 ? 0 : available < 0 ? 0x199 : Math.min(0xb33, Math.trunc(available / gaps));
  width += gap * gaps;
  let x = -Math.trunc(width / 2);
  order.forEach((id, i) => {
    const half = (widths[i] ?? 0) >> 1;
    places.set(id, x + half);
    x += 2 * half + gap;
  });

  return { places, width };
}

// Idle fighters clear the attack lane. A bystander already in that lane
// must stay put instead of starting the sidestep animation.
export function canSidestep(from: number, to: number, cell: number, width: number, actorWidth: number) {
  return !intersects(
    { ...cellPosition(from), y: 0 },
    { ...cellPosition(to), y: 0 },
    cell,
    0x2000 + (actorWidth >> 1) + (width >> 1),
  );
}
