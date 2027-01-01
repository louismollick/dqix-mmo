import type { Point } from "@dqix/rom/contact";
import { scriptFlag } from "./conditions.ts";
import { type Cue, cue } from "./cue.ts";
import type { Trip } from "./field/trip.ts";
import type { Hero } from "./hero.ts";
import { records, required } from "./records.ts";
import {
  type Call,
  enter,
  float,
  instruction,
  integer,
  type Machine,
  numberOf,
  scriptRoll,
  writeRef,
} from "./script.ts";
import {
  advanceActors,
  type GroundHeight,
  type Stage,
  type StageEffect,
  stage,
  stageCommand,
} from "./stage.ts";
import { type HeroRules, refreshStats } from "./stats.ts";

type Destination = { map: number; position: number[]; facing: number; entry: number; event?: number };
export type EventContext = {
  animationLengths?: Record<number, number>;
  continuations?: number[];
  buttons?: number;
  touchReleasedAfter?: number;
  dayThresholds?: number[];
  modelLoadTicks?: number;
  realm?: boolean;
  entry?: { index: number; angle: number };
  partyInfo?: [number, number, number, number];
  partyChoice?: number;
  companion?: { object: number; kind: number };
  grottoExit?: Destination;
  signal?: number;
  seed?: string;
  argument?: number;
  protagonist?: number;
  leader?: number;
  fieldNpcs?: Record<number, { point: Point; yaw: number }>;
  lighting?: number;
  wireless?: "host" | "guest";
};
export type EventState = Machine &
  Stage &
  EventContext & {
    entries: number[];
    protagonistDead?: boolean;
    reloadPeople?: true;
    message: number | null;
    closing: number;
    choice?: number;
    tick: number;
    staffRollTicks?: number;
    flags00: number;
    flags04: number;
    mapHidden: boolean;
    changingZone: boolean;
    eventResult?: number;
    soundHandles: boolean[];
    jingle?: number;
    jingleTicks?: number;
    loadRemaining?: number;
    saveRemaining?: number;
    saveLog?: string;
    camera: number[];
    queuedEvent?: number;
    nextEvent?: number;
    hiddenEquipment: Record<number, number>;
    destination?: Destination;
    musicPaused?: boolean;
    // The script clock counts a paused sequence, but not a prepared one.
    musicSlot?: boolean;
    musicStop?: number;
    dayRunning?: boolean;
    npcHidden?: boolean;
    controlDisabled?: boolean;
    zoneVisible?: boolean;
    zoneEffect?: number;
    zoneMode?: number;
    grottoActive?: boolean;
    doors: Record<string, { open: boolean; flags: number; silent?: true }>;
    released: number[];
    saveVisibility: boolean;
    task?: number[];
  };
type Output =
  | StageEffect
  | { type: "wait"; ticks: number }
  | { type: "message"; id: number }
  | { type: "task"; kind: number; args: number[] };

// 02154f24 clears the NPC manager when the event takes the field heap.
// 021552a8 can independently keep the ordinary field visibility masks.
export function eventLayout(flags: number) {
  return { reloadPeople: !!(flags & 5), regroup: !!(flags & 0x40), sceneProps: !(flags & 0x400) };
}

export function startEvent(
  id: number,
  list: DataView | undefined,
  file: DataView,
  context: EventContext = {},
): EventState {
  const row = list && Array.from(records(list)).find((r) => r.op === 102 && r.args[5] === id);
  if ((!row && (id !== 0xffff || !context.entry)) || file.getUint32(0, true) !== 0x324253)
    throw Error("Missing event");
  const state: EventState = {
    frames: [],
    globals: [],
    ...(eventLayout(row?.args[21] ?? 0).reloadPeople && { reloadPeople: true as const }),
    // 021bba08 supplies these three labels for the shared arrival program.
    entries: row ? [required(row.args[10]), required(row.args[9]), required(row.args[11])] : [200, 100, 300],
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
    camera: [0, 0, 0, 0],
    hiddenEquipment: {},
    released: [],
    doors: {},
    tick: 0,
  };
  enter(file, state, required(state.entries.shift()));
  return state;
}

