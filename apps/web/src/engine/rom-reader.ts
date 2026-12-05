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

/** A ROM already in memory (a Visit's copy its consoles share): always loaded. */
export function romInMemory(bytes: Uint8Array): RomReader {
  return {
    size: bytes.length,
    read(heap, dst, off, n) {
      heap.set(bytes.subarray(off, off + n), dst);
      return true;
    },
    load: async () => {},
  };
}

/** The ROM is read and kept in chunks this big: what the game reads is spread in small files. */
export const CHUNK = 64 * 1024;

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
      const first = Math.floor(off / CHUNK);
      const last = Math.floor((off + n - 1) / CHUNK);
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
      let first = Math.floor(off / CHUNK);
      let last = Math.floor((off + n - 1) / CHUNK);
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
