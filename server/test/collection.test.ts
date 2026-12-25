import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { rollGrotto, treasureTables } from "@dqix/rom/treasure";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { readCollection, recordMaps, registry } from "../src/collection.ts";
import { crc32, SLOT } from "../src/save.ts";

function save(state: number, named: boolean) {
  const b = Buffer.alloc(SLOT * 2);
  b[21] = 1;
  b.set([18, 57, 57], 136 + 320);
  b[24204] = 1;
  const entry = b.subarray(24206, 24234);
  entry[0] = state | 8;
  if (named) entry.set([18, 57, 57], 1);
  entry[21] = 11;
  entry[23] = 2;
  entry[26] = 50;
  b.writeUInt32LE(crc32(b.subarray(20, 36)), 16);
  b.writeUInt32LE(crc32(b.subarray(40, 132)), 36);
  b.writeUInt32LE(crc32(b.subarray(136, 28644)), 132);
  b.copy(b, SLOT, 0, SLOT);
  return b;
}

test("only an earlier unnamed map earns discovery, and a duplicate clear counts once", () => {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    const fresh = accounts.provision(save(1, false));
    accounts.provision(save(4, true));
    expect(registry(db)[0]).toMatchObject({ discoverer: null, clears: 1 });
    const id = accounts.list(fresh.id)[0]?.id;
    if (!id) throw new Error("Missing Hero");
    recordMaps(db, id, save(2, true));
    expect(registry(db)[0]).toMatchObject({ discoverer: "Ann", clears: 1 });
    for (let i = 0; i < 2; i++) recordMaps(db, id, save(4, true));
    expect(registry(db)[0]).toMatchObject({ key: "g2-50", clears: 2, clearers: ["Ann", "Ann"] });
  } finally {
    db.close();
  }
});

const { DQIX_BASE_SAVE = "", DQIX_ROM = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "resolve the postgame fixture's whole map list using local tables",
  () => {
    const bytes = readFileSync(DQIX_ROM);
    const tables = treasureTables(new Rom((at, n) => bytes.subarray(at, at + n)));
    const c = readCollection(readFileSync(DQIX_BASE_SAVE));
    expect(c?.storyCleared).toBe(true);
    expect(c?.maps.length).toBe(71);
    expect(tables.legacy.length).toBe(13);
    expect(rollGrotto(tables, 50, 2)).toMatchObject({ level: 1, boss: 1 });
    expect(rollGrotto(tables, 13830, 187).level).toBe(88);
    for (const m of c?.maps ?? []) {
      const name =
        m.quality !== null && m.seed !== null
          ? rollGrotto(tables, m.seed, m.quality).name
          : tables.legacy[m.boss - 1];
      expect(name).toBeTruthy();
      expect(name).not.toContain("undefined");
    }
  },
);
