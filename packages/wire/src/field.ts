import type { Look } from "./appearance.ts";
import type { Field, FieldActor, FieldChange } from "./facts.ts";
import { slots } from "./menu.ts";

type Rule = (value: unknown) => boolean;
const int = Number.isSafeInteger;
const num = Number.isFinite;
const bool = (v: unknown) => typeof v === "boolean";
const text = (v: unknown) => typeof v === "string" && v.length <= 5120;
const one =
  (...values: unknown[]): Rule =>
  (v) =>
    values.includes(v);
const optional =
  (check: Rule): Rule =>
  (v) =>
    v === undefined || check(v);
const list =
  (check: Rule, min = 0, max = 65536): Rule =>
  (v) =>
    Array.isArray(v) && v.length >= min && v.length <= max && v.every(check);
function record(v: unknown): v is Record<string, unknown> {
  return typeof v === "object" && !!v && !Array.isArray(v);
}
function shape<T = Record<string, unknown>>(fields: Record<keyof T, Rule>): Rule {
  const entries = Object.entries<Rule>(fields);
  return (v) =>
    record(v) &&
    Object.keys(v).every((k) => Object.hasOwn(fields, k)) &&
    entries.every(([k, check]) => check(v[k]));
}

const xyz = { x: int, y: int, z: int };
const facing = { ...xyz, yaw: int };
const point = shape(xyz);
const look = shape<Look>({
  gender: int,
  width: int,
  height: int,
  face: int,
  hair: int,
  hairColour: int,
  eyes: int,
  skin: int,
  arms: int,
  colour: int,
  worn: shape(Object.fromEntries(slots.map((slot) => [slot, optional(int)]))),
});
const closeup = optional(shape({ start: int, approach: bool, from: int }));
const dressed = shape({ kind: one("hero", "companion", "guest", "visitor"), look });
const ghost = shape({ kind: one("ghost"), look, steering: int, closeup });
const npc = shape({
  kind: one("npc"),
  style: text,
  tint: optional(int),
  compact: optional(bool),
  scale: optional(int),
  sleepYaw: optional(int),
});
const monster = shape<Extract<FieldActor["body"], { kind: "monster" }>>({
  kind: one("monster"),
  species: int,
  variant: optional(int),
  scale: int,
  missingData: optional(one(true)),
});
const object = shape({ kind: one("ride", "object"), model: int });
const halo = shape(facing);
const pose = {
  ...facing,
  id: text,
  height: int,
  opacity: optional(int),
  floating: optional(bool),
  alwaysVisible: optional(bool),
  halo: optional((v: unknown) => v === true || halo(v)),
  wings: optional(shape({ flying: bool, start: num })),
  activity: shape<FieldActor["activity"]>({
    kind: one("idle", "run", "walk", "climb", "ride", "gesture", "script"),
    start: num,
    speed: num,
    gesture: optional(int),
    motion: optional(int),
    motionSet: optional(text),
    named: optional(bool),
    phase: optional(one("enter", "loop", "exit")),
    reverse: optional(bool),
    once: optional(bool),
    rate: optional(num),
    transition: optional(
      shape({
        from: (v) => int(v) || one("idle", "run", "walk")(v),
        start: num,
        end: num,
        once: optional(bool),
      }),
    ),
    ladder: optional(shape({ alpha: int, ground: optional(int) })),
  }),
};
const actor = shape<FieldActor>({
  ...pose,
  body: (v) => dressed(v) || ghost(v) || npc(v) || monster(v) || object(v),
});
const blockers = [
  shape({ ...xyz, radius: int }),
  shape({ ...xyz, boss: int }),
  shape({ ...xyz, pot: one(true) }),
  shape({ ...xyz, chest: int, closed: bool }),
];
const check = shape<Field>({
  tick: int,
  leader: text,
  menu: bool,
  tricks: optional(list((v) => typeof v === "number" && int(v) && v >= 0 && v <= 127, 7, 7)),
  steering: int,
  closeup,
  travel: optional(int),
  actors: list(actor, 1),
  place: shape<Field["place"]>({
    id: int,
    map: text,
    minimap: text,
    focus: optional(point),
    displayed: optional(
      shape({
        arriving: optional(list(text, 1, 4)),
        promptFocus: optional(point),
        focus: point,
        elapsed: num,
        party: list(shape(pose), 1, 4),
      }),
    ),
    atDoor: optional(list(int)),
    chart: optional(
      shape({
        x: int,
        y: int,
        colours: list(int, 4, 4),
        initial: optional(shape({ x: int, y: int })),
        dock: optional(shape({ x: int, z: int })),
      }),
    ),
    sky: bool,
    shadowAlpha: int,
    daylight: optional(shape({ id: int, time: num })),
    elapsed: num,
    entry: optional(int),
    swayTicks: optional(int),
    gathering: optional(
      shape({ spots: list(shape({ ...xyz, order: int })), updates: int, irregular: list(list(int, 2, 2)) }),
    ),
    weather: optional(shape({ name: text, start: int, sheltered: bool })),
    floor: optional(
      shape({
        instance: optional(text),
        level: int,
        environment: int,
        eastEdge: optional(int),
        cells: list(shape({ index: int, variant: int, rotation: int })),
        stairs: list(shape({ ...facing, up: bool, group: int })),
        revealed: list(shape({ index: int, variant: int })),
      }),
    ),
    time: num,
    props: list(
      shape({ ...facing, group: int, entry: int, scale: point, alpha: optional(int), state: optional(int) }),
    ),
    containers: optional(list(shape({ ...xyz, barrel: bool }))),
    chests: list(shape({ ...facing, id: int, lid: int, blue: bool, closed: bool })),
  }),
  flight: optional(shape({ cars: list(shape(facing), 3, 3), sway: num, canLand: bool })),
  ship: optional(
    shape({
      ...facing,
      scale: num,
      sway: num,
      aboard: bool,
      wake: list(shape({ start: num, at: optional(shape(facing)) })),
    }),
  ),
  walkingEffect: optional(shape({ kind: int, start: int, repeated: bool })),
  notice: optional(shape({ kind: one("floor", "pickup"), text })),
  prompt: optional(
    shape({ kind: int, icon: int, target: (v) => text(v) || point(v), start: int, phase: int }),
  ),
  contacts: optional(
    shape({
      followers: optional(list(text, 0, 3)),
      pieces: list(list(int, 7, 9)),
      accepted: int,
      step: bool,
      paused: bool,
      pose: shape({
        ...facing,
        target: int,
        speed: int,
        moving: bool,
        paused: optional(bool),
        stopped: optional(bool),
        fall: optional(int),
        surface: optional(list(int, 2, 2)),
      }),
      blockers: list((v) => blockers.some((rule) => rule(v))),
    }),
  ),
});

