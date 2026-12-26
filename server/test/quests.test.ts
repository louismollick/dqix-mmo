import { expect, test } from "bun:test";
import { existsSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { hasQuickSave, SLOT } from "../src/save.ts";
import { readVitals } from "../src/vitals.ts";
import { bootTime } from "./replay.ts";

const { DQIX_ROM, DQIX_QUESTS } = process.env;
const program = DQIX_ROM && DQIX_QUESTS && loadProgram(DQIX_ROM, "");

type Run = {
  travel?: [map: number, facing: number, x: number, y: number, z: number];
  steps: [frames: number | "command" | "field" | "seed", value: number][];
};

// Skip travel between objectives. Never replace the server's progress with the reference save.
function travel(slot: Buffer, [map, facing, x, y, z]: NonNullable<Run["travel"]>) {
  slot.writeUInt16LE(map, 11476);
  slot.writeUInt16LE(map, 27104);
  slot.writeInt16LE(facing, 27106);
  slot.writeInt32LE(x, 27108);
  slot.writeInt32LE(y, 27112);
  slot.writeInt32LE(z, 27116);
  slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
}

// The walk can take different numbers of ticks. Align the encounter and then the battle rolls.
function seed(c: Console, value: number) {
  const word = (at: number) => c.view.getUint32(at, true);
  c.view.setBigUint64(0x02108ddc, BigInt(value), true);
  c.view.setUint32(0x020eef30, value, true);
  const manager = word(word(0x020f33d8) + 0x3718);
  const scene = manager && word(manager + 0x6ac);
  if (scene > 0x02000000 && scene < 0x023f8000) {
    c.view.setUint32(scene + 0x6e40, value, true);
    c.view.setBigUint64(word(manager + 0x6b0), BigInt(value), true);
  }
}

function play(save: Buffer, run: Run) {
  if (!program) throw Error("Missing quest fixtures");
  if (run.travel) travel(save.subarray(SLOT), run.travel);
  const c = new Console(program, { save, bootTime });
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
    c.frame({ buttons: !c.view.getUint16(0x020fb3f0, true) && i % 24 < 4 ? BUTTONS.a : 0 });
  expect(c.game.party_ready(0)).toBeTruthy();
  const writes = c.saveWrites;
  for (const [step, value] of run.steps) {
    if (typeof step === "number") {
      for (let i = 0; i < step; i++) c.frame({ buttons: value });
    } else if (step === "seed") seed(c, value);
    else {
      for (let i = 0; ; i++) {
        const v = readVitals(c);
        if (v && (step === "command" ? v.battle && v.active >= 0 : !v.battle && c.game.party_ready(0))) break;
        if (i === 20000) throw Error(`Timed out waiting for ${step}`);
        c.frame({ buttons: i % 45 < 5 ? value : 0 });
      }
    }
  }
  expect(c.saveWrites).toBeGreaterThan(writes);
  expect(hasQuickSave(c.save)).toBe(true);
  return Buffer.from(c.save);
}

const types = [
  "item",
  "trick",
  "craft",
  "travel",
  "equipment",
  "defeat-count",
  "accolade",
  "battle-item",
  "nonlethal",
  "conditional-battle",
  "vocation",
  "other-quests",
  "grotto",
  "multi-stage",
];

for (const type of types) {
  const dir = join(DQIX_QUESTS ?? "", type);
  test.skipIf(!program || !existsSync(dir))(
    `quest: ${type} through hand-in and cold restart`,
    () => {
      const { quest, runs }: { quest: number; runs: Run[] } = JSON.parse(
        readFileSync(join(dir, "route.json"), "utf8"),
      );
      const cleared = (save: Buffer) => !!(save.readUInt8(SLOT + 0x30f8 + (quest >> 3)) & (1 << (quest & 7)));
      let save = readFileSync(join(dir, "start.sav"));
      expect(cleared(save)).toBe(false);
      expect(runs.length).toBeGreaterThanOrEqual(2);
      for (const [i, run] of runs.entries()) {
        if (i === runs.length - 1) expect(run.travel).toBeUndefined();
        save = play(save, run);
        const actual = save.subarray(SLOT);
        const reference = readFileSync(join(dir, `${i + 1}.sav`));
        expect(hasQuickSave(reference)).toBe(true);
        const original = reference.subarray(SLOT);
        // Compare characters, inventory, gold, unlocks, active quests and rewards.
        // Skip transient party bytes, dates, clocks and the position after a battle.
        for (const [from, to] of [
          [136, 7573 + original.readUInt8(7577)], // Only occupied party slots have defined IDs.
          [7577, 7578],
          [0x1df0, 0x3114],
          [0x3e5c, 0x3e98],
          [0x3ea3, 0x3eb4],
          [0x696a, 0x696c], // Includes the active title, excludes the clock-dependent age.
        ] as const) {
          const at = actual.subarray(from, to).findIndex((byte, j) => byte !== original[from + j]);
          if (at >= 0)
            throw Error(`Run ${i + 1} differs from original at slot +0x${(from + at).toString(16)}`);
        }
        expect(cleared(save)).toBe(i >= runs.length - 2);
      }
    },
    120000,
  );
}
