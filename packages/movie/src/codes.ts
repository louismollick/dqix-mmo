import { get } from "./bits.ts";

/**
 * MODS N3 bitstream codebooks. Format references:
 * https://gist.github.com/quatric/3e2f0caa5c22a9a8b24d9cf1ffdfe860
 * https://docs.rs/crate/mobiclip/0.2.1/source/src/ds/ (DS code assignments)
 */

// The two coefficient alphabets use the same prefixes. Each row gives
// bit length, first code, then consecutive symbols as run * 100 + level.
// A negative entry ends the block. The sign of the level follows separately.
function alphabet(rows: [number, number, ...number[]][]) {
  const symbols = new Array<{ bits: number; run: number; level: number; last: boolean }>(4096);
  const levels = new Uint8Array(128);
  const runs = new Uint8Array(128);
  for (const [bits, start, ...entries] of rows) {
    let code = start;
    for (const entry of entries) {
      const last = entry < 0;
      const run = Math.floor(Math.abs(entry) / 100);
      const level = Math.abs(entry) % 100;
      const base = last ? 64 : 0;
      levels[base + run] = Math.max(get(levels, base + run), level);
      runs[base + level] = Math.max(get(runs, base + level), run + 1);
      symbols.fill({ bits, run, level, last }, code << (12 - bits), (code + 1) << (12 - bits));
      code++;
    }
  }
  return { symbols, levels, runs };
}

export const standard = alphabet([
  [2, 2, 1],
  [3, 6, 101],
  [4, 7, -1],
  [4, 14, 201, 2],
  [5, 11, 501, 401, 301],
  [6, 12, -401, -301, -201, -101, 901, 801, 701, 601, 102, 3],
  [7, 16, -801, -701, -601, -501, 1201, 1101, 1001, 4],
  [8, 19, -1601, -1501, -1401, -1301, -1201, -1101, -1001, -901, 1401, 1301, 202, 103, 5],
  [
    9, 17, -2401, -2301, -2201, -2101, -2001, -1901, -1801, -1701, -2, 2201, 2101, 2001, 1901, 1801, 1701,
    1601, 1501, 402, 302, 7, 6,
  ],
  [10, 4, -2801, -2701, -2601, -2501, 902, 802, 702, 602, 502, 303, 203, 104],
  [10, 32, 9, 8],
  [11, 4, -102, -3, 11, 10],
  [11, 32, 12, 105, 2301, 2401, -2901, -3001, -3101, -3201],
  [12, 80, 106, 204, 403, 503, 603, 1002, 2501, 2601, -3301, -3401, -3501, -3601, -3701, -3801, -3901, -4001],
]);

export const alternate = alphabet([
  [2, 2, 1],
  [3, 6, 2],
  [4, 7, -1],
  [4, 14, 101, 3],
  [5, 11, 201, 5, 4],
  [6, 12, -2, 501, -201, -101, 401, 301, 8, 7, 102, 6],
  [7, 16, -401, -301, 601, -501, 701, 202, 103, 9],
  [8, 19, -801, -701, -601, -3, 1001, 901, 801, -901, 302, 104, 12, 11, 10],
  [
    9, 17, -1401, -1301, -1201, -1101, -1001, -102, -4, 1201, 1101, 702, 602, 502, 303, 203, 106, 105, 16,
    402, 15, 14, 13,
  ],
  [10, 4, -202, -103, -5, 1301, 503, 802, 403, 304, 204, 107, 20, 19],
  [10, 32, 18, 17],
  [11, 4, -7, -6, 22, 21],
  [11, 32, 23, 24, 108, 902, -302, -402, -1501, -1601],
  [12, 80, 25, 26, 27, 109, 603, 110, 205, 703, 1401, -8, -502, -602, -1701, -1801, -1901, -2001],
]);

// Masks in Exp-Golomb order. Low four bits are quadrants in raster order,
// next two are the chroma planes.
export const intra = [
  0, 31, 63, 15, 8, 4, 2, 1, 11, 14, 27, 13, 3, 7, 12, 23, 29, 10, 30, 5, 16, 47, 55, 59, 19, 61, 62, 9, 28,
  6, 21, 26, 51, 17, 18, 20, 24, 32, 60, 53, 25, 22, 58, 48, 49, 50, 39, 52, 43, 45, 57, 56, 35, 54, 46, 33,
  37, 34, 36, 44, 42, 40, 41, 38,
];
export const inter = [
  0, 15, 4, 1, 8, 2, 12, 3, 5, 10, 13, 7, 14, 11, 31, 9, 6, 16, 63, 30, 23, 29, 27, 28, 19, 24, 26, 18, 17,
  20, 21, 32, 47, 22, 25, 55, 61, 62, 59, 60, 51, 53, 33, 36, 34, 40, 35, 44, 48, 39, 45, 37, 58, 43, 46, 42,
  49, 52, 56, 50, 41, 38, 57, 54,
];
export const smallIntra = [0, 15, 0, 2, 1, 4, 8, 12, 3, 11, 13, 14, 7, 10, 5, 9, 6];
export const smallInter = [0, 4, 1, 8, 2, 12, 3, 5, 10, 15, 7, 13, 14, 11, 9, 6, 0];

// Motion prefixes by width and height: predicted, references 1..5,
// whole/split intra, horizontal/vertical partition.
export const partitions: { bits: number; mode: number }[][] = [];
function partition(w: number, h: number, codes: string) {
  const table = new Array<{ bits: number; mode: number }>(32);
  codes.split(" ").forEach((prefix, mode) => {
    if (prefix === "-") return;
    const bits = prefix.length;
    const code = Number.parseInt(prefix, 2);
    table.fill({ bits, mode }, code << (5 - bits), (code + 1) << (5 - bits));
  });
  partitions[w * 32 + h] = table;
}
partition(16, 16, "11 00 1001 10001 10000 10110 10111 1010 010 011");
partition(16, 8, "00 11 100 1010 0101 0100 - - 011 1011");
partition(16, 4, "00 11 100 010 0111 1010 - - 0110 1011");
partition(16, 2, "110 0 101 1111 1001 1110 - - - 1000");
partition(8, 16, "00 11 100 1010 0111 0110 - - 1011 010");
partition(8, 8, "00 11 101 010 1000 0110 - - 1001 0111");
partition(8, 4, "101 11 00 011 1001 1000 - - 0100 0101");
partition(8, 2, "101 11 00 100 010 0111 - - - 0110");
partition(4, 16, "01 11 101 000 1000 0011 - - 1001 0010");
partition(4, 8, "00 11 101 010 1001 0111 - - 1000 0110");
partition(4, 4, "00 11 101 011 010 1001 - - 10000 10001");
partition(4, 2, "00 11 101 100 010 0111 - - - 0110");
partition(2, 16, "111 0 110 100 1010 10111 - - 10110");
partition(2, 8, "00 11 01 100 1010 10111 - - 10110");
partition(2, 4, "00 11 101 100 010 0111 - - 0110");
partition(2, 2, "10 01 111 110 001 000");
