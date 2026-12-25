import { view } from "./rom.ts";

/** Nintendo's backwards LZ. Reading the tail only needs later bytes for
 * references, so a caller looking up a palette can stop at its start. */
export function backwards(packed: Uint8Array, start = 0) {
  const v = view(packed);
  const extra = v.getUint32(packed.length - 4, true);
  if (!extra) return packed.subarray(start);
  const info = v.getUint32(packed.length - 8, true);
  const stop = packed.length - (info & 0xffffff);
  let from = packed.length - (info >>> 24);
  if (stop < 0 || from < stop || from > packed.length - 8 || extra > 0x1000000)
    throw new Error("Invalid backwards LZ header");
  const out = new Uint8Array(packed.length + extra - start);
  out.set(packed.subarray(start, stop));
  let to = out.length;
  const next = () => {
    if (from <= stop) throw new Error("Short backwards LZ stream");
    return packed[--from] ?? 0;
  };
  while (from > stop && to > 0) {
    const flags = next();
    for (let bit = 0x80; bit && from > stop && to > 0; bit >>= 1) {
      if (!(flags & bit)) {
        out[--to] = next();
        continue;
      }
      const pair = (next() << 8) | next();
      const distance = (pair & 0xfff) + 3;
      if (distance > out.length - to) throw new Error("Invalid backwards LZ distance");
      for (let n = (pair >> 12) + 3; n > 0 && to > 0; n--) {
        to--;
        out[to] = out[to + distance] ?? 0;
      }
    }
  }
  if (to !== Math.max(0, stop - start)) throw new Error("Invalid backwards LZ size");
  return out;
}
