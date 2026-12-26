import { expect, test } from "bun:test";
import { mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { gzipSync } from "node:zlib";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { hasAdventureLog, hasQuickSave, playTime, SLOT, summarize } from "../src/save.ts";
import { readVitals } from "../src/vitals.ts";
import { harvest, readDump } from "./harvest.ts";

test("reject truncated and wrong-size RAM archives", () => {
  const dir = mkdtempSync(join(tmpdir(), "harvest-"));
  const file = join(dir, "test.ram.gz");
  try {
    const archive = gzipSync(new Uint8Array(0x400000));
    writeFileSync(file, archive.subarray(0, -12));
    expect(() => readDump(file)).toThrow();
    for (const n of [0x3fffff, 0x400001]) {
      writeFileSync(file, gzipSync(new Uint8Array(n)));
      expect(() => readDump(file)).toThrow();
    }
  } finally {
    rmSync(dir, { recursive: true });
  }
});

// The private US reference run. No ROM, RAM, or save bytes belong in Git.
const { DQIX_ROM = "", DQIX_HARVEST_DIR = "" } = process.env;
const dump = (frame: number) => join(DQIX_HARVEST_DIR, `${String(frame).padStart(7, "0")}.ram.gz`);
const reference = test.skipIf(!DQIX_HARVEST_DIR);

reference(
  "a harvested Observatory Quick Save imports and resumes through the server",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    const ram = readDump(dump(18548));
    const original = Buffer.from(ram);
    const save = harvest(program, ram);
    expect(Buffer.compare(ram, original)).toBe(0);
    expect(hasQuickSave(save)).toBe(true);
    expect(hasAdventureLog(save)).toBe(false);
    expect(playTime(save, SLOT)).toBe(280);
    expect(summarize(save)?.map).toBe(4105);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0];
      if (!hero) throw new Error("Missing imported Hero");
      const game = await Game.open(db, program, hero.id, save);
      for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
      expect(game.console.game.party_ready(0)).toBe(1);
      expect(game.console.view.getUint16(0x020fb3f0, true)).toBe(4105);
      const next = game.console.portable(save);
      expect(next && hasQuickSave(next)).toBe(true);
      expect(next && hasAdventureLog(next)).toBe(false);
      expect(readVitals(game.console)?.members[0]).toMatchObject({ hero: true, hp: 19, mp: 6 });
    } finally {
      db.close();
    }
  },
  30000,
);

reference(
  "refuse incompatible code, bad pointers, uncertain time and changed progress",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const ram = readDump(dump(18548));
    for (const [at, reason] of [
      [0xe9170, "main image"],
      [0x18b5a0, "ov017 image"],
      [0xf33d8, "bad pointer"],
    ] as const) {
      const wrong = Buffer.from(ram);
      wrong.writeUInt32LE(0, at);
      expect(() => harvest(program, wrong)).toThrow(reason);
    }
    expect(() => harvest(program, ram, 1n)).toThrow("inconsistent timer");
    const ambiguous = readDump(dump(21200));
    expect(() => harvest(program, ambiguous)).toThrow("ambiguous play time");
    // The reference run captured ARM9 Timer 0 at this frame.
    const save = harvest(program, ambiguous, 185361561n);
    expect(playTime(save, SLOT)).toBe(324);
    expect(summarize(save)?.map).toBe(4101);
    // Both X and Z change by one fixed-point unit on reload.
    expect(() => harvest(program, readDump(dump(22075)))).toThrow("reloaded position");
  },
  30000,
);

for (const [frame, count] of [
  [71665, 2],
  [161600, 4],
] as const) {
  reference(
    `frame ${frame} restores ${count} party members and the standby records`,
    () => {
      const program = loadProgram(DQIX_ROM, "");
      const save = harvest(program, readDump(dump(frame)));
      expect(save[SLOT + 7577]).toBe(count);
      expect(save[SLOT + 7572]).toBe(3);
    },
    30000,
  );
}
