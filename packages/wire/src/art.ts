/**
 * Art goes over the wire as places in the ROM: which file, which member of
 * it, which part of that once unfolded, and which bytes. The server finds them by comparing what
 * the game has in memory with everything in the ROM; the client reads them
 * from the player's own copy. Meshes use verified references plus lighting
 * changes. Unmatched texture and tile bytes still require a local connection.
 */
import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Reader, Writer } from "./bytes.ts";
import { MeshIndex, readMesh } from "./meshes.ts";
import { Movies } from "./movies.ts";

/** The words that are compared at once, and the shortest piece worth a reference. */
const BLOCK = 8;
/** Files with nothing to see in them. */
const NOT_ART = /\.(sdat|sadl|mods)$/;

type Part = { file: number; member: number; part: number; at: number };

/** Everything in the ROM one after the other, and where each block of it is. The server's side. */
export class ArtIndex {
  readonly meshes = new MeshIndex();
  readonly movies: Movies;
  /** The parts' words, each part from the start of a block. */
  readonly #art: Uint32Array;
  readonly #parts: Part[] = [];
  /** By hash: the number of a block, plus 1. */
  readonly #blocks: Uint32Array;
  readonly #mask: number;
  /** Where the last piece found ended: more of the same is likely next. */
  #next = 0;

