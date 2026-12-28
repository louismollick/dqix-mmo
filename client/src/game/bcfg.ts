import { latin1, view } from "@dqix/rom/rom";

// A Level-5 command has two type bits per argument, then aligned words.
// Read strings from its own pool, never the executable's zone table.
export function commands(
  bytes: Uint8Array,
  visit: (op: number, arg: (i: number) => number, text: (i: number) => string, count: number) => void,
) {
  const d = view(bytes),
    pool = d.getUint32(4, true);
  let at = 16;
  for (let n = d.getUint32(0, true); n > 0; n--) {
    const count = d.getUint8(at + 2),
      args = at + 4 * Math.ceil((3 + count / 4) / 4);
    const arg = (i: number) => {
      const type = (d.getUint8(at + 3 + (i >> 2)) >> ((i & 3) * 2)) & 3;
      return type === 2 ? d.getFloat32(args + 4 * i, true) : d.getInt32(args + 4 * i, true);
    };
    const text = (i: number) => {
      if (arg(i) < 0 || pool + arg(i) >= bytes.length) return "";
      const start = pool + arg(i);
      return latin1(bytes.subarray(start, bytes.indexOf(0, start)));
    };
    visit(d.getUint16(at, true), arg, text, count);
    at = args + 4 * count;
  }
}
