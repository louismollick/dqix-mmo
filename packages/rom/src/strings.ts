import { latin1, type Rom, view } from "./rom.ts";
import { unfold } from "./unfold.ts";

// Each localized archive has its own member order, independent of
// firmware order. Resolve names in the worker from the player's ROM.
export function member(rom: Rom, file: string, order: number[], language: number) {
  const part = unfold(rom.file(file))[order[language - 1] ?? 0]?.()[0];
  if (!part) throw Error("Missing menu resource");
  return part;
}
export function string(bytes: Uint8Array, start: number) {
  return latin1(bytes.subarray(start, bytes.indexOf(0, start))).replaceAll("[-]", "");
}
export function strings(bytes: Uint8Array) {
  const v = view(bytes),
    n = v.getUint32(0, true) & 4095;
  const entries = new Map<number, number>();
  for (let i = 0; i < n; i++)
    entries.set(v.getUint32(4 + 8 * i, true), 4 + 8 * n + v.getUint32(8 + 8 * i, true));
  return (id: number) => {
    const at = entries.get(id);
    return at === undefined ? "" : string(bytes, at);
  };
}
