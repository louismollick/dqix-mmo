import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { gunzipSync } from "node:zlib";
import { Rom } from "@dqix/rom/rom";
import { arena, B, S } from "../../src/battle/arena.ts";
import { zoneMonster } from "../../src/battle/monster.ts";
import { rules } from "../../src/battle/tables.ts";
import type { Encounter } from "../../src/battle/types.ts";
import { Hero } from "../../src/hero.ts";

type Setup = {
  ids: number[];
  overrides: string;
  rows: string;
  tests: { input: string; fixed: boolean; stats: string; encounter: string; rng: string }[];
};
const decode = (s: string) => Buffer.from(s, "base64");
test.skipIf(!process.env.DQIX_ORIGINAL_RULES || !process.env.DQIX_ROM)(
  "all recorded group assignments, enemy stats, zone overrides and setup draws",
  () => {
    const rom = read(process.env.DQIX_ROM ?? "");
    const lib = rules(
      new Rom((i, n) => rom.subarray(i, i + n)),
      new WebAssembly.Module(read(new URL("../../build/rules.wasm", import.meta.url))),
      JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
    );
    const dir = process.env.DQIX_ORIGINAL_RULES;
    const cases: Setup[] = JSON.parse(gunzipSync(read(`${dir}/setup.json.gz`)).toString());
    const party = lib.party([Hero.read(read(`${dir}/setup.sav`).subarray(32768, 65536))]);
    const ids = new Set<number>(),
      modified = new Set<number>();
    let total = 0;
    for (const entry of cases) {
      const data = decode(entry.overrides);
      const overrides = Array.from({ length: data.length / 64 }, (_, i) =>
        zoneMonster(data.subarray(i * 64, (i + 1) * 64)),
      );
      for (const id of entry.ids) (data.length ? modified : ids).add(id);
      const rows = decode(entry.rows);
      for (const [index, t] of entry.tests.entries()) {
        const input = decode(t.input);
        const groups = Array.from({ length: (input.readUInt8(1) >>> 4) & 3 }, (_, i) => ({
          monster: input.readUInt16LE(4 + 24 * i),
          count: input.readUInt8(14 + 24 * i) & 15,
        }));
        const z = arena(lib, party, {
          lead: input.readUInt16LE(2),
          script: null,
          fixedStats: t.fixed,
          surprise: 0,
          seeds: { battle: "1", public: "3039", field: 1 },
          groups,
          overrides,
        });
        const check = (at: number, expected: Buffer, what: string) => {
          const diff = expected.findIndex((v, i) => z.mem[at + i] !== v);
          if (diff !== -1)
            throw Error(
              `monsters ${entry.ids} case ${index} ${what} +${diff} expected ${expected[diff]} got ${z.mem[at + diff]}`,
            );
        };
        if (!index) {
          const ptr = z.mem.readUInt32LE(S + 0x688);
          for (let i = 0; i < rows.length; i += 132) {
            const id = rows.readUInt16LE(i) & 32767;
            if (!entry.ids.includes(id)) continue;
            let at = ptr;
            while (at < ptr + lib.battle.length - 4 && (z.mem.readUInt16LE(at) & 32767) !== id) at += 132;
            // Name glyphs are filled by the original's model loader.
            check(at, rows.subarray(i, i + 44), "monster");
            check(at + 64, rows.subarray(i + 64, i + 132), "attributes");
          }
        }
        check(S + 0x158, decode(t.stats), "stats");
        check(B + 0x81b0, decode(t.encounter), "groups");
        check(z.pub, decode(t.rng), "seed");
        total++;
      }
    }
    expect(ids.size).toBe(438);
    expect(modified).toEqual(ids);
    expect(total).toBe(8052);

    // The lead was already first in all 8,052 setups above. These five
    // contacts capture both sides of the original model loader.
    const contacts: (Pick<Encounter, "groups" | "lead"> & {
      public: string;
      after: string;
      stats: string;
      encounter: string;
    })[] = JSON.parse(read(`${dir}/../battle-order-1/setup.json`, "utf8"));
    expect(contacts).toHaveLength(5);
    const positions = new Set<number>();
    for (const { lead, groups, public: seed, after, stats, encounter } of contacts) {
      positions.add(groups.findIndex((g) => g.monster === lead));
      const input = { lead, groups, surprise: 0, seeds: { battle: "1", public: seed, field: 1 } } as const;
      const z = arena(lib, party, { ...input, script: null });
      const compare = (at: number, hex: string) =>
        expect(Buffer.from(hex, "hex").findIndex((v, i) => z.mem[at + i] !== v)).toBe(-1);
      compare(B + 0x81b0, encounter);
      expect(z.mem.readUInt16LE(z.enemyAt(z.allies) + 2)).toBe(lead);
      compare(S + 0x158, stats);
      expect(z.mem.readBigUInt64LE(z.pub).toString(16)).toBe(after);
      const scripted = arena(lib, party, { ...input, script: 1 });
      for (const [i, group] of groups.entries())
        expect(scripted.mem.readUInt16LE(B + 0x81b4 + i * 24)).toBe(group.monster);
    }
    expect(positions).toEqual(new Set([1, 2]));
  },
  600000,
);
