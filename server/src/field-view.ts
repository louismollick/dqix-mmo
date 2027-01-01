import { latin1 } from "@dqix/rom/rom";
import { type Blocker, closeupWeight, type Point, STEP } from "@dqix/rom/walk";
import type { Look } from "@dqix/wire/appearance";
import type { Field, FieldActor, Placement } from "@dqix/wire/facts";
import { slots } from "@dqix/wire/menu";
import { appearanceAt, slots as indices } from "./appearance.ts";
import type { Console } from "./console.ts";
import { nearestBy } from "./ghost.ts";
import { heroSlot, readVitals } from "./vitals.ts";
import { contactPieces, nearTransition } from "./walk.ts";

const zone = 0x020fb3f0,
  state = 0x020f33d8;
const valid = (at: number, n: number) => at >= 0x02000000 && at + n <= 0x02400000;

// Build activity origins from updates, including the first partially loaded
// frame and 50 ms steps. The first update after a blend only clears a hold.
// An observer joining mid-loop need not read a rendered animation timer.
const moves = ["idle", "run", "walk"] as const;
type ActivityClock = {
  move: number;
  rate: number;
  once: boolean;
  transition: { from: number; once: boolean; duration: number; age: number } | undefined;
  model: number;
  action: number;
  elapsed: number;
  faded: boolean;
};
// These are observation clocks, not network state. A saved console can
// resume mid-action, including a Visit where each seat has its own clocks.
export type FieldHistory = {
  swayTicks?: number;
  closeup?: Field["closeup"];
  daylight?: { id: number; time: number };
  zone?: {
    group: number;
    elapsed: number;
    weather: number;
    time: number;
    last?: Point;
    focus?: Point;
    displayed?: Field["place"]["displayed"];
    leader?: number;
  };
  clocks: Record<number, ActivityClock>;
  prompts?: { loaded: number; revealed: Record<number, { start: number; phase: number }> };
  sprites?: Record<number, { action: number; since: number }>;
  hits?: { kind: number; since: number; repeated: boolean };
  gathering?: {
    pass: number;
    order: Record<number, number>;
    next: number;
    updates: number;
    irregular: [number, number][];
  };
};

// Prompt sprites load together, before the first interaction is offered.
// A loading pause can briefly clear the candidate without reloading it.
function observePrompts(c: Console) {
  const v = c.view;
  const resources = v.getInt32(state, true);
  if (!valid(resources, 0x36b6)) {
    delete c.fieldHistory.prompts;
    return;
  }
  const now = v.getUint32(0x02114e50, true);
  let group = c.fieldHistory.prompts;
  if (!group || !v.getUint16(zone, true)) {
    group = { loaded: now, revealed: {} };
    c.fieldHistory.prompts = group;
  }
}

// Only visible prompts receive updates. After an interruption they advance
// at most one frame, regardless of how much time passed while hidden.
export function observePrompt(c: Console, sprite: number, now: number) {
  const offset = sprite - c.view.getUint32(state, true) - 0x2b90;
  const icon = offset / 0x88;
  const group = c.fieldHistory.prompts;
  if (!group || !Number.isInteger(icon) || icon < 0 || icon >= 18) return;
  const w = (at: number) => c.view.getUint32(at, true);
  const start = w(sprite + 0x78);
  // Reloading the sprite after a battle resets its animation without
  // unloading the zone. Take the phase at this update, before it advances.
  const phase = w(sprite + 0x70);
  group.revealed[icon] ??= { start, phase };
  const clock = group.revealed[icon];
  clock.start = start;
  clock.phase = phase;
  if ((now - start) >>> 0 <= w(sprite + 0x7c)) return;
  const action = w(sprite + 12) + w(sprite + 0x74) * 8;
  if (!valid(action, 8) || phase >= w(action)) return;
  const frame = w(action + 4) + phase * 12;
  if (!valid(frame, 12)) return;
  clock.phase = w(frame);
  clock.start = now;
}

// Sprite durations use their own counter. Latch it when the directional
// action changes, before the next animation frame resets the timestamp.
function observeSprites(c: Console) {
  const w = (p: number) => c.view.getInt32(p, true);
  let starts = c.fieldHistory.sprites;
  if (!starts) {
    starts = {};
    c.fieldHistory.sprites = starts;
  }
  for (let i = 0; i < 32; i++) {
    const npc = w(0x021075f4 + 12 + 4 * i);
    if (!valid(npc, 24)) continue;
    const image = w(npc + 20);
    if (!valid(image, 150)) continue;
    const action = w(image + 48);
    if (starts[image]?.action !== action) starts[image] = { action, since: w(0x02114e50) };
  }
}

// A Visit can update a single party member zero, one or twice in a tick.
// Count the time each action actually runs, including holds during loading.
// No draw state or animation timer is read here.
export function observeActivity(c: Console, p: number, delta: number) {
  const view = c.view;
  const current = c.fieldHistory.clocks;
  const model = view.getUint32(p + 8, true);
  const action = view.getUint32(p + 20, true);
  if (!valid(action, 28)) return;
  let clock = current[p];
  if (delta < 0 || !clock || clock.action !== action || clock.model !== model) {
    const move = view.getUint8(p + 24);
    const rate = view.getInt32(action + 24, true);
    const last = clock?.model === model ? clock : undefined;
    let transition: ActivityClock["transition"];
    if (last && last.rate > 0 && view.getUint32(p + 44, true)) {
      transition = {
        from: last.move,
        once: last.once,
        duration: last.elapsed / Math.round((7951 * last.rate) / 4096),
        age: 0,
      };
    }
    clock = {
      model,
      action,
      move,
      rate,
      once: !!(view.getUint8(p + 25) & 1),
      elapsed: 0,
      faded: !!last?.faded,
      transition,
    };
    current[p] = clock;
  }
  if ((view.getUint16(p + 64, true) & 0x1ff8) !== 0x1ff8) clock.faded = true;
  if (delta === 0 && clock.transition) clock.transition.age++;
  if (delta <= 0) return;
  const step = Math.round((delta * clock.rate) / 4096);
  const speed = view.getInt16(p + 124, true);
  const increment = Math.round((step * speed) / 4096);
  clock.elapsed += view.getUint8(p + 25) & 4 ? -increment : increment;
}

