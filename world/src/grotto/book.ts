import type { Rom } from "@dqix/rom/rom";
import type { MapBook, MapChoice } from "@dqix/wire/menu";
import type { Hero } from "../hero.ts";
import { required } from "../records.ts";
import { type Generation, generation } from "./generate.ts";
import { count, discard, follow, readMap, record } from "./maps.ts";

// The three sorts are stable. The displayed sort names the *next* order.
// Keep the original indices until the room commits the displayed order.
export function treasureBooks(rom: Rom, code: WebAssembly.Module) {
  const readers = new Map<number, Generation>();
  function book(h: Hero, language: number): MapBook | undefined {
    const n = count(h);
    if (!n) return;
    let reader = readers.get(language);
    if (!reader) {
      reader = generation(rom, code, language);
      readers.set(language, reader);
    }
    const lib = reader;
    const entries = Array.from({ length: n }, (_, i) => {
      const map = readMap(h, i);
      const { name, level, rank, bossId } = lib.mapLabel(map);
      const state = { undiscovered: 1, discovered: 2, cleared: 3 }[map.state];
      const legacy = Number(map.kind === "legacy");
      const { treasures } = lib.boss(
        map.kind === "regular"
          ? { kind: "regular", id: bossId }
          : { kind: "legacy", id: bossId, level: map.level },
      );
      const row = {
        name,
        level,
        state,
        following: map.following,
        image: lib.entrance(map.location).image,
        discovered: map.discoveredBy,
        cleared: map.clearedBy,
        ...(map.kind === "legacy" && map.turns > 0 && { turns: map.turns }),
        treasure: treasures.map((t, j) =>
          map.drops & (1 << j) || (t.rate === 100 && state !== 1) ? t : null,
        ),
      };
      return { i, row, state, rank, legacy };
    });
    const sorted = entries
      .slice()
      .sort((a, b) => b.legacy - a.legacy || a.state - b.state || a.rank - b.rank);
    const order = () => sorted.map((e) => e.i);
    const orders = [order()];
    sorted.sort((a, b) => a.state - b.state || a.rank - b.rank || a.legacy - b.legacy);
    orders.push(order());
    sorted.sort((a, b) => a.rank - b.rank || a.legacy - b.legacy);
    orders.push(order());
    return { unknown: lib.unknown, hiddenRate: lib.hiddenRate, rows: entries.map((e) => e.row), orders };
  }
  function apply(h: Hero, a: MapChoice, language: number) {
    const order = book(h, language)?.orders[a.sort];
    if (!order || !Number.isInteger(a.index) || a.index < 0 || a.index >= order.length) return false;
    const index = required(order[a.index]);
    if (a.choice !== "keep" && readMap(h, index).following) return false;
    const records = order.map((i) => record(h, i).slice());
    for (const [i, bytes] of records.entries()) record(h, i).set(bytes);
    if (a.choice === "discard") discard(h, a.index);
    if (a.choice === "follow") follow(h, a.index);
    return true;
  }
  return { book, apply };
}
