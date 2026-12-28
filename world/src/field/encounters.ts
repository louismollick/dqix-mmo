import type { Rom } from "@dqix/rom/rom";
import { battleSeed, type Contact, fieldRoll } from "../battle/encounter.ts";
import type { Encounter } from "../battle/types.ts";
import type { Hero } from "../hero.ts";
import { commands } from "./archive.ts";
import type { LootRandom } from "./loot.ts";

type Group = {
  id: number;
  settings: number;
  monsters: { id: number; weight: number; scale: number; extra: boolean }[];
};
type Section = { start: number; end: number; groups: Group[] };
export function readEncounters(rom: Rom) {
  const zones = new Map<number, Section[]>();
  let section: Section | undefined, group: Group | undefined;
  for (const r of commands(rom.file("data/prm/encfld.bin"))) {
    const n = r.number;
    if (r.op === 105) {
      const rows = zones.get(n(0)) ?? [];
      section = { start: 100 * n(1) + n(2), end: 100 * n(3) + n(4), groups: [] };
      rows.push(section);
      zones.set(n(0), rows);
      group = undefined;
    } else if (r.op === 104 && section) {
      group = { id: n(0), settings: 0, monsters: [] };
      section.groups.push(group);
    } else if (group && r.op === 102) group.settings = n(0);
    else if (group && r.op === 103) {
      const packed = n(0);
      group.monsters.push({
        id: packed & 4095,
        weight: (packed >>> 12) & 7,
        extra: !!(packed & 0x8000),
        scale: r.fixed(1) || 4096,
      });
    }
  }
  // Keep battle-script order. It is independent of the order of field groups.
  const battles = new Map<number, Uint8Array>();
  let row: DataView | undefined;
  for (const r of commands(rom.file("data/prm/encbtl.bin"))) {
    if (r.op === 104) {
      const bytes = new Uint8Array(76);
      row = new DataView(bytes.buffer);
      row.setUint16(0, r.number(0), true);
      battles.set(r.number(0), bytes);
    } else if (r.op === 102 && row) {
      const index = row.getUint8(2);
      row.setUint32(4 + index * 8, r.number(0), true);
      row.setUint16(8 + index * 8, r.number(1), true);
      row.setUint8(2, index + 1);
    } else if (r.op === 103 && row) {
      const index = row.getUint8(3);
      row.setUint32(52 + index * 4, r.number(0), true);
      row.setUint8(3, index + 1);
    }
  }
  const scripts = new Map<number, { groups: { monster: number; count: number }[]; zone: number }>();
  for (const r of commands(rom.file("data/event/eventbattle.bin"))) {
    if (r.op !== 100) continue;
    const groups = [1, 3, 5]
      .map((i) => ({ monster: r.number(i), count: r.number(i + 1) }))
      .filter((g) => g.count);
    scripts.set(r.number(0), { groups, zone: r.number(8) });
  }
  return { zones, battles, scripts };
}
type Encounters = ReturnType<typeof readEncounters>;
export function encounterGroups(
  data: Encounters,
  zone: number,
  story: Pick<Hero["story"], "chapter" | "step">,
) {
  const now = 100 * story.chapter + story.step;
  let groups: Group[] = [];
  for (const s of data.zones.get(zone) ?? []) {
    if (!s.start && !s.end) groups = s.groups;
    else if (now >= s.start && now <= s.end) return s.groups;
  }
  return groups;
}
export function battleZone(surface: number) {
  return 30000 + (surface & 31) * 100 + ((surface >>> 5) & 31) * 10 + ((surface >>> 10) & 31);
}
export function battleRows(data: Encounters, groups: Group[]) {
  const rows = new Uint8Array(6 * 76);
  let offset = 0;
  for (const [id, bytes] of data.battles) {
    if (!groups.some((g) => g.id === id)) continue;
    rows.set(bytes, offset);
    offset += 76;
  }
  return rows;
}
function roll(r: LootRandom, n: number) {
  const result = fieldRoll(r.seed, n);
  r.seed = result.seed;
  return result.value;
}
export function pickGroup(groups: Group[], mask: number, night: boolean, random: LootRandom) {
  const active = groups.filter((g) => (g.settings & 7) !== Number(night ? 0 : 1));
  const matches = active.filter((g) => {
    const area = (g.settings >>> 13) & 255;
    return !area || !!(area & mask);
  });
  const available = matches.length ? matches : active;
  return available.length ? available[roll(random, available.length)] : undefined;
}
export function pickMonster(group: Group, random: LootRandom) {
  let value = roll(
    random,
    group.monsters.reduce((sum, m) => sum + m.weight, 0),
  );
  for (const m of group.monsters) {
    value -= m.weight;
    if (value < 0) return m;
  }
}
// Ground determines the formation, but scripted encounters roll against
// the monster's original group even after it has moved out of that area.
export function battleGroup(groups: Group[], night: boolean, mask: number) {
  return groups.find(
    (g) => ((g.settings & 7) === Number(night) || (g.settings & 7) === 2) && (g.settings >>> 13) & mask & 255,
  );
}
function special(data: Encounters, origin: number, lead: number) {
  const bytes = data.battles.get(origin);
  if (!bytes) return null;
  const row = new DataView(bytes.buffer);
  for (let i = 0; i < row.getUint8(2); i++) {
    const at = 4 + 8 * i;
    if ((row.getUint16(at, true) & 4095) !== lead) continue;
    return { id: row.getUint8(at + 4), chance: row.getUint8(at + 5) };
  }
  return null;
}
export function scripted(data: Encounters, origin: number, lead: number, random: LootRandom) {
  const match = special(data, origin, lead);
  return match && roll(random, 100) < match.chance ? match.id : null;
}

export function eventBattle(
  data: Encounters,
  script: number,
  seeds: { public: string; field: number; cycles: bigint },
): Encounter {
  const groups = data.scripts.get(script)?.groups;
  const first = groups?.[0];
  if (!groups || !first) throw Error("Missing event battle");
  return {
    lead: first.monster,
    groups,
    script,
    surprise: 0,
    seeds: { public: seeds.public, field: seeds.field, battle: battleSeed(seeds.cycles) },
  };
}

export function contact(
  data: Encounters,
  groups: Group[],
  lead: number,
  group: number,
  origin: number,
  bias: Contact["bias"],
): Contact {
  const entry = groups.find((g) => g.id === group);
  if (!entry) throw Error("Unknown field encounter group");
  const limit = (entry.settings >>> 10) & 7;
  const match = special(data, origin, lead);
  const fixed = match && data.scripts.get(match.id);
  return {
    rows: battleRows(data, groups),
    lead,
    group,
    origin,
    bias,
    ...(limit ? { limit } : {}),
    ...(match ? { special: { chance: match.chance, ...(fixed ? { groups: fixed.groups } : {}) } } : {}),
  };
}
