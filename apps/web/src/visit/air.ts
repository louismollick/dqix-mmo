/**
 * The page's side of the air (engine/runtime/air.c): the SharedArrayBuffer
 * every console's Worker attaches to. Byte 0-63 is the bell (word 0 counts
 * sleeping consoles, word 1 rings), the engine's AirShared struct follows.
 *
 * The page uses it for the Visit's network traffic: it writes the buttons
 * other PCs send into their consoles' input rings, and reads this PC's own
 * console's ring and every console's fingerprints to send them out.
 * Offsets come from the engine itself (dqix_air_layout), so they always match.
 */

/** Bytes of air the page allocates: AirShared is about 1.5 MB, checked against the engine's size. */
export const AIR_BYTES = 4 << 20;
const HEAD = 64;
/** A console was switched off before this frame (AIR_INPUT_END). */
export const INPUT_END = 0xffffffff;

/** dqix_air_layout's output, in its order. */
export interface AirLayout {
  size: number;
  in: number;
  inSize: number;
  inCount: number;
  inRead: number;
  inV: number;
  inRing: number;
  hashFrame: number;
  hash: number;
  hashN: number;
}

/** Names dqix_air_layout's output (13 numbers). */
export function airLayout(raw: readonly number[]): AirLayout {
  const at = (i: number) => {
    const x = raw[i];
    if (x === undefined) throw new Error("bad air layout");
    return x;
  };
  const l: AirLayout = {
    size: at(0),
    in: at(1),
    inSize: at(2),
    inCount: at(3),
    inRead: at(4),
    inV: at(5),
    inRing: at(6),
    hashFrame: at(7),
    hash: at(8),
    hashN: at(9),
  };
  if (l.size + HEAD > AIR_BYTES) throw new Error(`the air needs ${l.size + HEAD} bytes`);
  return l;
}

/** Reads and writes the parts of the air a Visit's network needs. */
export class Air {
  private readonly bell: Int32Array;
  private readonly i32: Int32Array;
  private readonly i64: BigUint64Array;

  constructor(
    readonly buffer: SharedArrayBuffer,
    private readonly l: AirLayout,
  ) {
    this.bell = new Int32Array(buffer, 0, 16);
    this.i32 = new Int32Array(buffer, HEAD);
    this.i64 = new BigUint64Array(buffer, HEAD);
  }

  /** Frames of console k's buttons written so far. */
  inputCount(k: number): number {
    return Number(Atomics.load(this.i64, (this.ringAt(k) + this.l.inCount) >> 3));
  }

  /** Console k's buttons for frames [from, to). They must be written already. */
  readInputs(k: number, from: number, to: number): number[] {
    const v = (this.ringAt(k) + this.l.inV) >> 2;
    const out: number[] = [];
    for (let f = from; f < to; f++) out.push(Atomics.load(this.i32, v + (f % this.l.inRing)) >>> 0);
    return out;
  }

  /**
   * Writes console k's buttons for frames first, first+1, ... like
   * air_input_put: frames already there are skipped, a gap reads as nothing
   * pressed. Stops where the ring is full (the console hasn't used them up
   * yet) and returns how many of `v` it took.
   */
  writeInputs(k: number, first: number, v: readonly number[]): number {
    const ring = this.ringAt(k);
    const countAt = (ring + this.l.inCount) >> 3;
    const readAt = (ring + this.l.inRead) >> 3;
    const vAt = (ring + this.l.inV) >> 2;
    let c = Number(Atomics.load(this.i64, countAt));
    const end = first + v.length;
    while (c < end) {
      if (c - Number(Atomics.load(this.i64, readAt)) >= this.l.inRing) break;
      Atomics.store(this.i32, vAt + (c % this.l.inRing), c < first ? 0 : (v[c - first] ?? 0) | 0);
      c++;
      Atomics.store(this.i64, countAt, BigInt(c));
    }
    this.ring();
    return Math.max(0, Math.min(v.length, c - first));
  }

  /** Console k's fingerprint at `frame` (16 hex digits), if it has got there and it's still kept. */
  hash(k: number, frame: number): string | null {
    const slot = k * this.l.hashN + (Math.floor(frame / 60) % this.l.hashN);
    if (Atomics.load(this.i64, (this.l.hashFrame >> 3) + slot) !== BigInt(frame + 1)) return null;
    return Atomics.load(this.i64, (this.l.hash >> 3) + slot)
      .toString(16)
      .padStart(16, "0");
  }

  private ringAt(k: number) {
    return this.l.in + k * this.l.inSize;
  }

  /** Wakes consoles waiting on the air (air.c's airRing). */
  private ring() {
    Atomics.add(this.bell, 1, 1);
    if (Atomics.load(this.bell, 0)) Atomics.notify(this.bell, 1);
  }
}
