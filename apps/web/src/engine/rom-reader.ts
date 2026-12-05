/**
 * How the engine reads the ROM (Module.rom, engine/runtime/main.c rom_read).
 * The game reads a small part of its 256 MB ROM in a session, so the page
 * keeps only the chunks it asked for, read from the ROM's file, instead of
 * the whole of it: phones close tabs that hold too much.
 */
export interface RomReader {
  /** The ROM's length in bytes. */
  readonly size: number;
  /** Copies [off, off + n) to `heap` at `dst` and returns true, or false (copying nothing) when some of it isn't loaded. */
  read(heap: Uint8Array, dst: number, off: number, n: number): boolean;
  /** Loads [off, off + n), so that read gives it. The engine waits for it (JSPI). */
  load(off: number, n: number): Promise<void>;
}

/** The ROM is read and kept in chunks this big. 64 KB kept 56% more of it (the game reads small files) for 58% fewer reads. */
export const CHUNK = 16 * 1024;

/** The chunks [first, last] that [off, off + n) is in. */
const chunksOf = (off: number, n: number) =>
  [Math.floor(off / CHUNK), Math.floor((off + n - 1) / CHUNK)] as const;

/**
 * The ROM's file (the player's stored ROM, or the one they picked), read a
 * chunk at a time as the game asks for it and kept. The file must not change
 * while the game runs.
 */
export function romFromFile(file: Blob): RomReader {
  const chunks = new Map<number, Uint8Array>();
  return {
    size: file.size,
    read(heap, dst, off, n) {
      const [first, last] = chunksOf(off, n);
      for (let c = first; c <= last; c++) if (!chunks.has(c)) return false;
      for (let c = first; c <= last; c++) {
        const chunk = chunks.get(c) as Uint8Array;
        const from = Math.max(off, c * CHUNK);
        const to = Math.min(off + n, (c + 1) * CHUNK);
        heap.set(chunk.subarray(from - c * CHUNK, to - c * CHUNK), dst + from - off);
      }
      return true;
    },
    async load(off, n) {
      let [first, last] = chunksOf(off, n);
      while (first <= last && chunks.has(first)) first++;
      while (last >= first && chunks.has(last)) last--;
      if (first > last) return;
      // (one read from the first missing chunk to the last: the ones between that are kept are read again)
      const bytes = new Uint8Array(await file.slice(first * CHUNK, (last + 1) * CHUNK).arrayBuffer());
      for (let c = first; c <= last; c++)
        if (!chunks.has(c)) chunks.set(c, bytes.subarray((c - first) * CHUNK, (c - first + 1) * CHUNK));
    },
  };
}

/**
 * A Visit's ROM, which every console's Worker reads: one buffer the size of
 * the ROM, filled from its file as any console asks for a part. A buffer's
 * memory only counts once written, so it takes what the game read, once for
 * all the consoles. `loaded` has a bit per chunk.
 */
export interface SharedRom {
  file: Blob;
  bytes: SharedArrayBuffer;
  loaded: SharedArrayBuffer;
}

export function sharedRom(file: Blob): SharedRom {
  const chunks = Math.ceil(file.size / CHUNK);
  return {
    file,
    bytes: new SharedArrayBuffer(file.size),
    loaded: new SharedArrayBuffer(Math.ceil(chunks / 32) * 4),
  };
}

/** A console's reader of a SharedRom (in its Worker). */
export function romFromShared(rom: SharedRom): RomReader {
  const bytes = new Uint8Array(rom.bytes);
  const loaded = new Int32Array(rom.loaded);
  const has = (c: number) => (Atomics.load(loaded, c >> 5) >>> (c & 31)) & 1;
  return {
    size: rom.file.size,
    read(heap, dst, off, n) {
      const [first, last] = chunksOf(off, n);
      for (let c = first; c <= last; c++) if (!has(c)) return false;
      heap.set(bytes.subarray(off, off + n), dst);
      return true;
    },
    async load(off, n) {
      const [first, last] = chunksOf(off, n);
      for (let c = first; c <= last; c++) {
        if (has(c)) continue;
        // (another console may load it at the same time: the same bytes)
        bytes.set(new Uint8Array(await rom.file.slice(c * CHUNK, (c + 1) * CHUNK).arrayBuffer()), c * CHUNK);
        Atomics.or(loaded, c >> 5, 1 << (c & 31));
      }
    },
  };
}
