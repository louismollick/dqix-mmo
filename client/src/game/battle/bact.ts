import { latin1, view } from "@dqix/rom/rom";

export type Instruction = { op: number; args: (string | number | null)[] };

/** The action and animation directories use Script's two-bit argument tags.
 * These are visual programs. No battle conditions or rules are evaluated here. */
export function instructions(bytes: Uint8Array): Instruction[] {
  const d = view(bytes);
  const u32 = (at: number) => d.getUint32(at, true);
  const strings = u32(4),
    end = strings + u32(8),
    count = u32(0);
  if (strings < 16 || end > bytes.length || count > (strings - 16) / 4) throw Error("Invalid action header");
  let at = 16;
  const code: Instruction[] = [];
  for (let i = 0; i < count; i++) {
    const op = d.getUint16(at, true);
    const n = d.getUint8(at + 2);
    const argsAt = at + ((3 + Math.ceil(n / 4) + 3) & ~3);
    const next = argsAt + n * 4;
    if (next > strings || n > 128) throw Error("Invalid action arguments");
    const args = Array.from({ length: n }, (_, j) => {
      const tag = (d.getUint8(at + 3 + (j >> 2)) >> ((j & 3) * 2)) & 3;
      const p = argsAt + 4 * j;
      const value = d.getInt32(p, true);
      if (tag === 1) return value;
      if (tag === 2) return d.getFloat32(p, true);
      if (tag !== 0) throw Error("Unknown action argument");
      if (value === -1) return "";
      if (value === -2) return null;
      const start = strings + value;
      if (start < strings || start >= end) throw Error("Invalid action string");
      const zero = bytes.indexOf(0, start);
      if (zero < 0 || zero >= end) throw Error("Unterminated action string");
      return latin1(bytes.subarray(start, zero));
    });
    code.push({ op, args });
    at = next;
  }
  return code;
}

export type Cue = {
  at: number;
  motion?: string;
  camera?: number;
  effect?: string;
  anchor?: number;
};

// StageBattleAction frames the actor and target immediately unless the
// script owns the opening shot. Script execution begins one update later.
export function shotDelay(program: Instruction[]) {
  const shot = program.findIndex(({ op }) => op === 12);
  const result = program.findIndex(({ op }) => op === 7 || op === 61);
  if (result >= 0 && shot > result) return 0;
  const scripted =
    (shot >= 0 && program[shot]?.args[0] !== 10) || program.some(({ op }) => op === 32 || op === 34);
  if (!scripted) return 0;
  let updates = 1;
  let loading = false;
  for (const { op } of program) {
    if (op === 12 || op === 32 || op === 34) break;
    if (op === 18 || op === 29) loading = true;
    // Files queued together are ready on the next loader update.
    if (op === 19 && loading) {
      updates++;
      loading = false;
    }
  }
  return updates;
}

// An isolated party member can play an animation and show a result without
// leaving the lineup. Resetting the view stops the camera, not the clip.
export function actorShot(program: Instruction[], step: number, updates: number) {
  let visible = false,
    alone = false;
  let motion: string | undefined;
  let view: { drop: number; scale: number } | undefined;
  let at = 0;
  for (const {
    op,
    args: [a, b, , drop, scale],
  } of program) {
    if (op === 22) {
      if (a === 4) {
        alone = b === 0;
        visible = !alone;
      } else if (a === 7 || a === 23) visible = b === 1;
      else if (b) return;
    } else if (op === 3 && a === 7 && typeof b === "string") {
      motion = b;
    } else if (op === 12) {
      if (a === 10) {
        updates = Math.min(updates, at);
        break;
      }
      if (a !== 5 && a !== 13) return;
      view = { drop: Number(drop ?? 0), scale: Number(scale ?? (a === 5 ? 1.8 : 0)) };
    } else if (op === 67) {
      // The default instantaneous result is applied, then withdrawn from
      // the display queue before the next command can advance.
      at += 2;
    } else if (op === 8 && typeof a === "number") {
      at += Math.ceil(a / step);
    } else if (op !== 7) return;
  }
  if (visible && alone && view && motion) return { ...view, motion, updates };
}

