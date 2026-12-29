import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Hero, slotSize } from "@dqix/world/hero";
import { canvass, dismiss, inInn, innEquipment } from "@dqix/world/inn";
import { Console, loadProgram } from "../../src/console.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "guest cards, privacy, maps and a repeated meeting match portable exports",
  () => {
    const program = loadProgram(DQIX_ROM);
    function boot(file: string) {
      const save = readFileSync(join(DQIX_PARTY_SAVES, file));
      const c = new Console(program, { save, bootTime: 1760000000 });
      for (let i = 0; i < 2000 && !c.guestbook; i++) c.frame({ buttons: i >= 600 && i % 200 < 5 ? 1 : 0 });
      if (!c.guestbook) throw Error("No guestbook");
      return {
        c,
        card() {
          const bytes = c.portable(save);
          if (!bytes) throw Error("No export");
          return bytes;
        },
      };
    }
    const a = boot("1.sav"),
      b = boot("2.sav");
    const original = a.c.state();
    const map = 0x020f98ce;
    const equipment = innEquipment(program.modules);
    const remove = (a.c.game as typeof a.c.game & { func_02098970(book: number, entry: number): number })
      .func_02098970;
    b.c.memory.set([18, 19, 255, 8, 0, 20, 21, 22], 0x020f33d8 + 0x569c + 8);
    for (const scenario of ["map", "malformed", "empty"]) {
      const greeting = scenario !== "empty";
      a.c.restore(original);
      if (scenario === "malformed") {
        let first = map;
        while (first < map + 99 * 28 && (b.c.view.getUint8(first) & 7) !== 4) first += 28;
        if (first >= map + 99 * 28) throw Error("No cleared map");
        b.c.memory.copyWithin(map, first, first + 28);
        b.c.memory.copyWithin(map + 28, map, map + 28);
        b.c.memory[map + 21] = 0;
        b.c.memory[map - 2] = 2;
      }
      if (!greeting) b.c.memory[map - 2] = 0;
      const before = a.card();
      const to = Hero.read(before.subarray(slotSize)),
        from = Hero.read(b.card().subarray(slotSize));
      expect(inInn(to.map) && to.map === from.map).toBeTrue();
      expect(Buffer.compare(from.playerId, b.c.playerId)).toBe(0);
      if (scenario === "malformed") {
        // The guest sender clamps its scan even when the imported count is too large.
        b.c.memory[map - 2] = 255;
        from.treasureMaps[0] = 255;
      }
      const sender = b.c.state(),
        unchanged = from.seal();
      for (let i = 0; i < 2; i++) {
        const added = a.c.canvass({ player: b.c, greeting });
        expect(added).toBe(i === 0);
        expect(canvass(to, from, { year: 2025, month: 10, day: 9, greeting })).toBe(added);
        before.set(to.seal(), slotSize);
        const after = a.card();
        const different: number[] = [];
        for (let j = 0; j < before.length; j++) if (before[j] !== after[j]) different.push(j - slotSize);
        expect(different.slice(0, 40)).toEqual([]);
        expect(Buffer.compare(b.c.state(), sender)).toBe(0);
        expect(Buffer.compare(from.seal(), unchanged)).toBe(0);
      }
      const book = a.c.guestbook;
      expect(remove(book, book)).toBe(1);
      expect(dismiss(to, to.guestTotal, equipment)).toBeTrue();
      before.set(to.seal(), slotSize);
      expect(Buffer.compare(before, a.card())).toBe(0);
    }
    a.c.restore(original);
    const before = a.card();
    const live = Hero.read(before.subarray(slotSize));
    let h = Hero.read(before.subarray(slotSize));
    for (let i = 0; i < 31; i++) {
      b.c.playerId[0] = i + 1;
      const from = Hero.read(b.card().subarray(slotSize));
      const added = a.c.canvass({ player: b.c, greeting: true });
      expect(added).toBe(i < 30);
      expect(canvass(h, from, { year: 2025, month: 10, day: 9, greeting: true })).toBe(added);
      expect(canvass(live, from, { year: 2025, month: 10, day: 9, greeting: true })).toBe(added);
      expect(Buffer.compare(h.seal(), live.seal())).toBe(0);
      before.set(h.seal(), slotSize);
      expect(Buffer.compare(before, a.card()), `insertion ${i}`).toBe(0);
      h = Hero.read(before.subarray(slotSize));
    }
  },
  20000,
);
