import { mul, type Point, Q } from "@dqix/rom/contact";
import type { Rom } from "@dqix/rom/rom";
import { scriptFlag } from "../conditions.ts";
import type { Hero } from "../hero.ts";
import { archive, type Command, commands } from "./archive.ts";
import { rotate } from "./map.ts";

export function peopleFiles(rom: Rom, map: string) {
  // 021a2c14 takes the district from the map table, whose prefixes are
  // uppercase even when the map asset on disk uses a different spelling.
  const district = map.slice(0, 3).toUpperCase();
  const path = `data/scenario/${district.startsWith("F") ? "F" : district}.npc`;
  return rom.paths.has(path) ? archive(rom, path) : [];
}
export function readPeople(rom: Rom, map: string) {
  return peopleFiles(rom, map)
    .filter((f) => f.name.endsWith("place.bin"))
    .flatMap((f) => {
      // The script runner reuses its parameter array. A few short placement
      // and patrol rows read an omitted coordinate or angle from the previous row.
      const params: number[] = [];
      return Array.from(commands(f.read()), (r) => {
        for (const [i, v] of r.args.entries()) params[i] = typeof v === "number" ? v : 0;
        const count = r.args.length;
        const required = r.op === 5 ? 13 : r.op === 6 ? 6 : r.op === 8 ? 3 : 0;
        for (let i = count; i < required; i++) r.args.push(params[i] ?? 0);
        return { ...r, count };
      });
    });
}
export type Placement = {
  npc: number;
  order: number;
  point: Point;
  yaw: number;
  animation: number;
  quest: number;
  flags: number;
  speed: number;
  angleOffset: number;
  direction: number;
  movement: number;
  bounds: number[];
  path: Point[];
  trigger: number[][];
  color: number;
  look: Point | null;
  offset: number[];
  model: string[];
  mode: number;
  range: number;
  option: number;
};
const progress = (chapter: number, step: number, sub: number) => chapter * 1000 + step * 10 + sub;
function qualifies(h: Hero, id: number, condition: number) {
  const q = h.quest(id);
  switch (condition) {
    case -1:
      return q.stage === 0;
    case 0:
      return q.stage === 2;
    case 1:
      return q.cancelled;
    case 2:
      return q.stage === 3;
    case 3:
      return q.stage === 1;
    case 4:
      return q.unlocked && q.stage === 0;
    default:
      return true;
  }
}
function modify(p: Placement, r: Command) {
  const { number: n, fixed: f } = r;
  switch (r.op) {
    case 6:
      p.trigger.push([f(1), f(2), f(3), f(4), Math.trunc(n(5))]);
      break;
    case 7:
      p.movement = 7;
      p.bounds = [f(1), f(2), f(3), f(4)];
      break;
    case 8: {
      p.movement = 8;
      p.direction = f(1);
      const dir = rotate({ x: 0, y: 0, z: Q }, f(1)),
        radius = f(2);
      const dx = Math.abs(mul(dir.x, radius)),
        dz = Math.abs(mul(dir.z, radius));
      p.bounds = [p.point.x + dx, p.point.z + dz, p.point.x - dx, p.point.z - dz];
      break;
    }
    case 9:
    case 10:
      p.movement = r.op;
      for (let i = 1; i < r.args.length; i += 3) p.path.push(r.point(i));
      break;
    case 11:
      for (let i = 1; i < r.args.length; i++) p.flags |= n(i);
      break;
    case 12:
      p.option = n(1);
      break;
    case 13:
      p.speed = f(1);
      break;
    case 15:
      p.flags |= 0x800;
      p.angleOffset = f(1);
      break;
    case 16:
      p.flags |= 0x2000;
      p.look = r.point(1);
      break;
    case 18:
      p.mode = n(1) & 7;
      if (r.args.length > 2) p.range = f(2);
      break;
    case 19:
      p.model = [1, 2].map((i) => (r.args[i] == null ? "" : r.text(i)));
      break;
    case 20:
      p.offset = [f(2), 0, f(3), f(1)];
      break;
    case 22:
      p.color = n(1) | (n(2) << 5) | (n(3) << 10);
      break;
    default:
      throw Error(`Unknown NPC command ${r.op}`);
  }
}

