// Runs inside the offline container. The emulator never sees the expected RAM.
import { execFileSync } from "node:child_process";
import { readFileSync, rmSync, writeFileSync } from "node:fs";
import { gunzipSync } from "node:zlib";

const size = 0x400000;
const state = 0xf33d8;
const party = state + 0x2a04;

function field(ram: Buffer) {
  if (ram.length !== size) throw Error("Expected 4 MiB RAM");
  const byte = (at: number) => ram.readUInt8(at);
  const half = (at: number) => ram.readUInt16LE(at);
  const word = (at: number) => ram.readUInt32LE(at);
  const bytes = (at: number, length: number) => ram.subarray(at, at + length);
  const actor = (id: number) => {
    const at = word(state + 8 + 4 * id) - 0x02000000;
    if (id >= 4 || at < 0 || at + 0x154 > size) throw Error(`Invalid actor ${id}`);
    return at;
  };

  const count = byte(state + 0x571c);
  const standby = byte(party + 0x2c8c);
  const order = bytes(state + 0x5718, count);
  const hero = word(state + 0x3ac);
  const leader = byte(state + 0x397c);
  if (
    !count ||
    count > 4 ||
    count + standby > 13 ||
    new Set(order).size !== count ||
    !order.includes(hero) ||
    !order.includes(leader)
  )
    throw Error("Invalid party");

  const fields: Record<string, Buffer> = {
    map: bytes(0xfb3f0, 2),
    position: bytes(actor(leader) + 0x44, 12),
    story: bytes(state + 0x5cb0, 16),
    flags: bytes(0x108844, 0x333),
    quests: bytes(0x109418, 0xa0),
    questRecords: bytes(0x109590, 0x34a),
    profile: bytes(state + 0x569c, 0x7c),
    hero: bytes(state + 0x3ac, 4),
    leader: bytes(state + 0x397c, 1),
    order,
    standby: bytes(party + 0xf80, standby * 0x23c),
    items: bytes(party + 0xc, 0x1c8),
    equipment: bytes(party + 0x1d4, 0xbd0),
    keyItems: bytes(party + 0xe10, 0x11c),
    moneyAndMedals: bytes(party + 0xf68, 16),
    monsters: bytes(state + 0x75f0, 0x4d0),
    alchemy: bytes(state + 0x7ac0, 0x3b4),
    maps: bytes(state + 0x64f4, 0xad6),
  };

  // The cartridge can repopulate member slots in a different order.
  for (const id of order) {
    const at = word(actor(id) + 0x150) - 0x02000000;
    const slot = (at - state - 0x474) / 0x964;
    if (!Number.isInteger(slot) || slot < 0 || slot >= 4 || half(at + 0x568) !== id)
      throw Error(`Invalid member ${id}`);
    const name = bytes(at + 0x3c, 12);
    const prefix = `member[${id}].`;
    fields[`${prefix}name`] = name.includes(0) ? name.subarray(0, name.indexOf(0)) : name;
    fields[`${prefix}baseStats`] = bytes(at, 0x1c);
    fields[`${prefix}hpMp`] = bytes(at + 0x1c, 4);
    fields[`${prefix}totals`] = bytes(at + 0x6c, 0x10);
    fields[`${prefix}vocations`] = bytes(at + 0x138, 0x5b);
    fields[`${prefix}itemsAndSkills`] = bytes(at + 0x454, 0x112);
    fields[`${prefix}bonuses`] = bytes(at + 0x850, 0xc9);
    fields[`${prefix}tacticsAndJob`] = bytes(at + 0x94c, 10);
  }
  const at = word(actor(hero) + 0x150) - 0x02000000;
  const job = word(at + 0x950);
  if (job >= 13) throw Error("Invalid vocation");
  const summary =
    `map=${half(0xfb3f0)} chapter=${word(state + 0x5cb0)} progress=${word(state + 0x5cbc)} party=${count} ` +
    `level=${half(at + 0x16c + job * 2)} hp=${half(at + 0x1c)} mp=${half(at + 0x1e)} gold=${word(party + 0xf6c)}`;
  return { fields, summary };
}

// DeSmuME trims erased bytes on .sav import, losing the chip size. Replace
// the whole chip and preserve only the emulator's freshly formatted footer.
const path = ".config/desmume/rom.dsv";
const battery = readFileSync(path);
if (battery.length !== 65536 + 122) throw Error("Expected a formatted 512 Kbit battery");
for (const frame of process.argv.slice(2)) {
  const name = frame.padStart(7, "0");
  try {
    const save = readFileSync(`/library/${name}.sav`);
    if (save.length !== 65536) throw Error("Expected 64 KiB save");
    save.copy(battery);
    writeFileSync(path, battery);
    execFileSync("build/runner", ["--reload"]);
    const actual = field(readFileSync("field.ram"));
    const expected = field(gunzipSync(readFileSync(`/captures/${name}.ram.gz`), { maxOutputLength: size }));
    for (const [label, before] of Object.entries(expected.fields)) {
      const after = actual.fields[label];
      if (!after || before.length !== after.length) throw Error(`${label} missing or changed length`);
      const offset = before.findIndex((value, i) => value !== after[i]);
      if (offset >= 0)
        throw Error(
          `${label} +0x${offset.toString(16)} expected ${before[offset]}, got ${after[offset]} (${actual.summary})`,
        );
    }
    console.log(`PASS ${name} ${actual.summary}`);
  } catch (error) {
    console.error(`FAIL ${name}`, error instanceof Error ? error.message : error);
    process.exitCode = 1;
  } finally {
    rmSync("field.ram", { force: true });
  }
}
