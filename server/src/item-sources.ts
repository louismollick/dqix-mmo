import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Console } from "./console.ts";

// The source lists are the same in all five archives. Names stay in the
// player's ROM. Only send the entries this Hero has already discovered.
function sources(file: Uint8Array) {
  const data = view(file),
    count = data.getUint16(0, true);
  const records = 8 + 8 * count,
    strings = records + 8 * data.getUint16(2, true);
  const index = new Map<number, string[]>();
  for (let i = 0; i < count; i++) {
    const at = 8 + 8 * i,
      offset = data.getUint32(at + 4, true);
    const codes = [];
    for (let j = 0; j < data.getUint16(at + 2, true); j++) {
      const line = records + 8 * (offset + j);
      if (!file[line + 1]) continue;
      const start = strings + data.getUint32(line + 4, true);
      codes.push(latin1(file.subarray(start, file.indexOf(0, start))));
    }
    index.set(data.getUint16(at, true), codes);
  }
  return index;
}
function load(rom: Rom) {
  const parts = unfold(rom.file("data/prm/iteminfo_en.gp2"));
  const monsters = parts[3]?.()[0],
    places = parts[4]?.()[0];
  if (!monsters || !places) throw Error("Missing item sources");
  return { monsters: sources(monsters), places: sources(places) };
}
const tables = new WeakMap<Rom, ReturnType<typeof load>>();
const zones = new Map(Object.entries({ C: 0, M: 1000, X: 4000, D: 7000, T: 9000, S: 5000, H: 15000 }));
export function discoveries(c: Console) {
  const state = 0x020f33d8;
  const flag = (id: number) => !!(c.view.getUint8(0x02108844 + 0x8c + (id >> 3)) & (1 << (id & 7)));
  return itemSources(c.models.program.rom, {
    flag,
    chapter: c.view.getUint32(state + 0x5cb0, true),
    recipe: (i) => c.view.getUint16(state + 0x7ac4 + i * 2, true),
    monster: (i) => c.view.getUint32(state + 0x75f0 + i * 4, true),
    zone: (i) => c.view.getInt8(0x020e6ddc + i),
    trick: c.view.getInt16(0x020e87c0 + 46, true),
  });
}

type Discoveries = {
  flag: (id: number) => boolean;
  chapter: number;
  recipe: (i: number) => number;
  monster: (i: number) => number;
  zone: (i: number) => number;
  trick: number;
};

export function itemSources(rom: Rom, { flag, chapter, recipe, monster, zone, trick }: Discoveries) {
  let table = tables.get(rom);
  if (!table) {
    table = load(rom);
    tables.set(rom, table);
  }
  const { monsters, places } = table;
  const made = new Set<number>();
  if (flag(0x1198))
    for (let i = 0; i < 471; i++) {
      const entry = recipe(i);
      if (!entry) break;
      if (entry & 2) made.add(entry >>> 2);
    }
  const field = (id: number) => (id >= 60 && id <= 63 ? zone(id - 60) : id);
  const visited = (id: number) => id >= 0 && id < 60 && flag(0xa5a + id);
  function place(code: string) {
    const prefix = code.charAt(0),
      n = Number(code.slice(1));
    if (prefix === "a") return made.has(n) ? { id: -1, rank: 1 } : null;
    if (prefix === "b") return flag(0xc02 + trick - 17) ? { id: -2, rank: 3 } : null;
    if (prefix === "f")
      return visited(field(Number(code.slice(2, 4)))) ? { id: Number(code.slice(5)), rank: 2 } : null;
    const base = zones.get(prefix);
    if (base === undefined) return null;
    let id = base + 100 * Number(code.slice(1, 3));
    if (id === 15800) id = 20056;
    if (id >= 20000 ? visited(field(id - 20000)) : id < 10000 && flag(0xa96 + id / 100))
      return { id, rank: 4 };
    return null;
  }
  return (item: number) => {
    const drops: number[] = [],
      found = [];
    for (const code of monsters.get(item) ?? []) {
      const number = Number(code),
        id = number % 10000;
      if (!(id >= 1 && id <= 308)) continue;
      const record = monster(id - 1);
      if ((record >>> (number >= 10000 ? 18 : 11)) & 127) drops.push(id);
      if (drops.length === 3) break;
    }
    if (chapter !== 1)
      for (const code of places.get(item) ?? []) {
        const entry = place(code);
        if (entry) found.push(entry);
        if (found.length === 4) break;
      }
    return { drops, places: found.sort((a, b) => b.rank - a.rank).map((v) => v.id) };
  };
}