// Scripts for the entire district run in file order. A matching placement in
// another room can remove an earlier local one. Higher priority replacements
// keep the old list position, and modifiers belong only to their own row.
export function placements(hero: Hero, rows: ReturnType<typeof readPeople>, zone: number, night: boolean) {
  const { chapter, step, subStep } = hero.story,
    now = progress(chapter, step, subStep);
  const people = new Map<number, { rank: number; start: number; person: Placement }>();
  let order = 0,
    last = -1,
    previous = -1,
    previousStory = -1;
  for (const r of rows) {
    const { op, number: n, args } = r;
    let at = 0,
      rank = 5,
      start = 0,
      quest = -1;
    if (op === 4 || op === 5) {
      order++;
      start = progress(n(0), n(1), n(2));
      if (op === 4) {
        if (n(0) !== chapter || n(1) !== step || n(2) !== subStep) continue;
        at = 4;
      } else {
        if (now < start || now > progress(n(3), n(4), n(5))) continue;
        at = 7;
      }
      rank = op === 5 && n(4) ? 4 : n(1) ? 3 : 5;
    } else if (op === 14 || op === 21) {
      order++;
      at = op === 14 ? 3 : 9;
      quest = n(0);
      const id = n(at + 1);
      if (last !== id) {
        last = id;
        previous = previousStory = -1;
      }
      if (op === 14 && previousStory > 0) continue;
      const prior = op === 14 ? previous : previousStory;
      if (prior > quest && hero.questStage(prior) === 3 && hero.questStage(quest) === 3) continue;
      if (!qualifies(hero, quest, n(1))) continue;
      if (op === 21) {
        start = progress(n(2), n(3), n(4));
        if (now < start || now > progress(n(5), n(6), n(7))) continue;
      }
      rank = op === 14 ? 2 : 1;
    } else if (op === 17) {
      if (args.length < 9) continue;
      order++;
      at = args.length - (args.length % 2 ? 7 : 8) + 1;
      let matches = true;
      for (let i = 0; i < at - 1; i += 2) {
        const flag = n(i),
          type = flag >>> 16,
          index = flag & 65535;
        if (
          (type !== 1 && type !== 2) ||
          hero.flags.has(type === 1 ? index : scriptFlag(index)) !== !!n(i + 1)
        ) {
          matches = false;
          break;
        }
      }
      if (!matches) continue;
      rank = 0;
    } else if (op === 3) order++;
    else {
      const p = people.get(n(0))?.person;
      if (p?.order === order) modify(p, r);
      continue;
    }
    if (at && n(at - 1) === Number(!night)) continue;
    const npc = n(at + 1);
    if (n(at) !== zone) {
      if (op !== 3) people.delete(npc);
      continue;
    }
    if (op === 14) previous = quest;
    if (op === 21) previousStory = quest;
    if (r.count <= at + 2) {
      people.delete(npc);
      continue;
    }
    const prior = people.get(npc);
    if (
      prior &&
      (rank > prior.rank || (rank === prior.rank && (!(rank === 1 || rank === 4) || start >= prior.start)))
    )
      continue;
    const person: Placement = {
      npc,
      order,
      point: r.point(at + 2),
      yaw: r.fixed(at + 5),
      animation: args.length > at + 6 ? n(at + 6) : 0,
      quest,
      flags: 0,
      speed: 122,
      angleOffset: 0,
      direction: 0,
      movement: 0,
      bounds: [0, 0, 0, 0],
      path: [],
      trigger: [],
      color: 0,
      look: null,
      offset: [],
      model: [],
      mode: 0,
      range: 0,
      option: 0,
    };
    people.set(npc, { rank, start, person });
  }
  return Array.from(people.values(), (v) => v.person).reverse();
}

export function residents(rom: Rom, map: string) {
  return peopleFiles(rom, map)
    .filter((f) => f.name.endsWith("npc.bin"))
    .flatMap((file) =>
      Array.from(commands(file.read()), (r) => ({
        npc: r.number(0),
        type: r.number(1),
        resource: r.args[3] === null ? "" : r.text(3),
        option: r.number(4),
      })),
    )
    .reverse();
}

export function roster(people: Placement[], locals: ReturnType<typeof residents>, zone: number) {
  const byId = new Map(people.map((p) => [p.npc, p]));
  return locals.flatMap((d) => {
    if (zone >= 0xc3b5 && zone <= 0xc55b && d.npc >= 1 && d.npc <= 63) return [];
    const placement = byId.get(d.npc);
    return placement ? [{ ...d, placement }] : [];
  });
}