function origin(c: Console, p: number, tick: number, rate: number) {
  const clock = c.fieldHistory.clocks[p];
  const step = Math.round((7951 * rate) / 4096);
  return clock && step > 0 ? tick - Math.abs(clock.elapsed) / step : tick;
}

function opacity(p: number, view: DataView, faded = false) {
  const flags = view.getUint16(p + 64, true);
  const value = Math.trunc((((flags >> 3) & 31) * ((flags >> 8) & 31)) / 31);
  return value === 31 && !faded ? {} : { opacity: value };
}

// The gathering pass also runs during loading, when a single field step can
// span several display frames. Its elapsed seconds change once per pass.
// Keep spawn order stable if the player picks up an earlier spot.
// A walking effect starts a five-frame flash with a twenty-frame return.
// A hit on any party member uses the same overlay. Identify the effect
// from its configured pulse, without copying the animated fade level.
function observeWalkingEffect(c: Console) {
  const view = c.view,
    fade = 0x02108d5c;
  if (!view.getUint8(fade + 4)) {
    delete c.fieldHistory.hits;
    return;
  }
  if (view.getInt32(fade + 16, true) !== 20 || view.getUint8(fade + 4) !== 15) return;
  const previous = c.fieldHistory.hits;
  const now = view.getUint32(0x02114e50, true);
  if (previous && (now - previous.since) >>> 0 < 3) return;
  for (const offset of [4, 0x24, 0x40, 0x5c, 0x78]) {
    const effect = 0x02108f0c + offset;
    const colour =
      view.getInt32(effect + 12, true) |
      (view.getInt32(effect + 16, true) << 5) |
      (view.getInt32(effect + 20, true) << 10);
    if (view.getUint16(fade + 2, true) === colour) {
      c.fieldHistory.hits = { kind: view.getUint8(effect + 4), since: now, repeated: !!previous };
      return;
    }
  }
}

function observeGathering(c: Console) {
  const w = (at: number) => c.view.getUint32(at, true);
  const first = w(0x0210902c);
  if (!valid(first, 24) || !w(0x02109028)) {
    delete c.fieldHistory.gathering;
    return;
  }
  const pass = w(0x02109024);
  let group = c.fieldHistory.gathering;
  if (!group) {
    group = { pass, order: {}, next: 0, updates: 0, irregular: [] };
    for (let p = first; valid(p, 24) && group.order[p] === undefined; p = w(p + 20))
      group.order[p] = group.next++;
    c.fieldHistory.gathering = group;
  }
  if (group.pass !== pass) {
    for (let p = first; valid(p, 24); p = w(p + 20)) group.order[p] ??= group.next++;
    group.pass = pass;
    const delta = w(state + 0x3b4);
    if (delta !== 33) group.irregular.push([group.updates, delta]);
    group.updates++;
  }
}

// Observe after each reference frame, including loading. CalculateDeltaTime
// consumes currentNumTicks on an update. Repeated display frames, including
// a multi-frame wait for loading, must not advance the zone clock.
export function observeField(c: Console) {
  const v = c.view,
    group = v.getUint32(zone + 0x41c, true);
  observeGathering(c);
  observeWalkingEffect(c);
  observePrompts(c);
  if (!v.getUint32(state + 0x3c8, true)) {
    // Keep counting during loading. A delayed step can cover three ticks.
    const camera = v.getUint32(state + 0x3b0, true);
    if (camera >= 0x02000000 && camera + 0x2c8 <= v.byteLength) {
      if (v.getUint8(camera + 0x1f8))
        c.fieldHistory.swayTicks = (c.fieldHistory.swayTicks ?? 0) + v.getUint32(state + 0x3c4, true);
      const zoom = v.getUint8(camera + 0x2c4);
      if (!zoom) delete c.fieldHistory.closeup;
      else {
        const approach = zoom === 1;
        const last = c.fieldHistory.closeup;
        if (last?.approach !== approach) {
          const start = v.getUint32(0x02114e50, true);
          const from = last ? closeupWeight((start - last.start) >>> 0, last.approach, last.from) : 0;
          c.fieldHistory.closeup = { start, approach, from };
        }
      }
    }
  }
  if (!group || v.getUint8(zone + 0x424) || !v.getUint32(zone + 0x428, true)) {
    delete c.fieldHistory.zone;
    delete c.fieldHistory.sprites;
    return;
  }
  // RecomputeAdvancedLighting leaves ambient colour untouched indoors.
  // Remember the previous source, so a late join can resolve it locally.
  if (v.getInt32(zone + 0x410, true) === 2)
    c.fieldHistory.daylight = { id: v.getUint16(zone, true), time: v.getFloat32(state + 0x3cc, true) };
  observeSprites(c);
  let clock = c.fieldHistory.zone;
  if (clock?.group !== group) {
    clock = { group, elapsed: 0, weather: 0, time: v.getFloat32(state + 0x3cc, true) };
    c.fieldHistory.zone = clock;
  } else if (!v.getUint32(state + 0x3c8, true)) {
    clock.elapsed += v.getUint32(state + 0x3c0, true);
    // The effect is loaded before the field is active. The visibility
    // dirty bit clears on activation. Scrolling advances once per step.
    if (
      v.getUint32(zone + 0xf4, true) &&
      !(v.getUint8(zone + 0x108) & 128) &&
      !(v.getUint8(zone + 0x105) & 1)
    )
      clock.weather++;
  }
  // The follow camera uses the position before movement. A viewer who joins
  // on a ladder, for example, has no prior snapshot to take that position from.
  if (c.fieldStep) {
    const hero = v.getUint32(state + 8 + 4 * heroSlot(v), true);
    if (!valid(hero, 80)) return;
    if (clock.leader !== hero) delete clock.displayed;
    // JSON drops undefined keys, which would change focus's position after a restore.
    if (clock.leader === hero && clock.last) clock.focus = clock.last;
    else delete clock.focus;
    clock.leader = hero;
    clock.last = {
      x: v.getInt32(hero + 68, true),
      y: v.getInt32(hero + 72, true),
      z: v.getInt32(hero + 76, true),
    };
  } else if (clock.focus) {
    // At a cold join the first movement update may already have changed
    // both the camera and the party. Keep the last draw, without equipment.
    const party = [];
    for (let i = 0; i < 4; i++) {
      const pose = partyPose(c, -1, v.getUint16(zone, true), i);
      if (pose) party.push(pose);
    }
    const previous = clock.displayed;
    const arriving = previous
      ? party
          .filter((p) => p.opacity !== undefined && !previous.party.some((a) => a.id === p.id))
          .map((p) => p.id)
      : [];
    clock.displayed = {
      focus: clock.focus,
      ...(previous && { promptFocus: previous.focus }),
      ...(arriving.length && { arriving }),
      elapsed: clock.elapsed,
      party,
    };
  }
}

