import { instructions } from "@dqix/rom/battle-motion";
import { latin1, view } from "@dqix/rom/rom";
import { dictionary, name } from "./materials.ts";
export type Clip = { bytes: Uint8Array; speed: number; start?: number; end?: number };
export function first(file: Uint8Array) {
  const d = view(file),
    section = d.getUint32(16, true),
    dict = section + 8;
  const table = dict + d.getUint16(dict + 6, true);
  const offset = dictionary(d, dict, (q) => d.getUint32(q, true))[0];
  if (offset === undefined) throw Error("Missing model or clip");
  return {
    key: name(d, table + d.getUint16(table + 2, true)).replace(/\0+$/, ""),
    data: file.subarray(section + offset),
  };
}

export function clips(parts: Uint8Array[], effect = false) {
  const result = new Map<string, Clip>();
  const settings = new Map<string, Omit<Clip, "bytes">>();
  for (const file of parts) {
    if (latin1(file.subarray(0, 4)) === "BCA0") {
      const { key, data } = first(file);
      if (!result.has(key)) result.set(key, { bytes: data, speed: 0.25 });
    } else if (file.length >= 18 && view(file).getUint16(16, true) === 100) {
      for (const { op, args } of instructions(file))
        if (op === 102 && typeof args[0] === "string" && typeof args[3] === "number")
          settings.set(args[0], { start: Number(args[1]), end: Number(args[2]), speed: args[3] });
    }
  }
  // Effects can name their sole playback range independently of the joint track.
  const range = effect && settings.size === 1 ? settings.values().next().value : undefined;
  for (const [key, clip] of result) Object.assign(clip, settings.get(key) ?? range);
  // One joint track can have distinct playback ranges for a short swing
  // and a lunge. The action names the range when it starts the effect.
  const source = result.size === 1 && result.values().next().value;
  if (source && effect)
    for (const [key, limits] of settings) result.set(key, { bytes: source.bytes, ...limits });
  return result;
}
