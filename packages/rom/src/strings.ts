import { latin1, type Rom, view } from "./rom.ts";
import { unfold } from "./unfold.ts";

// Each localized archive has its own member order, independent of
// firmware order.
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

// Label scripts share strings across IDs. Their text pool is not an index.
export function labels(bytes: Uint8Array, start = 40) {
  const v = view(bytes),
    base = v.getUint32(4, true);
  const entries = new Map<number, string>();
  for (let at = start; at + 12 <= base && v.getUint16(at, true) === 0x67; at += 12) {
    const offset = v.getUint32(at + 8, true);
    if (offset !== 0xffffffff) entries.set(v.getUint32(at + 4, true), string(bytes, base + offset));
  }
  return (id: number) => entries.get(id) ?? "";
}

export function actionNames(rom: Rom, language: number) {
  const skills = new Map<number, string>();
  for (const bytes of [
    member(rom, "data/prm/actdt_a.gp2", [3, 2, 4, 1, 5], language),
    member(rom, "data/prm/actdt_b.gp2", [5, 4, 1, 3, 2], language),
  ]) {
    const v = view(bytes),
      n = v.getUint32(0, true) & 4095;
    for (let i = 0; i < n; i++) {
      const at = 4 + 60 * i;
      skills.set(v.getUint16(at + 4, true) & 4095, string(bytes, 4 + n * 60 + v.getUint32(at, true)));
    }
  }
  return skills;
}
