import { Q } from "@dqix/rom/contact";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";

// Read root files only. Nested directories have no member index of their own.
export function archive(rom: Rom, path: string) {
  const bytes = rom.file(path),
    data = view(bytes);
  const names = 24 + data.getUint32(20, true);
  let at = names + data.getUint32(names, true);
  const members = unfold(bytes);
  const files = [];
  let index = data.getUint16(names + 4, true);
  for (let n = data.getUint8(at++); n; n = data.getUint8(at++)) {
    if (n & 128) {
      at += (n & 127) + 2;
      continue;
    }
    const open = members[index];
    if (!open) throw Error("Invalid map directory");
    const name = latin1(bytes.subarray(at, at + n));
    at += n;
    files.push({
      name,
      index: index++,
      read() {
        const part = open()[0];
        if (!part) throw Error(`Missing ${name} in ${path}`);
        return part;
      },
    });
  }
  return files;
}

// Packed parameter types, aligned word values and a relative string pool.
export function* commands(bytes: Uint8Array) {
  const data = view(bytes),
    pool = data.getUint32(4, true);
  let at = 16;
  for (let n = data.getUint32(0, true); n > 0; n--) {
    const op = data.getUint16(at, true),
      count = data.getUint8(at + 2);
    const base = at + 4 * Math.ceil((3 + count / 4) / 4);
    const args = Array.from({ length: count }, (_, i) => {
      const kind = (data.getUint8(at + 3 + (i >> 2)) >> ((i & 3) * 2)) & 3;
      const offset = base + i * 4;
      if (kind === 2) return data.getFloat32(offset, true);
      const value = data.getInt32(offset, true);
      if (kind === 1) return value;
      if (kind !== 0) throw Error(`Unsupported parameter in map command ${op}`);
      if (value === -1) return null;
      const end = bytes.indexOf(0, pool + value);
      if (value < 0 || end === -1) throw Error("Invalid map string");
      return latin1(bytes.subarray(pool + value, end));
    });
    function number(i: number) {
      const value = args[i];
      if (typeof value !== "number") throw Error(`Expected number at ${op}[${i}]`);
      return value;
    }
    function text(i: number) {
      const value = args[i];
      if (typeof value !== "string") throw Error(`Expected string at ${op}[${i}]`);
      return value;
    }
    const fixed = (i: number) => (number(i) * Q) | 0;
    const point = (i: number) => ({ x: fixed(i), y: fixed(i + 1), z: fixed(i + 2) });
    yield { op, args, number, text, fixed, point };
    at = base + count * 4;
  }
}
export type Command = ReturnType<typeof commands> extends Generator<infer T> ? T : never;

// Animation3D takes the rate from BCFG, but the duration from the joint
// clip. The configured interval can include an extra frame.
export function jointClip(parts: Uint8Array[], config: Uint8Array, name: string) {
  let motion = -1;
  for (const part of parts) {
    if (latin1(part.subarray(0, 4)) !== "BCA0") continue;
    motion++;
    const v = view(part),
      block = v.getUint32(16, true),
      dict = block + 8;
    const entry = dict + v.getUint16(dict + 6, true);
    const key = entry + v.getUint16(entry + 2, true);
    if (latin1(part.subarray(key, part.indexOf(0, key))) !== name) continue;
    const anim = block + v.getUint32(entry + 4, true);
    for (const row of commands(config))
      if (row.op === 102 && row.text(0) === name)
        return { motion, duration: (v.getUint16(anim + 4, true) - 1) * Q, rate: row.fixed(3) };
  }
}
