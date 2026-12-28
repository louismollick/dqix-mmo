import { view } from "@dqix/rom/rom";

// Static parameter scripts have four two-bit type tags per byte and
// word-aligned, 32-bit literal arguments. No script VM or on-disk cache.
export function* rows(bytes: Uint8Array) {
  const script = view(bytes);
  let at = 16;
  for (let left = script.getUint32(0, true); left > 0; left--) {
    const op = script.getUint16(at, true),
      n = script.getUint8(at + 2);
    at += (6 + Math.ceil(n / 4)) & ~3;
    const args = Array.from({ length: n }, (_, i) => script.getInt32(at + i * 4, true));
    at += n * 4;
    function arg(index: number) {
      const value = args[index];
      if (value === undefined) throw new Error("Missing script argument");
      return value;
    }
    yield { op, args, arg };
  }
}
