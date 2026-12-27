import { expect, test } from "bun:test";
import { existsSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { hasQuickSave, SLOT } from "../src/save.ts";
import { readVitals } from "../src/vitals.ts";
import { checkActions } from "./action-replay.ts";
import { extraIds, grantExtras } from "./extras.ts";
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

function play(save: Buffer, run: Run, observe?: (c: Console, buttons: number) => void) {
  if (!program) throw Error("Missing quest fixtures");
  if (run.travel) travel(save.subarray(SLOT), run.travel);
  const c = new Console(program, { save, bootTime });
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
  expect(c.game.party_ready(0)).toBeTruthy();
  const writes = c.saveWrites;
  function frame(buttons: number) {
    observe?.(c, buttons);
    c.frame({ buttons });
  }
  for (const [step, value] of run.steps) {
    if (typeof step === "number") {
      for (let i = 0; i < step; i++) frame(value);
    } else if (step === "seed") seed(c, value);
    else {
      for (let i = 0; ; i++) {
        const v = readVitals(c);
        if (v && (step === "command" ? v.battle && v.active >= 0 : !v.battle && c.game.party_ready(0))) break;
        if (i === 20000) throw Error(`Timed out waiting for ${step}`);
        frame(i % 45 < 5 ? value : 0);
      }
    }
  }
  expect(c.saveWrites).toBeGreaterThan(writes);
  expect(hasQuickSave(c.save)).toBe(true);
  return c;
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
        const played = play(save, run);
        save = Buffer.from(played.save);
        const actual = save.subarray(SLOT);
        const reference = readFileSync(join(dir, `${i + 1}.sav`));
        expect(hasQuickSave(reference)).toBe(true);
        const original = reference.subarray(SLOT);
        grantExtras(played, original);
        // These routes visit extra quest givers. The game marks offers (including
        // a repeat offer after hand-in) without touching the completion record.
        function offered(number: number) {
          const id = Buffer.from(extraIds(played)).readUInt8(number - 121);
          const at = 0x300c + (id >> 1);
          const shift = (id & 1) * 4;
          original[at] = (original.readUInt8(at) & ~(7 << shift)) | (1 << shift);
        }
        if (type === "craft") {
          offered(123);
          if (i >= 1) offered(124);
        }
        if (type === "equipment") offered(122);
        if (type === "other-quests" && i === 3) offered(142);
        if (type === "grotto" && i === 2) offered(125);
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

test.skipIf(!program)(
  "quest buttons and browser actions reach the same next prompt",
  async () => {
    if (!program || !DQIX_QUESTS) throw Error("Missing fixtures");
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = accounts.create(accounts.provision().id);
      if (!hero) throw Error("Missing Hero");
      const game = await Game.open(db, program, hero.id, null);
      const replay = checkActions(game);
      const all = process.env.DQIX_REPLAY_ACTIONS === "all";
      for (const type of all ? types : ["item", "equipment", "nonlethal", "conditional-battle", "vocation"]) {
        const dir = join(DQIX_QUESTS, type);
        const { runs }: { runs: Run[] } = JSON.parse(readFileSync(join(dir, "route.json"), "utf8"));
        let save = readFileSync(join(dir, "start.sav"));
        // The second item leg visits a native list after leaving the shop.
        const selected = all ? runs : runs.slice(0, type === "item" ? 2 : 1);
        for (const [i, run] of selected.entries()) {
          try {
            save = Buffer.from(play(save, run, replay.frame).save);
            replay.finish();
          } catch (cause) {
            throw Error(`Quest ${type}, leg ${i + 1}`, { cause });
          }
        }
      }
      for (const kind of [
        "pick",
        "choose",
        "advance",
        "openMenu",
        "closeMenu",
        "equip",
        "buy",
        "leaveShop",
        "submitTurn",
      ] as const)
        expect(replay.seen.has(kind), kind).toBeTrue();
    } finally {
      db.close();
    }
  },
  120000,
);

test.skipIf(!program)("extra quests preserve a hand-in and accept its follow-up from the giver", () => {
  if (!program || !DQIX_QUESTS) throw Error("Missing fixtures");
  const dir = join(DQIX_QUESTS, "grotto");
  const { runs }: { runs: Run[] } = JSON.parse(readFileSync(join(dir, "route.json"), "utf8"));
  const save = readFileSync(join(dir, "2.sav"));
  const slot = save.subarray(SLOT);
  const inn = runs[1]?.travel;
  if (!inn) throw Error("Missing inn position");
  travel(slot, inn);
  function resume(save: Uint8Array) {
    if (!program) throw Error("Missing program");
    const c = new Console(program, { save, bootTime });
    for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
    expect(c.game.party_ready(0)).toBeTruthy();
    return c;
  }
  const c = resume(save);
  const ids = Buffer.from(extraIds(c));
  expect(new Set(ids).size).toBe(64);
  const state = (c: Console, id: number) => (c.view.getUint8(0x02108b10 + (id >> 1)) >> ((id & 1) * 4)) & 15;
  for (const id of ids) {
    const before = (slot.readUInt8(0x300c + (id >> 1)) >> ((id & 1) * 4)) & 15;
    expect(before & 8).toBe(0);
    expect(state(c, id) & 8).toBe(8);
  }
  const previous = ids.readUInt8(123 - 121);
  const next = ids.readUInt8(125 - 121);
  expect(state(c, previous)).toBe(11);
  expect(state(c, next) & 7).toBeLessThan(2);
  function hold(buttons: number, frames: number) {
    for (let i = 0; i < frames; i++) c.frame({ buttons });
  }
  hold(0, 48);
  hold(BUTTONS.down, 18);
  for (let i = 0; i < 40 && (state(c, next) !== 10 || !c.game.party_ready(0)); i++) {
    hold(BUTTONS.a, 4);
    hold(0, 86);
  }
  expect(state(c, next)).toBe(10);
  expect(c.memory[0x0210941c]).toBe(next);
  const packed = c.portable(save);
  if (!packed) throw Error("Could not export active quest");
  const loaded = resume(packed);
  expect(state(loaded, previous)).toBe(11);
  expect(state(loaded, next)).toBe(10);
  expect(loaded.memory[0x0210941c]).toBe(next);
});
