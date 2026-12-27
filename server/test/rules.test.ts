import { expect, test } from "bun:test";
import { readdirSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { gunzipSync } from "node:zlib";
import { BUTTONS, Console, loadProgram, type Program } from "../src/console.ts";
import { readDump } from "./harvest.ts";
import { ram, relocate, restoreCall } from "./ram.ts";

const { DQIX_ORIGINAL_RULES: dir = "", DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
const rules = test.skipIf(!dir || !DQIX_ROM);
const size = 0x400000;
type Write = [number, number, number];

function apply(memory: Uint8Array, writes: Write[], base = 0) {
  for (const [at, width, value] of writes)
    for (let i = 0; i < width; i++) memory[at - base + i] = value >>> (8 * i);
}

// The recordings store changes as pairs of word index and new value.
function changes(expected: Buffer, file: Buffer, offset: number, bytes: number) {
  if (bytes % 8) throw Error("Incomplete RAM change");
  for (let end = offset + bytes; offset < end; offset += 8)
    expected.writeUInt32LE(file.readUInt32LE(offset + 4), file.readUInt32LE(offset) * 4);
  return offset;
}

function compare(label: string, actual: Buffer, expected: Buffer, fixed: Set<number>) {
  // Audio state belongs to ARM7. Only addresses actually rebound by the loader
  // can hold WebAssembly function indices in place of original pointers.
  actual.copy(expected, 0x111600, 0x111600, 0x113000);
  if (actual.equals(expected)) return;
  for (let i = 0; i < size; i += 4) {
    const want = expected.readUInt32LE(i),
      got = actual.readUInt32LE(i);
    if (got !== want && !fixed.has(ram + i))
      throw Error(`${label} at 0x${(ram + i).toString(16)} expected ${want}, got ${got}`);
  }
}

type Battle = {
  act: number;
  name: string;
  turns: Write[][];
  sizes: number[];
  args?: [number, ...number[]];
};

function battles(program: Program, folder: string, count: number, total: number) {
  const actions = new Set<number>();
  let turns = 0;
  // Every fight in a recording starts from the same call.
  let start: ReturnType<typeof setup> | undefined;
  function setup(path: string) {
    const c = restoreCall(program, readDump(join(dir, path)));
    const fixed = relocate(program, c, ["ov000", "ov024"]);
    return { path, c, fixed, state: c.state(), initial: c.memory.slice(ram, ram + size) };
  }
  const files = readdirSync(join(dir, folder))
    .filter((f) => /^\d+$/.test(f))
    .sort((a, b) => Number(a) - Number(b));
  expect(files.length).toBe(count);
  for (const n of files) {
    const file = readFileSync(join(dir, folder, n));
    let offset = 4 + file.readUInt32LE(0);
    const head: Battle = JSON.parse(file.toString("utf8", 4, offset));
    const path = head.args ? "monster.gz" : `${head.name}.before.gz`;
    start ??= setup(path);
    if (path !== start.path) throw Error(path);
    const { c, fixed } = start;
    c.restore(start.state);
    const [, , battle, allocator] = head.name.split("-");
    if (!battle || !allocator || !head.turns.length || head.turns.length !== head.sizes.length)
      throw Error(head.name);
    const actual = Buffer.from(c.memory.buffer, ram, size);
    const expected = Buffer.from(start.initial);
    const game = c.game as typeof c.game & {
      ProcessCombatTurn(at: number, allocator: number): void;
      EndBattleRound_ov000_0215e6e8(at: number): void;
      InitActionRunner_ov024_021eb510(at: number): void;
      RunBattleAction_ov024_021eb5d0(...args: number[]): void;
    };
    for (const [t, writes] of head.turns.entries()) {
      apply(c.memory, writes);
      apply(expected, writes, ram);
      if (head.args) {
        game.InitActionRunner_ov024_021eb510(head.args[0]);
        game.RunBattleAction_ov024_021eb5d0(...head.args, 0);
      } else {
        const at = Number.parseInt(battle, 16);
        game.ProcessCombatTurn(at, Number.parseInt(allocator, 16));
        game.EndBattleRound_ov000_0215e6e8(at);
        actions.add(head.act);
      }
      const bytes = head.sizes[t];
      if (bytes === undefined) throw Error(head.name);
      offset = changes(expected, file, offset, bytes);
      // The two spare bytes after each 22-entry susceptibility array
      // held stack residue on the DS. The port clears them.
      for (let i = 0; i < 4; i++)
        for (const x of [0x37, 0x92, 0xe8]) {
          const p = 0xf384c + i * 0x964 + x;
          expected.writeUInt16LE(actual.readUInt16LE(p), p);
        }
      compare(`${folder}/${n} turn ${t + 1}`, actual, expected, fixed);
      turns++;
    }
    expect(offset).toBe(file.length);
  }
  if (folder.startsWith("round")) expect(actions.size).toBe(681);
  expect(turns).toBe(total);
}

rules(
  "recorded combat turns and action runners",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    battles(program, "round0", 681, 6806);
    battles(program, "round1", 681, 6807);
    battles(program, "round2", 681, 6810);
    battles(program, "foe", 2043, 2043);
    battles(program, "group", 6, 6);
  },
  600000,
);

type Case = { pokes: Write[]; calls: [string, ...number[]][]; void: number[] };

function field(program: Program, c: Console, name: string, count: number, overlays: string[]) {
  const cases: Case[] = JSON.parse(readFileSync(join(dir, `${name}.json`), "utf8"));
  const file = readFileSync(join(dir, `${name}.out`));
  expect(cases.length).toBe(count);
  c.memory.set(readDump(join(dir, `${name}.gz`)), ram);
  const fixed = relocate(program, c, ["ov004", "ov011", "ov023", "ov033", ...overlays]);
  const actual = Buffer.from(c.memory.buffer, ram, size);
  const start = Buffer.from(actual);
  const scratch = c.memory.slice(ram + size, 0x02c00000);
  const game: Record<string, unknown> = c.game;
  let offset = 0;
  for (const [index, entry] of cases.entries()) {
    const label = `${name}/${index}`;
    const error = file.readUInt32LE(offset);
    const returns = file.readUInt32LE(offset + 4);
    const words = file.readUInt32LE(offset + 8);
    if (error || returns !== entry.calls.length) throw Error(`Incomplete recording ${label}`);
    offset += 12;
    actual.set(start);
    c.memory.set(scratch, ram + size);
    apply(c.memory, entry.pokes);
    for (const [i, [fn, ...args]] of entry.calls.entries()) {
      const call = game[fn];
      if (typeof call !== "function") throw Error(`Missing debug export ${fn}`);
      const result = call(...args) >>> 0;
      if (!entry.void.includes(i)) expect(result, `${label} call ${i}`).toBe(file.readUInt32LE(offset));
      offset += 4;
    }
    const expected = Buffer.from(start);
    offset = changes(expected, file, offset, words * 8);
    // The recorder stubbed overlay push and pop with two instructions each.
    function skip(at: number, bytes: number) {
      actual.copy(expected, at - ram, at - ram, at - ram + bytes);
    }
    skip(0x020a1df8, 8);
    skip(0x020a1e54, 8);
    // Compiler-local level script state has no fixed DS address in Wasm.
    if (name === "gain") skip(0x02108ee8, 8);
    if (["level", "rev", "gain"].includes(name)) skip(0x02108ef0, 12);
    // The allocator root and its parent links live in different storage.
    if (name === "level" || name === "rev") {
      skip(0x02109ffc, 4);
      skip(0x0210a008, 4);
    }
    if (["sell", "recipe", "match", "order", "finish", "reward"].includes(name)) {
      skip(0x02109ffc, 16);
      skip(0x02200198, 4);
      skip(0x023e1004, 4);
    }
    compare(label, actual, expected, fixed);
  }
  expect(offset).toBe(file.length);
}

test.skipIf(!dir || !DQIX_ROM || !DQIX_BASE_SAVE)(
  "recorded field calls and return values",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const c = new Console(program, { save: readFileSync(DQIX_BASE_SAVE), bootTime: 1760000000, language: 1 });
    for (let i = 0; i < 4000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? 1 : 0 });
    expect(c.game.party_ready(0)).toBeTruthy();
    const game = c.game as typeof c.game & { func_020a3720(): number; func_020a1df8(n: number): void };
    expect(game.func_020a3720()).toBeTruthy();
    game.func_020a1df8(4);
    const state = c.state();
    for (const [name, count, ...overlays] of [
      ["item", 57, "ov003"],
      ["sell", 45],
      ["recipe", 1],
      ["match", 48, "ov006"],
      ["level", 1188],
      ["gain", 120],
      ["skill", 606, "ov013"],
      ["rev", 36, "ov003"],
      ["quest", 184],
      ["order", 552],
      ["finish", 249],
      ["reward", 249],
    ] as const) {
      c.restore(state);
      field(program, c, name, count, overlays);
    }
  },
  120000,
);

