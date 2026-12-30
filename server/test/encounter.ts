import { expect } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { SoundMessage } from "@dqix/sound/messages";
import { battlePrompt } from "../src/battle.ts";
import { BUTTONS, Console, type Language, type Program } from "../src/console.ts";
import { SLOT } from "../src/save.ts";
import { bootTime } from "./replay.ts";

const { DQIX_BASE_SAVE = "", DQIX_QUESTS = "" } = process.env;
const { a, up, right } = BUTTONS;
const state = 0x020f33d8;
const word = (c: Console, at: number) => c.view.getUint32(at, true);
export function hold(c: Console, ticks: number, buttons = 0) {
  for (let i = 0; i < ticks; i++) c.frame({ buttons });
}
export function field(program: Program, save: Buffer, language: Language = 1) {
  const c = new Console(program, { save, bootTime, language });
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? a : 0 });
  expect(c.game.party_ready(0)).toBe(1);
  return c;
}
// Bring the reference party to the recorded encounter, retaining its
// spells, skills, tactics, duplicate held items and nontrivial order.
export function firstPrompt(
  program: Program,
  setup?: (c: Console) => void,
  seed = 1,
  language: Language = 1,
  prepare?: (save: Buffer) => void,
) {
  const original = readFileSync(DQIX_BASE_SAVE);
  const start = field(program, original, language);
  hold(start, 60);
  const portable = start.portable(original);
  if (!portable) throw Error("Missing field save");
  const save = Buffer.from(portable);
  const slot = save.subarray(SLOT);
  const route = readFileSync(join(DQIX_QUESTS, "battle-item", "start.sav")).subarray(SLOT);
  route.copy(slot, 11476, 11476, 11478);
  route.copy(slot, 27104, 27104, 27120);
  slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
  prepare?.(save);
  const c = field(program, save, language);
  hold(c, 50);
  c.view.setBigUint64(0x02108ddc, BigInt(seed), true);
  c.view.setUint32(0x020eef30, seed, true);
  const manager = word(c, state) + 0x3718;
  const scene = () => word(c, word(c, manager) + 0x6ac);
  const fieldPlayer = c.view.getUint8(word(c, 0x02109bf4 + 0xbc) + 0x3c);
  let entry: SoundMessage[] = [];
  for (let i = 0; i < 750 && !scene(); i++) {
    hold(c, 1, up | right);
    if (c.sound.messages.some((m) => m.type === "prepare" && m.archive === "bgm"))
      entry = c.sound.messages.slice();
  }
  for (let i = 0; i < 750 && !battlePrompt(c); i++) {
    setup?.(c);
    hold(c, 1);
    if (c.sound.messages.some((m) => m.type === "prepare" && m.archive === "bgm"))
      entry = c.sound.messages.slice();
  }
  if (!battlePrompt(c)) throw Error("Missing command prompt");
  return { c, save, entry, fieldPlayer };
}

export function encounter(...args: Parameters<typeof firstPrompt>) {
  const result = firstPrompt(...args);
  hold(result.c, 12);
  return result;
}