function outfit(view: DataView, at: number, colour: number): Look {
  const worn: Look["worn"] = {};
  for (const k of slots) {
    const item = view.getInt16(at + 2 * indices[k], true);
    if (item >= 0) worn[k] = item;
  }
  return { ...appearanceAt(view, at, colour), worn };
}

// The inn holds a compact appearance beside the guest's private card.
// Only resolve the occupied slot that the zone actually spawned.
function innVisitor(c: Console, npc: number) {
  const book = c.guestbook;
  if (!book || npc < 1 || npc > 63) return;
  for (let i = 0; i < 30; i++) {
    const p = book + i * 0xe8;
    if ((c.view.getUint8(p + 15) & 63) === npc && c.view.getUint32(p + 16, true) & 3) {
      return outfit(c.view, p + 0x1a, c.view.getUint8(p + 0x4f));
    }
  }
}

function partyActor(c: Console, tick: number, id: number, slot: number, n: number): FieldActor | undefined {
  const pose = partyPose(c, tick, id, n);
  if (!pose) return;
  const { view } = c;
  const p = view.getUint32(state + 8 + 4 * n, true);
  const member = view.getUint32(p + 0x150, true);
  if (!valid(member, 0x56b)) return;
  return {
    ...pose,
    body: {
      kind: n === slot ? "hero" : "companion",
      look: outfit(view, member + 0x488, view.getUint8(member + 0x56a)),
    },
  };
}

function partyPose(c: Console, tick: number, id: number, n: number): Omit<FieldActor, "body"> | undefined {
  const { view } = c;
  const w = (p: number) => view.getInt32(p, true),
    h = (p: number) => view.getInt16(p, true),
    b = (p: number) => view.getUint8(p);
  const p = w(state + 8 + 4 * n);
  if (
    !valid(p, 0x2be) ||
    !w(p + 8) ||
    w(p + 108) & 0x201 ||
    ((h(p + 64) >> 3) & 31) * ((h(p + 64) >> 8) & 31) < 31 ||
    b(p + 0x1ce) & 4 ||
    view.getUint16(p + 6, true) !== id
  )
    return;
  // The gesture queue fills a step before the party member switches away
  // from its normal movement package.
  const gestureIndex = b(p + 0x17d);
  const gesture =
    w(p + 12) !== w(p + 16) && view.getInt8(p + 0x17c) > 0 && gestureIndex < 4
      ? view.getInt8(p + 0x178 + gestureIndex)
      : -1;
  const prior = w(p + 56) && c.fieldHistory.clocks[p]?.transition;
  const from = prior && moves[prior.from];
  const ladder = b(p + 0x26c) && b(p + 0x26d);
  const ground = ladder === 2 || ladder === 6;
  const move = b(p + 24);
  const phase = (["enter", "loop", "exit"] as const)[move - 3];
  const kind = move === 0 ? "idle" : move === 1 ? "run" : move === 2 ? "walk" : phase ? "climb" : "script";
  const action = w(p + 20);
  const rate = valid(action, 28) ? w(action + 24) : 0;
  const resources = w(state);
  const primary = n === 0 && valid(resources, 0x433c);
  const wings = primary && w(resources + 0x4334);
  return {
    ...(primary && w(resources + 0x4338) && { halo: true as const }),
    ...(wings &&
      valid(wings, 32) && {
        wings: { flying: !(w(p + 0x18c) & 64), start: origin(c, wings, tick, 409) },
      }),
    ...opacity(p, view),
    ...((w(p + 108) & 0x800 || (valid(resources, 8) && w(resources + 4) & 0x1000)) && {
      alwaysVisible: true,
    }),
    id: `party/${n}`,
    x: w(p + 68),
    y: w(p + 72),
    z: w(p + 76),
    yaw: w(p + 84),
    height: w(p + 104),
    ...(w(p + 108) & 16 && { floating: true }),
    activity: {
      kind: gesture >= 0 ? "gesture" : kind,
      ...(gesture >= 0 && { gesture }),
      ...(b(p + 25) & 1 && { once: true }),
      ...(phase && { phase }),
      ...(prior &&
        from && {
          transition: {
            from,
            start: tick - prior.age - prior.duration,
            end: tick - prior.age,
            ...(prior.once && { once: true }),
          },
        }),
      ...((c.fieldHistory.clocks[p]?.elapsed ?? 0) < 0 && { reverse: true }),
      ...((ground || ladder === 1 || ladder === 4) && {
        ladder: { alpha: h(p + 0x2bc), ...(ground && { ground: w(p + 0x2b8) }) },
      }),
      ...(gesture >= 0 && { rate }),
      start: origin(c, p, tick, rate),
      speed: h(p + 178),
    },
  };
}

