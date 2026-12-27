import type { Reader, Writer } from "./bytes.ts";
import { MODEL_CONFIG, validateDrawing } from "./commands.ts";
import { MODEL, readModel } from "./model.ts";

// A field scene is bound on entry. Until the composition changes, an
// instance only needs its transform and its joint/material animation time
// and blend. Other Heroes share our camera. Keep the mapping local to the
// immutable appearance so viewers can have different baselines.
type Layout = { fields: number[]; cameras: number[] };
const scenes = new WeakMap<Uint32Array, Layout>();
const heroes = new WeakMap<Uint32Array, Layout>();
function layout(words: Uint32Array, remote: boolean) {
  const layouts = remote ? heroes : scenes;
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
      if (remote) cameras.push(at + 1);
      else fields.push(at + 26, at + 27, at + 28);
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
export function writePose(out: Writer, now: Uint32Array, old: Uint32Array, remote: boolean) {
  if (old.length !== now.length || !old.length) return false;
  const start = out.length;
  const rig = layout(old, remote);
  let next = 0,
    camera = 0,
    last = -1;
  out.number(1);
  for (let k = 0; k < now.length; k++) {
    if (k === rig.cameras[camera]) {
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
  (remote ? heroes : scenes).set(now, rig);
  return true;
}

export function readPose(from: Reader, old: Uint32Array, remote: boolean) {
  if (!old.length) throw Error("No field appearance");
  const rig = layout(old, remote);
  const words = old.slice();
  let index = -1;
  for (let n = from.number(); n; n = from.number()) {
    index += n;
    const at = rig.fields[index];
    if (at === undefined) throw Error("Invalid pose");
    const bits = from.number();
    words[at] = (words[at] ?? 0) + ((bits >>> 1) ^ -(bits & 1));
  }
  (remote ? heroes : scenes).set(words, rig);
  return words;
}
