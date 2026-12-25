import { Bits, get } from "./bits.ts";
import { inter, intra, smallInter, smallIntra } from "./codes.ts";
import { Motion } from "./motion.ts";
import { chroma, predict, predicted } from "./predict.ts";
import { Transform } from "./transform.ts";

const quadrants = [0, 8, 2048, 2056];
const quarters = [0, 4, 1024, 1028];
const separate = -1;

/** One screen of Y followed by half-resolution negative Co and Cg side by side.
 * Keep five previous pictures for motion compensation. */
export class Decoder {
  private frames = Array.from({ length: 6 }, () => new Uint8Array(chroma * 1.5));
  private motion = new Motion();
  private transform = new Transform();
  private modes = new Uint8Array(25);

  decode(bytes: Uint8Array) {
    const bits = new Bits(bytes);
    const key = bits.take(1) !== 0;
    if (key) bits.take(1); // colour space
    this.transform.start(bits, key);
    this.motion.reset();
    const p = this.frames.pop();
    if (!p) throw new Error("missing movie buffer");
    this.frames.unshift(p);
    for (let y = 0; y < 192; y += 16) {
      for (let x = 0; x < 256; x += 16) {
        const at = y * 256 + x;
        const type = key ? 6 + bits.take(1) : this.motion.block(bits, this.frames, at);
        const coded = get(type ? intra : inter, bits.unsigned());
        let mode = predicted;
        if (type === 7) {
          mode = separate;
          this.modes.fill(predicted);
        } else if (type === 6) {
          mode = bits.take(3);
          if (mode === 2) {
            predict(bits, p, at, 16, mode);
            mode = predicted;
          }
        }
        for (let i = 0; i < 4; i++) {
          this.block(
            bits,
            p,
            at + get(quadrants, i),
            mode,
            coded & (1 << i),
            type,
            6 + (i & 1) * 2 + (i >> 1) * 10,
          );
        }
        const c = chroma + at / 2;
        mode = type ? bits.take(3) : predicted;
        if (mode === 2) {
          predict(bits, p, c, 8, mode);
          predict(bits, p, c + 128, 8, mode);
          mode = predicted;
        }
        this.block(bits, p, c, mode, coded & 16, type, 0);
        this.block(bits, p, c + 128, mode, coded & 32, type, 0);
      }
    }
    return p;
  }

  private block(
    bits: Bits,
    p: Uint8Array,
    at: number,
    mode: number,
    coded: number,
    type: number,
    cell: number,
  ) {
    // A zero Exp-Golomb value means one 8x8, otherwise four 4x4s.
    const split = coded ? bits.unsigned() : 0;
    if (!split) {
      if (mode === separate) mode = this.mode(bits, cell, true);
      predict(bits, p, at, 8, mode);
      if (coded) this.transform.add(bits, p, at, 8);
      return;
    }
    const pattern = (type ? smallIntra : smallInter)[split];
    if (pattern === undefined) throw new Error("bad movie sub-block pattern");
    for (let i = 0; i < 4; i++) {
      const start = at + get(quarters, i);
      const m = mode === separate ? this.mode(bits, cell + (i & 1) + (i >> 1) * 5, false) : mode;
      predict(bits, p, start, 4, m);
      if (pattern & (1 << i)) this.transform.add(bits, p, start, 4);
    }
  }

  // The top and left of the 4x4 grid have a one-cell sentinel border.
  private mode(bits: Bits, cell: number, large: boolean) {
    const grid = this.modes;
    let m = Math.min(get(grid, cell - 1), get(grid, cell - 5));
    if (m === predicted) m = 3;
    if (!bits.take(1)) {
      const other = bits.take(3);
      m = other >= m ? other + 1 : other;
    }
    grid[cell] = m;
    if (large) grid[cell + 1] = grid[cell + 5] = grid[cell + 6] = m;
    return m;
  }
}