// The one-line floor banner and unboxed pickup text do not own input.
// Read only the released portion of the message, never the next page.
function fieldNotice(c: Console, window: number, floor: boolean): Field["notice"] {
  if (!valid(window, 0x1e30)) return;
  const w = (at: number) => c.view.getUint32(window + at, true);
  const b = (at: number) => c.view.getUint8(window + at);
  if (!w(0x998) || b(0x19cc) || b(0x19dc) !== 1 || b(0x19d1)) return;
  const banner = floor && b(0x19b1) && b(0x19b8) && w(0x1864) === 20;
  const pickup = !b(0x19b1) && !b(0x19b8) && w(0x1864) === 16;
  if (!banner && !pickup) return;
  const at = w(0x4c),
    end = w(0x78);
  if (!end || end > w(0x6c) || end > 320 || !valid(at, 2 * end)) return;
  const { letters } = c.models.program;
  let text = "";
  for (let i = Math.max(w(0x74), w(0x88)); i < end; i++) {
    const code = c.view.getUint16(at + 2 * i, true);
    if (code < 128) text += letters[b(0x9cf + 28 * code)] ?? "";
    else if (code === 0xff19) text += " ";
    else if (code === 0xff1a || code === 0xff1d || (code >= 0xff01 && code <= 0xff0d)) break;
    else return;
  }
  if (text) return { kind: banner ? "floor" : "pickup", text };
}

// Read only the active viewer's zone and roster after a committed field step.
// A missing or partially loaded object cannot disclose its previous occupant.
// On a long loading step the first draw can itself advance the actors.
// Ordinary draws reuse the snapshot captured with the preceding input.
export function delayedFieldDraw(c: Console) {
  return !c.fieldStep && c.view.getUint32(state + 0x3c8, true) > 1;
}

function closeupCue(c: Console, tick: number) {
  const cue = c.fieldHistory.closeup;
  if (!cue) return;
  const now = c.view.getUint32(0x02114e50, true);
  return { closeup: { ...cue, start: tick - ((now - cue.start) >>> 0) } };
}

// Story companions can use a single model instead of an equipped body.
// Keep their native drawing, and travel effects until local playback has
// their meshes and animation. The ship wake is already drawn locally.
export function nativeFieldModels(c: Console, field: Field) {
  const view = c.view;
  const object = (slot: number) => view.getUint32(state + 8 + slot * 4, true);
  for (const actor of field.actors) {
    if (actor.body.kind !== "companion") continue;
    const p = object(Number(actor.id.slice("party/".length)));
    if (valid(p, 4) && view.getInt16(p + 2, true) === -1) return true;
  }
  for (let i = 0; i < 16; i++) {
    const p = object(0xd0 + i);
    if (!valid(p, 0xd4) || !view.getUint32(p + 8, true) || view.getInt16(p + 0xb0, true) > 0) continue;
    const effect = view.getUint32(p + 0xd0, true);
    if (!field.ship || (effect !== 20 && effect !== 21)) return true;
  }
  return false;
}

