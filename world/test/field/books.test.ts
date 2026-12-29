import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { shelfFile } from "../../src/field/books.ts";
import { zone } from "../../src/field/map.ts";
import { sceneStep } from "../../src/field/scene.ts";
import { area, arrive, ground, readPlaces, walk } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { counterStory, flags, program, ready } from "../kit/reference.ts";
import { restore } from "../restore.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL)(
  "shelf scripts, unread recipes and closing a restored page against the original",
  () => {
    const p = program(),
      c = ready(p, readFileSync(required(save))),
      data = readPlaces(p.rom, p.modules);
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      _ZN13SafeAllocator5ResetEv(heap: number): void;
      RunBookshelfScript_ov017_021acc8c(heap: number, input: number, length: number, entry: number): void;
      UpdateBookshelfTask_ov017_021ac3b0(task: number): void;
      SetFlag_0206df6c(flags: number, base: number, id: number, value: number): void;
    };
    const task = 0x800000,
      heap = task + 16,
      entry = task + 0x100,
      input = task + 0x10000;
    const v = c.view,
      word = (a: number) => v.getUint32(a, true);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, task + 0x50000, 0x50000);
    v.setUint32(task + 12, entry, true);
    let count = 0,
      cards = 0,
      learned = 0;
    const story = { ...counterStory(p, "M03D0"), rows: [] },
      now = { year: 2010, month: 3, day: 4, hour: 12, minute: 45 };
    const card = () => required(p.writeQuickSave(c.memory) ?? undefined);
    for (const [name, map] of data.list.authored) {
      const layout = zone(p.rom, data.list, name);
      for (const f of layout.features) {
        if (f.kind !== 8 || f.data.type !== "marker") continue;
        const { id } = f.data;
        const file = required(shelfFile(p.rom, p.modules, name.charAt(0).toUpperCase()));
        c.memory.set(file, input);
        c.memory.fill(0, entry, entry + 24);
        v.setUint16(entry + 16, map, true);
        v.setUint16(entry + 18, id, true);
        g._ZN13SafeAllocator5ResetEv(heap);
        g.RunBookshelfScript_ov017_021acc8c(heap, input, file.length, entry);
        const book = data.books.lookup(name, map, id);
        count++;
        expect(!!book).toBe(!!v.getUint8(entry + 23));
        if (!book) continue;
        const flag = v.getUint8(entry + 20) === 1 ? 0x114c + v.getUint8(entry + 21) : null;
        expect(book.flag).toBe(flag);
        expect([book.ordinary, book.recipe, book.known]).toEqual([0, 4, 8].map((i) => !!word(entry + i)));
        expect(book.recipes).toEqual(
          Array.from({ length: v.getUint8(entry + 22) }, (_, i) =>
            v.getInt16(word(entry + 12) + i * 2, true),
          ),
        );
        if (flag === null) continue;
        g.SetFlag_0206df6c(flags, flags + 0x8c, flag, 0);
        for (const unlocked of [0, 1, 1]) {
          g.SetFlag_0206df6c(flags, flags + 0x8c, 0x777, unlocked);
          const before = card(),
            h = Hero.read(before.subarray(slotSize));
          // The room in the reference stays loaded. Mirror just the book task there,
          // with no post-book scenario installed on either side.
          const room = area(data, map);
          const trip = arrive(
            h,
            data,
            room,
            {
              random: { seed: 15 },
              field: { hi: 68, lo: 73 },
              clock: { index: 1, seconds: 37 },
              tick: 23,
              cooldown: 1,
              repel: null,
            },
            { point: f.center, yaw: f.facing, entry: 1 },
          );
          walk(h, trip, room, ground(h, data, room, trip), [], { yaw: null, examine: true });
          expect(trip.pending?.kind).toBe("book");
          const original = h.position;
          const oldMap = h.map;
          h.map = map;
          const read = h.flags.has(flag);
          const initial = h.alchemy.slice();
          sceneStep(h, data, room, trip, story, { type: "interact" }, now);
          if (trip.pending?.kind !== "reading") throw Error("No page");
          expect(trip.pending.page).toBe(
            unlocked
              ? read
                ? "known"
                : book.recipe
                  ? "recipe"
                  : "empty"
              : book.ordinary
                ? "ordinary"
                : "empty",
          );
          expect(h.flags.has(flag)).toBe(read);
          expect(h.alchemy).toEqual(initial);
          const restored = restore(trip);
          const { events } = sceneStep(h, data, room, restored, story, { type: "closeBook" }, now);
          expect(restored.pending).toBeNull();
          h.map = oldMap;
          if (original) h.setPosition(original);
          learned += events.length;
          v.setUint8(task + 0x28, 5);
          g.UpdateBookshelfTask_ov017_021ac3b0(task);
          expect(v.getUint8(task + 0x28)).toBe(6);
          before.set(h.seal(), slotSize);
          expect(Buffer.compare(before, card())).toBe(0);
          cards++;
        }
      }
    }
    expect(count).toBeGreaterThan(150);
    expect(cards).toBeGreaterThan(140);
    expect(learned).toBeGreaterThan(0);
  },
);
