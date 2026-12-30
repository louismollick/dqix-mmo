import { startEvent } from "../../src/event.ts";

export function script(...calls: number[][]) {
  const list = new DataView(
    new Int32Array([1, 72, 0, 0, 102 | (12 << 16), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1]).buffer,
  );
  const file = new DataView(new Int32Array([0x324253, 20, 36, 0, 0, 0, 0, 1, 0, ...calls.flat()]).buffer);
  return { file, state: startEvent(0, list, file) };
}
export const call = (id: number, ...args: number[]) => [
  3,
  1,
  id,
  ...args,
  21,
  1 + args.length / 3,
  0,
  23,
  0,
  0,
];
