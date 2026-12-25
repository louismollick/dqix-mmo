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
