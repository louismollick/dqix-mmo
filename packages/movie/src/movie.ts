import { get } from "./bits.ts";
import { Decoder } from "./decoder.ts";
import { chroma } from "./predict.ts";

type Read = (offset: number, length: number) => Uint8Array;

function view(b: Uint8Array) {
  return new DataView(b.buffer, b.byteOffset, b.byteLength);
}

/** Silent 256x192 Mobiclip DS movies. Offsets are relative to the MODS file. */
export class Movie {
  readonly frameCount: number;
  readonly framesPerSecond: number;
  readonly width = 256;
  readonly height = 192;
  private read: Read;
  private keys: { frame: number; offset: number }[] = [];
  private end: number;
  private decoder = new Decoder();
  private next = 0;
  private at = 0;
  private pixels = new Uint8ClampedArray(256 * 192 * 4);

  constructor(read: Read, size: number) {
    this.read = read;
    if (size < 52) throw new Error("short movie header");
    const header = view(read(0, 52));
    const u32 = (i: number) => header.getUint32(i, true);
    if (
      header.getUint32(0) !== 0x4d4f4453 ||
      header.getUint32(4) !== 0x4e330a00 ||
      u32(12) !== 256 ||
      u32(16) !== 192 ||
      u32(24) !== 0 ||
      u32(48) !== 0x4548
    )
      throw new Error("unsupported movie format");
    this.frameCount = u32(8);
    this.framesPerSecond = u32(20) / 2 ** 24;
    this.end = u32(40);
    const count = u32(44);
    if (!count || count > this.frameCount || this.end < 52 || this.end + count * 8 > size)
      throw new Error("bad movie index");
    const index = view(read(this.end, count * 8));
    for (let i = 0; i < count * 8; i += 8) {
      const frame = index.getUint32(i, true);
      const offset = index.getUint32(i + 4, true);
      const previous = this.keys.at(-1);
      if (
        (previous ? frame <= previous.frame || offset <= previous.offset : frame !== 0) ||
        frame >= this.frameCount ||
        offset < 52 ||
        offset >= this.end
      )
        throw new Error("bad movie key frame");
      this.keys.push({ frame, offset });
    }
    this.at = get(this.keys, 0).offset;
  }

  /** Zero-based. The returned RGBA buffer is reused on the next call. */
  frame(n: number) {
    if (!Number.isInteger(n) || n < 0 || n >= this.frameCount)
      throw new RangeError("movie frame out of range");
    if (n === this.next - 1) return this.pixels;
    if (n !== this.next) {
      const key = this.keys.findLast((k) => k.frame <= n);
      if (!key) throw new Error("missing movie key frame");
      if (n < this.next || key.frame > this.next) {
        this.next = key.frame;
        this.at = key.offset;
      }
    }
    while (this.next <= n) {
      if (this.at + 4 > this.end) throw new Error("short movie frame header");
      const size = view(this.read(this.at, 4)).getUint32(0, true) >>> 14;
      if (!size || this.at + 4 + size > this.end) throw new Error("bad movie frame size");
      const p = this.decoder.decode(this.read(this.at + 4, size));
      this.at += 4 + size;
      if (this.next++ === n) display(p, this.pixels);
    }
    return this.pixels;
  }
}

// The DS player subtracts half a colour step on alternating pixels
// before reducing to RGB555. Expand through the DS's 6-bit display.
function channel(value: number) {
  const c = Math.min(31, Math.max(0, value >> 3));
  return (c << 3) | (c >> 3);
}

function display(p: Uint8Array, out: Uint8ClampedArray) {
  for (let i = 0; i < chroma; i++) {
    const j = chroma + ((i >> 1) & 127) + (i >> 9) * 256;
    const co = 128 - (p[j] ?? 128);
    const cg = (p[j + 128] ?? 128) - 128;
    const y = (p[i] ?? 0) - ((i ^ (i >> 8)) & 1) * 4;
    out[i * 4] = channel(y - cg + co);
    out[i * 4 + 1] = channel(y + cg);
    out[i * 4 + 2] = channel(y - cg - co);
    out[i * 4 + 3] = 255;
  }
}
