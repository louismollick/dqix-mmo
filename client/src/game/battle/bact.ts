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
