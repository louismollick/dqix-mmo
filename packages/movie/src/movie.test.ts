import { afterAll, expect, test } from "bun:test";
import { closeSync, existsSync, openSync, readFileSync, readSync } from "node:fs";
import { homedir } from "node:os";
import { Rom } from "../../rom/src/rom.ts";
import { Movie } from "./movie.ts";

const path = process.env.DQIX_ROM ?? `${homedir()}/code/dqix-mmo/rom/dqix.nds`;
const fd = existsSync(path) ? openSync(path, "r") : undefined;
afterAll(() => {
  if (fd !== undefined) closeSync(fd);
});

const rom =
  fd === undefined
    ? undefined
    : new Rom((at, n) => {
        const bytes = new Uint8Array(n);
        if (readSync(fd, bytes, 0, n, at) !== n) throw new Error("short ROM read");
        return bytes;
      });

function openMovie(name: string, onRead?: (length: number) => void) {
  const id = rom?.paths.get(name);
  const file = id === undefined ? undefined : rom?.files[id];
  if (!rom || !file) throw new Error(`missing ${name}`);
  return new Movie((at, n) => {
    onRead?.(n);
    return rom.read(file.start + at, n);
  }, file.end - file.start);
}

const title = "data/movie/TD_nouhin_DS_form.mods";
test.skipIf(!rom)("seeks to a key frame and replays the following motion frames", () => {
  let bytes = 0;
  const movie = openMovie(title, (length) => {
    bytes += length;
  });
  expect(movie.framesPerSecond).toBe(12);
  expect(movie.frameCount).toBe(1196);
  // Frame 523 starts from key frame 500. Even at the largest chunk
  // size, the header, index and 24 chunks fit in 350 KB.
  const middle = movie.frame(523).slice();
  expect(bytes).toBeLessThan(350000);
  const first = movie.frame(0).slice();
  expect(first).not.toEqual(middle);
  for (let i = 1; i <= 523; i++) movie.frame(i);
  expect(movie.frame(523)).toEqual(middle);
  expect(movie.frame(0)).toEqual(first);
  expect(() => movie.frame(-1)).toThrow(RangeError);
  expect(() => movie.frame(movie.frameCount)).toThrow(RangeError);
});

for (const name of rom?.paths.keys() ?? []) {
  if (!name.endsWith(".mods")) continue;
  test(`plays ${name} to the end`, () => {
    const movie = openMovie(name);
    expect([12, 15]).toContain(movie.framesPerSecond);
    const midpoint = Math.floor(movie.frameCount / 2);
    const middle = movie.frame(midpoint).slice();
    for (let i = 0; i < movie.frameCount; i++) {
      const rgba = movie.frame(i);
      if (i === midpoint) expect(rgba).toEqual(middle);
    }
    expect(movie.frame(movie.frameCount - 1)).toHaveLength(256 * 192 * 4);
  }, 30000);
}

// bash run.sh ~/code/dqix-mmo/rom/base.sav "600:A:5" 6870 "1117,1817,2217,2817,3417,3917,4517,5117,5617,6217,6617,6865" "$DQIX_MOVIE_SCREENS"
// Each .scr holds both screens. Compare the top screen, ignoring its unused alpha byte.
const screens = process.env.DQIX_MOVIE_SCREENS;
const samples = [
  [1117, 41],
  [1817, 182],
  [2217, 262],
  [2817, 382],
  [3417, 503],
  [3917, 603],
  [4517, 723],
  [5117, 844],
  [5617, 944],
  [6217, 1064],
  [6617, 1144],
  [6865, 1195],
] as const;
test.skipIf(!rom || !screens)("matches the original player's title movie", () => {
  const movie = openMovie(title);
  for (const [tick, frame] of samples) {
    const expected = readFileSync(`${screens}/${tick}.scr`);
    const actual = movie.frame(frame);
    let max = 0;
    for (const [i, c] of actual.entries()) {
      if (i % 4 !== 3) max = Math.max(max, Math.abs(c - expected.readUInt8(i)));
    }
    expect(max, `frame ${frame}`).toBe(0);
  }
});
