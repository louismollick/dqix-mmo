import { expect, test } from "bun:test";
import { mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { checkEnding, observations } from "./library.ts";

test("reference rows preserve lag frames and exact timestamps and reject missing or malformed frames", async () => {
  const dir = mkdtempSync(join(tmpdir(), "observation-"));
  const path = join(dir, "trace");
  const header = "frame map event battle chapter step substep progress x y z hp mp gold ticks"
    .split(" ")
    .join("\t");
  const row = "7 01af 0 1 1 0 1 -12 0 23 -1 0 50 9007199254740993".split(" ").join("\t");
  async function read(...rows: string[]) {
    writeFileSync(path, [header, ...rows].join("\n"));
    const result = [];
    for await (const entry of observations(path, 2)) result.push(entry);
    return result;
  }
  try {
    const first = `1\t${row}`,
      second = `2\t${row}`;
    const frames = await read(first, second);
    expect(frames).toHaveLength(2);
    expect(frames[1]).toMatchObject({
      frame: 2,
      map: 7,
      event: "01af",
      battle: false,
      ticks: 9007199254740993n,
    });
    await expect(read(first)).rejects.toThrow("Incomplete reference at frame 2");
    for (const invalid of [
      first,
      `3\t${row}`,
      second.replace("01af", "xxxx"),
      second.replace("-12", "-"),
      `${second} `,
      second.replace("01af\t0", "01af\t2"),
    ])
      await expect(read(first, invalid)).rejects.toThrow("Invalid reference at frame 2");
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
});

test("an exhausted recording must reach the ending with every boss win and field chapter", () => {
  const ram = Buffer.alloc(0x110000);
  ram.writeUInt16LE(20207, 0xfb3f0);
  ram.writeUInt32LE(19, 0xf33d8 + 0x5cb0);
  ram.writeUInt32LE(147, 0xf33d8 + 0x5cbc);
  const chapters = new Set(Array.from({ length: 17 }, (_, i) => i + 1));
  const win = (id: number, count: number) => ram.writeUInt32LE(count, 0xf33d8 + 0x75f0 + 4 * id);
  for (let id = 256; id < 276; ++id) win(id, [269, 270, 271].includes(id) ? 2 : 1);
  expect(() => checkEnding(ram, 57, chapters)).toThrow("monster 276");
  win(276, 1);
  checkEnding(ram, 57, chapters);
  // A blank map at EOF suppresses the emulator's RAM capture.
  expect(() => checkEnding(undefined, 57, chapters)).toThrow("ending");
  ram.writeUInt16LE(0, 0xfb3f0);
  expect(() => checkEnding(ram, 57, chapters)).toThrow("ending");
  ram.writeUInt16LE(20207, 0xfb3f0);
  expect(() => checkEnding(ram, 56, chapters)).toThrow("battle");
  chapters.delete(9);
  expect(() => checkEnding(ram, 57, chapters)).toThrow("chapter 9");
});