export function validField(value: unknown): value is Field {
  if (!check(value)) return false;
  const { actors, leader, prompt } = value as Field;
  const ids = new Set(actors.map((a) => a.id));
  const followers = (value as Field).contacts?.followers;
  if (
    followers &&
    (new Set(followers).size !== followers.length ||
      followers.some((id) => !actors.some((a) => a.id === id && a.body.kind === "companion")))
  )
    return false;
  return (
    ids.size === actors.length &&
    ids.has(leader) &&
    (typeof prompt?.target !== "string" || ids.has(prompt.target))
  );
}

// Field facts contain no nulls. Replacing lists as a unit keeps removals and
// reordering unambiguous. Preserve actor bodies during ordinary movement.
function changes(old: Record<string, unknown>, next: Record<string, unknown>) {
  const result: Record<string, unknown> = {};
  for (const key of Object.keys(old)) if (!Object.hasOwn(next, key)) result[key] = null;
  for (const key of Object.keys(next)) {
    const value = next[key];
    const before = old[key];
    if (value === before) continue;
    if (record(before) && record(value)) {
      const edit = changes(before, value);
      if (Object.keys(edit).length) result[key] = edit;
    } else if (!Array.isArray(value) || JSON.stringify(before) !== JSON.stringify(value)) result[key] = value;
  }
  return result;
}

export function fieldChange(next: Field, previous?: Field): FieldChange {
  if (
    !previous ||
    previous.tick + 1 !== next.tick ||
    previous.place.id !== next.place.id ||
    next.place.floor?.instance !== previous.place.floor?.instance
  ) {
    // Validate a new source once. During playback the decoder still checks
    // every reconstructed snapshot before exposing it to the renderer.
    if (!validField(next)) throw Error("Invalid field facts");
    return { start: next };
  }
  const { actors, ...rest } = next;
  const { actors: prior, ...base } = previous;
  const delta = changes(base, rest);
  if (actors.length !== prior.length || actors.some((a, i) => a.id !== prior[i]?.id)) delta.actors = actors;
  else {
    const rows = actors.map((a, i) => changes(prior[i] ?? {}, a));
    if (rows.some((row) => Object.keys(row).length)) delta.actors = rows;
  }
  // During speech most updates advance only the two clocks. The tick
  // always advances by one, so keep just its baseline and the zone time.
  if (
    Object.keys(delta).length === 2 &&
    record(delta.place) &&
    Object.keys(delta.place).length === 1 &&
    delta.place.elapsed !== undefined
  )
    return [previous.tick, next.place.elapsed];
  return { after: previous.tick, changes: delta };
}

function apply(old: Record<string, unknown>, edit: Record<string, unknown>) {
  const result = { ...old };
  for (const [key, value] of Object.entries(edit)) {
    if (key === "__proto__") throw Error("Invalid field key");
    const before = old[key];
    if (value === null) {
      if (!Object.hasOwn(old, key)) throw Error("Unknown field key");
      delete result[key];
    } else result[key] = record(before) && record(value) ? apply(before, value) : value;
  }
  return result;
}

// Decode against the last committed sample only. Validate the entire candidate
// before exposing it, leaving the baseline intact on any failure.
export function applyField(change: unknown, previous?: Field): Field {
  if (Array.isArray(change) && change.length === 2 && previous)
    change = { after: change[0], changes: { tick: previous.tick + 1, place: { elapsed: change[1] } } };
  if (!record(change)) throw Error("Invalid field change");
  const keys = Object.keys(change).length;
  if (keys === 1 && validField(change.start)) return change.start;
  if (keys !== 2 || !previous || change.after !== previous.tick || !record(change.changes))
    throw Error("Missing field baseline");
  const { actors, ...rest } = change.changes;
  const field = apply(previous, rest);
  if (actors !== undefined) {
    if (!Array.isArray(actors)) throw Error("Invalid field roster");
    field.actors = actors.map((a, i) => {
      const old = previous.actors[i];
      if (record(a) && !Object.hasOwn(a, "id") && old && actors.length === previous.actors.length)
        return apply(old, a);
      return a;
    });
  }
  if (
    !validField(field) ||
    field.tick !== previous.tick + 1 ||
    field.place.id !== previous.place.id ||
    field.place.floor?.instance !== previous.place.floor?.instance
  )
    throw Error("Invalid field update");
  return field;
}
