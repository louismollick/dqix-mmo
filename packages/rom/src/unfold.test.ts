import { expect, test } from "bun:test";
import { unfold } from "./unfold.ts";

test("GP2 type 1 uses the short LZ77 length nibble, including zero", () => {
  // One plain directory entry pointing to a compressed member.
  const bytes = new Uint8Array(48);
  const v = new DataView(bytes.buffer);
  v.setUint32(0, 0x32435047, true);
  v.setUint16(4, 1, true);
  v.setUint16(8, 9, true);
  v.setUint16(10, 9, true);
  v.setUint32(20, 12 << 3, true);
  v.setUint32(32, 12, true);
  v.setUint32(36, (12 << 3) | 1, true);
  bytes.set([0x18, 1, 2, 3, 0, 2, 0x30, 2], 40);
  expect(unfold(bytes)[0]?.()[0]).toEqual(Uint8Array.from([1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3]));
});

test("GP1 members keep offsets within the single decompressed archive", () => {
  const data = new Uint8Array(56);
  const v = new DataView(data.buffer);
  v.setUint32(0, 0x31435047, true);
  v.setUint16(4, 2, true);
  v.setUint16(8, 11, true);
  v.setUint16(10, 11, true);
  v.setUint32(28, 4, true);
  v.setUint32(36, 2, true);
  v.setUint32(40, 4, true);
  data.set([1, 2, 3, 4], 44);
  data.set([5, 6, 7, 8], 52);
  // A type 1 stream containing only literals.
  const packed = new Uint8Array(4 + 7 * 9);
  new DataView(packed.buffer).setUint32(0, (data.length << 3) | 1, true);
  for (let i = 0; i < 7; i++) packed.set(data.subarray(i * 8, i * 8 + 8), 5 + i * 9);
  const locations: (number | null | undefined)[][] = [];
  const parts = unfold(packed, (...args) => locations.push(args))[0]?.();
  expect(parts).toEqual([data.slice(44, 48), data.slice(52)]);
  expect(locations).toEqual([
    [0, 0, 0, 44, undefined],
    [0, 1, 0, 52, undefined],
  ]);
});
