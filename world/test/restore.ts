import { expect } from "bun:test";

// Heroes already have a byte representation. The rest of a running game must survive JSON.
export function restore<T>(record: T): T {
  const saved: T = JSON.parse(JSON.stringify(record));
  expect(saved).toEqual(record);
  return saved;
}
export const deep = process.env.DQIX_DEEP === "1";
