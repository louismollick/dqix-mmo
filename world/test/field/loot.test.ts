import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { resumeSlot } from "../../../server/src/save.ts";
import { collect, containers, looted, treasure } from "../../src/field/loot.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { program, ready } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
const heap = 0x800000,
  manager = heap + 0x100,
  name = heap + 0x200,
  arc = heap + 0x1000,
  seed = 0x20eef30;

test.skipIf(!save || !process.env.DQIX_ROM)(
  "container placement, rolls and draw order match LoadZoneContainers",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      card = readFileSync(save),
      c = ready(p, card),
      tables = treasure(p.rom);
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      _ZN13SafeAllocator5ResetEv(heap: number): void;
      _ZN24LootableContainerManager5ResetEv(manager: number): void;
      _ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator(
        manager: number,
        archive: number,
        size: number,
        name: number,
        heap: number,
      ): void;
    };
    const arcData = p.rom.file("data/scenario/treasure.nsarc");
    c.memory.set(arcData, arc);
    const w = (p: number) => c.view.getInt32(p, true),
      u = (p: number) => c.view.getUint16(p, true);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x20000, 0x50000);
    const start = resumeSlot(card);
    if (start === null) throw Error("Missing slot");
    const slot = card.subarray(start, start + slotSize);
    for (const initial of [0, 1, 0xdeadbeef, 0xffffffff]) {
      const random = { seed: initial };
      c.view.setUint32(seed, initial, true);
      for (const map of tables.maps.keys()) {
        g._ZN13SafeAllocator5ResetEv(heap);
        g._ZN24LootableContainerManager5ResetEv(manager);
        c.memory.set(new TextEncoder().encode(`${map}\0`), name);
        g._ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator(
          manager,
          arc,
          arcData.length,
          name,
          heap,
        );
        const room = containers(tables, map, random);
        expect(room.length, map).toBe(u(manager + 8));
        expect(random.seed, map).toBe(c.view.getUint32(seed, true));
        let at = w(manager + 4);
        for (const row of room) {
          const flags = u(at + 4),
            kind = (flags >>> 4) & 7;
          const expected = (["chest", "pot", "barrel", "cupboard", "blue"] as const)[kind];
          if (!expected) throw Error("Unknown container kind");
          expect(row, map).toEqual({
            kind: expected,
            id: u(at),
            lock: flags & 3,
            point: { x: w(at + 8), y: w(at + 12), z: w(at + 16) },
            // Pot and barrel orientation is an uninitialized stack read in the original.
            orientation: kind === 1 || kind === 2 ? 0 : c.view.getInt16(at + 6, true),
            loot: { type: (flags >>> 2) & 3, value: u(at + 2) },
          });
          if (initial === 0) {
            const hero = Hero.read(slot);
            hero.flags.bytes.fill(0);
            const { ids, counts } = hero.importantBag;
            ids.fill(0);
            counts.fill(0);
            const delivered: number[] = [];
            const receive = (_: Hero, item: number) => {
              delivered.push(item);
              return [];
            };
            if (row.lock) {
              const before = hero.seal();
              expect(collect(hero, row, receive)[0]?.kind).toBe("locked");
              expect(hero.seal()).toEqual(before);
              ids[0] = 0x5619 + row.lock;
              counts[0] = 1;
            }
            expect(collect(hero, row, receive)[0]?.kind).toBe("opened");
            const after = hero.seal(),
              copy = Hero.read(after);
            expect(looted(copy, row)).toBeTrue();
            expect(collect(copy, row, receive)[0]?.kind).toBe("searched");
            expect(copy.seal()).toEqual(after);
            expect(delivered).toEqual(row.loot.type === 2 ? [row.loot.value] : []);
          }
          at = w(at + 20);
        }
        expect(at).toBe(0);
      }
    }
  },
  30000,
);
