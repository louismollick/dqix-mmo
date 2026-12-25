import { latin1, type Rom, view } from "./rom.ts";
import { unfold } from "./unfold.ts";

type Rows = readonly (readonly [number, number, number, number])[];

/** The seventeen tables in the English treasure-map archive. The other
 * members have different word order and inflections. */
export function treasureTables(rom: Rom) {
  const data = unfold(rom.file("data/tmap/tdata.gp2"))[1]?.()[0];
  if (!data) throw new Error("Missing treasure map data");
  const v = view(data);
  const bytes = data;
  const start = (index: number) => v.getUint32(4 + index * 4, true);

  function rows<T>(index: number, read: (word: () => string, byte: () => number) => T) {
    let at = start(index);
    const count = v.getUint16(at, true);
    at += 2;
    const byte = () => v.getUint8(at++);
    function word() {
      const length = v.getUint16(at + 2, true);
      at += 4;
      const text = latin1(bytes.subarray(at, at + length));
      at += length;
      return text.replaceAll("<1>", "'");
    }

    return Array.from({ length: count }, () => read(word, byte));
  }

  const ranges = (index: number): Rows => rows(index, (_, byte) => [byte(), byte(), byte(), byte()] as const);
  const words = (index: number, n: number) =>
    rows(index, (word, byte) => {
      byte();
      return Array.from({ length: n }, word);
    });
  const legacy = rows(16, (word, byte) => {
    for (let i = 0; i < 10; i++) byte();
    word();
    return word();
  });
  return {
    legacy,
    ENVIRONS: rows(2, (_, byte) => {
      byte();
      return byte();
    }),
    FLOORS: ranges(5),
    MONSTER_RANKS: ranges(7),
    BOSSES: ranges(0),
    BOSS_WEIGHTS: rows(1, (_, byte) => {
      byte();
      byte();
      byte();
      return byte();
    }),
    PREFIXES_BY_RANK: ranges(3),
    SUFFIXES_BY_BOSS: ranges(12),
    LOCALES_BY_FLOORS: ranges(10),
    PREFIXES: words(4, 1).flat(),
    SUFFIXES: words(13, 1).flat(),
    LOCALES: words(11, 5),
  };
}
export type Tables = ReturnType<typeof treasureTables>;

/**
 * A regular map's name, level and boss (1-12), as the game rolls them from
 * its seed and quality: its rand() (the C library's LCG) seeded with the
 * map's seed, then one draw per step in Populate's order.
 */
export function rollGrotto(
  tables: Tables,
  seed: number,
  quality: number,
): { name: string; level: number; boss: number } {
  const {
    ENVIRONS,
    FLOORS,
    MONSTER_RANKS,
    BOSSES,
    BOSS_WEIGHTS,
    PREFIXES_BY_RANK,
    SUFFIXES_BY_BOSS,
    LOCALES_BY_FLOORS,
    PREFIXES,
    LOCALES,
    SUFFIXES,
  } = tables;
  let x = seed >>> 0;
  const rand = () => {
    x = (Math.imul(x, 1103515245) + 12345) >>> 0;
    return (x >>> 16) & 0x7fff;
  };
  const roll = (rows: Rows, value: number) => {
    const r = rows.find(([from, to]) => from <= value && value <= to);
    return r ? r[2] + (rand() % (r[3] - r[2] + 1)) : 0;
  };
  for (let i = 0; i < 12; i++) rand(); // GenerateUnknownData: 12 draws, none of which can hit
  const e = rand() % 100;
  let environ = 0;
  for (let i = 0, sum = 0; i < ENVIRONS.length && !environ; i++) {
    sum += ENVIRONS[i] ?? 0;
    if (e < sum) environ = i + 1;
  }
  const floors = roll(FLOORS, quality);
  const rank = roll(MONSTER_RANKS, quality);
  let boss = 0;
  const b = BOSSES.find(([from, to]) => from <= quality && quality <= to);
  if (b) {
    const weights = BOSS_WEIGHTS.slice(b[2] - 1, b[3]);
    let w = rand() % weights.reduce((a, n) => a + n, 0);
    let i = 0;
    while (w >= (weights[i] ?? Infinity)) w -= weights[i++] ?? 0;
    boss = b[2] + i;
  }
  for (let i = 0; i < 12; i++) rand(); // GenerateUnusedChestRanks
  const prefix = roll(PREFIXES_BY_RANK, rank);
  const suffix = roll(SUFFIXES_BY_BOSS, boss);
  const locale = roll(LOCALES_BY_FLOORS, floors);
  const level = Math.min(99, Math.max(1, (rand() % 11) - 5 + (floors + rank + boss - 4) * 3));
  const place = LOCALES[locale - 1]?.[environ - 1];
  return { name: `${PREFIXES[prefix - 1]}${place}${SUFFIXES[suffix - 1]}`, level, boss };
}
