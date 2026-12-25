/**
 * The game's program as the ROM holds it: its main module, the two small
 * memories beside the CPU and the overlays, decompressed. Only the server
 * uses it, for the data tables the C++ refers to.
 */
import { type Rom, view } from "./rom.ts";

export type Module = {
  /** "main", "itcm", "dtcm" or "ov000".. */
  name: string;
  base: number;
  bytes: Uint8Array;
  bssSize: number;
  /** The static initializer table (addresses), empty outside overlays. */
  ctors: { start: number; end: number };
};

/** Nintendo's code compression: LZ from the end of the block to its start. */
export function unpackCode(packed: Uint8Array): Uint8Array {
  const v = view(packed);
  const extra = v.getUint32(packed.length - 4, true);
  if (extra === 0) return packed;
  const info = v.getUint32(packed.length - 8, true);
  const stop = packed.length - (info & 0xffffff);
  const out = new Uint8Array(packed.length + extra);
  out.set(packed);
  let from = packed.length - (info >>> 24);
  let to = out.length;
  const next = () => out[--from] ?? 0;
  while (from > stop) {
    const flags = next();
    for (let bit = 0x80; bit && from > stop; bit >>= 1) {
      if (!(flags & bit)) {
        out[--to] = next();
        continue;
      }
      const pair = (next() << 8) | next();
      const distance = (pair & 0xfff) + 3;
      for (let n = (pair >> 12) + 3; n > 0; n--) {
        to--;
        out[to] = out[to + distance] ?? 0;
      }
    }
  }
  return out;
}

const MAGIC = [0x21, 0x06, 0xc0, 0xde, 0xde, 0xc0, 0x06, 0x21];

function indexOf(b: Uint8Array, what: number[]): number {
  for (let i = 0; i + what.length <= b.length; i += 4) if (what.every((w, k) => b[i + k] === w)) return i;
  throw new Error("no module parameters: not a retail DS ROM");
}

export function readProgram(rom: Rom): Module[] {
  const base = rom.u32(0x28);
  let main = rom.read(rom.u32(0x20), rom.u32(0x2c));
  const params = indexOf(main, MAGIC) - 0x1c;
  const packedEnd = view(main).getUint32(params + 0x14, true);
  if (packedEnd) {
    const n = packedEnd - base;
    const head = unpackCode(main.subarray(0, n));
    const whole = new Uint8Array(head.length + main.length - n);
    whole.set(head);
    whole.set(main.subarray(n), head.length);
    main = whole;
  }
  const v = view(main);
  const p = (i: number) => v.getUint32(params + 4 * i, true);
  const none = { start: 0, end: 0 };
  const modules: Module[] = [
    { name: "main", base, bytes: main.slice(0, p(2) - base), bssSize: p(4) - p(3), ctors: none },
  ];
  let at = p(2) - base;
  for (let e = p(0) - base; e < p(1) - base; e += 12) {
    const to = v.getUint32(e, true);
    const size = v.getUint32(e + 4, true);
    const bssSize = v.getUint32(e + 8, true);
    modules.push({
      name: to < 0x02000000 ? "itcm" : "dtcm",
      base: to,
      bytes: main.slice(at, at + size),
      bssSize,
      ctors: none,
    });
    at += size;
  }
  const table = view(rom.read(rom.u32(0x50), rom.u32(0x54)));
  for (let o = 0; o < table.byteLength; o += 32) {
    const w = (i: number) => table.getUint32(o + 4 * i, true);
    const packed = rom.file(w(6));
    const isPacked = (w(7) >>> 24) & 1;
    modules.push({
      name: `ov${String(w(0)).padStart(3, "0")}`,
      base: w(1),
      bytes: (isPacked ? unpackCode(packed.slice(0, w(7) & 0xffffff)) : packed).slice(0, w(2)),
      bssSize: w(3),
      ctors: { start: w(4), end: w(5) },
    });
  }
  return modules;
}