  constructor(rom: Rom) {
    this.movies = new Movies(rom);
    const found: { at: number; data: Uint8Array }[] = [];
    let at = 0;
    for (const [path, file] of rom.paths) {
      if (NOT_ART.test(path)) continue;
      unfold(rom.file(file)).forEach((parts, member) => {
        parts().forEach((data, part) => {
          this.#parts.push({ file, member, part, at });
          found.push({ at, data });
          at += Math.ceil(data.length / (BLOCK * 4)) * BLOCK;
        });
      });
    }
    this.#art = new Uint32Array(new SharedArrayBuffer(at * 4));
    const bytes = new Uint8Array(this.#art.buffer);
    for (const [i, { at, data }] of found.entries()) {
      bytes.set(data, at * 4);
      const { file, member, part } = this.#parts[i] as Part;
      this.meshes.add(file, member, part, bytes.subarray(at * 4, at * 4 + data.length));
    }
    const size = 1 << (33 - Math.clz32(at / BLOCK));
    this.#mask = size - 1;
    this.#blocks = new Uint32Array(new SharedArrayBuffer(size * 4));
    for (let block = 0; block < at; block += BLOCK) {
      if (isPlain(this.#art, block)) continue;
      let slot = hash(this.#art, block) & this.#mask;
      for (let other = this.#blocks[slot]; other; other = this.#blocks[slot]) {
        if (isSame(this.#art, (other - 1) * BLOCK, this.#art, block)) break;
        slot = (slot + 1) & this.#mask;
      }
      this.#blocks[slot] ||= block / BLOCK + 1;
    }
  }

  /** Writes words of the game's memory as pieces of the ROM and what is between them. */
  write(out: Writer, words: Uint32Array) {
    let sent = 0;
    for (let i = 0; i + BLOCK <= words.length; ) {
      const found = this.#find(words, i);
      if (found < 0) {
        i++;
        continue;
      }
      const number = this.#partAt(found);
      const { file, member, part, at } = this.#parts[number] as Part;
      const end = this.#parts[number + 1]?.at ?? this.#art.length;
      let before = 0;
      while (
        i - before > sent &&
        found - before > at &&
        words[i - before - 1] === this.#art[found - before - 1]
      )
        before++;
      let after = BLOCK;
      while (i + after < words.length && found + after < end && words[i + after] === this.#art[found + after])
        after++;
      this.#plain(out, words.subarray(sent, i - before));
      out.number((before + after) * 2 + 1);
      out.number(file);
      out.number(member);
      out.number(part);
      out.number(found - before - at);
      this.#next = found + after;
      i = sent = i + after;
    }
    this.#plain(out, words.subarray(sent));
  }

  #plain(out: Writer, words: Uint32Array) {
    if (!words.length) return;
    out.number(words.length * 2);
    out.data(new Uint8Array(words.buffer, words.byteOffset, words.byteLength));
  }

  /** Where in the art the block at words[i] is, or -1. */
  #find(words: Uint32Array, i: number): number {
    if (isPlain(words, i)) return -1;
    if (isSame(this.#art, this.#next, words, i)) return this.#next;
    let slot = hash(words, i) & this.#mask;
    for (let block = this.#blocks[slot]; block; block = this.#blocks[slot]) {
      if (isSame(this.#art, (block - 1) * BLOCK, words, i)) return (block - 1) * BLOCK;
      slot = (slot + 1) & this.#mask;
    }
    return -1;
  }

  /** The number of the part that a word of the art is in. */
  #partAt(word: number): number {
    let low = 0;
    let high = this.#parts.length;
    while (high - low > 1) {
      const middle = (low + high) >> 1;
      if ((this.#parts[middle]?.at ?? 0) <= word) low = middle;
      else high = middle;
    }
    return low;
  }
}

/** Reads what ArtIndex wrote, with the player's ROM. The client's side. */
export class ArtReader {
  readonly movies: Movies;
  readonly #rom: Rom;
  /** Files taken apart, and their unfolded members by "file/member". */
  readonly #files = new Kept<number, ReturnType<typeof unfold>>(8);
  readonly #members: Kept<string, Uint8Array[]>;

  /** `most` is how many bytes of unfolded art to keep for the next time. */
  constructor(rom: Rom, most = 12 << 20) {
    this.movies = new Movies(rom);
    this.#rom = rom;
    this.#members = new Kept(most, (parts) => parts.reduce((sum, part) => sum + part.length, 0));
  }

  mesh(from: Reader, size: number) {
    const part = this.#member(from.number(), from.number())[from.number()];
    if (!part) throw new Error("Missing model");
    return readMesh(from, part, size);
  }

  read(from: Reader, bytes: number): Uint8Array<ArrayBuffer> {
    const out = new Uint8Array(bytes);
    for (let at = 0; at < bytes; ) {
      const head = from.number();
      const length = (head >>> 1) * 4;
      if (head & 1) {
        const part = this.#member(from.number(), from.number())[from.number()];
        const start = from.number() * 4;
        if (!part) throw new Error("a piece of art that isn't in the ROM");
        out.set(part.subarray(start, start + length), at);
      } else out.set(from.data(length), at);
      at += length;
    }
    return out;
  }

  #member(file: number, member: number): Uint8Array[] {
    return this.#members.get(`${file}/${member}`, () => {
      const members = this.#files.get(file, () => unfold(this.#rom.file(file)));
      return members[member]?.() ?? [];
    });
  }
}

/** Things kept up to a total size; the one that wasn't needed for the longest goes first. */
class Kept<Name, Thing> {
  readonly #things = new Map<Name, Thing>();
  #size = 0;

  constructor(
    private readonly most: number,
    private readonly sizeOf: (thing: Thing) => number = () => 1,
  ) {}

  get(name: Name, make: () => Thing): Thing {
    let thing = this.#things.get(name);
    if (thing) this.#things.delete(name);
    else {
      thing = make();
      this.#size += this.sizeOf(thing);
    }
    this.#things.set(name, thing);
    for (const [old, its] of this.#things) {
      if (this.#size <= this.most || old === name) break;
      this.#things.delete(old);
      this.#size -= this.sizeOf(its);
    }
    return thing;
  }
}

/** Whether a block is the same word over and over: found everywhere, and cheap to send. */
function isPlain(words: Uint32Array, at: number): boolean {
  const first = words[at];
  for (let i = 1; i < BLOCK; i++) if (words[at + i] !== first) return false;
  return true;
}

function isSame(a: Uint32Array, atA: number, b: Uint32Array, atB: number): boolean {
  for (let i = 0; i < BLOCK; i++) if (a[atA + i] !== b[atB + i]) return false;
  return true;
}

function hash(words: Uint32Array, at: number): number {
  let h = 0;
  for (let i = 0; i < BLOCK; i++) {
    h = Math.imul(h ^ (words[at + i] ?? 0), 0x9e3779b1);
    h ^= h >>> 15;
  }
  return h >>> 0;
}
