/** Builds a message: numbers take as many bytes as they need (7 bits in each). */
export class Writer {
  #bytes = new Uint8Array(1 << 14);
  #length = 0;

  /** What was written so far, valid until the next `clear`. */
  get bytes(): Uint8Array<ArrayBuffer> {
    return this.#bytes.subarray(0, this.#length);
  }

  get length(): number {
    return this.#length;
  }

  clear() {
    this.#length = 0;
  }

  /** Forgets what was written after `length`. */
  cut(length: number) {
    this.#length = length;
  }

  number(value: number) {
    this.#fit(5);
    let left = value >>> 0;
    for (; left > 0x7f; left >>>= 7) this.#bytes[this.#length++] = (left & 0x7f) | 0x80;
    this.#bytes[this.#length++] = left;
  }

  data(data: Uint8Array) {
    this.#fit(data.length);
    this.#bytes.set(data, this.#length);
    this.#length += data.length;
  }

  text(text: string) {
    const data = new TextEncoder().encode(text);
    this.number(data.length);
    this.data(data);
  }

  #fit(more: number) {
    if (this.#length + more <= this.#bytes.length) return;
    const bytes = new Uint8Array(Math.max(this.#bytes.length * 2, this.#length + more));
    bytes.set(this.#bytes);
    this.#bytes = bytes;
  }
}

/** Reads what a Writer wrote. */
export class Reader {
  readonly #bytes: Uint8Array;
  #at = 0;

  constructor(bytes: Uint8Array) {
    this.#bytes = bytes;
  }

  get isDone(): boolean {
    return this.#at >= this.#bytes.length;
  }

  number(): number {
    let value = 0;
    for (let shift = 0; ; shift += 7) {
      const byte = this.#bytes[this.#at++];
      if (byte === undefined) throw new Error("a message ends too early");
      value |= (byte & 0x7f) << shift;
      if (byte < 0x80) return value >>> 0;
    }
  }

  data(length: number): Uint8Array {
    if (this.#at + length > this.#bytes.length) throw new Error("a message ends too early");
    this.#at += length;
    return this.#bytes.subarray(this.#at - length, this.#at);
  }

  text(): string {
    return new TextDecoder().decode(this.data(this.number()));
  }
}
