import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { Console, loadProgram, type Program } from "../../../server/src/console.ts";
import { readFacilities } from "../../src/facilities.ts";
import type { Hero } from "../../src/hero.ts";
import type { SaveState } from "../../src/save.ts";
import { type StoryData, triggers } from "../../src/story.ts";
import { instrument, observe } from "./instrument.ts";

export function program() {
  const path = process.env.DQIX_ROM;
  if (!path) throw Error("Set DQIX_ROM and build the debug game");
  return loadProgram(path, "");
}
export function ready(p: Program, save: Uint8Array, bootTime = 1230768000) {
  const c = new Console(p, { save, bootTime });
  for (let i = 0; i < 2400; i++) {
    if (c.game.party_ready(0)) return c;
    c.frame({ buttons: i % 24 < 4 ? 1 : 0 });
  }
  throw Error("Did not reach the field");
}

export const state = 0x020f33d8,
  party = state + 0x2a04,
  flags = 0x02108844,
  quests = 0x02109418;
export function member(c: Pick<Console, "view">, id: number) {
  for (let i = 0; i < 4; i++) {
    const at = state + 0x474 + 0x964 * i;
    if (c.view.getInt16(at + 0x568, true) === id) return at;
  }
  throw Error(`Missing party member ${id}`);
}

export function restore(p: Program, checkpoint: Uint8Array) {
  const c = new Console(p, { bootTime: 0 });
  c.restore(checkpoint);
  return c;
}

export function play(c: Console, controls: Iterable<Parameters<Console["frame"]>[0]>, stop = () => false) {
  let ticks = 0;
  for (const input of controls) {
    if (stop()) break;
    c.frame(input);
    ticks++;
  }
  return ticks;
}

export function probe(watch: RegExp, allArguments = false) {
  const p = program();
  const build = process.env.DQIX_BUILD ?? join(import.meta.dir, "../../../game/build");
  const trace = instrument(readFileSync(join(build, "game.wasm")), watch, allArguments);
  p.code = trace.code;
  return { p, ...trace };
}

export type Access = { caller: string; context: string | undefined };
export type Event = { name: string; args: number[] };
export type Trace = ReturnType<typeof record>;

// The first read of a byte is an input only if the call hasn't already written it.
// Record the last writer even for stores that put the original value back.
export function record<T>(source: ReturnType<typeof probe>, c: Console, action: () => T) {
  const game = c.game as typeof c.game & { trace: WebAssembly.Global; observer: WebAssembly.Table };
  const inputs = new Map<number, Access>(),
    writes = new Map<number, Access>();
  const branches = new Set<number>(),
    calls = new Set<number>();
  const events: Event[] = [],
    stack: string[] = [];
  const draws: { generator: number; caller: string; value: number }[] = [];
  // LLVM inlines the primitive inside the float and bounded helpers.
  // Count an outer call only when the generator actually advances.
  let previous: bigint | undefined;
  const name = (i: number) => source.names[i] ?? String(i);
  observe(game.observer, (i, a, b, d, kind) => {
    if (kind === -1) {
      branches.add(a + Math.min(b >>> 0, d));
      calls.add(i);
    } else if (kind === -2) {
      if (name(i).includes("NextRandom") && previous === undefined) previous = c.view.getBigUint64(a, true);
      stack.push(name(i));
      events.push({ name: name(i), args: [a, b, d] });
    } else if (kind === -3) {
      if (stack.pop() !== name(i)) throw Error("Unbalanced trace");
      if (name(i) === "rand") draws.push({ generator: 0x20eef30, caller: name(d), value: b >>> 0 });
      else if (name(i).includes("NextRandom") && !stack.at(-1)?.includes("NextRandom")) {
        if (c.view.getBigUint64(a, true) !== previous)
          draws.push({ generator: a, caller: name(d), value: c.view.getUint32(a + 4, true) });
        previous = undefined;
      }
    } else {
      const access = { caller: name(kind), context: stack.at(-1) };
      for (let j = a; j < a + b; j++) {
        if (d) writes.set(j, access);
        else if (!writes.has(j) && !inputs.has(j)) inputs.set(j, access);
      }
    }
  });
  const before = c.memory.slice();
  game.trace.value = 1;
  try {
    const result = action();
    const possible = Array.from(calls).reduce((n, i) => n + (source.sites.get(i) ?? 0), 0);
    return { before, inputs, writes, events, draws, result, coverage: { hit: branches.size, possible } };
  } finally {
    game.trace.value = 0;
    game.observer.set(0, null);
  }
}

export function atCounter(hero: Hero, name: "church" | "alchemy"): SaveState {
  return {
    map: hero.map,
    scene: { type: "service", name, args: [] },
    fight: false,
    visit: "solo",
    controlled: false,
    visible: hero.order.length,
  };
}

export function counterStory(p: Program, chapter: string): StoryData {
  const dir = process.env.DQIX_STORY_TRIAL;
  assert(dir);
  const talk = namedArchive(p.rom.file(`data/scenario/${chapter}.gp2`));
  const trigger = unfold(p.rom.file(`data/scenario/trigger${chapter.slice(0, 3)}.bin`))[0]?.()[0];
  assert(trigger);
  return {
    facilities: readFacilities(p.modules),
    rows: triggers(view(trigger)),
    controls: JSON.parse(readFileSync(join(dir, "controls.json"), "utf8")),
    quests: view(readFileSync(join(dir, "orders.bin"))),
    talk(npc) {
      const file = talk(`${String(npc).padStart(3, "0")}_en.bin`);
      assert(file);
      return view(file);
    },
  };
}

// Isolate the serializer from the frame task. Reproduce the two transfers
// in UpdateSaveProgress using the game's actual scratch buffer and length.
export function writeLog(c: Console, options: 1 | 8) {
  const g = c.game as typeof c.game & {
    g_fileScratchSpace: WebAssembly.Global;
    WriteSaveData_020a9eb8(progress: number, scratch: number, options: number, quick: number): number;
  };
  const progress = 0x870000,
    dest = g.g_fileScratchSpace.value + 0x2901c;
  c.memory.set(c.save.subarray(0x8000, 0x8000 + 0x6fe4), dest);
  c.view.setUint32(progress + 4, dest, true);
  c.view.setUint32(0x2108e00, dest, true);
  assert.equal(g.WriteSaveData_020a9eb8(progress, 0x880000, options, 0), 1);
  c.view.setUint32(0x2108e00, 0, true);
  for (const offset of [16, 0x8010]) c.save.set(c.memory.subarray(dest + 16, dest + 16 + 0x6fe4), offset);
}