// Some party actions cut from the user to a single ally. Clip completion
// drives the cut. Effects after the result start on its observed tick, even
// when the game is already fading to white.
export function partyCast(
  program: Instruction[],
  duration: (motion: string) => number | undefined,
  step: number,
  updates: number,
  resultAge: number | undefined,
  refresh: boolean,
) {
  const subject = program.findIndex((c) => c.op === 12 && c.args[0] === 5);
  if (subject < 0) return;
  const cut = program.findIndex((c) => c.op === 12 && c.args[0] === 6);
  // Automatic recovery keeps the field stance, with no cast animation.
  const recovery = cut < 0 && program.some((c) => c.op === 66) && !program.some((c) => c.op === 3);
  const target = recovery ? subject : cut;
  if (target < subject) return;
  const opening = program.slice(subject, target);
  const motion = opening.find((c) => c.op === 3 && c.args[0] === 7)?.args[1];
  if (!recovery && !opening.some((c) => c.op === 26 && c.args[0] === 7 && c.args.length === 1)) return;
  const length = recovery ? -1 : typeof motion === "string" ? duration(motion) : undefined;
  if (length === undefined) return;
  const elapsed = updates - length - 2;
  const onTarget = elapsed >= 0;
  const shot = program[onTarget ? target : subject];
  if (!shot) return;
  const effects: { key: string; age: number; range?: string }[] = [];
  let fade = 0,
    hidden = false,
    returning = false;
  if (onTarget) {
    let at = 0;
    const files = new Map<number, string>();
    for (const {
      op,
      args: [a, b],
    } of program)
      if (op === 20 && typeof a === "number" && typeof b === "string") files.set(a, b);
    for (const {
      op,
      args: [a, b, range],
    } of program.slice(target + 1)) {
      if (op === 61) {
        if (resultAge === undefined || resultAge < 0) break;
        at = elapsed - resultAge;
      }
      if (at > elapsed || op === 11 || op === 12) break;
      if (op === 8) at += Math.ceil(Number(a) / step);
      if (op === 21 || op === 66) {
        const key = files.get(Number(a));
        if (key) effects.push({ key, age: elapsed - at, ...(typeof range === "string" && { range }) });
      }
      if (op === 44) {
        const from = fade;
        const sample = (age: number) =>
          Math.trunc(from + (Number(a) - from) * Math.min(1, (age * step) / Number(b)));
        // Master brightness changes on the second refresh. Geometry for
        // a fully white screen has already been skipped on the first.
        fade = sample(elapsed - at + Number(refresh));
        hidden = sample(elapsed - at + 1) === 16;
        returning = !hidden && sample(elapsed - at) === 16;
      }
    }
  }
  return {
    motion: onTarget || typeof motion !== "string" ? "stand" : motion,
    recovery,
    hideWeapon:
      !onTarget && program.slice(0, subject).some((c) => c.op === 22 && c.args[0] === 34 && c.args[1] === 0),
    onTarget,
    effects,
    fade,
    hidden,
    returning,
    updates: onTarget ? elapsed + 1 : updates,
    drop: Number(shot.args[3] ?? 0),
    scale: Number(shot.args[4] ?? 1.8),
  };
}

/** A visual timeline only. A wait on a result is resolved by the observed
 * impact tick, never by applying an action locally. */
export function timeline(program: Instruction[], impact: number | undefined) {
  const effects = new Map<number, string>();
  const cues: Cue[] = [];
  let at = 0,
    motion = 0;
  for (const {
    op,
    args: [a, b],
  } of program) {
    switch (op) {
      case 3:
        if (a === 7 && typeof b === "string") {
          cues.push({ at, motion: b });
          motion = at;
        }
        break;
      case 8:
        if (typeof a === "number") at += Math.round(a * 0.06);
        break;
      case 12:
        if (typeof a === "number") cues.push({ at, camera: a });
        break;
      case 20:
        if (typeof a === "number" && typeof b === "string") effects.set(a, b);
        break;
      case 21: {
        const effect = typeof a === "number" && effects.get(a);
        if (effect && typeof b === "number") cues.push({ at, effect, anchor: b });
        break;
      }
      case 66: {
        const effect = typeof a === "number" && effects.get(a);
        if (effect) cues.push({ at, effect, anchor: 0 });
        break;
      }
      case 26:
        if (typeof b === "number" && b > 1) at = Math.max(at, motion + Math.round(b * 0.06));
        break;
      case 61:
        if (impact === undefined) return cues;
        // Script waits can end on a camera or a motion boundary. Re-anchor
        // pending target effects when the original publishes the impact.
        for (const cue of cues) {
          if (cue.effect && cue.anchor !== 26) cue.at = Math.max(0, impact - (at - cue.at));
        }
        at = impact;
        break;
    }
  }
  return cues;
}