export function readField(
  c: Console,
  tick: number,
  accepted: number,
  visitSeats?: ReadonlySet<number>,
  stance = false,
): Field | undefined {
  const { view, memory } = c;
  const w = (p: number) => view.getInt32(p, true),
    h = (p: number) => view.getInt16(p, true),
    b = (p: number) => view.getUint8(p);
  const point = (p: number) => ({ x: w(p), y: w(p + 4), z: w(p + 8) });
  const text = (p: number, n: number) => latin1(memory.subarray(p, p + n)).split("\0")[0] ?? "";
  const slot = heroSlot(view),
    resources = w(state),
    camera = w(state + 0x3b0);
  const id = view.getUint16(zone, true),
    entry = w(zone + 8);
  if (
    !id ||
    slot >= 4 ||
    !valid(entry, 12) ||
    camera < 0x02000000 ||
    camera + 0x1f9 > view.byteLength ||
    !valid(resources, 0x3bbc) ||
    b(zone + 0x424)
  )
    return;
  const queue = w(resources + 0x36fc);
  const head = valid(queue, 4) ? w(queue) : 0;
  const task = valid(head, 2) ? b(head) : 0;
  // The field menu and records tasks can still own the last drawing
  // after movement resumes. Wait for a draw in their closing phase so
  // the next interaction prompt has a previous camera to project from.
  if ((task === 12 || task === 41) && (!b(head + 1) || c.fieldStep)) return;
  const map = text(entry + 5, 7);
  const actors: FieldActor[] = [];
  const leader = `party/${slot}`;
  const hero = w(state + 8 + slot * 4);
  if (!valid(hero, 0x154)) return;
  // DrawPartyMembers visits object slots, independently of marching order.
  for (let n = 0; n < 4; n++) {
    const actor = partyActor(c, tick, id, slot, n);
    if (actor) {
      if (n !== slot && visitSeats?.has(n) && "look" in actor.body)
        actor.body = { kind: "guest", look: actor.body.look };
      actors.push(actor);
    }
  }
  if (!actors.some((a) => a.id === leader)) return;
  const display = w(resources + 0x36d0);
  // Only a chart containing the current berth shows the ship. The dock
  // coordinates are in world units, before scaling and scroll.
  function berth() {
    if (!(b(0x02108844 + 0x8c + (0x2b >> 3)) & (1 << (0x2b & 7)))) return;
    const ship = zone + 0x276c + 8;
    const count = Math.min(32, h(display + 0xaa0));
    for (let i = 0; i < count; i++) {
      const row = display + 0xaa2 + i * 8;
      if (h(row) === h(ship + 0x12) && b(row + 2) === b(ship + 0x10)) return { x: h(row + 4), z: h(row + 6) };
    }
  }
  let chart: Field["place"]["chart"];
  if (valid(display, 0xccc)) {
    const dock = berth();
    chart = {
      x: w(display + 0x44),
      y: w(display + 0x48),
      colours: [0, 1, 2, 3].map((i) => {
        const object = w(state + 8 + i * 4);
        const member = valid(object, 0x154) && w(object + 0x150);
        return member && valid(member, 0x56b) ? h(0x02109dcc + 32 * (b(member + 0x56a) & 15) + 30) : 0;
      }),
      ...(dock && { dock }),
    };
  }
  // Group markers count the whole party before the visibility test, so
  // hidden followers can still move a visible marker away from the door.
  const atDoor: number[] = [];
  if (valid(hero, 0x1b1) && w(hero + 0x18c) & 16) {
    for (let n = 0; n < 4; n++) {
      const member = w(state + 8 + n * 4);
      if (
        valid(member, 0x1b1) &&
        w(member) & 256 &&
        (w(member + 0x18c) & 24) === 24 &&
        b(member + 0x1b0) === b(hero + 0x1b0)
      )
        atDoor.push(n);
    }
  }
  const props: Placement[] = [];
  let floor: Field["place"]["floor"];
  const nearby = new Set<number>();
  const cell = (pos: number) => Math.trunc((pos + 0x4000) / 0x8000);
  const local = (p: number) => nearby.has(cell(w(p)) + 16 * cell(w(p + 8)));
  if (b(zone + 0x23b8)) {
    const level = id % 20,
      environment = b(state + 0x63e9);
    const tiles = w(zone + 0x420),
      floorMap = zone + 0x25b4;
    if (level < 1 || level > 16 || !valid(tiles, 256 * 72) || environment < 1 || environment > 5) return;
    const adjacency = w(floorMap + 4);
    if (!valid(adjacency, 256)) return;
    const mask = state + 0x6fcc + 32 * (level - 1);
    floor = { level, environment, cells: [], revealed: [], stairs: [] };
    // The local view includes walls around the leader. The minimap has a
    // separate discovery bit per cell and must never infer it from that view.
    const col = cell(w(hero + 68)),
      row = cell(w(hero + 76)),
      radius = environment === 5 ? 4 : 2;
    if (environment === 5) {
      const width = w(zone + 0x23ec + 0x258);
      if (col + radius >= width) floor.eastEdge = width;
    }
    for (let i = 0; i < 256; i++) {
      const revealed = !!(b(mask + (i >> 3)) & (1 << (i & 7)));
      if (revealed) {
        // Resolve only the explored cell's shape. The adjacency graph and
        // every unseen branch stay with the owner on the server.
        let variant = 0;
        for (let j = 0; j < 47; j++) {
          const row = 0x020e7090 + 2 * j;
          if (b(row) === b(adjacency + i)) {
            variant = b(row + 1);
            break;
          }
        }
        floor.revealed.push({ index: i, variant });
      }
      if (Math.abs((i & 15) - col) > radius || i >> 4 < row - radius || i >> 4 > row + 1) continue;
      nearby.add(i);
      const tile = tiles + i * 72,
        group = w(tile);
      if (!valid(group, 72) || !valid(w(group + 68), 4) || h(w(group + 68) + 2) & 4) continue;
      floor.cells.push({ index: i, variant: w(group), rotation: w(tile + 56) });
    }
    let g = w(zone + 0x41c);
    for (let i = 0; i < 6 && valid(g, 88); i++, g = w(g + 84)) {
      if (i < 4) continue;
      const at = floorMap + (i === 4 ? 56 : 108);
      if (!local(at) || !valid(w(g + 68), 4) || h(w(g + 68) + 2) & 4) continue;
      floor.stairs.unshift({ ...point(at), up: i === 4, group: w(g), yaw: w(at + 12) });
    }
  } else
    for (let group = w(zone + 0x41c), count = 0; group; group = w(group + 84)) {
      if (!valid(group, 88) || ++count > 256) return;
      const start = w(group + 68),
        n = w(group + 20);
      if (n < 0 || n > 2048 || !valid(start, n * 112)) return;
      // DrawZone visits a placement's children before the next sibling.
      // Children have their own world transform. A hidden or unloaded
      // parent suppresses the entire subtree.
      const pending = n ? [start] : [];
      let remaining = n;
      while (pending.length) {
        const e = pending.pop();
        if (!e || !remaining-- || e < start || e >= start + n * 112 || (e - start) % 112) return;
        const sibling = w(e + 48);
        if (sibling) pending.push(sibling);
        const r = w(e + 36);
        if (!valid(r, 8) || h(e + 2) & 4) continue;
        if (h(r) === 0 ? !w(r + 4) : h(r) !== 2 || !valid(w(e + 84), 12) || !w(w(e + 84) + 8)) continue;
        const child = w(e + 44);
        if (child) pending.push(child);
        props.push({
          group: w(group),
          entry: h(e),
          ...point(e + 8),
          yaw: h(e + 6) + h(e + 56),
          scale: point(e + 20),
          ...((h(e + 2) & 8 || b(e + 4) & 128) && { alpha: b(e + 4) & 127 }),
        });
      }
    }
  const chests: Field["place"]["chests"] = [],
    blockers: Blocker[] = [];
  for (let i = 0; i < b(zone + 0x477); i++) {
    const p = w(zone + 0x47c) + 36 * i;
    if (!valid(p, 36) || !b(p + 22) || (floor && !local(p))) continue;
    const yaw = h(p + 12),
      closed = b(p + 22) === 1;
    chests.push({ id: i, ...point(p), yaw, lid: h(p + 14), blue: !!b(p + 23), closed });
    blockers.push({ ...point(p), chest: yaw, closed });
  }
  for (let i = 0; i < 32; i++) {
    const p = w(0x021075f4 + 12 + i * 4);
    if (!valid(p, 32) || w(p) & 0x8000 || (w(0x021075f4 + 0x98) && !(w(p) & 0x10000))) continue;
    const info = w(p + 8),
      placement = w(p + 12),
      image = w(p + 20),
      model = w(p + 24);
    if (!valid(info, 12) || b(info + 2) === 1 || !valid(placement, 100)) continue;
    if (image ? !valid(image, 150) : !valid(model, 0xd5) || b(model + 0xd4) & 1) continue;
    const style = text(info + 4, 8);
    const guest = b(info + 2) === 4 ? innVisitor(c, h(info)) : undefined;
    if (b(info + 2) === 4 ? !guest : !style) continue;
    const at = image ? image + 4 : model + 68;
    if (floor && !local(at)) continue;
    const pos = point(at),
      halo = w(p + 16);
    const since = image ? c.fieldHistory.sprites?.[image]?.since : undefined;
    const action = !image && w(model + 20);
    const start = action && valid(action, 28) ? origin(c, model, tick, w(action + 24)) : tick;
    // A named action can come from the second package attached by
    // the placement. Expose its local archive stem and action index.
    const pkg = !image && w(model + 16);
    const extra = pkg && valid(pkg, 4) && ((w(pkg) >> 1) & 255) === 1 && w(placement + 84);
    const motionSet = extra && valid(extra, 40) && /^event_lv5\/(\w+)\.chr$/.exec(text(extra, 40))?.[1];
    const walking = image && w(image + 92) & 9;
    const compact = image && b(image + 149);
    const tint = !image && b(placement + 10) & 128 && h(placement + 32) & 0x7fff;
    actors.push({
      ...pos,
      ...(valid(halo, 88) && { halo: { ...point(halo + 68), yaw: w(halo + 84) } }),
      id: `npc/${i}`,
      body: guest
        ? { kind: "visitor", look: guest }
        : {
            kind: "npc",
            style,
            ...(compact && { compact: true }),
            ...(tint && { tint }),
            ...(!image && { scale: h(model + 92) }),
            ...(image && w(image + 80) & 8 && { sleepYaw: w(image + 144) }),
          },
      height: 0x1800 + w(placement + 96),
      ...(image && h(image + 44) !== 31 && { opacity: h(image + 44) }),
      ...((w(p) & 0x60 || (model && w(model + 108) & 16)) && { floating: true }),
      yaw: image ? w(image + 96) : w(model + 84),
      activity: {
        kind: walking && !compact ? "walk" : "idle",
        start: since === undefined ? start : tick - ((w(0x02114e50) - since) >>> 0),
        speed: 0,
        ...(image ? { rate: view.getFloat32(image + 64, true) } : { motion: b(model + 24) }),
        ...(motionSet && { motionSet }),
        ...(!image && w(model + 204) && { named: true }),
      },
    });
    // Moving NPCs with a saved position still draw, but the original
    // movement preview leaves them out of its static blockers.
    if (w(p) & 0x40000) continue;
    const circle = w(placement + 92);
    if (circle && !valid(circle, 16)) continue;
    const radius = (circle ? w(circle + 12) : model ? w(model + 100) >> 1 : 2048) + (w(hero + 100) >> 1);
    blockers.push({
      x: pos.x + (circle ? w(circle) : 0),
      y: pos.y + (circle ? w(circle + 4) : 0),
      z: pos.z + (circle ? w(circle + 8) : 0),
      radius,
    });
  }
  // LootableContainerManager provides the shape. Only disclose intact
  // containers and their positions, never the contents of the loot table.
  const containers: NonNullable<Field["place"]["containers"]> = [];
  const types = new Map<number, number>();
  if (b(zone + 0x476) && w(zone + 0x2750)) {
    let entry = w(0x02108e94);
    for (let i = 0; i < view.getUint16(0x02108e98, true) && valid(entry, 24); i++) {
      types.set(h(entry), (b(entry + 4) >> 4) & 7);
      entry = w(entry + 20);
    }
  }
  for (let i = 0; i < b(zone + 0x476); i++) {
    const p = w(zone + 0x478) + 0x368 * i;
    if (!valid(p, 48) || b(p + 2) || (floor && !local(p + 36))) continue;
    const at = point(p + 36);
    const type = types.get(h(p));
    if (type === 1 || type === 2) containers.push({ ...at, barrel: type === 2 });
    if (
      Math.hypot(at.x - w(hero + 68), at.z - w(hero + 76)) <= 4096 + 10 * STEP &&
      Math.abs(at.y - w(hero + 72)) < 8192
    )
      blockers.push({ ...at, pot: true });
  }
  let encounter = false;
  const active = w(resources + 0x36f8);
  if (valid(active, 4) && view.getUint16(active, true) === id) {
    const first = 0x70 + 12 * (h(active + 2) & 3);
    const candidates: FieldActor[] = [];
    for (let i = first; i < first + 12; i++) {
      const p = w(state + 8 + 4 * i);
      if (
        !valid(p, 0x188) ||
        !w(p + 8) ||
        h(p + 2) < 0 ||
        b(p + 190) === 2 ||
        w(p + 108) & 1 ||
        view.getUint16(p + 6, true) !== id ||
        (floor && !local(p + 68))
      )
        continue;
      const pos = point(p + 68),
        action = w(p + 20),
        rate = valid(action, 28) ? w(action + 24) : 0;
      const move = b(p + 24);
      const prior = w(p + 56) && c.fieldHistory.clocks[p]?.transition;
      candidates.push({
        ...pos,
        ...opacity(p, view, c.fieldHistory.clocks[p]?.faded),
        id: `monster/${i}`,
        yaw: w(p + 84),
        height: w(p + 104),
        // A Visit can replicate a monster without its local species record.
        body: {
          kind: "monster",
          species: h(p + 2),
          scale: h(p + 92),
          ...(!w(p + 0x180) && { missingData: true as const }),
        },
        activity: {
          kind: move === 0 ? "idle" : move === 1 ? "run" : "script",
          motion: move,
          ...(b(p + 25) & 1 && { once: true }),
          ...(prior && {
            transition: {
              from: prior.from,
              start: tick - prior.age - prior.duration,
              end: tick - prior.age,
              ...(prior.once && { once: true }),
            },
          }),
          speed: h(p + 178),
          start: origin(c, p, tick, rate),
        },
      });
      if (w(hero + 72) + w(hero + 104) < pos.y || pos.y + w(p + 104) < w(hero + 72)) continue;
      const flags = b(p + 0x17d),
        data = w(p + 0x184);
      const radius = (w(hero + 100) >> 1) + (valid(data, 10) ? h(data + 8) >> 1 : 2048);
      const distance = Math.hypot(pos.x - w(hero + 68), pos.z - w(hero + 76));
      if (flags & 6) blockers.push({ ...pos, boss: radius });
      else if (!(flags & 1) && distance <= radius + 4 * STEP) encounter = true;
    }
    const distance = (a: FieldActor) =>
      Math.hypot(a.x - w(hero + 68), a.y - w(hero + 72), a.z - w(hero + 76));
    const limit =
      7 -
      Array.from({ length: 4 }, (_, i) => w(state + 8 + 4 * i)).filter(
        (p) => valid(p, 8) && view.getUint16(p + 6, true) === id,
      ).length;
    const selected = new Set(
      candidates
        .slice()
        .reverse()
        .sort((a, b) => distance(a) - distance(b))
        .slice(0, limit),
    );
    actors.push(...candidates.filter((a) => selected.has(a)));
  }
  const train = w(state + 0x330);
  const flight: Field["flight"] =
    id === 10100 && valid(train, 0x184) && !(w(resources + 4) & 0x40000)
      ? {
          cars: [
            { ...point(train + 68), yaw: w(train + 84) },
            { ...point(train + 0x164), yaw: w(train + 0x170) },
            { ...point(train + 0x174), yaw: w(train + 0x180) },
          ],
          sway: view.getUint16(train + 0x14c, true),
          canLand: !!(h(train + 0x116) & 0x3e0),
        }
      : undefined;
  const boat = w(state + 0x32c);
  const wake: NonNullable<Field["ship"]>["wake"] = [];
  if (id === 10000) {
    // UpdateEffects walks live slots in order. The bow is attached to
    // object 0xc9. The trail has independent origins and wraps at sea.
    for (let i = 0; i < 16; i++) {
      const p = w(state + 8 + (0xd0 + i) * 4);
      if (!valid(p, 0xd4) || h(p + 0xb0) > 0) continue;
      const effect = w(p + 0xd0);
      if (effect !== 20 && effect !== 21) continue;
      const action = w(p + 20);
      if (!valid(action, 28)) continue;
      const start = origin(c, p, tick, w(action + 24));
      wake.push(effect === 20 ? { start } : { start, at: { ...point(p + 68), yaw: w(p + 84) } });
    }
  }
  const ship =
    valid(boat, 0x13e) && w(boat + 8) && !(w(boat + 108) & 1)
      ? {
          ...point(boat + 68),
          yaw: w(boat + 84),
          scale: h(boat + 92),
          sway: view.getUint16(boat + 0x13c, true),
          aboard: id === 10000,
          wake,
        }
      : undefined;
  // Field overlay availability is independent of movement prediction.
  // A message or a queued task can own input even on a walkable surface.
  const window = w(0x0210781c);
  const notice = fieldNotice(c, window, !!floor);
  const queued = (offset: number) => {
    const task = w(resources + offset);
    return valid(task, 3) && !!b(task + 2);
  };
  const group = c.fieldHistory.gathering;
  const spots: NonNullable<Field["place"]["gathering"]>["spots"] = [];
  if (group && !(valid(head, 1) && b(head) === 10) && !(w(resources + 4) & 2)) {
    for (let p = w(0x0210902c); valid(p, 24); p = w(p + 20)) {
      const order = group.order[p] ?? group.next;
      spots.push({ ...point(p + 4), order });
    }
  }
  const overlay = !(w(resources + 4) & 0x40);
  const menu =
    overlay &&
    !(valid(head, 1) && b(head) === 4) &&
    !(valid(window, 0x99c) && w(window + 0x998)) &&
    !b(state + 0x3fa) &&
    !(h(hero + 0xc4) & 0x7fff) &&
    !(valid(hero, 0x26d) && b(hero + 0x26c)) &&
    !queued(0x3710) &&
    !queued(0x3720) &&
    ![10, 20, 1, 16, 7, 11, 27, 4, 47, 9, 6, 42, 29, 30, 21, 43].some((i) => queued(0x3afc + 4 * i));
  const hit = c.fieldHistory.hits;
  const prompt = c.fieldHistory.prompts;
  const icon = b(resources + 0x36b5);
  const since = (time?: number) => (time === undefined ? tick : tick - ((w(0x02114e50) - time) >>> 0));
  const clock = prompt?.revealed[icon];
  const source = c.fieldHistory.daylight;
  const kind = b(resources + 0x36b4),
    target = h(resources + 0x36b6);
  const anchor =
    kind === 0
      ? `npc/${target}`
      : kind === 9
        ? `monster/${target}`
        : [10, 13].includes(kind)
          ? `party/${target}`
          : leader;
  // A service counter can have an interaction target without a drawn actor.
  // GetNPCPosition also checks the placement's third, invisible model.
  function promptTarget() {
    if (actors.some((a) => a.id === anchor)) return anchor;
    if (kind !== 0 || target < 0 || target >= 32) return;
    const npc = w(0x021075f4 + 12 + target * 4);
    if (!valid(npc, 32) || w(npc) & 0x8000) return;
    const sprite = w(npc + 20);
    const model = w(npc + 24) || w(npc + 28);
    const placement = w(npc + 12);
    const at = sprite ? sprite + 4 : model + 68;
    if (!valid(at, 12)) return;
    const pos = point(at);
    pos.y += 0x1800 + (valid(placement, 100) ? w(placement + 96) : 0);
    return pos;
  }
  const interaction = icon < 17 && promptTarget();
  let pieces =
    (stance || c.game.party_field_ready()) && h(hero + 180) === 393 && h(hero + 182) === 40
      ? contactPieces(c, map)
      : undefined;
  if (floor && pieces) {
    const stairs = floor.stairs.some((s) => s.up);
    pieces = pieces.filter((p) => (p[8] === 256 ? stairs : p[8] !== undefined && nearby.has(p[8])));
  }
  const followers: string[] = [];
  if (pieces) {
    for (let i = 1; i < Math.min(4, b(0x020f8af9)); i++) {
      const slot = b(0x020f8af5 + i);
      const id = `party/${slot}`;
      if (
        actors.some((a) => a.id === id && a.body.kind === "companion") &&
        w(w(state + 8 + 4 * slot)) & 0x1000
      )
        followers.push(id);
    }
  }
  const pose = {
    ...point(hero + 68),
    yaw: w(hero + 84),
    target: h(hero + 174),
    speed: h(hero + 178),
    moving: b(hero + 190) === 1,
  };
  const { focus, displayed } = c.fieldHistory.zone ?? {};
  const joining =
    !tick &&
    c.fieldStep &&
    focus &&
    displayed &&
    (focus.x !== displayed.focus.x || focus.y !== displayed.focus.y || focus.z !== displayed.focus.z) &&
    displayed.party.some((a) => a.id === leader);
  return {
    tick,
    place: {
      ...(joining && {
        displayed: { ...displayed, party: displayed.party.filter((p) => actors.some((a) => a.id === p.id)) },
      }),
      ...(!tick &&
        focus &&
        (joining || focus.x !== pose.x || focus.y !== pose.y || focus.z !== pose.z) && { focus }),
      id,
      map,
      minimap: text(zone + 0x26, 8),
      ...(atDoor.length > 1 && { atDoor }),
      ...(chart && { chart }),
      shadowAlpha: w(zone + 60),
      ...(b(camera + 0x1f8) && { swayTicks: c.fieldHistory.swayTicks ?? 0 }),
      ...(group &&
        spots.length && {
          gathering: { spots, updates: group.updates, irregular: group.irregular.slice() },
        }),
      ...(source && source.id !== id && { daylight: source }),
      sky: !(w(resources + 4) & 0x800),
      ...(w(zone + 0xf4) &&
        !(b(zone + 0x105) & 1) && {
          weather: {
            name: text(zone + 22, 16),
            // The first active draw starts at zero and scrolls afterwards.
            start: tick - Math.max(0, (c.fieldHistory.zone?.weather ?? 0) - 1),
            sheltered: (h(hero + 0x116) & 0x3e0) === 0x40,
          },
        }),
      elapsed: c.fieldHistory.zone?.elapsed ?? 0,
      // Town models are tinted once, when loaded. Outside, two lights
      // interpolate on every step, using the current time of day.
      time:
        (w(zone + 0x410) === 1 ? c.fieldHistory.zone?.time : undefined) ??
        view.getFloat32(state + 0x3cc, true),
      props,
      ...(containers.length && { containers }),
      chests,
      ...(floor && { floor }),
    },
    actors,
    ...(ship && { ship }),
    ...(flight && { flight }),
    ...(hit &&
      (w(0x02114e50) - hit.since) >>> 0 < 14 && {
        walkingEffect: { kind: hit.kind, start: since(hit.since), repeated: hit.repeated },
      }),
    ...(notice && { notice }),
    leader,
    steering: w(camera + 112),
    ...closeupCue(c, tick),
    menu,
    ...(valid(resources, 0x4084) &&
      w(resources + 0x4080) &&
      w(resources + 0x4078) >= 4 &&
      w(hero + 0x260) === -1 &&
      camera + 0x2c4 < view.byteLength &&
      b(camera + 0x2c4) === 1 && {
        tricks: Array.from({ length: 7 }, (_, i) => Math.max(0, view.getInt8(state + 0x2a04 + 0x2c8d + i))),
      }),
    ...(overlay &&
      view.getInt8(hero + 0x17c) <= 0 &&
      !head &&
      !(kind === 0 && w(resources + 4) & 8) &&
      interaction && {
        prompt: {
          kind,
          icon,
          target: interaction,
          start: since(clock?.start ?? prompt?.loaded),
          phase: clock?.phase ?? 0,
        },
      }),
    ...(pieces?.length && {
      contacts: {
        ...(followers.length && { followers }),
        pieces,
        pose,
        blockers,
        accepted,
        step: c.fieldStep,
        paused:
          stance || encounter || !!flight || !!ship?.aboard || nearTransition(c, pose.x, pose.y, pose.z),
      },
    }),
  };
}

