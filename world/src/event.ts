import { scriptFlag } from "./conditions.ts";
import type { Hero } from "./hero.ts";
import { records, required } from "./records.ts";
import { type Call, enter, instruction, integer, type Machine, numberOf, writeRef } from "./script.ts";
import { advanceActors, type Stage, type StageEffect, stage, stageCommand } from "./stage.ts";

export type EventContext = {
  animationLengths?: Record<number, number>;
  floor?: number;
  seed?: string;
  argument?: number;
  protagonist?: number;
  leader?: number;
  lighting?: number;
  wireless?: "host" | "guest";
};
export type EventState = Machine &
  Stage &
  EventContext & {
    entries: number[];
    message: number | null;
    closing: number;
    choice?: number;
    tick: number;
    flags00: number;
    flags04: number;
    mapHidden: boolean;
    changingZone: boolean;
    gesture?: number;
    soundHandles: boolean[];
    jingle?: number;
    saveVisibility: boolean;
    task?: number[];
  };
type Output =
  | StageEffect
  | { type: "wait"; ticks: number }
  | { type: "message"; id: number }
  | { type: "task"; kind: number; args: number[] };
export function startEvent(
  id: number,
  list: DataView,
  file: DataView,
  context: EventContext = {},
): EventState {
  const row = Array.from(records(list)).find((r) => r.op === 102 && r.args[5] === id);
  if (!row || file.getUint32(0, true) !== 0x324253) throw Error("Missing event");
  const state: EventState = {
    frames: [],
    globals: [],
    entries: [required(row.args[10]), required(row.args[9]), required(row.args[11])],
    ...stage(),
    ...context,
    flags00: 0,
    flags04: 0,
    mapHidden: false,
    changingZone: false,
    soundHandles: Array(16).fill(false),
    saveVisibility: false,
    message: null,
    closing: 0,
    tick: 0,
  };
  enter(file, state, required(state.entries.shift()));
  return state;
}

function random(s: EventState, min: number, max: number) {
  const width = max - min + 1;
  if (width <= 0) return min;
  const seed = BigInt.asUintN(64, BigInt(required(s.seed)) * 0x5d588b656c078965n + 0x269ec3n);
  s.seed = seed.toString();
  const fraction = Math.fround(Number(seed >> 32n) / 0xffffffff);
  return min + Math.min(width - 1, Math.trunc(Math.fround(width * fraction)));
}
function command(s: EventState, call: Call, hero?: Hero): Output | undefined {
  const { id, args } = call;
  const first = args[0]?.bits ?? 0;
  const n = (i: number) => required(args[i]).bits;
  const write = (index: number, v: number | boolean) =>
    writeRef(s, required(args[index]), integer(Number(v)));
  const flags = (mask: number, on: boolean) => {
    s.flags04 = on ? s.flags04 | mask : s.flags04 & ~mask;
  };
  switch (id) {
    case 3:
      s.mapHidden = !first;
      break;
    case 7:
      write(2, random(s, first, n(1)));
      return;
    case 8:
    case 9:
      s.changingZone = id === 8;
      return;
    case 400:
      s.message = first;
      return { type: "message", id: first };
    case 401:
      s.message = null;
      s.closing = 0;
      break;
    case 405:
      write(0, s.message !== null);
      return;
    case 512:
      flags(first, !!n(1));
      return;
    case 536:
      flags(first === 0 ? 8 : first === 1 ? 0x400 : 0, !n(1));
      return;
    case 537:
      write(0, required(s.protagonist));
      return;
    case 547:
    case 583:
      s.task = args.map(numberOf);
      return { type: "task", kind: id, args: s.task };
    case 558:
      write(0, required(s.choice));
      return;
    case 559:
      s.gesture = first & 255;
      return;
    case 560:
      write(0, s.wireless !== "guest");
      return;
    case 595:
      write(0, s.argument ?? 0);
      return;
    case 597:
      write(0, required(s.lighting));
      return;
    case 598:
      write(0, required(s.leader));
      return;
    case 600:
    case 602:
    case 603: {
      const h = required(hero);
      write(1, (id === 602 ? h.stepFlags : h.flags).has(id === 603 ? scriptFlag(first) : first));
      return;
    }
    // These five handlers return without reading any operands.
    case 706:
    case 707:
    case 708:
    case 709:
    case 724:
      return;
    case 712:
    case 728:
    case 732: {
      if (args.length > 1) {
        const handle = s.soundHandles.indexOf(false);
        if (handle < 0) throw Error("Event sound handles exhausted");
        s.soundHandles[handle] = true;
        write(1, handle);
      }
      break;
    }
    case 723:
    case 729:
      if (first >= 0 && first < 16) s.soundHandles[first] = false;
      break;
    case 720:
    case 737:
      s.jingle = first;
      break;
    case 801:
      write(0, !!s.wireless);
      return;
    case 825:
      write(0, required(hero).story.chapter >= 19);
      return;
    case 833:
      flags(0x800, !first);
      return;
    case 840:
      write(0, 2);
      return;
    case 841:
      s.flags00 = first ? s.flags00 | 0x4000 : s.flags00 & ~0x4000;
      return;
    case 844:
      s.saveVisibility = true;
      break;
    // Screen and lighting
    case 100:
    case 101:
    case 102:
    case 103:
    case 105:
    case 106:
    case 107:
    case 109:
    case 110:
    case 112:
    case 114:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
    case 122:
    // Models and camera
    case 201:
    case 223:
    case 238:
    case 300:
    case 302:
    case 303:
    case 304:
    case 305:
    case 306:
    case 310:
    case 311:
    case 317:
    case 321:
    case 322:
    case 324:
    case 325:
    case 326:
    case 327:
    case 328:
    // Window, environment and visibility
    case 409:
    case 410:
    case 411:
    case 413:
    case 414:
    case 417:
    case 418:
    case 420:
    case 421:
    case 509:
    case 531:
    case 532:
    case 541:
    case 542:
    case 545:
    case 546:
    case 548:
    case 549:
    case 550:
    case 552:
    case 554:
    case 561:
    case 570:
    case 571:
    case 572:
    case 574:
    case 575:
    case 576:
    case 577:
    case 578:
    case 580:
    case 588:
    case 589:
    // Sound and effects
    case 713:
    case 714:
    case 715:
    case 721:
    case 726:
    case 727:
    case 730:
    case 731:
    case 733:
    case 734:
    case 736:
    case 738:
    case 803:
    case 804:
    case 809:
    case 820:
    case 821:
    case 822:
    case 824:
    case 826:
    case 832:
    case 839:
      break;
    default:
      return stageCommand(s, call);
  }
  return { type: "presentation", command: call };
}
// One script update. Command arguments, PC and yield boundaries are also the comparison surface.
export function updateEvent(
  file: DataView,
  s: EventState,
  input: "tick" | "dismiss" | "resume",
  hero?: Hero,
) {
  if (s.task) {
    if (input !== "resume") throw Error("Event task pending");
    delete s.task;
  } else if (input === "resume") throw Error("No event task");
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
        if (s.entries.length && !s.flags) continue;
      }
      return { tick, pcs, calls, effects };
    }
    if (step === "wait") {
      effects.push({ type: "wait", ticks: 1 });
      return { tick, pcs, calls, effects };
    }
    if (step) {
      calls.push(step);
      const effect = command(s, step, hero);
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
