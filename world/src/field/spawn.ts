import { add, atan2, div, mul, normalize, type Point, Q, scale, sub } from "@dqix/rom/contact";
import type { Rom } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { commands } from "./archive.ts";
import { type encounterGroups, pickGroup, pickMonster } from "./encounters.ts";
import { draw, type LootRandom } from "./loot.ts";
import { rotate } from "./map.ts";

export type Node = { id: number; area: number; point: Point; links: number[]; flags: number };
export function readPaths(rom: Rom) {
  const paths = namedArchive(rom.file("data/pack_lv5/path.gp2"));
  return (map: string) => {
    const bytes = paths(`${map.slice(0, 3)}P${map.length < 6 ? "00" : map.slice(4)}.bin`);
    return bytes ? unfold(bytes)[0]?.()[0] : undefined;
  };
}
export function graph(bytes?: Uint8Array) {
  const nodes: Node[] = [],
    byId = new Map<number, Node>();
  if (bytes)
    for (const r of commands(bytes)) {
      if (r.op === 100) {
        const fixed = (i: number) => r.fixed(i) & ~4095;
        const node: Node = {
          id: r.number(0),
          area: r.number(1),
          point: { x: fixed(2), y: fixed(3), z: fixed(4) },
          flags: 0,
          links: [],
        };
        nodes.push(node);
        byId.set(node.id, node);
      } else if (r.op === 101) {
        const a = byId.get(r.number(0)),
          b = byId.get(r.number(1));
        if (!a || !b || a === b) continue;
        a.links.push(b.id);
        b.links.push(a.id);
      } else if (r.op < 104 || r.op > 107) throw Error(`Unknown node command ${r.op}`);
    }
  return { nodes, byId };
}
type Graph = ReturnType<typeof graph>;
const distance = (a: Point, b: Point) => Math.round(Math.hypot(a.x - b.x, a.y - b.y, a.z - b.z));
const dot = (a: Point, b: Point) => Math.round((a.x * b.x + a.y * b.y + a.z * b.z) / Q);
const direction = (a: Point, b: Point) => normalize(a.x - b.x, a.y - b.y, a.z - b.z);
export function nearest(graph: Graph, point: Point) {
  let best = Infinity,
    index = 0;
  for (const [i, n] of graph.nodes.entries()) {
    const d = distance(n.point, point);
    if (d < best) {
      best = d;
      index = i;
    }
  }
  return index;
}
// Once walking, the Hero tracks the nearest node in whole map units
// along the three axes. Initial placement instead uses Euclidean distance.
export function trackNode(graph: Graph, point: Point) {
  const x = point.x >> 12,
    y = point.y >> 12,
    z = point.z >> 12;
  let best = Infinity,
    index = 0;
  for (const [i, n] of graph.nodes.entries()) {
    const d =
      Math.abs((n.point.x >> 12) - x) + Math.abs((n.point.y >> 12) - y) + Math.abs((n.point.z >> 12) - z);
    if (d < best) {
      best = d;
      index = i;
    }
  }
  return index;
}
function segment(start: Point, end: Point, at: Point) {
  const length = distance(start, end),
    d = distance(start, at);
  if (!length || !d) return { point: at, d };
  const along = scale(sub(end, start), div(Q, length));
  const cosine = dot(along, scale(sub(at, start), div(Q, d)));
  if (cosine <= 0) return { point: start, d };
  const projection = mul(d, cosine);
  const point = projection > length ? end : add(start, scale(along, projection));
  return { point, d: distance(point, at) };
}
// Distant nodes spawn on the link approaching the Hero. Keep each rounding
// step: even a one-unit difference can move the spawn into a crowded box.
function position(current: Node, next: Node, hero: Point) {
  if (current === next || distance(next.point, hero) <= 10 * Q) return next.point;
  const { point, d } = segment(next.point, current.point, hero);
  if (!d) return next.point;
  if (d >= 10 * Q) return;
  const max = 10 * Math.round(Math.sqrt((Q - div(mul(d, d), 100 * Q)) * Q));
  if (max <= 5 * Q) return next.point;
  return add(point, scale(direction(next.point, point), Math.min(distance(next.point, point), max)));
}
export type SpawnState = {
  spawnMs: number;
  random: LootRandom;
};
type Visible = { point: Point; node: number };
export type Spawn = {
  monster: number;
  group: number;
  scale: number;
  point: Point;
  yaw: number;
  node: number;
};
export function spawn(
  state: SpawnState,
  ms: number,
  graph: Graph,
  groups: ReturnType<typeof encounterGroups>,
  night: boolean,
  leader: Point & { yaw: number },
  index: number,
  party: Point[],
  visible: Visible[],
  free: boolean,
  visitors: (Point & { yaw: number; node: number })[] = [],
): Spawn | undefined {
  state.spawnMs += ms;
  if (!free || state.spawnMs < 1000) return;
  // The host tries each linked leader once, preferring the least crowded.
  // Even an attempt blocked by the group timer can consume a draw.
  function population(at: Point) {
    let count = 0;
    for (const body of visible) {
      const { x, y, z } = sub(body.point, at);
      if (Math.abs(x) <= 15 * Q && Math.abs(z) <= 15 * Q && y >= -Q / 2 && y <= 1.5 * Q) count++;
    }
    return count;
  }
  if (!visitors.length) return population(leader) < 3 ? attempt(leader, index) : undefined;
  const targets = [{ ...leader, node: index }, ...visitors].map((target) => ({
    target,
    count: population(target),
  }));
  for (const { target, count } of targets.sort((a, b) => a.count - b.count)) {
    if (count >= 3) break;
    const result = attempt(target, target.node);
    if (result) return result;
  }
  function attempt(leader: Point & { yaw: number }, index: number) {
    const current = graph.nodes[index] ?? graph.nodes[nearest(graph, leader)];
    if (!current?.links.length) return;
    const candidates = current.links.slice();
    if (distance(current.point, leader) > 5 * Q && !candidates.includes(current.id))
      candidates.push(current.id);
    const options = candidates.filter((id) => !visible.some((body) => body.node === id));
    const facing = rotate({ x: 0, y: 0, z: Q }, leader.yaw);
    let best = 0,
      chosen: Node | undefined;
    for (const id of options) {
      const node = graph.byId.get(id);
      if (!node) continue;
      const alignment = dot(facing, direction(node.point, leader));
      if (alignment > best) {
        best = alignment;
        chosen = node;
      }
    }
    if (!chosen && options.length)
      chosen = graph.byId.get(options[draw(state.random) % options.length] ?? -1);
    if (!chosen) return;
    const point = position(current, chosen, leader);
    if (!point || party.some((p) => distance(point, p) < 0x3800)) return;
    for (const body of visible) {
      const { x, y, z } = sub(body.point, point);
      if (Math.abs(x) <= 3 * Q && Math.abs(y) <= 5 * Q && Math.abs(z) <= 3 * Q) return;
    }
    if (chosen.flags & 2) return;
    const group = pickGroup(groups, chosen.area, night, state.random);
    if (!group || state.spawnMs < 1000 * (7 - ((group.settings >>> 21) & 15))) return;
    const monster = pickMonster(group, state.random);
    if (!monster) return;
    state.spawnMs = 0;
    const face = direction(leader, point);
    return {
      monster: monster.id,
      group: group.id,
      scale: monster.scale,
      point: { ...point },
      yaw: atan2(face.x, face.z),
      node: chosen.id,
    };
  }
}
