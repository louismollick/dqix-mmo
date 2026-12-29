import type { Reader, Writer } from "./bytes.ts";
import { MODEL_CONFIG, validateDrawing } from "./commands.ts";
import { MODEL, readModel } from "./model.ts";

// A pose only changes values, so the next immutable drawing can reuse
// the same word offsets. A regular delta always gets a fresh layout.
type Layout = { fields: number[] };
const layouts = new WeakMap<Uint32Array, Layout>();
function layout(words: Uint32Array) {
  const known = layouts.get(words);
  if (known) return known;
  validateDrawing(words);
  const fields: number[] = [];
  for (let at = 0; at < words.length; ) {
    const tag = words[at] ?? 0;
    const end = at + 1 + (tag >>> 8);
    if (tag === MODEL_CONFIG) {
      // View and projection occupy the first 28 words. Keep lighting
      // fixed. A following 4x3 matrix places this instance in the scene.
      fields.push(at + 26, at + 27, at + 28);
      if (words[end] === 0xc19) for (let j = 1; j <= 12; j++) fields.push(end + j);
    } else if ((tag & 255) === MODEL) {
      readModel(words, at, undefined, (time) => fields.push(time, time + 1));
    }
    at = end;
  }
  const result = { fields };
  layouts.set(words, result);
  return result;
}

// Compare the fixed spans between pose fields. This also proves that the
// drawing still names exactly the same meshes, materials and texture slots.
export function poseLayout(now: Uint32Array, old: Uint32Array) {
  if (old.length !== now.length || !old.length) return;
  const rig = layout(old);
  let start = 0;
  for (let i = 0; i <= rig.fields.length; i++) {
    const field = rig.fields[i] ?? now.length;
    for (let k = start; k < field; k++) if (now[k] !== old[k]) return;
    start = field + 1;
  }
  layouts.set(now, rig);
  return rig;
}

// Marker 1 is a pose. Zero still repeats a drawing. A new light, mesh,
// clip selection or visibility change needs the regular drawing delta.
export function writePose(out: Writer, now: Uint32Array, old: Uint32Array) {
  const rig = poseLayout(now, old);
  if (!rig) return false;
  let last = -1;
  out.number(1);
  for (let next = 0; next < rig.fields.length; next++) {
    const k = rig.fields[next] ?? 0;
    const delta = ((now[k] ?? 0) - (old[k] ?? 0)) | 0;
    if (delta) {
      out.number(next - last);
      out.number((delta << 1) ^ (delta >> 31));
      last = next;
    }
  }
  out.number(0);
  return true;
}

export function readPose(from: Reader, old: Uint32Array) {
  if (!old.length) throw Error("Missing pose baseline");
  const rig = layout(old);
  const words = old.slice();
  let index = -1;
  for (let n = from.number(); n; n = from.number()) {
    index += n;
    const at = rig.fields[index];
    if (at === undefined) throw Error("Invalid pose");
    const bits = from.number();
    words[at] = (words[at] ?? 0) + ((bits >>> 1) ^ -(bits & 1));
  }
  layouts.set(words, rig);
  return words;
}
