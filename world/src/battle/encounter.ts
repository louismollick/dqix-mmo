import { instance, type Observe } from "./arena.ts";
import { regions } from "./entry.ts";
import type { Party, Rules } from "./tables.ts";
import { type Encounter, required } from "./types.ts";

export function fieldRoll(seed: number, limit: number) {
  const next = (Math.imul(seed, 0x41c64e6d) + 0x3039) >>> 0;
  return { seed: next, value: Math.trunc(limit * ((((next >>> 16) & 32767) - 1) / 32767)) };
}

// The zone owns six 76-byte encounter rows. Field and battle can use
// different groups for a monster that wandered across a boundary.
export type Contact = {
  rows: Uint8Array;
  lead: number;
  group: number;
  origin: number;
  limit?: number;
  bias: 0 | 1 | 2;
  joining?: boolean;
  ship?: boolean;
  special?: { id: number; chance: number; groups: Encounter["groups"] | undefined };
};
export function scripted(special: Contact["special"], roll: (source: "script") => number) {
  return special && roll("script") < special.chance ? special : null;
}

export function battleSeed(cycles: bigint) {
  return ((cycles + 64n) >> 6n).toString(16);
}

export function encounter(
  rules: Rules,
  party: Party,
  contact: Contact,
  seeds: { public: string; field: number; cycles: bigint },
  observe?: Observe,
  onFieldRoll?: (source: "surprise" | "script", seed: number) => void,
): Encounter {
  const { rows, lead, group, origin, limit, bias } = contact;
  if (rows.length !== 6 * 76 || (limit !== undefined && (!Number.isInteger(limit) || limit < 1 || limit > 7)))
    throw Error("Invalid encounter table");
  let field = seeds.field;
  function roll(source: "surprise" | "script") {
    const draw = fieldRoll(field, 100);
    field = draw.seed;
    onFieldRoll?.(source, field);
    return draw.value;
  }
  let surprise: Encounter["surprise"] = 0;
  if (!contact.joining) {
    const f = Math.fround;
    const best = Math.max(
      0,
      ...party.members.filter((m) => party.local.includes(m.id) && !(m.status & 1)).map((m) => m.deftness),
    );
    const chance = Math.trunc(f(f(2 + f(f(0.05) * best)) + (bias === 1 ? 10 : 0)));
    if (bias !== 2 && roll("surprise") < chance) surprise = 1;
    else if (bias !== 1 && roll("surprise") < (bias === 2 ? 12 : 2)) surprise = 2;
    if (!contact.ship && rules.noSurprise.has(lead)) surprise = 0;
  }
  // The field tests the original roaming group for a fixed formation
  // before the public generator chooses a normal group on this surface.
  const battle = battleSeed(seeds.cycles);
  const fixed = scripted(contact.special, roll);
  if (fixed?.groups) {
    return {
      // A fixed formation skips the picker, leaving the lead field zero.
      lead: 0,
      groups: fixed.groups.map((g) => ({ ...g })),
      surprise,
      script: null,
      seeds: { field, public: seeds.public, battle },
    };
  }
  const g = instance(rules);
  const m = Buffer.from(g.memory.buffer);
  const mark = observe?.(g, m);
  const main = required(rules.data[0]);
  m.set(main.bytes, main.at);
  mark?.(main.at, main.bytes.length);
  const table = 0x100000,
    zone = table + 512,
    out = zone + 512;
  m.set(rows, table);
  mark?.(table, 6 * 76);
  if (!contact.ship && !Array.from({ length: 6 }, (_, i) => m.readUInt16LE(table + i * 76)).includes(group))
    throw Error("Missing encounter group");
  m.fill(0, zone, out + 12);
  mark?.(zone, 524);
  if (limit !== undefined) {
    m.writeUInt16LE(group, zone + 0x60);
    m.writeUInt32LE(limit << 10, zone + 0x64);
    m.writeUInt32LE(1, zone + 0x120);
  }
  const pub = g._Z11GetBTRandomv(),
    state = BigInt(`0x${seeds.public}`);
  g._Z12SeedRandom32P6Randomjj(pub, Number(state >> 32n), Number(state & 0xffffffffn));
  if (contact.ship) {
    // Ship formations consume the field rand() stream before the public shuffle.
    const [, base, , at] = regions[0];
    const state = at + 0x20eef30 - base;
    m.writeUInt32LE(field, state);
    mark?.(state, 4);
    g.func_0209b448(table, group, out, zone);
    field = m.readUInt32LE(state);
  } else g.PickBattleEncounterMonsters_0209afd4(table, lead, group, origin, out, zone);
  const groups = Array.from({ length: 3 }, (_, i) => ({
    monster: m.readUInt16LE(out + i * 2),
    count: m.readUInt16LE(out + 6 + i * 2),
  })).filter((r) => r.count);
  return {
    lead,
    groups,
    surprise,
    script: null,
    seeds: {
      field,
      public: m.readBigUInt64LE(pub).toString(16),
      battle,
    },
  };
}
