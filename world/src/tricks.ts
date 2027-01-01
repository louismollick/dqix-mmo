import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import type { Hero } from "./hero.ts";

export function readTricks(rom: Rom, modules = readProgram(rom)) {
  const main = modules.find((m) => m.name === "main");
  if (!main) throw Error("Missing party trick list");
  const data = view(main.bytes);
  return Array.from({ length: 32 }, (_, i) => data.getInt16(0x020e87c0 - main.base + 2 * i, true));
}
// The menu looks up tricks by list position. The save stores their animation IDs.
export function availableTricks(h: Hero, order: number[]) {
  return order.filter((_, i) => i <= 16 || h.flags.has(0xc02 + i - 17));
}
export function assignTrick(h: Hero, order: number[], slot: number, trick: number) {
  if (
    !Number.isInteger(slot) ||
    slot < 0 ||
    slot >= h.tricks.length ||
    !availableTricks(h, order).includes(trick)
  )
    return { kind: "refused" as const, reason: "trick" as const };
  h.tricks[slot] = trick;
  return { kind: "trick" as const, slot, trick };
}

// The field menu counts a whole sequence once, even when it fires no trigger.
export function recordGesture(hero: Hero) {
  if (hero.gestureCounted) {
    delete hero.gestureCounted;
    return;
  }
  const data = view(hero.records);
  for (const [at, shift] of [
    [0x64, 12],
    [0xb8, 0],
  ] as const) {
    const word = data.getUint32(at, true);
    if (((word >>> shift) & 1023) < 1023) data.setUint32(at, word + (1 << shift), true);
  }
}
