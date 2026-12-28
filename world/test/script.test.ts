import { expect, test } from "bun:test";
import { float, instruction, integer, type Machine, numberOf } from "../src/script.ts";

function run(op: number, values: ReturnType<typeof integer>[], x = 0, y = 0) {
  const file = new DataView(new Int32Array([0, 0, 12, op, x, y]).buffer);
  const frame = { pc: 0, locals: [integer(0)], stack: values };
  const state: Machine = { frames: [frame], globals: [] };
  const result = instruction(file, state);
  return { result, pc: frame.pc, stack: frame.stack };
}
test("script arithmetic preserves integer overflow and binary32 precision", () => {
  expect(run(8, [integer(0x70000001), integer(0x70000001)]).stack).toEqual([integer(-536870911)]);
  expect(run(9, [integer(-5), integer(2)]).stack).toEqual([integer(-2)]);
  expect(run(9, [integer(-5), float(2)]).stack).toEqual([float(-2.5)]);
  expect(run(10, [integer(-5), integer(2)]).stack).toEqual([integer(-1)]);
  expect(run(6, [integer(16777217), float(-16777216)]).stack).toEqual([float(0)]);
  expect(run(11, [float(0)]).stack).toEqual([float(-0)]);
  expect(numberOf(float(-0))).toBe(-0);
  expect(run(25, [integer(8), integer(2)]).stack).toEqual([integer(10)]);
  expect(run(26, [integer(0)]).stack).toEqual([integer(1)]);
  expect(run(29, [float(0)]).stack).toEqual([float(0)]);
  expect(run(30, [float(0)]).stack).toEqual([float(1)]);
});
test("only integer zero is false and a taken branch can leave its result on the stack", () => {
  expect(run(18, [float(0)], 60, 1)).toEqual({ pc: 60, stack: [integer(1)], result: undefined });
  expect(run(17, [integer(0)], 48, 1)).toEqual({ pc: 48, stack: [integer(0)], result: undefined });
  expect(run(17, [float(0)], 48, 1).pc).toBe(12);
  expect(run(14, [float(2), integer(3)], 42).stack).toEqual([integer(1)]);
  expect(() => run(26, [float(0)])).toThrow("Expected integer");
});
