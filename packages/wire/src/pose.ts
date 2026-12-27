import type { Reader, Writer } from "./bytes.ts";
import { MODEL_CONFIG, validateDrawing } from "./commands.ts";
import { MODEL, readModel } from "./model.ts";

// A pose only changes values, so the next immutable drawing can reuse
// the same word offsets. A regular delta always gets a fresh layout.
type Layout = { fields: number[]; cameras: number[] };
const layouts = new WeakMap<Uint32Array, Layout>();
function layout(words: Uint32Array) {
  const known = layouts.get(words);
  if (known) return known;
  validateDrawing(words);
  const fields: number[] = [];
  const cameras: number[] = [];
  for (let at = 0; at < words.length; ) {
    const tag = words[at] ?? 0;
    const end = at + 1 + (tag >>> 8);
    if (tag === MODEL_CONFIG) {
      // View and projection occupy the first 28 words. Keep lighting
      // fixed. A following 4x3 matrix places this instance in the scene.
      cameras.push(at + 1);
      fields.push(at + 26, at + 27, at + 28);
      if (words[end] === 0xc19) for (let j = 1; j <= 12; j++) fields.push(end + j);
    } else if ((tag & 255) === MODEL) {
      readModel(words, at, undefined, (time) => fields.push(time, time + 1));
    }
    at = end;
  }
  const result = { fields, cameras };
  layouts.set(words, result);
  return result;
}

// Marker 1 is a pose. Zero still repeats a drawing. A new light, mesh,
// clip selection or visibility change needs the regular drawing delta.
export function writePose(out: Writer, now: Uint32Array, old: Uint32Array, projected: boolean) {
  if (old.length !== now.length || !old.length) return false;
  const start = out.length;
  const rig = layout(old);
  let next = 0,
    camera = 0,
    last = -1;
  out.number(1);
  for (let k = 0; k < now.length; k++) {
    // inCamera replaces all 28 words for other Heroes. Inn guests
    // and the local drawing always need their own camera.
    if (projected && k === rig.cameras[camera]) {
      next += 3; // camera translation
      k += 27;
      camera++;
      continue;
    }
    const delta = ((now[k] ?? 0) - (old[k] ?? 0)) | 0;
    if (k === rig.fields[next]) {
      if (delta) {
        out.number(next - last);
        out.number((delta << 1) ^ (delta >> 31));
        last = next;
      }
      next++;
    } else if (delta) {
      out.cut(start);
      return false;
    }
  }
  out.number(0);
  layouts.set(now, rig);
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
