import { describe, expect, it } from "vitest";
import { CHUNK, type RomReader, romFromFile, romFromShared, sharedRom } from "./rom-reader";

/** A ROM-like file whose every byte says where it is. */
const rom = new Uint8Array(CHUNK * 5 + 123).map((_, i) => (i * 7 + (i >> 8)) & 0xff);
const file = new Blob([rom]);

/** The file, read synchronously as a page or Worker would, counting the reads. */
function fileReads() {
  const reads: [number, number][] = [];
  return {
    reads,
    readSync: (off: number, n: number) => {
      reads.push([off, n]);
      return rom.slice(off, off + n);
    },
  };
}

/** [off, off + n) as the engine reads it (main.c rom_read). */
function engineRead(r: RomReader, off: number, n: number) {
  const heap = new Uint8Array(n + 16);
  r.read(heap, 8, off, n);
  expect(heap.subarray(0, 8).every((b) => b === 0)).toBe(true); // (nothing outside it)
  return heap.subarray(8, 8 + n);
}

describe("romFromFile", () => {
  it("reads the chunks it doesn't keep, once, and copies the file's bytes", () => {
    const f = fileReads();
    const r = romFromFile(file, f.readSync);
    expect(r.size).toBe(rom.length);
    expect(engineRead(r, 100, 16)).toEqual(rom.subarray(100, 116));
    expect(f.reads).toEqual([[0, CHUNK]]);
    expect(engineRead(r, 200, 16)).toEqual(rom.subarray(200, 216));
    expect(f.reads.length).toBe(1); // (kept)
  });

  it("reads across chunks, the file's last short one and runs between kept ones", () => {
    const f = fileReads();
    const r = romFromFile(file, f.readSync);
    for (const [off, n] of [
      [CHUNK - 3, 10], // across two chunks
      [CHUNK * 2 + 5, CHUNK * 2], // three chunks
      [CHUNK * 5, 123], // the file's last, short chunk
      [0, rom.length], // all of it: all kept by now
    ] as const)
      expect(engineRead(r, off, n)).toEqual(rom.subarray(off, off + n));
    // one read per run of chunks not kept: 0-1, 2-4 (all three at once), the last
    expect(f.reads).toEqual([
      [0, CHUNK * 2],
      [CHUNK * 2, CHUNK * 3],
      [CHUNK * 5, 123],
    ]);
  });
});

describe("romFromShared", () => {
  it("reads what any console loaded from the one buffer, loading the rest once", () => {
    const shared = sharedRom(file);
    const f = fileReads();
    const [a, b] = [romFromShared(shared, f.readSync), romFromShared(shared, f.readSync)];
    expect(engineRead(a, CHUNK - 4, 8)).toEqual(rom.subarray(CHUNK - 4, CHUNK + 4));
    expect(f.reads).toEqual([[0, CHUNK * 2]]);
    expect(engineRead(b, CHUNK - 4, 8)).toEqual(rom.subarray(CHUNK - 4, CHUNK + 4));
    expect(f.reads.length).toBe(1); // (a loaded it)
    expect(engineRead(b, CHUNK * 5, 123)).toEqual(rom.subarray(CHUNK * 5));
    expect(engineRead(a, 0, rom.length)).toEqual(rom);
  });
});