function random(s: EventState, min: number, max: number) {
  const roll = scriptRoll(BigInt(required(s.seed)), max - min + 1);
  s.seed = roll.seed.toString();
  return min + roll.value;
}
type EventResources = {
  height?: GroundHeight;
  measure?: () => void;
  jingle?: (id: number, queued: boolean) => number;
  messages?: ReadonlySet<number>;
};
function command(
  s: EventState,
  call: Call,
  hero?: Hero,
  rules?: HeroRules,
  resources?: EventResources,
): Output | undefined {
  const { id, args } = call;
  const first = args[0]?.bits ?? 0;
  const n = (i: number) => required(args[i]).bits;
  const write = (index: number, v: number | boolean) =>
    writeRef(s, required(args[index]), integer(Number(v)));
  const flags = (mask: number, on: boolean) => {
    s.flags04 = on ? s.flags04 | mask : s.flags04 & ~mask;
  };
  switch (id) {
    case 0: {
      const buttons = required(s.buttons);
      write(0, [1, 2, 1024, 2048].filter((mask) => buttons & mask).length);
      return;
    }
    case 2:
      write(0, s.touchReleasedAfter !== undefined && s.touchReleasedAfter >= 0 && s.touchReleasedAfter < 10);
      return;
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
    case 300:
      s.camera.fill(0);
      break;
    case 301:
      write(
        0,
        s.camera.some((t) => t > 0),
      );
      return;
    case 304:
    case 305:
    case 306:
    case 311:
    case 317:
    case 321:
    case 322:
    case 326:
    case 328: {
      const duration = n(id === 328 ? 0 : id === 304 || id === 322 ? 6 : 3);
      const channel = id === 305 ? 1 : id === 306 ? 2 : id === 311 || id === 317 || id === 326 ? 3 : 0;
      s.camera[channel] = required(s.camera[channel]) + duration;
      if (id === 322) s.camera[3] = required(s.camera[3]) + duration;
      break;
    }
    case 400:
      // A missing numeric row leaves the message window untouched.
      if (args[0]?.tag === 0 && resources?.messages && !resources.messages.has(first)) return;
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
    case 538:
      s.queuedEvent = first;
      return;
    case 540:
    case 584:
    case 585:
    case 586:
    case 563:
    case 843: {
      const key = `${first}/${n(1)}`,
        open = id !== 563 && id !== 843;
      const previous = s.doors[key]?.flags ?? 0;
      s.doors[key] = {
        open,
        ...(open && args[2]?.bits === 0 && { silent: true as const }),
        flags: open ? previous | 0x200 | (id === 540 ? 0 : (id - 583) << 7) : previous & ~0x200,
      };
      break;
    }
    case 553:
      if (s.entry && s.entry.index >= 0) {
        write(0, s.entry.index);
        if (args[1]) writeRef(s, args[1], float(s.entry.angle));
      }
      return;
    case 557:
      s.controlDisabled = true;
      return;
    case 562:
      for (let i = 0; i < args.length; i++) write(i, required(required(s.partyInfo)[i]));
      return;
    case 579:
      s.dayRunning = !first;
      return;
    case 581:
      s.npcHidden = !first;
      break;
    case 582:
      s.npcHidden = false;
      s.released = [];
      break;
    case 591:
      s.zoneVisible = !!first;
      break;
    case 596: {
      const actor = s.cast[first];
      if (!actor) {
        write(1, -1);
        if (args.length > 2) write(2, 2);
        return;
      }
      if (![0, 1, 9, 10, 11, 12, 13].includes(actor.kind)) {
        write(1, 0);
        if (args.length > 2) write(2, 0);
        return;
      }
      const h = required(hero),
        slot = h.order.indexOf(actor.object);
      const npc = actor.kind === 10;
      let kind = npc ? required(s.companion).kind + 2 : actor.object === 0 ? 1 : 2;
      if (slot < 0) {
        if (!npc) return;
        write(1, kind);
        if (args.length > 2) write(2, actor.object === 0xce ? 0 : 2);
        if (actor.object === 0xce && args.length > 3) write(3, -1);
        return;
      }
      const member = h.party(slot);
      if (!npc && member.npcKind) kind = member.npcKind + 7;
      // A solo party member has the companion flag. Type 14 identifies another player.
      else if (!npc && s.wireless && actor.object > 0 && actor.object < 4) kind = 14;
      write(1, kind);
      if (args.length > 2) write(2, !member.stat("hp") && (npc || member.status.has(0)));
      if (args.length > 3) write(3, npc ? -1 : actor.object);
      return;
    }
    case 599:
      s.zoneEffect = first;
      break;
    case 547:
    case 583:
      s.task = args.map(numberOf);
      return { type: "task", kind: id, args: s.task };
    case 558:
      write(0, required(s.choice));
      return;
    case 559:
      s.eventResult = (first << 24) >> 24;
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
    case 710:
    case 711:
      break;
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
    case 713:
    case 714:
    case 736:
    case 738:
      s.musicSlot = id === 714 || id === 736;
      delete s.musicStop;
      break;
    case 721:
      s.musicStop = first;
      if (!first) s.musicSlot = false;
      break;
    case 720:
    case 737:
      if (id === 737) s.musicSlot = false;
      s.jingle = first;
      s.jingleTicks = resources?.jingle?.(first, id === 720) ?? -1;
      break;
    case 725:
      if (s.jingleTicks === -1) throw Error("Event command 725 requires jingle timing");
      write(0, !!s.jingleTicks);
      return;
    case 735:
      s.musicPaused = !first;
      break;
    case 800:
    case 827: {
      const h = required(hero);
      const slot = id === 800 ? h.order.indexOf(0) : 0;
      if (slot >= 0) write(0, !(required(h.party(slot).appearance[20]) & 1));
      return;
    }
    case 802:
      if (s.cast[first] && !s.released.includes(first)) s.released.push(first);
      return;
    case 805:
      s.zoneMode = first;
      return;
    case 806:
      s.grottoActive = true;
      return;
    case 807: {
      const fixed = args.slice(1, 5).map((v) => Math.trunc(numberOf(v) * 4096));
      // 02161f80 writes the optional event ID at +0x20. The entrance at +0x1e stays unset.
      const event = args[5]?.bits ?? -1;
      s.destination = {
        map: first,
        position: fixed.slice(0, 3),
        facing: required(fixed[3]),
        entry: -1,
        ...(event > 0 && { event }),
      };
      break;
    }
    case 808:
      if (first >= 0 && first < 4) required(hero).dayTimer = required(required(s.dayThresholds)[first]);
      break;
    case 810:
      if (s.queuedEvent) {
        s.nextEvent = s.queuedEvent;
        delete s.queuedEvent;
      }
      return;
    case 811:
      s.staffRollTicks = 0;
      s.flags00 |= 0x1000;
      break;
    case 812:
      delete s.staffRollTicks;
      s.flags00 &= ~0x1000;
      break;
    case 815:
      write(0, 0);
      return;
    case 816:
    case 819:
      if (id === 819 && !required(s.realm)) return;
      s.task = [];
      return { type: "task", kind: id, args: [] };
    case 823:
      if (required(s.realm)) write(0, 1);
      return;
    case 828: {
      const h = required(hero),
        member = h.order.indexOf(first);
      if (member < 0) return;
      const slot = n(1),
        equipment = h.party(member).equipment,
        key = first * 16 + slot;
      if (!args[2]?.bits) {
        s.hiddenEquipment[key] = required(equipment[slot]);
        equipment[slot] = -1;
      } else if (required(equipment[slot]) < 0 && s.hiddenEquipment[key] !== undefined) {
        equipment[slot] = required(s.hiddenEquipment[key]);
        delete s.hiddenEquipment[key];
      }
      refreshStats(h.party(member), required(rules));
      s.flags00 &= ~0x10;
      s.loadRemaining = s.modelLoadTicks ?? -1;
      break;
    }
    case 829:
      if (s.loadRemaining === -1) throw Error("Event command 829 requires model load timing");
      write(0, !(s.flags00 & 0x10) && !!s.loadRemaining);
      if (!s.loadRemaining) s.flags00 |= 0x10;
      return;
    case 830:
      required(hero).flags.set(0x1142);
      // UpdateSaveProgress advances only when polled. The local card is
      // ready on each pass through read, write log, write mirror, finish.
      delete s.saveLog;
      s.saveRemaining = 4;
      break;
    case 831:
      if (s.saveRemaining === undefined) return;
      if (!s.saveRemaining) {
        write(0, true);
        return;
      }
      if (--s.saveRemaining === 2) {
        // Option 8 forces the return zone. The mirror must use this same
        // image, even if a field clock advances between the two polls.
        const h = required(hero);
        if (!h.flags.has(0x113c)) h.returnMap = 0x6d;
        s.saveLog = Buffer.from(h.seal()).toString("base64");
      }
      write(0, s.saveRemaining > 0);
      return;
    case 834:
      write(0, !!s.queuedEvent);
      return;
    case 836:
      write(0, required(s.signal));
      s.signal = 0;
      return;
    case 837:
      write(0, required(s.protagonistDead));
      return;
    case 838:
      // Staff roll reads the hardware timer (one tick per 64 cycles) in milliseconds.
      write(0, Math.floor((required(s.staffRollTicks) * 64) / 0x82ea));
      return;
    case 842:
      s.destination = required(s.grottoExit);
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
    case 302:
    case 303:
    case 310:
    case 324:
    case 325:
    case 327:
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
    case 715:
    case 726:
    case 727:
    case 730:
    case 731:
    case 733:
    case 734:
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
    default: {
      const effect = stageCommand(s, call, id === 566 ? hero?.order : undefined);
      if (effect?.type === "stage" && s.fieldNpcs) {
        const actor = required(s.actors[effect.actor]);
        const npc = actor.npc ?? actor.residentNpc;
        const local = npc === undefined ? undefined : s.fieldNpcs[npc];
        if (local) {
          const { x, y, z } = local.point;
          actor.position = [x, y, z];
          actor.rotation[1] = local.yaw;
        }
        if (actor.npc === null && actor.object === s.leader && hero?.position) {
          const { x, y, z, facing } = hero.position;
          actor.position = [x, y, z];
          actor.rotation[1] = facing;
        }
      }
      return effect;
    }
  }
  return { type: "presentation", command: call };
}
// One script update. Command arguments, PC and yield boundaries are also the comparison surface.
export function updateEvent(
  file: DataView,
  s: EventState,
  input: "tick" | "dismiss" | "resume" | "closed",
  hero?: Hero,
  elapsedTimerTicks?: number,
  rules?: HeroRules,
  resources?: EventResources,
) {
  // 021552a8 snapshots object 0's status before the setup script runs.
  if (!s.tick && hero) {
    const slot = hero.order.indexOf(0);
    s.protagonistDead = slot >= 0 && hero.party(slot).status.has(0);
  }
  if (s.staffRollTicks !== undefined) {
    if (elapsedTimerTicks === undefined || !Number.isSafeInteger(elapsedTimerTicks) || elapsedTimerTicks < 0)
      throw Error("Staff roll requires elapsed timer ticks");
    s.staffRollTicks += elapsedTimerTicks;
  }
  if (s.task) {
    if (input !== "resume") throw Error("Event task pending");
    delete s.task;
  } else if (input === "resume") throw Error("No event task");
  if (s.closing > 0) {
    s.closing = Math.max(0, s.closing - 2);
    if (!s.closing) s.message = null;
  }
  if (input === "closed") {
    // Choice and timed windows signal completion after their own closing animation.
    if (s.message === null || s.closing) throw Error("No pending message");
    s.message = null;
  }
  if (input === "dismiss") {
    if (s.message === null) throw Error("No open message");
    if (s.closing) throw Error("Already closing");
    // A continuation clears the busy flag without closing the window.
    // The final page starts a five-tick close. The script runs every two ticks.
    if (s.continuations?.includes(s.message)) s.message = null;
    else s.closing = 5;
  }
  if (!s.frames.length) throw Error("Event ended");
  if (s.tick) {
    if (s.musicStop && --s.musicStop === 0) s.musicSlot = false;
    s.camera = s.camera.map((v) => Math.max(0, v - 1));
    for (const key of ["loadRemaining", "jingleTicks"] as const) {
      const value = s[key];
      if (value !== undefined && value > 0) s[key] = value - 1;
    }
  }
  const pcs: number[] = [],
    calls: Call[] = [],
    cues: Cue[] = [],
    effects: Output[] = [];
  const tick = s.tick++;
  const result = { tick, pcs, calls, effects, cues };
  for (let budget = 10000; budget > 0; budget--) {
    const f = required(s.frames.at(-1));
    pcs.push(f.pc);
    const step = instruction(file, s);
    if (step === "return") {
      if (s.entries.length) {
        enter(file, s, required(s.entries.shift()));
        // Loading and main can share an update. Cleanup starts on the next update.
        // 02154c64 queues both actor models and animation archives.
        const loading =
          Object.keys(s.archives).length > 0 ||
          Object.values(s.cast).some((actor) => [2, 3, 6, 7, 8].includes(actor.kind));
        if (s.entries.length && !s.flags && !loading) continue;
      }
      return result;
    }
    if (step === "wait") {
      // 02153948 and 02153994 advance tracks only when the script yields.
      // Returning from main and cleanup must not extend an unfinished walk.
      resources?.measure?.();
      advanceActors(s, resources?.height);
      effects.push({ type: "wait", ticks: 1 });
      return result;
    }
    if (step) {
      calls.push(step);
      const effect = command(s, step, hero, rules, resources);
      if (effect) {
        effects.push(effect);
        if (effect.type !== "task") cues.push(cue(file, s, step));
      }
    }
  }
  throw Error("Event did not yield");
}

