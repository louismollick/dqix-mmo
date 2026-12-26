import type { Rom } from "@dqix/rom/rom";
import { bind, PlayerModel } from "./animation.ts";

// Represent a source pose as normal drawing commands with references to
// verified joints. Compare these against the previous compact drawing just
// like any other commands. Meshes, materials and camera are still explicit.
const POSE = 0x13a0;
const JOINT = 0x80;
const SKIN = 0x90;
export const posed = (words: Uint32Array) => words[0] === POSE;
export type Motion = {
  body: string;
  cloth: string;
  clip: string;
  second: string;
  t: number;
  u: number;
  weight: number;
};
const readers = new WeakMap<Rom, PlayerModel>();
function reader(rom: Rom) {
  let actor = readers.get(rom);
  if (!actor) {
    actor = new PlayerModel(rom);
    readers.set(rom, actor);
  }
  return actor;
}

function asset(id: string) {
  return id ? id.split(".").map(Number) : [0, 0, 0, 0];
}

// Several Heroes can use the same animation clocks in a tick. Share only
// verified results from this ROM. Camera, gear commands and skin can still
// differ, so only an identical drawing can skip the matrix checks.
type Sample = Motion & { parts: number[][]; full: Uint32Array; pose: Uint32Array };
const samples = new WeakMap<Rom, Sample[]>();

export function pack(rom: Rom, full: Uint32Array, { body, cloth, clip, second, t, u, weight }: Motion) {
  const actor = reader(rom);
  const recent = samples.get(rom) ?? [];
  const known = recent.find(
    (s) =>
      s.t === t &&
      s.u === u &&
      s.weight === weight &&
      s.clip === clip &&
      s.second === second &&
      s.body === body &&
      s.cloth === cloth,
  );
  if (known && known.full.length === full.length) {
    let i = 0;
    while (i < full.length && full[i] === known.full[i]) i++;
    if (i === full.length) return known.pose.slice();
  }
  const parts = known?.parts ?? actor.pose([body, clip, t, second || 0, u, weight], cloth);
  const offsets = bind(full, parts);
  const labels = new Map<number, number>();
  function check(at: number, values: number[], token: number) {
    for (let i = 0; i < values.length; i++) {
      const value = values[i];
      if (value === undefined || full[at + i] !== value >>> 0) throw Error("Pose mismatch");
    }
    labels.set(at - 1, token);
  }
  for (const [i, at] of offsets.entries()) {
    const n = i % parts.length;
    const values = parts[n];
    if (!values) throw Error("Missing joint");
    check(at, values, JOINT + n + (parts.length === 11 && n > 0 ? 3 : 2));
  }
  for (const { at, v } of actor.skin(full, parts, body, cloth)) check(at, v, SKIN);
  const result = new Uint32Array(20 + full.length);
  result.set([POSE, ...asset(body), ...asset(cloth), ...asset(clip), ...asset(second), t, u, weight]);
  let n = 20;
  for (let i = 0; i < full.length; ) {
    const h = full[i] ?? 0;
    const next = i + 1 + (h >>> 8);
    const tag = labels.get(i);
    if (tag) {
      result[n++] = tag;
      i = next;
    } else {
      // Copy short commands directly, without allocating a view per command.
      while (i < next) result[n++] = full[i++] ?? 0;
    }
  }
  const pose = result.subarray(0, n);
  // Keep private copies, bounded to about 256 KiB of command words per ROM.
  if (!known && full.length <= 2048) {
    if (!recent.length) samples.set(rom, recent);
    if (recent.length === 16) recent.shift();
    recent.push({ body, cloth, clip, second, t, u, weight, parts, full: full.slice(), pose: pose.slice() });
  }
  return pose;
}

export function expand(rom: Rom, words: Uint32Array) {
  const name = (at: number) => words.subarray(at, at + 4).join(".");
  const body = name(1),
    cloth = name(5);
  const actor = reader(rom);
  const parts = actor.pose(
    [body, name(9), words[17] ?? 0, words[13] ? name(13) : 0, words[18] ?? 0, words[19] ?? 0],
    cloth,
  );
  const out = new Uint32Array(words.length + 512);
  let n = 0;
  for (let i = 20; i < words.length; ) {
    const h = words[i] ?? 0;
    if (h === SKIN) {
      out[n] = 0xc17;
      n += 13;
    } else if (h >= JOINT + 2 && h <= JOINT + 13) {
      const node = h - JOINT;
      const values = parts[node - (parts.length === 11 && node > 3 ? 3 : 2)];
      if (!values) throw Error("Missing pose joint");
      out[n++] = values.length === 12 ? 0xc19 : values.length === 9 ? 0x91a : 0x31c;
      out.set(values, n);
      n += values.length;
    } else {
      const size = 1 + (h >>> 8);
      out.set(words.subarray(i, i + size), n);
      n += size;
    }
    i += 1 + (h >>> 8);
  }
  const drawing = out.subarray(0, n);
  for (const { at, v } of actor.skin(drawing, parts, body, cloth)) drawing.set(v, at);
  return drawing;
}
