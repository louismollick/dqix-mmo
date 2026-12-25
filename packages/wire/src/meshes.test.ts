import { expect, test } from "bun:test";
import { Reader, Writer } from "./bytes.ts";
import { MeshIndex, readMesh } from "./meshes.ts";

test("the mesh comes from the model, with only vertex lighting supplied at runtime", () => {
  const model = new Uint8Array(160);
  const v = new DataView(model.buffer);
  const word = (at: number, x: number) => v.setUint32(at, x, true);
  word(0, 0x30444d42);
  word(16, 20);
  word(20, 0x304c444d);
  function dictionary(at: number, offset: number) {
    model[at + 1] = 1;
    model[at + 6] = 12;
    model[at + 12] = 4;
    word(at + 16, offset);
  }
  dictionary(28, 32);
  word(52 + 12, 44);
  dictionary(96, 24);
  word(120 + 8, 16);
  const list = Uint32Array.of(0x41242040, 1, 0x7fff, 123);
  word(120 + 12, list.byteLength);
  new Uint32Array(model.buffer, 136, list.length).set(list);
  const index = new MeshIndex();
  index.add(2, 3, 4, model);
  const out = new Writer();
  list[2] = 0x1234;
  index.write(out, list);
  const from = new Reader(out.bytes);
  expect([from.number(), from.number(), from.number()]).toEqual([2, 3, 4]);
  expect(new Uint32Array(readMesh(from, model, list.byteLength).buffer)).toEqual(list);
  expect(from.isDone).toBe(true);
  expect(v.getUint32(144, true)).toBe(0x7fff);
  for (const invalid of [
    Uint32Array.of(0x23, 3),
    Uint32Array.of(0xff),
    Uint32Array.of(0x41242040, 1, 0x8000, 123),
    Uint32Array.of(0x41242040, 1, 0, 124),
  ]) {
    out.clear();
    expect(() => index.write(out, invalid)).toThrow();
    expect(out.length).toBe(0);
  }
});
