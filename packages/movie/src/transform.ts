import { type Bits, get } from "./bits.ts";
import { alternate, standard } from "./codes.ts";

// The 4x4 and 8x8 scans start on opposite diagonals.
const scan4 = [0, 4, 1, 2, 5, 8, 12, 9, 6, 3, 7, 10, 13, 14, 11, 15];
const scan8 = [
  0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7,
  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46,
  53, 60, 61, 54, 47, 55, 62, 63,
];

// H.264 inverse quantization. The scale doubles every six steps.
const scales4 = [
  [10, 13, 16],
  [11, 14, 18],
  [13, 16, 20],
  [14, 18, 23],
  [16, 20, 25],
  [18, 23, 29],
];
const scales8 = [
  [20, 19, 25, 18, 24, 32],
  [22, 21, 28, 19, 26, 35],
  [26, 24, 33, 23, 31, 42],
  [28, 26, 35, 25, 33, 45],
  [32, 30, 40, 28, 38, 51],
  [36, 34, 46, 32, 43, 58],
];
const pattern8 = [0, 1, 2, 1, 1, 3, 4, 3, 2, 4, 5, 4, 1, 3, 4, 3];

export class Transform {
  private values = new Int32Array(64);
  private scale4 = new Int32Array(16);
  private scale8 = new Int32Array(64);
  private codes = standard;
  private q = 0;

  start(bits: Bits, key: boolean) {
    this.codes = key && bits.take(1) ? alternate : standard;
    const q = key ? bits.take(6) : this.q + bits.signed();
    if (q < 12 || q > 53) throw new Error("bad movie quantizer");
    if (q === this.q) return;
    this.q = q;
    const shift = Math.floor(q / 6);
    for (let i = 0; i < 16; i++) this.scale4[i] = get(get(scales4, q % 6), (i & 1) + ((i >> 2) & 1)) << shift;
    for (let i = 0; i < 64; i++) {
      const index = get(pattern8, ((i >> 1) & 12) + (i & 3));
      this.scale8[i] = get(get(scales8, q % 6), index) << (shift - 2);
    }
  }

  /** Decode the nonzero coefficients, then add the residual to the prediction. */
  add(bits: Bits, p: Uint8Array, at: number, n: number) {
    const v = this.values;
    const scan = n === 4 ? scan4 : scan8;
    const scale = n === 4 ? this.scale4 : this.scale8;
    const { symbols, levels, runs } = this.codes;
    v.fill(0, 0, n * n);
    let pos = 0;
    for (;;) {
      // Escape 0000011 extends a level (0), a run (10), or gives both literally (11).
      let extension = 0;
      if (bits.peek(7) === 3) {
        bits.take(7);
        extension = bits.take(1) ? 2 + bits.take(1) : 1;
      }
      let last: boolean, run: number, level: number;
      if (extension === 3) {
        last = bits.take(1) !== 0;
        run = bits.take(6);
        level = (bits.take(12) << 20) >> 20;
      } else {
        const token = symbols[bits.peek(12)];
        if (!token) throw new Error("bad movie coefficient");
        bits.take(token.bits);
        ({ last, run, level } = token);
        const base = last ? 64 : 0;
        if (extension === 1) level += get(levels, base + run);
        if (extension === 2) run += get(runs, base + level);
        if (bits.take(1)) level = -level;
      }
      pos += run;
      if (pos >= scan.length) throw new Error("movie coefficient outside block");
      const i = get(scan, pos++);
      v[i] = level * get(scale, i);
      if (last) break;
    }

    if (pos > 1) {
      for (let i = 0; i < n; i++) inverse(v, i * n, 1, n);
      for (let i = 0; i < n; i++) inverse(v, i, n, n);
    }
    for (let y = 0; y < n; y++, at += 256) {
      for (let x = 0; x < n; x++) {
        // The transform's first axis is vertical.
        const delta = (get(v, pos === 1 ? 0 : x * n + y) + 32) >> 6;
        p[at + x] = Math.min(255, Math.max(0, get(p, at + x) + delta));
      }
    }
  }
}

// One axis of the integer inverse transform. The even frequencies of
// an 8-point transform use the same butterfly as a 4-point transform.
function inverse(v: Int32Array, i: number, s: number, n: number) {
  const step = s * (n / 4);
  const a = get(v, i),
    b = get(v, i + step),
    c = get(v, i + 2 * step),
    d = get(v, i + 3 * step);
  const u = a + c + b + (d >> 1),
    z = a + c - b - (d >> 1);
  const w = a - c + (b >> 1) - d,
    t = a - c - (b >> 1) + d;
  if (n === 4) {
    v[i] = u;
    v[i + s] = w;
    v[i + 2 * s] = t;
    v[i + 3 * s] = z;
    return;
  }
  const e = get(v, i + s),
    f = get(v, i + 3 * s),
    g = get(v, i + 5 * s),
    h = get(v, i + 7 * s);
  const p = e + (e >> 1) + f + g,
    q = g - f - h - (h >> 1);
  const r = e + h - f - (f >> 1),
    l = h - e + g + (g >> 1);
  const o0 = p - (q >> 2),
    o1 = (r >> 2) - l,
    o2 = r + (l >> 2),
    o3 = q + (p >> 2);
  v[i] = u + o0;
  v[i + 7 * s] = u - o0;
  v[i + s] = w + o1;
  v[i + 6 * s] = w - o1;
  v[i + 2 * s] = t + o2;
  v[i + 5 * s] = t - o2;
  v[i + 3 * s] = z + o3;
  v[i + 4 * s] = z - o3;
}
