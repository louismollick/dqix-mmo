import { type Bits, get } from "./bits.ts";
import { partitions } from "./codes.ts";
import { chroma } from "./predict.ts";

function median(v: Int16Array, i: number) {
  const a = get(v, i - 1),
    b = get(v, i),
    c = get(v, i + 1);
  return a + b + c - Math.min(a, b, c) - Math.max(a, b, c);
}

/** Motion vectors are in half pixels. The last partition's vector becomes
 * the macroblock's contribution to predictions for its neighbours. */
export class Motion {
  private x = new Int16Array(18);
  private y = new Int16Array(18);
  private dx = 0;
  private dy = 0;
  private column = 0;

  reset() {
    this.x.fill(0);
    this.y.fill(0);
  }

  block(bits: Bits, frames: Uint8Array[], at: number, w = 16, h = 16): number {
    if (w === 16 && h === 16) {
      const i = ((at & 255) >> 4) + 1;
      this.column = i;
      this.dx = median(this.x, i);
      this.dy = median(this.y, i);
      this.x[i] = this.y[i] = 0;
    }
    const { bits: length, mode } = get(get(partitions, w * 32 + h), bits.peek(5));
    bits.take(length);
    if (mode === 6 || mode === 7) return mode;
    if (mode >= 8) {
      if (mode === 8) h /= 2;
      else w /= 2;
      this.block(bits, frames, at, w, h);
      this.block(bits, frames, at + (mode === 8 ? h * 256 : w), w, h);
    } else {
      const dx = this.dx + (mode ? bits.signed() : 0);
      const dy = this.dy + (mode ? bits.signed() : 0);
      this.x[this.column] = dx;
      this.y[this.column] = dy;
      const src = get(frames, mode || 1),
        dst = get(frames, 0);
      copy(src, dst, at, w, h, dx, dy);
      copy(src, dst, chroma + at / 2, w / 2, h / 2, dx >> 1, dy >> 1);
      copy(src, dst, chroma + at / 2 + 128, w / 2, h / 2, dx >> 1, dy >> 1);
    }
    return 0;
  }
}

// The DS truncates each half before adding, first across then down.
function copy(src: Uint8Array, dst: Uint8Array, at: number, w: number, h: number, dx: number, dy: number) {
  let from = at + (dx >> 1) + 256 * (dy >> 1);
  const half = (dx & 1) + (dy & 1) * 256;
  for (let y = 0; y < h; y++, at += 256, from += 256) {
    for (let x = 0; x < w; x++) {
      const i = from + x;
      let value = get(src, i);
      if (half === 257) {
        const top = (value >> 1) + (get(src, i + 1) >> 1);
        const bottom = (get(src, i + 256) >> 1) + (get(src, i + 257) >> 1);
        value = (top >> 1) + (bottom >> 1);
      } else if (half) value = (value >> 1) + (get(src, i + half) >> 1);
      dst[at + x] = value;
    }
  }
}