type Setup = {
  ids: number[];
  overrides: string;
  rows: string;
  tests: { input: string; fixed: boolean; stats: string; encounter: string; rng: string }[];
};

rules(
  "recorded enemy tables and starting combat stats",
  () => {
    const cases: Setup[] = JSON.parse(gunzipSync(readFileSync(join(dir, "setup.json.gz"))).toString());
    const c = new Console(loadProgram(DQIX_ROM, ""), {
      save: readFileSync(join(dir, "setup.sav")),
      bootTime: 1230768000,
    });
    const game = c.game as typeof c.game & {
      GetActiveZones_02027ca4(): number;
      FindActiveZone_02028bd0(zones: number, id: number): number;
      LoadBattleMonsters_ov000_02165490(scene: number): void;
      func_ov000_0215ed8c(battle: number): void;
    };
    // Enter the same field battle as susceptibility.test.ts for a live file
    // loader and enemy allocator. Restore it before replacing each lineup.
    for (let i = 0; i < 2400 && !game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
    expect(game.party_ready(0)).toBeTruthy();
    const rng = 0x02108ddc;
    c.view.setBigUint64(rng, 2n, true);
    for (let i = 0; i < 1200; i++) c.frame({ buttons: i >= 50 && i < 600 ? BUTTONS.right : 0 });
    const word = (a: number) => c.view.getUint32(a, true);
    const scene = 0x02391a50;
    const battle = word(scene + 0x29c),
      setup = word(scene + 0x2a0);
    const encounter = battle + 0x81b0,
      table = setup + 0x684,
      stats = setup + 0x158;
    const zone = game.FindActiveZone_02028bd0(
      game.GetActiveZones_02027ca4(),
      c.view.getUint16(0x020fb3f0, true),
    );
    expect(zone).toBeTruthy();
    const state = c.state();
    const decode = (s: string) => Buffer.from(s, "base64");
    const check = (at: number, expected: Buffer, label: string) => {
      const diff = expected.findIndex((byte, i) => byte !== c.memory[at + i]);
      if (diff !== -1)
        throw Error(`${label} +${diff} expected ${expected[diff]}, got ${c.memory[at + diff]}`);
    };
    const ids = new Set<number>(),
      modified = new Set<number>();
    let total = 0;
    for (const entry of cases) {
      c.restore(state);
      const first = entry.tests[0];
      if (!first) throw Error("Empty setup");
      const overrides = decode(entry.overrides);
      const label = `IDs ${entry.ids} override ${Boolean(overrides.length)}`;
      if (entry.ids.length === 1) for (const id of entry.ids) (overrides.length ? modified : ids).add(id);
      c.memory.set(decode(first.input), encounter);
      c.view.setUint32(zone + 0x30c, overrides.length / 64, true);
      c.memory.set(overrides, word(zone + 0x310));
      game.LoadBattleMonsters_ov000_02165490(scene);
      const rows = decode(entry.rows);
      expect((word(table) & 4095) * 132, label).toBe(rows.length);
      // The reference stopped before model loading. That later step writes
      // localized names into bytes 0x2c..0x3f of each battle record.
      for (let i = 0; i < rows.length; i += 132) {
        const at = word(table + 4) + i;
        check(at, rows.subarray(i, i + 0x2c), label);
        check(at + 0x40, rows.subarray(i + 0x40, i + 132), `${label} attributes`);
      }
      // The table is shared by all group sizes. Re-run the slot assignment
      // and stat initialization with the recording's seed and battle type.
      for (const test of entry.tests) {
        c.memory.set(decode(test.input), encounter);
        c.view.setInt32(setup + 12, test.fixed ? 0 : -1, true);
        c.memory.fill(0, stats, stats + 8 * 0xa4);
        c.view.setBigUint64(rng, 12345n, true);
        game.func_ov000_0215ed8c(battle);
        check(stats, decode(test.stats), `${label} stats`);
        check(encounter, decode(test.encounter), `${label} groups`);
        check(rng, decode(test.rng), `${label} RNG`);
        total++;
      }
    }
    expect(ids.size).toBe(438);
    expect(modified).toEqual(ids);
    expect(total).toBe(8052);
  },
  120000,
);