// Only candidates already authorized for this room may be supplied. A
// spectator receives the owner's public body, never their party or props.
export function fieldGhosts(
  viewer: Console,
  field: Field,
  others: Iterable<{ console: Console; hero: string }>,
  previous: readonly string[] = [],
) {
  const origin = field.actors.find((a) => a.id === field.leader);
  const ghosts: FieldActor[] = [];
  const eligible = (c: Console) =>
    c.memory[0x02109da4] === 1 && c.game.party_field_ready() && readVitals(c)?.battle === false;
  if (!origin) return ghosts;
  // Reading party vitals is only necessary for a peer in the same place.
  let checkedViewer = false;
  for (const { console: c, hero } of others) {
    if (c === viewer || c.view.getUint16(zone, true) !== field.place.id) continue;
    if (!checkedViewer && !eligible(viewer)) return ghosts;
    checkedViewer = true;
    if (!eligible(c)) continue;
    const slot = heroSlot(c.view);
    if (slot >= 4 || c.memory[zone + 0x424]) continue;
    const actor = partyActor(c, field.tick, field.place.id, slot, slot);
    const camera = c.view.getUint32(state + 0x3b0, true);
    if (actor?.body.kind === "hero" && camera >= 0x02000000 && camera + 116 <= c.view.byteLength)
      ghosts.push({
        ...actor,
        id: `ghost/${hero}`,
        body: {
          kind: "ghost",
          look: actor.body.look,
          steering: c.view.getInt32(camera + 112, true),
          ...closeupCue(c, field.tick),
        },
      });
  }
  return nearestBy(
    ghosts,
    previous,
    (a) => a.id,
    (a) => Math.hypot(a.x - origin.x, a.y - origin.y, a.z - origin.z),
  );
}
