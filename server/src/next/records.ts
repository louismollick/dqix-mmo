import { view } from "@dqix/rom/rom";
import type { RecordBook, RecordIndex } from "@dqix/wire/menu";
import { earned, monster, obtained } from "@dqix/world/collection";
import { type Hero, readName } from "@dqix/world/hero";
import type { World } from "./load.ts";

function index(world: World, h: Hero): RecordIndex {
  const { inventory, wardrobe } = obtained(h, world.places.items);
  const monsters: RecordIndex["monsters"] = [];
  for (let id = 1; id <= h.monsters.length / 4; id++) {
    const m = monster(h, id);
    if (m.defeats) monsters.push([id, m.defeats, m.complete]);
  }
  const titles: number[] = [];
  const flags = earned(h);
  for (let id = 1; id < flags.bytes.length * 8; id++) if (flags.has(id)) titles.push(id);
  const quests: RecordIndex["quests"] = [];
  for (let id = 1; id < 204; id++) {
    const stage = h.questStage(id);
    if (stage >= 2 || h.acceptedQuests.has(id)) quests.push([id, stage]);
  }
  const recipes: RecordIndex["recipes"] = [];
  const known = view(h.alchemy);
  if (h.flags.has(0x1198))
    for (let i = 4; i < known.byteLength; i += 2) {
      const entry = known.getUint16(i, true);
      if (!(entry & 1)) continue;
      const r = world.room.field.desks?.recipes.get(entry >>> 2);
      if (r) recipes.push({ result: r.result, ingredients: r.ingredients });
    }
  const pals: RecordIndex["pals"] = [];
  if (h.flags.has(0x119b))
    for (let i = 0; i < h.pals.length; i += 44) {
      const data = view(h.pals.subarray(i)),
        packed = data.getUint16(18, true);
      if (packed & 0x4000)
        pals.push([
          readName(h.pals.subarray(i + 6, i + 17)) ?? "",
          (packed & 0x3fff) * 60 + data.getUint8(17),
        ]);
    }
  return { monsters, titles, inventory, wardrobe, quests, recipes, pals };
}

export function recordBook(h: Hero, language: number, world?: World): RecordBook {
  const m = h.party(h.order.indexOf(0));
  const records = view(h.records.subarray(0x3c));
  const word = (i: number) => records.getUint32(i, true);
  const elapsed = (at: number) => records.getUint16(at, true) * 60 + records.getUint8(at + 2);
  const alchemy = h.flags.has(0x1198);
  const accolades = word(16) & 511;
  const entries = [0, 1, 2];
  if (alchemy) entries.push(3);
  if (accolades) entries.push(4);
  if (h.flags.has(0x119d)) entries.push(5);
  if (h.flags.has(0x119b)) entries.push(6);
  if (word(0xa0) >>> 23) entries.push(7);
  const counts = [
    Math.min(99999, word(8) & 0xffffff),
    alchemy ? Math.min(99999, view(h.alchemy).getUint32(0, true)) : null,
    accolades,
    word(8) >>> 24 || null,
    Math.min(9999, (word(12) >>> 14) & 16383) || null,
    h.flags.has(0x1199) ? Math.min(9999, (word(16) >>> 9) & 16383) : null,
  ];
  const percent = (n: number, total: number) => (n ? Math.max(1, Math.floor((n * 100) / total)) : 0);
  const completion = [percent(word(20) & 511, 307), percent(h.wardrobeCount, 944), percent(h.itemCount, 232)];
  if (alchemy) completion.push(percent(word(16) >>> 23, 448));
  const female = !!m.sex;
  const book = world ? index(world, h) : undefined;
  const clear = word(0xa0) >>> 23;
  const hero = readName(m.nameGlyphs) ?? "";
  if (book && clear) {
    const a = word(0x98),
      b = word(0x9c),
      c = word(0xa0),
      d = word(0xa4);
    book.clear = {
      language,
      details: {
        hero,
        female,
        title: clear,
        times: [elapsed(0x90), elapsed(0x94)],
        counts: [a & 0x1ffff, b & 0x1ffff, c & 511, d & 255, (c >>> 9) & 16383, (d >>> 8) & 16383],
        completion: [(a >>> 17) & 127, (b >>> 24) & 127, (b >>> 17) & 127, (a >>> 24) & 127],
      },
    };
  }
  return {
    entries,
    ...(book && { index: book }),
    stats: {
      language,
      details: {
        hero,
        female,
        title: h.title || (female ? 750 : 700) + m.vocation,
        times: [elapsed(0), elapsed(4)],
        counts,
        completion,
      },
    },
  };
}
