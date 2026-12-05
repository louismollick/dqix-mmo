/**
 * How the engine reads the ROM (Module.rom, engine/runtime/main.c rom_read).
 * The game reads a small part of its 256 MB ROM in a session, so the page
 * keeps only the chunks it asked for, read from the ROM's file, instead of
 * the whole of it: phones close tabs that hold too much.
 *
 * Reads are synchronous, in the middle of the game's frame: the page only
 * touches the engine between frames (input, the journal, a save put in), and
 * a read that waited for the file would let the page's events run inside one.
 */
export interface RomReader {
  /** The ROM's length in bytes. */
  readonly size: number;
  /** Copies [off, off + n) to `heap` at `dst`, reading what it doesn't keep yet from the file. */
  read(heap: Uint8Array, dst: number, off: number, n: number): void;
}

/** [off, off + n) of the ROM's file, read now. */
type ReadSync = (off: number, n: number) => Uint8Array;

/** The ROM is read and kept in chunks this big. 64 KB kept 56% more of it (the game reads small files) for 58% fewer reads. */
export const CHUNK = 16 * 1024;

/** The chunks [first, last] that [off, off + n) is in. */
const chunksOf = (off: number, n: number) =>
  [Math.floor(off / CHUNK), Math.floor((off + n - 1) / CHUNK)] as const;

/** Reads each run of chunks [first, last] that `has` doesn't have with one read of the file, and hands each chunk to `keep`. */
function loadMissing(
  size: number,
  readSync: ReadSync,
  [first, last]: readonly [number, number],
  has: (c: number) => boolean,
  keep: (c: number, bytes: Uint8Array) => void,
) {
  for (let c = first; c <= last; c++) {
    if (has(c)) continue;
    let end = c;
    while (end < last && !has(end + 1)) end++;
    const from = c * CHUNK;
    const bytes = readSync(from, Math.min(size, (end + 1) * CHUNK) - from);
    for (let k = c; k <= end; k++) keep(k, bytes.subarray((k - c) * CHUNK, (k - c + 1) * CHUNK));
    c = end;
  }
}

/**
 * The ROM's file (the player's stored ROM, or the one they picked), read a
 * chunk at a time as the game asks for it and kept. The file must not change
 * while the game runs.
 */
export function romFromFile(file: Blob, readSync: ReadSync = fileReadSync(file)): RomReader {
  const chunks = new Map<number, Uint8Array>();
  return {
    size: file.size,
    read(heap, dst, off, n) {
      const span = chunksOf(off, n);
      loadMissing(
        file.size,
        readSync,
        span,
        (c) => chunks.has(c),
        (c, b) => chunks.set(c, b),
      );
      for (let c = span[0]; c <= span[1]; c++) {
        const chunk = chunks.get(c) as Uint8Array;
        const from = Math.max(off, c * CHUNK);
        const to = Math.min(off + n, (c + 1) * CHUNK);
        heap.set(chunk.subarray(from - c * CHUNK, to - c * CHUNK), dst + from - off);
      }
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
export function romFromShared(rom: SharedRom, readSync: ReadSync = fileReadSync(rom.file)): RomReader {
  const bytes = new Uint8Array(rom.bytes);
  const loaded = new Int32Array(rom.loaded);
  const has = (c: number) => ((Atomics.load(loaded, c >> 5) >>> (c & 31)) & 1) === 1;
  return {
    size: rom.file.size,
    read(heap, dst, off, n) {
      // (another console may load the same chunk at the same time: the same bytes)
      loadMissing(rom.file.size, readSync, chunksOf(off, n), has, (c, b) => {
        bytes.set(b, c * CHUNK);
        Atomics.or(loaded, c >> 5, 1 << (c & 31));
      });
      heap.set(bytes.subarray(off, off + n), dst);
    },
  };
}

/** FileReaderSync: Workers only (not in TypeScript's DOM types). */
const FileReaderSync = (
  globalThis as { FileReaderSync?: new () => { readAsArrayBuffer(b: Blob): ArrayBuffer } }
).FileReaderSync;

/**
 * Reads parts of a file synchronously: in a Worker with FileReaderSync; on
 * the page with a synchronous request for the part's blob: URL, the only
 * synchronous read there is (about 0.3 ms for a chunk). Such a request only
 * gives text: bytes as characters with charset x-user-defined, behind a 0
 * byte, since text that starts with a byte order mark (FF FE, FE FF, EF BB
 * BF, which the ROM has) would be decoded as UTF-16 or UTF-8 whatever the
 * charset.
 */
function fileReadSync(file: Blob): ReadSync {
  const lost = () =>
    new Error(
      "The ROM's file can't be read any more (replaced in another tab, or the site's data cleared). Reload the page.",
    );
  if (FileReaderSync) {
    const reader = new FileReaderSync();
    return (off, n) => {
      let out: Uint8Array;
      try {
        out = new Uint8Array(reader.readAsArrayBuffer(file.slice(off, off + n)));
      } catch {
        throw lost();
      }
      if (out.length !== n) throw lost();
      return out;
    };
  }
  const zero = new Uint8Array(1);
  return (off, n) => {
    const url = URL.createObjectURL(new Blob([zero, file.slice(off, off + n)])); // (the file's part, not a copy)
    try {
      const x = new XMLHttpRequest();
      x.open("GET", url, false);
      x.overrideMimeType("text/plain; charset=x-user-defined");
      try {
        x.send();
      } catch {
        throw lost();
      }
      const s = x.responseText;
      if (x.status !== 200 || s.length !== n + 1) throw lost();
      const out = new Uint8Array(n);
      for (let i = 0; i < n; i++) out[i] = s.charCodeAt(i + 1) & 0xff;
      return out;
    } finally {
      URL.revokeObjectURL(url);
    }
  };
}
