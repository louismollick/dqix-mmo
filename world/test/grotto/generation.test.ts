import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import { treasureTables } from "@dqix/rom/treasure";
import { generation } from "../../src/grotto/generate.ts";

const dir = process.env.DQIX_GROTTO;
if (!dir) test.skip("grotto generation recordings", () => {});
else {
  const bytes = read(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const code = new WebAssembly.Module(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = generation(rom, code);
  const t = treasureTables(rom);
  const bands = [...new Set([...t.BOSSES, ...t.MONSTER_RANKS, ...t.FLOORS].map(([q]) => q))].sort(
    (a, b) => a - b,
  );

  test("all seeds, every quality band and every floor against the full build", () => {
    const hashes = read(join(dir, "generation.bin"));
    expect(hashes.length).toBe(65536 * 16);
    for (let seed = 0; seed <= 65535; seed++) {
      const maps = bands.map((q) => lib.regular(seed, q));
      if (Bun.hash.wyhash(JSON.stringify(maps)) !== hashes.readBigUInt64LE(seed * 16))
        throw Error(`Map mismatch at seed ${seed}`);
      const floors = Array.from({ length: 16 }, (_, i) => lib.floor(seed, i + 1));
      if (Bun.hash.wyhash(JSON.stringify(floors)) !== hashes.readBigUInt64LE(seed * 16 + 8))
        throw Error(`Layout mismatch at seed ${seed}`);
    }
  }, 600000);
}
