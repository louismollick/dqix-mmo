/** Most significant bit first, within little-endian 16-bit words. */
export class Bits {
  private at = 0;
  private words: Uint16Array;

  constructor(bytes: Uint8Array) {
    // A read may return an unaligned slice of a larger buffer.
    const b = bytes.byteOffset & 1 ? new Uint8Array(bytes) : bytes;
    this.words = new Uint16Array(b.buffer, b.byteOffset, b.byteLength / 2);
  }

  peek(n: number) {
    const i = this.at >> 4;
    const pair = ((this.words[i] ?? 0) << 16) | (this.words[i + 1] ?? 0);
    return (pair << (this.at & 15)) >>> (32 - n);
  }

  take(n: number) {
    const value = this.peek(n);
    this.at += n;
    if (this.at > this.words.length * 16) throw new Error("short movie frame");
    return value;
  }

  /** Unsigned and signed Exp-Golomb codes. */
  unsigned() {
    const zeros = Math.clz32(this.peek(16)) - 16;
    if (zeros === 16) throw new Error("bad movie code");
    this.at += zeros;
    return this.take(zeros + 1) - 1;
  }

  signed() {
    const n = this.unsigned();
    return n & 1 ? (n + 1) >> 1 : -(n >> 1);
  }
}

/** A corrupt code or motion vector must not turn into a NaN pixel. */
export function get<T>(values: ArrayLike<T>, index: number): T {
  const value = values[index];
  if (value === undefined) throw new Error("movie index out of bounds");
  return value;
}
