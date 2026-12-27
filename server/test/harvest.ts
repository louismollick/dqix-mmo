// Local, trusted US emulator captures only. Never run a frame on transplanted RAM.
// DQIX_ROM=... bun server/test/harvest.ts frame.ram.gz /outside/fixture.sav [ticks]
import { existsSync, readFileSync, realpathSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { gunzipSync } from "node:zlib";
import { BUTTONS, Console, loadProgram, type Program } from "../src/console.ts";
import { playTime, SLOT, summarize } from "../src/save.ts";
import { readVitals } from "../src/vitals.ts";
import { grantExtras, grantQuestBits } from "./extras.ts";
import { bootTime } from "./replay.ts";

const RAM = 0x02000000;
const SIZE = 0x400000;
const STATE = 0x020f33d8;
const PARTY = STATE + 0x2a04;
const ALLOCATOR = 0x020e9170;

function requireDump(ok: unknown, reason: string): asserts ok {
  if (!ok) throw new Error(`Unsupported RAM dump (${reason})`);
}

export function readDump(path: string) {
  const ram = gunzipSync(readFileSync(path), { maxOutputLength: SIZE });
  requireDump(ram.length === SIZE, "expected 4 MiB main RAM");
  return ram;
}

// GetCurrentTimestamp combines the overflow count with ARM9 TM0CNT_L.
// A pending overflow interrupt can add one carry if the low word is < 0x8000.
// Without the registers, accept only an unambiguous whole second.
function setClock(c: Console, ticks?: bigint) {
  const first = c.view.getBigUint64(0x02111640, true) << 16n;
  const last = first + 0x17fffn;
  const start = c.view.getBigUint64(STATE + 0x3e8, true);
  const seconds = (t: bigint) => (t * 64n) / 33514000n;
  requireDump(c.view.getUint16(0x02111638, true) === 1 && start > 0n && last < 1n << 58n, "invalid timer");
  if (ticks === undefined)
    requireDump(seconds(first) === seconds(last), "ambiguous play time, need captured ticks");
  const now = ticks ?? first;
  requireDump(now >= first && now <= last && now >= start, "inconsistent timer");
  // The host advances one tick on the first clock read.
  c.view.setBigUint64(c.game.gHost.value, (now - 1n) << 6n, true);
  const at = STATE + 0x7540;
  const elapsed = c.view.getUint16(at, true) * 3600 + c.view.getUint8(at + 2) * 60 + c.view.getUint8(at + 3);
  return elapsed + Number(seconds(now) - seconds(start));
}

// The separate save chip isn't in the dump. A signature on erased bytes
// makes Continue repair the first slot and prevents subsequent autosaves.
// Format the empty chip once, as in the emulator's initial 950 idle frames.
const chips = new WeakMap<Program, Uint8Array>();
function emptyChip(program: Program) {
  const known = chips.get(program);
  if (known) return known;
  const blank = new Console(program, { bootTime });
  for (let i = 0; i < 950; i++) blank.frame({ buttons: 0 });
  const chip = blank.save.slice();
  requireDump(chip[21] === 0 && chip[SLOT + 21] === 0, "could not format save chip");
  chips.set(program, chip);
  return chip;
}

function prepare(program: Program, ram: Uint8Array) {
  requireDump(ram.length === SIZE, "expected 4 MiB main RAM");
  const c = new Console(program, { bootTime });
  const allocator = c.memory.slice(ALLOCATOR, ALLOCATOR + 8);
  c.memory.set(ram, RAM);
  // Only immutable prefixes. The rest includes writable data and tables
  // whose function pointers the DS has already rearranged.
  function checkModule(name: string, length: number) {
    const m = program.modules.find((m) => m.name === name);
    requireDump(
      m &&
        m.bytes.length >= length &&
        Buffer.compare(m.bytes.subarray(0, length), c.memory.subarray(m.base, m.base + length)) === 0,
      `wrong ${name} image`,
    );
  }
  checkModule("main", 0xe9180);
  checkModule("ov017", 0x4b000);
  const overlay = c.view.getUint8(0x02109dae);
  requireDump(c.memory[0x02109da4] === 1 && (overlay === 0 || overlay === 3), "not a field overlay");
  checkModule(overlay === 0 ? "ov000" : "ov003", 0x20000);

  // The dump omits ITCM and HostState. Restore the two IDs checked by
  // Console.portable and party_field_ready from the verified field images.
  c.memory[0x01ffd364] = overlay;
  c.view.setUint32(c.game.gHost.value + 804 + 2 * 4, 17, true);
  // WriteSaveData invokes AllocatorTypeB::Allocate/Free indirectly. Only
  // these two pointers need the fresh Console's WebAssembly table indices.
  c.memory.set(allocator, ALLOCATOR);
  c.save.set(emptyChip(program));
  return c;
}

function progress(c: Console) {
  const word = (at: number) => c.view.getUint32(at, true);
  const half = (at: number) => c.view.getUint16(at, true);
  const bytes = (at: number, n: number) => c.memory.subarray(at, at + n);
  function pointer(at: number, size: number) {
    const p = word(at);
    requireDump(p >= RAM && p + size <= RAM + SIZE && p % 4 === 0, `bad pointer at ${at.toString(16)}`);
    return p;
  }
  const resources = pointer(STATE, 0x3b34);
  pointer(resources + 0x36fc, 4);
  pointer(resources + 0x3b30, 4);
  const task = pointer(resources + 0x3734, 12);
  requireDump(!c.memory[task + 3], "active event");
  const manager = pointer(resources + 0x3718, 0x6b0);
  requireDump(!word(manager + 0x6ac), "battle");
  pointer(0x0210781c, 0x9a4);
  const vitals = readVitals(c);
  requireDump(vitals && !vitals.battle, "dialogue or invalid party");
  const count = vitals.members.length;
  const standby = c.view.getUint8(PARTY + 0x2c8c);
  requireDump(
    word(STATE + 0x3ac) === 0 &&
      c.memory[STATE + 0x571c] === count &&
      c.memory[PARTY + 0xf7c] === count &&
      count + standby <= 13,
    "inconsistent roster",
  );
  const own = bytes(STATE + 0x5718, count);
  requireDump(
    vitals.members.every(({ id }) => own.includes(id)),
    "inconsistent party order",
  );
  const members = vitals.members.map(({ id }) => {
    const actor = pointer(STATE + 8 + 4 * id, 0x253);
    const at = word(actor + 0x150);
    requireDump(
      [0, 1, 2, 3].some((i) => at === STATE + 0x474 + i * 0x964) && half(at + 0x568) === id,
      "inconsistent member",
    );
    // Match by member ID. Reload can move records and change padding
    // after the name terminator. readVitals already checks the name.
    return {
      stats: bytes(at, 0x20),
      totals: bytes(at + 0x6c, 0x10),
      vocations: bytes(at + 0x138, 0x5b),
      itemsAndSkills: bytes(at + 0x454, 0x112),
      bonuses: bytes(at + 0x850, 0xc9),
      tactics: bytes(at + 0x94c, 10),
    };
  });
  const index = c.view.getUint8(STATE + 0x397c);
  requireDump(own.includes(index), "invalid leader");
  const leader = pointer(STATE + 8 + 4 * index, 0x253);
  requireDump(c.game.party_ready(0), "field not ready");
  const gear = PARTY + 0x1d4;
  let ids = gear;
  for (let i = 0; i < 8; i++) {
    const n = half(gear + 0xc10 + 2 * i);
    requireDump(
      n === half(0x020e8a24 + 2 * i) &&
        word(gear + 0xbd0 + 4 * i) === ids &&
        word(gear + 0xbf0 + 4 * i) === ids + 2 * n,
      "bad equipment bag",
    );
    ids += 3 * n;
  }
  return {
    map: half(0x020fb3f0),
    position: bytes(leader + 0x44, 12),
    story: bytes(STATE + 0x5cb0, 16),
    flags: bytes(0x02108844, 0x333),
    quests: bytes(0x02109418, 0xa0),
    questRecords: bytes(0x02109418 + 0x178, 0x34a),
    vitals,
    own,
    members,
    standby: bytes(PARTY + 0xf80, standby * 0x23c),
    items: bytes(PARTY + 0xc, 0x1c8),
    gear: bytes(gear, 0xbd0),
    important: bytes(PARTY + 0xe10, 0x11c),
    goldAndMedals: bytes(PARTY + 0xf68, 16),
    profile: bytes(STATE + 0x569c, 0x7c),
    playerId: c.playerId,
    monsters: bytes(STATE + 0x75f0, 0x4d0),
    alchemy: bytes(STATE + 0x7ac0, 0x3b4),
    maps: bytes(STATE + 0x64f4, 0xad6),
  };
}

export function harvest(program: Program, ram: Uint8Array, ticks?: bigint) {
  const c = prepare(program, ram);
  const expected = progress(c);
  const time = setClock(c, ticks);
  const save = c.portable(null);
  requireDump(save, "Quick Save refused");
  requireDump(playTime(save, SLOT) === time, "incorrect play time");
  const loaded = new Console(program, { bootTime, save });
  for (let i = 0; i < 2400 && !loaded.game.party_ready(0); i++)
    loaded.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
  requireDump(loaded.game.party_ready(0), "Quick Save did not resume");
  // party_ready can precede the final companion and bag setup.
  let again = loaded.portable(save);
  for (let i = 0; !again && i < 60; i++) {
    loaded.frame({ buttons: 0 });
    again = loaded.portable(save);
  }
  requireDump(again, "resumed party did not settle");
  const actual = progress(loaded);
  grantQuestBits(loaded, expected.flags);
  const reference = Uint8Array.from(save);
  grantExtras(loaded, reference.subarray(SLOT));
  requireDump(
    loaded.view.getUint32(STATE + 0x7540, true) ===
      new DataView(save.buffer, save.byteOffset).getUint32(SLOT + 0x3e98, true),
    "reloaded play time differs",
  );
  for (const key of Object.keys(expected) as (keyof typeof expected)[])
    requireDump(Bun.deepEquals(expected[key], actual[key]), `reloaded ${key} differs`);
  // Also compare the packed body, including standby and guest records,
  // ship, chests and doors. Reload runs the clock and field item timers,
  // and a walking NPC at the warp point may have moved.
  for (const [from, to] of [
    [0x88, 0x3448],
    [0x35d8, 0x3e98],
    [0x3e9c, 0x3f00],
    [0x3f04, 0x69f5],
    [0x69fc, 0x6fe4],
  ] as const) {
    const body = (s: Uint8Array) => s.subarray(SLOT + from, SLOT + to);
    const next = body(again);
    const diff = body(reference).findIndex((byte, i) => byte !== next[i]);
    requireDump(diff < 0, `resaved body differs at 0x${(from + diff).toString(16)}`);
  }
  for (let offset = 0; offset < 0x190; offset += 4) {
    const at = STATE + 0x5cdc + offset;
    const before = c.view.getUint32(at, true);
    // The low nine bits can count down once while the field settles.
    const after = loaded.view.getUint32(at, true);
    requireDump(before === after || ((before & 511) > 0 && before === after + 1), "field item changed");
  }
  return save;
}

if (import.meta.main) {
  const [input, output, ticks, ...rest] = process.argv.slice(2);
  const rom = process.env.DQIX_ROM;
  if (!rom || !input || !output || rest.length || (ticks !== undefined && !/^\d+$/.test(ticks)))
    throw new Error("Usage: DQIX_ROM=... bun server/test/harvest.ts input.ram.gz output.sav [ticks]");
  for (let dir = realpathSync(dirname(output)); dir !== dirname(dir); dir = dirname(dir))
    if (existsSync(join(dir, ".git"))) throw new Error("Keep test saves outside Git");
  const save = harvest(
    loadProgram(rom, ""),
    readDump(input),
    ticks === undefined ? undefined : BigInt(ticks),
  );
  writeFileSync(output, save, { flag: "wx", mode: 0o600 });
  console.log(`Verified Quick Save on map ${summarize(save)?.map} (${playTime(save, SLOT)} seconds)`);
}
