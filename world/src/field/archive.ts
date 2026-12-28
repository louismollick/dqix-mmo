import { Q } from "@dqix/rom/contact";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";

// Map archives have a single directory. Keep member indices for the shared walk reader.
export function archive(rom: Rom, path: string) {
  const bytes = rom.file(path),
    data = view(bytes);
  const names = 24 + data.getUint32(20, true);
  let at = names + data.getUint32(names, true);
  return unfold(bytes).map((open, index) => {
    const n = data.getUint8(at++);
    if (!n || n > 127) throw Error("Invalid map directory");
    const name = latin1(bytes.subarray(at, at + n));
    at += n;
    return {
      name,
      index,
      read() {
        const part = open()[0];
        if (!part) throw Error(`Missing ${name} in ${path}`);
        return part;
      },
    };
  });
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
