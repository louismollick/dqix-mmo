import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { gather, gathering, initSpots, markers, tickSpots } from "../../src/field/gather.ts";
import { draw } from "../../src/field/loot.ts";
import { Hero } from "../../src/hero.ts";
import { readItems } from "../../src/items.ts";
import { importCard } from "../../src/save.ts";
import { flags, program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
const manager = 0x2108fe4,
  records = state + 0x5cdc,
  seed = 0x20eef30,
  clock = 0x800000,
  name = 0x800100,
  zone = 0x20fb3f0;

test.skipIf(!save || !process.env.DQIX_ROM)(
  "all gathering layouts, countdowns, refills, collection and reload",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      card = readFileSync(save),
      c = ready(p, card),
      items = readItems(p.rom, p.modules);
    const g = c.game as typeof c.game & {
      ClearFieldItemSpots_0208e4bc(manager: number): void;
      InitFieldItemSpots_0208ea10(clock: number, newGame: number): void;
      UpdateFieldItemSpots_0208ec78(clock: number): void;
      LoadFieldItemSpots_0208e520(manager: number, name: number): void;
      _ZNK9GameState21GetEffectiveDeltaTimeEv(state: number): number;
      g_keyManager: WebAssembly.Global<"i32">;
      _ZN9GameState20GetUnknownGameObjectEv(state: number): number;
      func_ov017_021986fc(resources: number): void;
    };
    const { memory: m, view: v } = c,
      w = (at: number) => v.getUint32(at, true),
      set = (at: number, n: number) => v.setUint32(at, n, true);
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    const elapsed = g._ZNK9GameState21GetEffectiveDeltaTimeEv(state);
    const seeds = new Map<number, number>();
    for (let i = 0; i < 100; i++) seeds.set(draw({ seed: i }) % 8, i);
    expect(seeds.size).toBe(8);
    for (const [layout, initial] of seeds) {
      const hero = importCard(card).hero;
      hero.spots.fill(0);
      hero.spotSet = 8;
      hero.flags.set(1942, !!(layout & 1));
      hero.flags.set(1944, !!(layout & 2));
      m.set(hero.flags.bytes, flags + 0x8c);
      m.fill(0, records, records + 400);
      m[records - 2] = 8;
      set(seed, initial);
      g.ClearFieldItemSpots_0208e4bc(manager);
      g.InitFieldItemSpots_0208ea10(clock, 1);
      const random = { seed: initial },
        data = gathering(p.rom, draw(random) % 8, p.modules);
      initSpots(hero, data);
      function compare() {
        expect(hero.spotSet).toBe(v.getUint8(records - 2));
        expect(random.seed).toBe(w(seed));
        expect(
          Buffer.compare(
            new Uint8Array(hero.spots.buffer, hero.spots.byteOffset, 400),
            m.subarray(records, records + 400),
          ),
        ).toBe(0);
      }
      compare();
      const timer = { index: 0, seconds: 60 },
        guests = layout * 200;
      set(zone + 0x2374, guests);
      // Make the first update land exactly on the minute.
      timer.seconds = Math.fround(60 - Math.fround(elapsed / 1000));
      v.setFloat32(clock + 4, timer.seconds, true);
      for (let i = 0; i < 2000; i++) {
        g.UpdateFieldItemSpots_0208ec78(clock);
        tickSpots(hero, timer, random, elapsed, guests);
        expect(timer.index).toBe(v.getUint8(clock));
        expect(timer.seconds).toBe(v.getFloat32(clock + 4, true));
        compare();
      }
      // The reference supports two flag gates beyond the always-on ROM rows.
      for (const condition of [2, 3]) {
        const original = w(records);
        const word = 0x80000000 | (condition << 29) | (1 << 9) | 2;
        hero.spots[0] = word;
        set(records, word);
        timer.index = m[clock] = 0;
        timer.seconds = 60;
        v.setFloat32(clock + 4, 60, true);
        g.UpdateFieldItemSpots_0208ec78(clock);
        tickSpots(hero, timer, random, elapsed, guests);
        compare();
        hero.spots[0] = original;
        set(records, original);
      }
      for (const [map, spots] of data.maps) {
        m.set(new TextEncoder().encode(`${map}\0`), name);
        g.LoadFieldItemSpots_0208e520(manager, name);
        expect(v.getUint16(manager + 8, true), map).toBe(spots.length);
        let at = w(manager + 4);
        for (const s of spots) {
          expect((w(at) >>> 16) & 127, map).toBe(s.id);
          expect(w(at) & 65535, map).toBe(s.item);
          for (const [i, point] of s.points.entries()) {
            const q = at + 12 + i * 12;
            expect(point, map).toEqual({
              x: v.getInt32(q, true),
              y: v.getInt32(q + 4, true),
              z: v.getInt32(q + 8, true),
            });
          }
          at = w(at + 108);
        }
        expect(at).toBe(0);
        const bt = { lo: 0, hi: layout };
        set(0x2108ddc, bt.lo);
        set(0x2108de0, bt.hi);
        set(state + 0x5cb0, hero.story.chapter);
        // A single visible pickup at every possible position, independent of the refill roll.
        const leader = g._ZN9GameState20GetUnknownGameObjectEv(state);
        const resources = w(state),
          queue = w(resources + 0x36fc),
          task = w(resources + 0x3afc + 4 * 11);
        set(zone + 8, name - 5);
        set(g.g_keyManager.value, 1);
        at = w(manager + 4);
        for (const s of spots) {
          const word = hero.spots[s.id] ?? 0,
            slot = records + 4 * s.id;
          set(at + 8, slot);
          for (const [position, point] of s.points.slice(0, s.id >= 98 ? 7 : s.capacity).entries()) {
            const sample = Hero.read(hero.seal()),
              bit = 1 << position;
            for (const other of spots) sample.spots[other.id] = (sample.spots[other.id] ?? 0) & ~(255 << 17);
            sample.spots[s.id] = (word & ~(255 << 17)) | (bit << 17);
            set(slot, sample.spots[s.id] ?? 0);
            set(at + 4, (w(at + 4) & ~(255 << 21)) | (bit << 21));
            set(leader + 68, point.x);
            set(leader + 72, point.y);
            set(leader + 76, point.z);
            set(queue, 0);
            set(queue + 4, 0);
            m.set(sample.flags.bytes, flags + 0x8c);
            g.func_ov017_021986fc(resources);
            expect(w(queue), map).toBe(task);
            const item = v.getUint16(task + 12, true);
            const events = gather(sample, data, map, point, bt, items);
            expect(events[0], map).toEqual({ kind: "gathered", spot: s.id, position, item });
            expect(markers(sample, data, map).length).toBe(0);
            expect(sample.spots[s.id]).toBe(w(slot));
            expect(sample.flags.has(0xc12 + s.id)).toBeTrue();
            expect(bt).toEqual({ lo: w(0x2108ddc), hi: w(0x2108de0) });
          }
          set(at + 8, 0);
          set(slot, word);
          at = w(at + 108);
        }
      }
      g.InitFieldItemSpots_0208ea10(clock, 1);
      initSpots(hero, data);
      compare();
    }
  },
  30000,
);
