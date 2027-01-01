import type { PoseChange, SceneActor, SceneCast } from "@dqix/wire/scene-actor";
import { cue, eventString } from "./cue.ts";
import type { EventState } from "./event.ts";
import { required } from "./records.ts";
import { animate, type Stage } from "./stage.ts";

// A manual page freezes script waits. The model still plays through its
// queued gestures. Keep a second read position only while the clocks differ,
// never a second queue or a history of animation commands.
type Cursor = Omit<Parameters<typeof animate>[1], "animations"> & { skip: number };
export type Cursors = Record<number, Cursor>;

export function advanceClips(state: Stage, previous: Cursors | undefined, before?: Stage["actors"]) {
  const samples = new Map<number, Parameters<typeof animate>[1]>();
  for (const [key, actor] of Object.entries(state.actors)) {
    const slot = Number(key);
    const cursor = previous?.[slot];
    // On resume, a command can replace the actor in an occupied slot.
    if (before && (!cursor || before[slot] !== actor)) continue;
    if (!cursor && !actor.animations.length && (actor.playing ?? 0) <= 0) continue;
    const copy = { ...(cursor ?? actor), animations: actor.animations.slice(cursor?.skip ?? 0) };
    animate(state, copy);
    samples.set(slot, copy);
  }
  // The script can consume commands from the head on this same update.
  // Compute offsets after its advance, dropping cursors when it catches up.
  return () => {
    const next: Cursors = {};
    for (const [slot, { animations, playing, started, delay }] of samples) {
      const actor = required(state.actors[slot]);
      const skip = actor.animations.length - animations.length;
      if (!skip && playing === actor.playing && delay === actor.delay && started === actor.started) continue;
      next[slot] = {
        skip,
        ...(playing !== undefined && { playing }),
        ...(started !== undefined && { started }),
        ...(delay !== undefined && { delay }),
      };
    }
    return Object.keys(next).length ? next : undefined;
  };
}

export function poses(
  file: DataView,
  state: EventState,
  previous: SceneCast | undefined,
  tick: number,
  cursors?: Cursors,
) {
  const changes: PoseChange[] = [];
  for (const slot of Object.keys(previous ?? {}).map(Number))
    if (!state.actors[slot]) changes.push([slot, null]);
  for (const [key, actor] of Object.entries(state.actors)) {
    const slot = Number(key),
      old = previous?.[slot];
    const patch: Partial<SceneActor> = {};
    if (!old || old.object !== actor.object || old.kind !== actor.kind || old.npc !== actor.npc) {
      if (old) changes.push([slot, null]);
      Object.assign(patch, { kind: actor.kind, object: actor.object, npc: actor.npc });
    }
    const initial = patch.object !== undefined;
    // Setup sprites (kind 3) get their name from the 566 cue.
    if (actor.npc !== null) {
      const sprite = actor.sprite === undefined ? undefined : eventString(file, actor.sprite);
      if (sprite !== (initial ? undefined : old?.sprite)) patch.sprite = sprite ?? null;
    }
    // The script has already resolved explicit slots and missing targets.
    // Send the object number, with a JSON-safe clear on detachment.
    if (actor.attached !== (initial ? undefined : old?.attached)) patch.attached = actor.attached ?? null;
    for (const channel of ["position", "rotation", "scale"] as const) {
      const vector = actor[channel];
      if (initial || vector.some((n, i) => n !== old?.[channel][i])) patch[channel] = vector.slice();
    }
    for (const channel of ["alpha", "radius"] as const) {
      const value = required(actor[channel][0]);
      if (initial || old?.[channel] !== value) patch[channel] = value;
    }
    const cursor = cursors?.[slot];
    if ((cursor ?? actor).started) {
      const { args } = cue(file, state, required(actor.animations[cursor?.skip ?? 0]));
      const flags = Number(args[2]);
      patch.clip = {
        name: String(args[1]),
        start: tick,
        once: !!(flags & 1),
        ...(flags & 16 && { blend: true as const }),
      };
    }
    if (Object.keys(patch).length) changes.push([slot, patch]);
  }
  return changes;
}
