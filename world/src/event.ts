import type { Hero } from "./hero.ts";
import { records, required } from "./records.ts";
import {
  type Call,
  enter,
  type Frame,
  instruction,
  integer,
  type Machine,
  numberOf,
  type Value,
} from "./script.ts";

type Motion = { target: number[]; remaining: number; delta: number[] };
type Actor = { npc: number | null; position: number[]; rotation: number[]; move?: Motion; turn?: Motion };
export type EventState = Machine & {
  entries: number[];
  actors: Record<number, Actor>;
  message: number | null;
  closing: number;
  tick: number;
};

type Output =
  | { type: "wait"; ticks: number }
  | { type: "message"; id: number }
  | { type: "place" | "move" | "turn"; actor: number; target: number[]; duration: number }
  | { type: "stage"; actor: number; npc: number | null }
  | { type: "presentation"; command: Call };
export function startEvent(id: number, list: DataView, file: DataView): EventState {
  const row = Array.from(records(list)).find((r) => r.op === 102 && r.args[5] === id);
  if (!row || file.getUint32(0, true) !== 0x324253) throw Error("Missing event");
  const state: EventState = {
    frames: [],
    globals: [],
    entries: [required(row.args[10]), required(row.args[9]), required(row.args[11])],
    actors: {},
    message: null,
    closing: 0,
    tick: 0,
  };
  enter(file, state, required(state.entries.shift()));
  return state;
}
function fixed(v: Value) {
  return Math.trunc(numberOf(v) * 4096);
}
function command(s: EventState, f: Frame, call: Call): Output | undefined {
  const { id, args } = call;
  const first = args[0]?.bits ?? 0;
  switch (id) {
    case 566: {
      if (first !== 0 && first !== 5) throw Error("Unsupported actor");
      const npc = first === 5 ? required(args[1]).bits : null,
        actor = first === 5 ? required(args[2]).bits : required(args[1]).bits;
      s.actors[actor] = { npc, position: [0, 0, 0], rotation: [0, 0, 0] };
      return { type: "stage", actor, npc };
    }
    case 206:
    case 207:
    case 208:
    case 209: {
      const actor = s.actors[first];
      if (!actor) throw Error("Missing actor");
      const target = args.slice(1, 4).map(fixed),
        duration = args[4]?.bits ?? 0;
      if (id === 206) actor.position = target;
      if (id === 208) actor.rotation = target;
      if (id === 207 || id === 209) {
        if (duration <= 0) throw Error("Unsupported duration");
        const direction = id === 209 && args[5]?.bits ? -1 : 1;
        const origin = id === 207 ? actor.position : actor.rotation;
        const delta = target.map((v, i) => {
          let d = direction * (v - required(origin[i]));
          if (id === 209 && d < 0) d += 0x6487;
          return direction * 2 * Math.round(d / (2 * duration));
        });
        actor[id === 207 ? "move" : "turn"] = { target, remaining: duration, delta };
      }

      return { type: id === 206 ? "place" : id === 207 ? "move" : "turn", actor: first, target, duration };
    }
    case 400:
      s.message = first;
      return { type: "message", id: first };
    case 405:
      if (args[0]?.tag !== 3) throw Error("Expected message output");
      f.locals[first] = integer(Number(s.message !== null));
      return;
    case 595:
      // The solo field event has no incoming event-task argument.
      f.locals[first] = integer(0);
      return;
    case 101:
    case 120:
    case 121:
    case 210:
    case 300:
    case 303:
    case 310:
    case 321:
    case 532:
    case 545:
    case 546:
    case 570:
    case 571:
    case 727:
    case 731:
      return { type: "presentation", command: call };
    default:
      throw Error(`Unsupported event command ${id}`);
  }
}
function advanceActors(s: EventState) {
  for (const actor of Object.values(s.actors)) {
    // A sprite reads back its facing with the low byte cleared, even during a turn.
    if (actor.npc !== null) actor.rotation = [0, required(actor.rotation[1]) & ~255, 0];
    for (const kind of ["move", "turn"] as const) {
      const motion = actor[kind];
      if (!motion) continue;
      const key = kind === "move" ? "position" : "rotation";
      if (--motion.remaining === 0) {
        actor[key] = motion.target;
        delete actor[kind];
      } else {
        actor[key] = actor[key].map((n, i) => {
          const v = n + required(motion.delta[i]);
          if (kind === "move") return v;
          return v <= 0 ? v + 0x6487 : v > 0x6487 ? v - 0x6487 : v;
        });
      }
    }
  }
}

// One script update. Command arguments, PC and yield boundaries are also the comparison surface.
export function updateEvent(file: DataView, s: EventState, input: "tick" | "dismiss") {
  if (s.closing > 0) {
    s.closing = Math.max(0, s.closing - 2);
    if (!s.closing) s.message = null;
  }
  if (input === "dismiss") {
    if (s.message === null) throw Error("No open message");
    // Window dismissal starts a five-tick close. The event resumes every two ticks.
    if (s.closing) throw Error("Already closing");
    s.closing = 5;
  }
  if (!s.frames.length) throw Error("Event ended");
  if (s.tick) advanceActors(s);
  const pcs: number[] = [],
    calls: Call[] = [],
    effects: Output[] = [];
  const tick = s.tick++;
  for (let budget = 10000; budget > 0; budget--) {
    const f = required(s.frames.at(-1));
    pcs.push(f.pc);
    const step = instruction(file, s);
    if (step === "return") {
      if (s.entries.length) {
        enter(file, s, required(s.entries.shift()));
        // Loading and main can share an update. Cleanup starts on the next update.
        if (s.entries.length) continue;
      }
      return { tick, pcs, calls, effects };
    }
    if (step === "wait") {
      effects.push({ type: "wait", ticks: 1 });
      return { tick, pcs, calls, effects };
    }
    if (step) {
      calls.push(step);
      const effect = command(s, f, step);
      if (effect) effects.push(effect);
    }
  }
  throw Error("Event did not yield");
}

// Field collision resolves height after the scripted placement.
export function leaveEvent(hero: Hero, state: EventState) {
  if (state.frames.length || state.entries.length) throw Error("Event still running");
  const leader = Object.values(state.actors).find((actor) => actor.npc === null);
  if (!leader || !hero.position) throw Error("Missing leader");
  const nearest = Object.values(state.actors).find((actor) => actor.npc === hero.nearestNpcId);
  if (!nearest) throw Error("Nearest NPC outside this scene");
  hero.setNearestNpcXZ(required(nearest.position[0]), required(nearest.position[2]));
  hero.setPosition({
    ...hero.position,
    x: required(leader.position[0]),
    z: required(leader.position[2]),
    facing: required(leader.rotation[1]),
  });
}