// Field collision resolves height after the scripted placement.
export function leaveEvent(hero: Hero, state: EventState, people: Trip["people"] = []) {
  if (state.frames.length || state.entries.length) throw Error("Event still running");
  const leader = Object.values(state.actors).find((actor) => actor.npc === null && actor.object === 0);
  if (!leader || !hero.position) throw Error("Missing leader");
  for (const actor of Object.values(state.actors)) {
    const npc = actor.npc ?? actor.residentNpc;
    if (npc === undefined) continue;
    const person = people.find((p) => p.npc === npc);
    if (!person) continue;
    const [x, y, z] = actor.position;
    person.actor.point = { x: required(x), y: required(y), z: required(z) };
    person.actor.yaw = person.actor.facing = required(actor.rotation[1]);
  }
  const nearest = Object.values(state.actors).find((actor) => actor.npc === hero.nearestNpcId);
  if (nearest) {
    hero.setNearestNpcXZ(required(nearest.position[0]), required(nearest.position[2]));
    if (nearest.npc !== null && state.fieldNpcs?.[nearest.npc])
      hero.setNearestNpcHeight(required(nearest.position[1]));
  }
  hero.setPosition({
    ...hero.position,
    x: required(leader.position[0]),
    y: required(leader.position[1]),
    z: required(leader.position[2]),
    facing: required(leader.rotation[1]),
  });
}
