import type { Module } from "@dqix/rom/program";
import { view } from "@dqix/rom/rom";
import { required } from "./records.ts";

// QueueFacilityTask dispatches by index into the main program's prefix table.
const tasks = [
  "inn",
  "church",
  "bank",
  "shop",
  "party",
  "reception",
  "alchemy",
  "party",
  "abbey",
  "abbey",
  "starflight",
  "reception",
] as const;
export type Facility = { name: (typeof tasks)[number]; tag: number; argument: number };
export function readFacilities(modules: Module[]) {
  const { bytes, base } = required(modules.find((m) => m.name === "main"));
  const table = view(bytes);
  return tasks.map((name, index) => {
    const tag = index + 1;
    const start = table.getUint32(0x020f0afc + tag * 4 - base, true) - base;
    const end = bytes.indexOf(0, start);
    if (bytes[start] !== 60 || end <= start) throw Error("Invalid facility prefix");
    return { name, tag, prefix: bytes.subarray(start, end) };
  });
}

// The selected line can contain several facilities interleaved with text.
// Offsets refer to the original script, so a saved scene needs no localized text.
export function facilities(file: DataView, at: number, table: ReturnType<typeof readFacilities>) {
  const result: Facility[] = [];
  const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength);
  while (result.length < 4 && file.getUint8(at)) {
    const c = file.getUint8(at);
    if (c !== 60) {
      at += (c >= 0x81 && c <= 0x9f) || (c >= 0xe0 && c <= 0xea) ? 2 : 1;
      continue;
    }
    const match = table.find(({ prefix }) => prefix.every((byte, i) => byte === bytes[at + i]));
    if (match) {
      const { name, tag, prefix } = match;
      let argument = 0;
      if (tag === 1 || tag === 2 || tag === 4) {
        let i = at + prefix.length;
        const sign = bytes[i] === 45 ? -1 : 1;
        if (sign < 0) i++;
        for (let digit = file.getUint8(i); digit >= 48 && digit <= 57; digit = file.getUint8(++i))
          argument = argument * 10 + digit - 48;
        argument = ((sign * argument) << 16) >> 16;
      }
      result.push({ name, tag, argument });
    }
    while (file.getUint8(at) && file.getUint8(at) !== 62) at++;
    if (file.getUint8(at)) at++;
  }
  return result;
}
