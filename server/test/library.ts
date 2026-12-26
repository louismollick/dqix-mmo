// Local regression fixtures, never reachable from a running server.
import { createReadStream, existsSync, mkdirSync, readdirSync, realpathSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { createInterface } from "node:readline";
import { loadProgram } from "../src/console.ts";
import { summarize } from "../src/save.ts";
import { harvest, readDump } from "./harvest.ts";

export function newDirectory(out: string) {
  for (let dir = realpathSync(dirname(out)); dir !== dirname(dir); dir = dirname(dir))
    if (existsSync(join(dir, ".git"))) throw Error("Keep fixtures outside Git");
  mkdirSync(out, { mode: 0o700 });
}

export const frameName = (frame: number) => String(frame).padStart(7, "0");

// One row per *original* frame, including lag frames. A gap would silently
// pair subsequent controls or timer values with the wrong machine state.
export async function* observations(path: string, last: number) {
  const stream = createReadStream(path);
  let frame = 0;
  try {
    const lines = createInterface({ input: stream, crlfDelay: Infinity });
    const header = "frame map event battle chapter step substep progress x y z hp mp gold ticks"
      .split(" ")
      .join("\t");
    for await (const line of lines) {
      if (!frame && line === header) {
        frame = 1;
        continue;
      }
      const cols = line.split("\t");
      if (
        !frame ||
        cols[0] !== String(frame) ||
        !/^\d+\t\d+\t[0-9a-f]{4}\t[01](?:\t\d+){4}(?:\t-?\d+){5}\t\d+\t\d+$/.test(line)
      )
        throw Error(`Invalid reference at frame ${frame}`);
      yield {
        frame,
        map: Number(cols[1]),
        event: cols[2],
        scene: cols.slice(1, 8).join("\t"),
        battle: cols[3] === "1",
        chapter: Number(cols[4]),
        progress: Number(cols[7]),
        ticks: BigInt(cols[14] ?? ""),
      };
      if (frame === last) return;
      frame++;
    }
    throw Error(`Incomplete reference at frame ${frame}, expected ${last}`);
  } finally {
    stream.destroy();
  }
}

// Consuming the last input is insufficient. A desynced movie can run to EOF
// while stuck in a menu. Check the farewell scene and the recorded wins.
export function checkEnding(ram: Buffer | undefined, battles: number, chapters: ReadonlySet<number>) {
  if (
    ram?.readUInt16LE(0xfb3f0) !== 20207 ||
    ram.readUInt32LE(0xf33d8 + 0x5cb0) !== 19 ||
    ram.readUInt32LE(0xf33d8 + 0x5cbc) !== 147 ||
    battles !== 57
  )
    throw Error("Recording missed the ending or a battle");
  for (let id = 256; id <= 276; ++id) {
    const wins = ram.readUInt32LE(0xf33d8 + 0x75f0 + 4 * id) & 1023;
    if (wins !== (id >= 269 && id <= 271 ? 2 : 1)) throw Error(`Unexpected defeat count for monster ${id}`);
  }
  for (let chapter = 1; chapter <= 17; ++chapter)
    if (!chapters.has(chapter)) throw Error(`Missing portable save for chapter ${chapter}`);
}

if (import.meta.main) {
  const [dir, out, end = "1313897", ...extra] = process.argv.slice(2);
  const { DQIX_ROM } = process.env;
  const limit = Number(end);
  if (!dir || !out || extra.length || !DQIX_ROM || !Number.isInteger(limit) || limit <= 0 || limit > 1313897)
    throw Error("Usage: DQIX_ROM=... bun server/test/library.ts CAPTURES NEW_DIRECTORY [LAST_FRAME]");
  const program = loadProgram(DQIX_ROM, "");
  const candidates = new Set(
    readdirSync(dir).filter((name) => /^\d{7}\.ram\.gz$/.test(name) && parseInt(name, 10) <= limit),
  );
  if (!candidates.size) throw Error("No RAM captures");
  newDirectory(out);
  const maps = new Set<number>(),
    chapters = new Set<number>();
  // Include even short events with no resumable field. The preceding
  // emulator checkpoint plus the original inputs can replay each one.
  const scenes = ["frame\tmap\tevent\tbattle\tchapter\tstep\tsubstep\tprogress\tcheckpoint\tpreviousSave"];
  let previous = "",
    checkpoint = 0,
    lastSaved = 0,
    due = 0,
    lastCapture = 0;
  const rows = ["frame\tmap\tchapter\tprogress\tresult"];
  let ending: Buffer | undefined;
  let saved = 0,
    battles = 0,
    fighting = false;
  for await (const { frame, map, chapter, progress, ticks, battle, scene } of observations(
    join(dir, "state.tsv"),
    limit,
  )) {
    if (scene !== previous) {
      scenes.push([frame, scene, checkpoint, lastSaved].join("\t"));
      due = frame + 105;
      previous = scene;
    }
    if (battle && !fighting) battles++;
    fighting = battle;
    const name = frameName(frame);
    if (frame % 10000 === 0 || frame === 18548 || frame === 1313897) {
      if (!existsSync(join(dir, `${name}.dst`))) throw Error(`Missing checkpoint at ${frame}`);
      checkpoint = frame;
    }
    if (!candidates.delete(`${name}.ram.gz`)) {
      if (
        frame >= 1000 &&
        map &&
        (frame === due ||
          frame - lastCapture >= 1250 ||
          frame === 1313897 ||
          frame === 18548 ||
          frame === 19200 ||
          frame === 20730 ||
          frame === 21200)
      )
        throw Error(`Missing capture at ${frame}`);
      continue;
    }
    lastCapture = frame;
    const ram = readDump(join(dir, `${name}.ram.gz`));
    if (
      ram.readUInt16LE(0xfb3f0) !== map ||
      ram.readUInt32LE(0xf33d8 + 0x5cb0) !== chapter ||
      ram.readUInt32LE(0xf33d8 + 0x5cbc) !== progress
    )
      throw Error(`Mismatched capture at ${frame}`);
    if (frame === 1313897) ending = ram;
    let result = "saved";
    try {
      const data = harvest(program, ram, ticks);
      if (summarize(data)?.map !== map) throw Error("Map changed");
      writeFileSync(join(out, `${name}.sav`), data, { flag: "wx", mode: 0o600 });
      saved++;
      lastSaved = frame;
      chapters.add(chapter);
      maps.add(map);
    } catch (error) {
      if (!(error instanceof Error) || !error.message.startsWith("Unsupported RAM dump ("))
        throw new Error(`Capture ${frame}`, { cause: error });
      result = error.message;
    }
    rows.push([frame, map, chapter, progress, result].join("\t"));
  }
  if (limit === 1313897) checkEnding(ending, battles, chapters);
  if (candidates.size || !saved) throw Error("Incomplete harvest");
  writeFileSync(join(out, "scenes.tsv"), `${scenes.join("\n")}\n`, { flag: "wx", mode: 0o600 });
  writeFileSync(join(out, "library.tsv"), `${rows.join("\n")}\n`, { flag: "wx", mode: 0o600 });
  console.log({
    frames: limit,
    battles,
    candidates: rows.length - 1,
    saved,
    maps: maps.size,
    chapters: [...chapters],
  });
}
