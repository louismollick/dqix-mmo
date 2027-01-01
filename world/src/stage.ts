import type { Point } from "@dqix/rom/contact";
import { blendTicks } from "@dqix/wire/scene-actor";
import { follow, type Path } from "./motion.ts";
import { records, required } from "./records.ts";
import { type Call, discarded, float, integer, type Machine, numberOf, writeRef } from "./script.ts";

type Channel = "position" | "rotation" | "scale" | "alpha" | "radius";
type Motion = {
  target: number[];
  remaining: number;
  reverse: boolean;
  delta?: number[];
  path?: Path;
  grounded?: true;
};
export type Participant = { kind: number; object: number; npc: number | null };
type Binding = Participant & { sprite?: number };
type Actor = Binding &
  Record<Channel, number[]> & {
    queues: Partial<Record<Channel, Motion[]>>;
    // A clip may exist on just one of the actors using the same script name.
    // null means a confirmed miss, undefined means timing is unknown.
    animations: (Call & { ticks?: number | null })[];
    playing?: number;
    started?: boolean;
    delay?: number;
    path?: Path;
    weapon?: boolean;
    residentNpc?: number;
    attached?: number;
    parent?: { object: number; joint: number | null };
  };
export type Stage = {
  // Setup assigns participants before the runtime binds objects to motion tracks.
  cast: Record<number, Participant>;
  nextObject: number;
  actors: Record<number, Actor>;
  // Native tracks exist before binding. Only bound actors advance or appear in the scene.
  unbound?: Record<number, Actor>;
  slots: Record<number, Binding>;
  models: Record<number, number>;
  archives: Record<number, number[]>;
  loads: number[];
  pending: boolean;
  flags: number;
  setup: Call[];
  sprites: Record<number, number>;
  animationLengths?: Record<number, number>;
  leader?: number;
  partyChoice?: number;
  companion?: { object: number; kind: number };
};
export function stage(): Stage {
  return {
    sprites: {},
    cast: {},
    nextObject: 160,
    actors: {},
    slots: {},
    models: {},
    archives: {},
    loads: [],
    pending: false,
    flags: 0,
    setup: [],
  };
}
function actor(p: Participant): Actor {
  return {
    ...p,
    position: [0, 0, 0],
    rotation: [0, 0, 0],
    scale: [4096, 4096, 4096],
    alpha: [31],
    radius: [4096],
    queues: {},
    animations: [],
  };
}
// fix32_Atan2 looks up a rounded fixed-point angle after quantizing the slope.
export function facing(x: number, z: number) {
  const a = Math.abs(x),
    b = Math.abs(z);
  if (!a && !b) return 0;
  const slope = Math.round((4096 * Math.min(a, b)) / Math.max(a, b)) >> 5;
  let angle = Math.round(Math.atan(slope / 128) * 4096);
  if (a > b) angle = 6434 - angle;
  if (z < 0) angle = 12868 - angle;
  return x < 0 && angle ? 0x6488 - angle : angle;
}
function object(index: number) {
  return index < 0 ? 159 - index : index;
}
function move(a: Actor, key: Channel, target: number[], remaining: number, reverse = false) {
  a.queues[key] ??= [];
  const queue = a.queues[key];
  if (a.kind !== -1 && !remaining && !queue.length && key !== "position" && key !== "rotation")
    a[key] = target;
  else queue.push({ target, remaining, reverse });
}
export type GroundHeight = (p: Point) => number;
function advance(a: Actor, key: Channel, height?: GroundHeight) {
  const queue = a.queues[key];
  if (!queue) return;
  while (queue.length) {
    const m = required(queue[0]);
    if (m.path) {
      const current = follow(m.path, a.position);
      if (!current) {
        queue.shift();
        continue;
      }
      const dx = required(current[0]) - required(a.position[0]),
        dz = required(current[2]) - required(a.position[2]);
      if (dx || dz) a.rotation[1] = facing(dx, dz) || 0x6487;
      a.position = current;
      break;
    }
    if (m.remaining <= 0) {
      if (m.grounded) m.target[1] = required(a.position[1]);
      a[key] = m.target;
      queue.shift();
      continue;
    }
    const initial = !m.delta;
    const direction = m.reverse ? -1 : 1;
    m.delta ??= m.target.map((v, i) => {
      let d = direction * (v - required(a[key][i]));
      if (key === "rotation" && d < 0) d += 0x6487;
      return (direction * 2 * Math.round(d / (2 * m.remaining))) | 0;
    });
    // 021592bc and 021594cc calculate the step on the first update.
    // The following updates move, then start the next queued command at the endpoint.
    const transform = key === "position" || key === "rotation";
    if (initial && transform) break;
    if (--m.remaining === 0) {
      if (m.grounded) m.target[1] = required(a.position[1]);
      a[key] = m.target;
      queue.shift();
      if (transform) continue;
    } else {
      a[key] = a[key].map((n, i) => {
        const v = n + required(m.delta?.[i]);
        if (key !== "rotation") return v;
        return v <= 0 ? v + 0x6487 : v > 0x6487 ? v - 0x6487 : v;
      });
      // 021592bc samples the terrain only between the start and end frames.
      if (m.grounded) {
        const [x, y, z] = a.position;
        a.position[1] = required(height)({ x: required(x), y: required(y), z: required(z) });
      }
    }
    break;
  }
}
// A named BCFG clip can cover only part of the underlying animation. The
// initial pose is held for one update, then Object3D advances in fixed point.
export function animationTicks(file: DataView, name: string, milliseconds: number) {
  const delta = Math.trunc(Math.fround(Math.min(50, milliseconds) / 17) * 4096);
  for (const { op, args } of records(file)) {
    if (op !== 102) continue;
    let at = file.getUint32(4, true) + required(args[0]);
    let key = "";
    while (file.getUint8(at)) key += String.fromCharCode(file.getUint8(at++));
    if (key !== name) continue;
    const fixed = (i: number) => Math.trunc(4096 * numberOf({ tag: 1, bits: required(args[i]) }));
    const stride = Math.round((fixed(3) * delta) / 4096);
    if (stride <= 0) throw Error("Invalid animation step");
    return Math.max(1, Math.ceil((fixed(2) - fixed(1)) / stride));
  }
  throw Error("Missing animation clip");
}
export function animate(s: Stage, a: Pick<Actor, "animations" | "playing" | "started" | "delay">) {
  // The queued setter reads HasAnimationStopped before Object3D advances
  // this frame. Keep the final pose for one draw, without extending rule waits.
  let finishing = a.playing === 1;
  if (a.playing !== undefined && a.playing > 0) a.playing--;
  while (a.animations.length) {
    const { id, args, ticks } = required(a.animations[0]);
    if (id === 218) {
      a.delay ??= required(args[1]).bits;
      if (a.delay > 0) {
        a.delay--;
        return;
      }
      delete a.delay;
    } else if (id === 222) {
      a.playing = 0;
      finishing = false;
    } else if (a.started !== undefined) delete a.started;
    else {
      if (id === 213 || id === 224) {
        if (a.playing === -1) throw Error(`Event command ${id} requires animation timing`);
        if (a.playing || (id === 224 && finishing)) return;
      }
      if (id !== 213) {
        // The setter still takes one update on a miss, but neither restarts
        // the current motion nor publishes a new pose.
        if (ticks === null) {
          a.started = false;
          return;
        }
        const frames = ticks ?? s.animationLengths?.[required(args[1]).bits];
        // The native queues a speed but the model setter receives only the name and flags.
        const flags = args[2]?.bits ?? 0;
        const duration = frames === undefined ? -1 : frames + (flags & 16 ? blendTicks : 0);
        a.playing = flags & 1 ? duration : -2;
        a.started = true;
        return;
      }
    }
    a.animations.shift();
  }
}
export function advanceActors(s: Stage, height?: GroundHeight) {
  s.pending = false;
  for (const a of Object.values(s.actors)) {
    animate(s, a);
    // Sprites read back their facing with the low byte cleared, even during a turn.
    if (a.npc !== null) a.rotation = [0, required(a.rotation[1]) & ~255, 0];
    for (const key of ["position", "rotation", "scale", "alpha", "radius"] as const) advance(a, key, height);
  }
}
export type StageEffect =
  | { type: "removeNpc"; id: number }
  | { type: "place" | "move" | "turn"; actor: number; target: number[]; duration: number }
  | { type: "stage"; actor: number; npc: number | null }
  | { type: "presentation"; command: Call };
