import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Console, loadProgram } from "../src/console.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
const program =
  DQIX_ROM && DQIX_BASE_SAVE ? loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM) : null;
const debug = program && WebAssembly.Module.exports(program.code).some((e) => e.name === "func_020a3720");

test.skipIf(!debug)(
  "every legacy map uses its own localized boss and map name",
  () => {
    if (!program) throw new Error("Missing debug program");
    const save = readFileSync(DQIX_BASE_SAVE);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = new Console(program, { save, bootTime: 1760000000, language });
      for (let i = 0; i < 1000; i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
      const g = c.game as typeof c.game & {
        func_020a3720(): number;
        _ZN9GameState26GetTreasureMapLanguageDataEv(at: number): number;
        _Z16GetGameResourcesv(): number;
        _ZN23DetailedTreasureMapData17LegacyBossMapData8PopulateEhht(
          at: number,
          boss: number,
          level: number,
          turns: number,
        ): void;
      };
      expect(g.func_020a3720()).toBe(1);
      const word = (a: number) => c.view.getUint32(a, true);
      const half = (a: number) => c.view.getUint16(a, true);
      const base = g._ZN9GameState26GetTreasureMapLanguageDataEv(0x020f33d8);
      const offsets = word(g._Z16GetGameResourcesv() + 0x448c);
      let at = base + word(offsets + 64);
      expect(half(at)).toBe(13);
      at += 2;
      const text = () => {
        const length = half(at + 2);
        at += 4 + length;
        return c.memory.slice(at - length, at);
      };
      const dest = 0x023f0000;
      for (let i = 0; i < 13; i++) {
        const id = half(at),
          monster = half(at + 2);
        at += 10;
        const boss = text(),
          map = text();
        c.memory.fill(0, dest, dest + 4096);
        g._ZN23DetailedTreasureMapData17LegacyBossMapData8PopulateEhht(dest, id, 99, 1);
        expect(half(dest + 2)).toBe(monster);
        expect(c.memory.slice(dest + 14, dest + 14 + boss.length)).toEqual(boss);
        expect(Buffer.from(c.memory.subarray(dest, dest + 4096)).includes(map)).toBe(true);
      }
    }
  },
  15000,
);
