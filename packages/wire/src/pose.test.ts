import { expect, test } from "bun:test";
import { Reader, Writer } from "./bytes.ts";
import { MODEL } from "./model.ts";
import { readPose, writePose } from "./pose.ts";

test("only clip clocks and weights can change inside a bound model", () => {
  // A joint clip with three tracks, then a material clip. The packed
  // odd track count must not shift the second time into a handle.
  const joint = [2, 4096, 1024, 0, 3, 0x10000, 2];
  const material = [3, 0, 4096, 4, 0];
  const body = [1, 0, -1, 0, 0, 0, 4096, 0, 1, 1, ...joint, 1, 0, 0, 0, 1, ...material];
  const old = Uint32Array.of(MODEL | (body.length << 8), ...body);
  const out = new Writer();
  for (let i = 0; i < old.length; i++) {
    out.clear();
    const next = old.slice();
    next[i] = (old[i] ?? 0) ^ 0x80000000;
    const pose = writePose(out, next, old, false);
    expect(pose).toBe([12, 13, 24, 25].includes(i));
    if (pose) {
      const reader = new Reader(out.bytes);
      expect(reader.number()).toBe(1);
      expect(readPose(reader, old)).toEqual(next);
      expect(reader.isDone).toBeTrue();
    } else expect(out.length).toBe(0);
  }
  expect(() => readPose(new Reader(Uint8Array.of(5, 1, 0)), old)).toThrow("Invalid pose");
  // An appearance change after an encoded clock must undo the partial pose.
  const changed = old.slice();
  changed[12] = 15;
  changed[23] = 9;
  out.clear();
  out.number(42);
  expect(writePose(out, changed, old, false)).toBeFalse();
  expect(out.bytes).toEqual(Uint8Array.of(42));
});