export function stageCommand(s: Stage & Machine, call: Call, party?: Uint8Array): StageEffect | undefined {
  const { id, args } = call;
  const n = (i: number) => required(args[i]).bits;
  const first = args[0]?.bits ?? 0;
  function checkIndex(index: number) {
    if (!Number.isInteger(index) || index < 0 || index >= 24) throw RangeError("Invalid actor index");
  }
  function releaseSprite(index: number) {
    delete s.sprites[index];
    for (const [key, slot] of Object.entries(s.slots)) {
      if (slot.npc !== index || slot.sprite === undefined) continue;
      delete slot.sprite;
      delete s.unbound?.[Number(key)]?.attached;
    }
    for (const actor of Object.values(s.actors)) {
      if (actor.npc !== index || actor.sprite === undefined) continue;
      delete actor.sprite;
      delete actor.attached;
    }
  }
  let pending = false;
  function track() {
    checkIndex(first);
    const bound = s.actors[first];
    if (bound) return bound;
    pending = true;
    s.unbound ??= {};
    s.unbound[first] ??= actor({ kind: -1, object: -1, npc: null });
    return s.unbound[first];
  }
  const point = () => args.slice(1, 4).map((v) => (numberOf(v) * 4096) | 0);
  switch (id) {
    case 200:
    case 233:
      s.models[object(n(1))] = first;
      break;
    case 202: {
      const kind = n(2),
        index = object(n(1));
      // Capture the current allocation. A later 521 can reuse this NPC
      // number without changing existing residents or motion tracks.
      const npc = kind === 2 || kind === 6 ? index : null;
      const slot: Binding = { kind, object: index, npc };
      if (npc !== null && s.sprites[npc] !== undefined) slot.sprite = s.sprites[npc];
      // A link made before 205 belongs to the old slot.
      delete s.unbound?.[first]?.attached;
      s.slots[first] = slot;
      break;
    }
    case 203:
      checkIndex(first);
      delete s.actors[first];
      delete s.unbound?.[first];
      break;
    case 205: {
      // 0215bf94 changes the object index without resetting the queue.
      const a = track();
      const index = n(1);
      const slot = required(s.slots[index]);
      if (pending ? first !== index : a.npc !== slot.npc || a.kind !== slot.kind || a.sprite !== slot.sprite)
        delete a.attached;
      delete a.sprite;
      s.actors[first] = Object.assign(a, slot);
      delete s.unbound?.[first];
      pending = false;
      break;
    }
    case 204: {
      const a = track();

      writeRef(
        s,
        required(args[1]),
        integer(Number(!!a.animations.length || Object.values(a.queues).some((q) => q.length))),
      );
      return;
    }
    case 206:
    case 207:
    case 208:
    case 209: {
      if (first < 0 || first >= 24) return;
      const target = point(),
        duration = args[4]?.bits ?? 0;
      move(track(), id < 208 ? "position" : "rotation", target, duration, id === 209 && !!args[5]?.bits);
      if (pending) return;
      return { type: id === 206 ? "place" : id === 207 ? "move" : "turn", actor: first, target, duration };
    }
    case 214:
      track().path = { points: [], duration: 0 };
      break;
    case 215:
      required(track().path).duration = n(1);
      break;
    case 216: {
      const path = required(track().path);
      if (path.points.length < 16) path.points.push(point());
      break;
    }
    case 217: {
      const a = track(),
        path = required(a.path);
      a.queues.position ??= [];
      a.queues.position.push({
        target: required(path.points.at(-1)),
        remaining: 0,
        reverse: false,
        path: structuredClone(path),
      });
      break;
    }
    case 228: {
      const dest = object(n(1)),
        src = object(first);
      s.models[dest] = s.models[src] ?? src;
      if (s.archives[src]) s.archives[dest] = required(s.archives[src]).slice();
      break;
    }
    case 232: {
      const a = track();
      const x = (numberOf(required(args[1])) * 4096) | 0,
        z = (numberOf(required(args[2])) * 4096) | 0;
      a.queues.position ??= [];
      a.queues.position.push({ target: [x, 0xa000, z], remaining: n(3), reverse: false, grounded: true });
      break;
    }
    case 234: {
      const a = track();
      if (a.playing === -1) throw Error("Event command 234 requires animation timing");
      writeRef(s, required(args[1]), integer(Number(![0, 1, 4, 5, 6].includes(a.kind) || !!a.playing)));
      return;
    }
    case 239:
    case 240: {
      // 566 binds directly to the event slots that 202 can later replace.
      // 0215d08c links the NPC to the object without changing either track.
      const sprite = s.slots[n(0)] ?? s.actors[first];
      const target = id === 239 ? n(1) : undefined;
      if (!sprite || (sprite.npc === null && sprite.kind !== 3)) return;
      if (target === undefined) delete track().attached;
      else {
        const model = s.slots[target] ?? s.actors[target];
        if (!model) return;
        track().attached = model.object;
      }
      break;
    }
    case 521: {
      let slot = 0;
      while (slot < 32 && s.sprites[slot] !== undefined) slot++;
      if (slot === 32) throw Error("Event command 521 exhausted sprites");
      s.sprites[slot] = first;
      writeRef(s, required(args[1]), integer(slot));
      break;
    }
    case 522:
      releaseSprite(first);
      break;
    case 551:
      s.models[object(first)] = object(first);
      break;
    case 556:
      track().weapon = !!n(1);
      break;
    case 573: {
      // 02161754 removes the NPC bound to the script slot. Setup residents
      // use their field ID, separate from the numbered sprite allocations.
      const slot = s.slots[first];
      const actor = s.actors[first];
      const npc = actor?.residentNpc ?? (actor?.kind === 5 ? actor.npc : null);
      if (!slot && npc !== null) {
        delete s.actors[first];
        return { type: "removeNpc", id: npc };
      }
      if (slot?.kind !== 2 && slot?.kind !== 6) return;
      if (slot.sprite !== undefined) releaseSprite(slot.object);
      delete s.slots[first];
      delete s.actors[first];
      break;
    }
    case 210:
    case 213:
    case 218:
    case 222:
    case 224:
      track().animations.push(call);
      break;
    case 211:
      move(track(), "scale", point(), args[4]?.bits ?? 0);
      break;
    case 212: {
      const index = object(first);
      delete s.models[index];
      delete s.archives[index];
      for (const [key, p] of Object.entries(s.slots))
        if (p.kind === 1 && p.object === index) delete s.slots[Number(key)];
      for (const [key, p] of Object.entries(s.actors))
        if (p.kind === 1 && p.object === index) delete s.actors[Number(key)];
      break;
    }
    case 221: {
      const a = track(),
        other = required(s.actors[n(1)]);
      const angle = facing(
        required(other.position[0]) - required(a.position[0]),
        required(other.position[2]) - required(a.position[2]),
      );
      const target = a.rotation.slice();
      target[1] = angle;
      const diff = required(a.rotation[1]) - angle;
      move(
        a,
        "rotation",
        target,
        Math.trunc(numberOf(required(args[2]))),
        args.length >= 4 ? !!n(3) : Math.abs(diff) > 12868 ? diff < 0 : diff >= 0,
      );
      break;
    }
    case 219:
    case 220:
      move(track(), "alpha", [n(1)], id === 219 ? 0 : (args[2]?.bits ?? discarded(s, 3)));
      break;
    case 226:
    case 227:
      move(track(), "radius", [Math.trunc(numberOf(required(args[1])) * 4096)], id === 226 ? 0 : n(2));
      break;
    case 229: {
      const index = object(n(1));
      s.archives[index] ??= [];
      s.archives[index].push(first);
      break;
    }
    case 230:
      delete s.archives[object(first)];
      break;
    case 235: {
      const parent = s.slots[n(1)] ?? s.cast[n(1)];
      if (!(s.slots[first] ?? s.cast[first]) || !parent) return;
      track().parent = { object: parent.object, joint: args[2]?.bits ?? null };
      break;
    }
    case 236:
      // Cleanup scripts can detach a model they already destroyed.
      if (!s.slots[first] && !s.cast[first]) return;
      delete track().parent;
      break;
    case 567: {
      const index = s.cast[n(1)]?.object ?? n(1);
      s.archives[index] ??= [];
      s.archives[index].push(first);
      s.setup.push(call);
      break;
    }
    case 502:
    case 503:
    case 569:
    case 587:
      s.setup.push(call);
      break;
    case 506:
    case 845: {
      if (id === 506) s.loads = [];
      const files = args.slice(0, Math.max(0, args.length - s.loads.length)).map((v) => v.bits);
      s.loads.push(...files);
      s.pending = files.length > 0 || s.pending;
      break;
    }
    case 507:
      writeRef(s, required(args[0]), integer(Number(s.pending)));
      return;
    case 508:
      s.loads = [];
      s.pending = false;
      break;
    case 543:
    case 544: {
      const vector = id === 543 ? track().position : track().rotation;
      for (const [i, ref] of args.slice(1).entries()) writeRef(s, ref, float(required(vector[i]) / 4096));
      return;
    }
    case 566: {
      const index = n(first >= 2 && first <= 7 ? 2 : 1);
      checkIndex(index);
      const npc = first === 5 ? n(1) : null;
      if (s.nextObject > 191) return;
      let object = 0;
      if (first === 1) object = required(s.leader);
      else if (first === 9) {
        const chosen = s.partyChoice;
        object = chosen !== undefined && party?.includes(chosen) ? chosen : required(s.leader);
      } else if (first === 10) {
        if (!s.companion) return;
        object = s.companion.object;
      } else if (first >= 11 && first <= 13) {
        object = 14 - first;
        if (!required(party).includes(object)) return;
      } else if ([2, 4, 6, 7, 8].includes(first)) object = s.nextObject++;
      else if (first !== 0 && first !== 3 && first !== 5)
        throw Error(`Event command 566 actor kind ${first}`);
      if (first === 2) s.models[object] = n(1);
      const member = { kind: first, object, npc };
      s.cast[index] ??= member;
      // BindEventActor (0215ab54) resets even a previously queued track.
      delete s.unbound?.[index];
      s.actors[index] = actor(member);
      if (first === 4) s.actors[index].residentNpc = n(1);
      s.setup.push(call);
      return { type: "stage", actor: index, npc };
    }
    case 568:
      for (const v of args) s.flags |= v.bits;
      break;
    default:
      throw Error(`Unsupported event command ${id}`);
  }
  if (!pending) return { type: "presentation", command: call };
}
