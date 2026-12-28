import { expect, test } from "bun:test";
import { gathering } from "../../src/field/gather.ts";
import { collect, containers, receive, treasure } from "../../src/field/loot.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { field } from "../kit/items.ts";
import { flags } from "../kit/reference.ts";

test.skipIf(!process.env.DQIX_CARTRIDGE || !process.env.DQIX_ROM)(
  "field rewards leave the same full card as the original item and gold routines",
  () => {
    const { p, c, items, table } = field();
    const g = c.game as typeof c.game & {
      AddItem_0207d300(ctx: number, id: number, count: number, alive: number): number;
      func_0207d2c4(ctx: number, gold: number): number;
      SetFlag_0206df6c(flags: number, base: number, index: number, on: number): void;
    };
    const ctx = 0x810000;
    c.view.setUint32(ctx + 44, table, true);
    function card() {
      const out = p.writeQuickSave(c.memory);
      if (!out) throw Error("No card");
      return out;
    }
    const tables = treasure(p.rom);
    const gathered = new Set<number>();
    for (let layout = 0; layout < 8; layout++) {
      const data = gathering(p.rom, layout, p.modules);
      for (const id of data.prizes) gathered.add(id);
      for (const spots of data.maps.values()) for (const s of spots) if (s.item) gathered.add(s.item);
    }
    const random = { seed: 0x31415926 };
    const all = [...tables.maps.keys()].flatMap((map) => containers(tables, map, random));
    const set = (index: number, on: number) => g.SetFlag_0206df6c(flags, flags + 0x8c, index, on);
    for (const row of all) set(row.id + (row.kind === "chest" ? 0x212 : 0x79e), 0);
    g.AddItem_0207d300(ctx, 0x561c, 1, 0);
    const before = card(),
      ram = c.memory.slice(0x02000000, 0x02400000);
    function compare(hero: Hero, label: string) {
      const expected = before.slice();
      expected.set(hero.seal(), slotSize);
      const after = card();
      const diff = after.findIndex((b, i) => b !== expected[i]);
      expect(diff, label).toBe(-1);
    }
    for (const row of all) {
      c.memory.set(ram, 0x02000000);
      const hero = Hero.read(before.subarray(slotSize));
      const { value, type } = row.loot;
      if (type === 2) g.AddItem_0207d300(ctx, value, 1, 0);
      if (type === 1) g.func_0207d2c4(ctx, value);
      set(row.id + (row.kind === "chest" ? 0x212 : 0x79e), 1);
      expect(collect(hero, row, items)[0]?.kind).toBe("opened");
      compare(hero, `${row.kind} ${row.id}`);
    }
    for (const id of gathered) {
      c.memory.set(ram, 0x02000000);
      const hero = Hero.read(before.subarray(slotSize));
      g.AddItem_0207d300(ctx, id, 1, 0);
      receive(hero, items, id);
      compare(hero, `gather ${id}`);
    }
  },
  30000,
);
