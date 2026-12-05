import { describe, expect, it } from "vitest";
import { CHUNK, type RomReader, romFromFile, romFromShared, sharedRom } from "./rom-reader";

/** A ROM-like file whose every byte says where it is. */
const rom = new Uint8Array(CHUNK * 5 + 123).map((_, i) => (i * 7 + (i >> 8)) & 0xff);

/** Reads [off, off + n) as the engine does (main.c rom_read): read, else load and read again. */
async function engineRead(r: RomReader, off: number, n: number) {
  const heap = new Uint8Array(n + 16);
  if (!r.read(heap, 8, off, n)) {
    await r.load(off, n);
    expect(r.read(heap, 8, off, n)).toBe(true);
  }
  return heap.subarray(8, 8 + n);
}

describe("romFromFile", () => {
  it("has nothing until the engine loads it, then the file's bytes", async () => {
    const r = romFromFile(new Blob([rom]));
    expect(r.size).toBe(rom.length);
    const heap = new Uint8Array(16);
    expect(r.read(heap, 0, 100, 16)).toBe(false);
    expect(heap.every((b) => b === 0)).toBe(true); // (copies nothing when it can't copy it all)
    await r.load(100, 16);
    expect(r.read(heap, 0, 100, 16)).toBe(true);
    expect(heap).toEqual(rom.subarray(100, 116));
  });

  it("reads across chunks, the file's last short one and chunks kept from before", async () => {
    const r = romFromFile(new Blob([rom]));
    for (const [off, n] of [
      [CHUNK - 3, 10], // across two chunks
      [CHUNK * 2 + 5, CHUNK * 2], // three chunks
      [0, 1],
      [CHUNK * 5, 123], // the file's last, short chunk
      [CHUNK - 100, CHUNK * 4], // kept ones in the middle of missing ones
      [0, rom.length], // all of it
    ] as const)
      expect(await engineRead(r, off, n)).toEqual(rom.subarray(off, off + n));
  });
});

describe("romFromShared", () => {
  it("reads what any console loaded, from the one buffer", async () => {
    const shared = sharedRom(new Blob([rom]));
    const [a, b] = [romFromShared(shared), romFromShared(shared)];
    const heap = new Uint8Array(16);
    expect(b.read(heap, 0, CHUNK - 4, 8)).toBe(false);
    expect(await engineRead(a, CHUNK - 4, 8)).toEqual(rom.subarray(CHUNK - 4, CHUNK + 4));
    expect(b.read(heap, 2, CHUNK - 4, 8)).toBe(true); // (a loaded it)
    expect(heap.subarray(2, 10)).toEqual(rom.subarray(CHUNK - 4, CHUNK + 4));
    expect(await engineRead(b, CHUNK * 5, 123)).toEqual(rom.subarray(CHUNK * 5));
    expect(await engineRead(a, 0, rom.length)).toEqual(rom);
  });
});
