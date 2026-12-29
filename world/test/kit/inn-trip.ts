import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS } from "../../../server/src/console.ts";
import { addPlayTime, readDay } from "../../src/clock.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { advanceStay, bookRoom, readInn, wake } from "../../src/services.ts";
import { act } from "../../src/story.ts";
import { observe } from "./instrument.ts";
import { counterStory, party, probe, ready, state } from "./reference.ts";

const directory = process.env.DQIX_CARTRIDGE;
assert(directory);
const path = join(directory, "field/inn");
const source = probe(
  /^FindTalkTargetNPC_|^QueueFacilityTask_|^UpdateInn_|^SetInnPricePerGuest_|StringList9GetStringEi|^SetMessageNumber_|^UpdateInnJingleWait_|^PlayJingle_/,
);
const p = source.p,
  story = counterStory(p, "M03D0"),
  cycle = readDay(p.rom, p.modules);
const controls = readFileSync(join(path, "controls"), "utf8")
  .trim()
  .split("\n")
  .map((line) => Number(line.split(" ")[0]) & 4095);
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
const input = readFileSync(join(path, "input.sav"));
let ticks = 0,
  visits = 0,
  waits = 0;
function visit(save: Uint8Array, choice: "day" | "night" | "leave") {
  const c = ready(p, save),
    g = c.game as typeof c.game & {
      GetNPCManager_0203cf4c(): number;
      FindNPCById_0203df78(manager: number, id: number): number;
      GetNPCPosition_020406f8(out: number, npc: number): void;
      trace: WebAssembly.Global;
      observer: WebAssembly.Table;
    };
  const seconds = () => Number(((c.view.getBigUint64(g.gHost.value, true) >> 6n) << 6n) / 0x1ff6210n);
  let key = 0,
    queued = false,
    root = 0,
    rate = -1,
    phase = 0,
    tick = 0;
  const lines: number[] = [],
    numbers: number[] = [],
    cues: number[] = [],
    changes: number[] = [];
  const pauses: { remaining: number; ticks: number }[] = [];
  observe(g.observer, (i, a, b, n, k) => {
    const name = source.names[i];
    if (!queued && k === -3 && name?.startsWith("FindTalkTargetNPC_")) key = c.view.getUint16(b, true);
    if (k !== -2) return;
    if (name?.startsWith("QueueFacilityTask_")) queued = true;
    if (name?.startsWith("UpdateInn_")) root = a;
    if (!root) return;
    if (name?.startsWith("SetInnPricePerGuest_")) rate = b;
    if (name?.includes("StringList9GetStringEi") && a === root + 0x64 && b >= 1000 && b < 10000)
      lines.push(b);
    if (name?.startsWith("SetMessageNumber_")) numbers.push(n);
    if (name?.startsWith("PlayJingle_")) cues.push(b);
    if (name?.startsWith("UpdateInnJingleWait_")) {
      const remaining = c.view.getInt32(a + 0x3e8, true);
      if (remaining) pauses.push({ remaining, ticks: b });
    }
  });
  g.trace.value = 1;
  // Finish the approach, including the last walking input. Neither side
  // has started the inn task when we take this transaction snapshot.
  for (; tick < controls.length && !queued; tick++) c.frame({ buttons: controls[tick] ?? 0 });
  assert(queued && !root);
  const before = p.writeQuickSave(c.memory);
  assert(before);
  const start = seconds(),
    h = Hero.read(before.subarray(slotSize));
  const npc = 8,
    target = g.FindNPCById_0203df78(g.GetNPCManager_0203cf4c(), npc);
  assert(target);
  g.GetNPCPosition_020406f8(0x810000, target);
  const pos = (i: number) => c.view.getInt32(0x810000 + 4 * i, true);
  story.field = {
    message: key,
    npcPosition: [pos(0), pos(1), pos(2)],
    timeOfDay: c.view.getInt32(state + 0x3dc, true),
  };
  const { scene } = act(h, story, { type: "field" }, { type: "talk", npc }, now);
  assert(scene.type === "service" && scene.name === "inn" && scene.counter);
  assert(scene.args[0] !== undefined);
  const { pricePerGuest: price } = readInn(p.rom, scene.args[0]);
  const plan = bookRoom(h, cycle, price, choice);
  let gold = h.gold;
  for (; tick < controls.length; tick++) {
    let buttons = controls[tick] ?? 0;
    if (choice === "night" && tick >= 420 && tick < 424) buttons = BUTTONS.down;
    if (choice === "leave" && tick >= 500 && tick < 504) buttons = BUTTONS.b;
    c.frame({ buttons });
    const held = c.view.getUint32(party + 0xf6c, true);
    if (held !== gold) {
      changes.push(held);
      gold = held;
      phase = pauses.reduce((sum, x) => sum + x.ticks, 0);
    }
    if (root && g.party_ready(0)) break;
  }
  g.trace.value = 0;
  assert(tick < controls.length);
  assert.equal(rate, price);
  const greeting = plan.greeting;
  assert.deepEqual(numbers.slice(0, 3), [greeting.guests, greeting.price, h.gold]);
  if (plan.kind === "sleep") {
    assert.deepEqual(cues, [plan.cue]);
    assert.equal(phase, plan.ticks);
    assert.throws(() => wake(h, cycle, plan));
    let stay = plan;
    for (const pause of pauses) {
      assert.equal(stay.ticks, pause.remaining);
      advanceStay(stay, pause.ticks);
      stay = structuredClone(stay);
      waits++;
    }
    const result = wake(h, cycle, stay);
    assert.equal(result.events[0]?.kind, "paid");
    assert.throws(() => wake(h, cycle, structuredClone(stay)), /already settled/);
    assert.deepEqual(lines, [greeting.key, plan.key, result.key]);
    assert.deepEqual(changes, [h.gold]);
    assert.deepEqual(numbers, [greeting.guests, greeting.price, gold + greeting.price, h.gold]);
  } else {
    assert.deepEqual(lines, [greeting.key, plan.key]);
    assert.deepEqual(changes, []);
    assert.deepEqual(cues, []);
  }
  assert.equal(act(h, story, scene, { type: "return", service: "inn" }, now).scene.type, "field");
  addPlayTime(h, seconds() - start);
  const expected = before.slice();
  expected.set(h.seal(), slotSize);
  const actual = c.portable(null);
  assert(actual);
  assert.equal(Buffer.compare(actual, expected), 0);
  visits++;
  ticks += tick + 1;
  return expected;
}
const saved = visit(input, "day");
const cold = ready(p, saved);
assert.equal(cold.view.getUint32(party + 0xf6c, true), Hero.read(saved.subarray(slotSize)).gold);
visit(input, "night");
visit(input, "leave");
const poor = Uint8Array.from(input),
  h = Hero.read(poor.subarray(slotSize));
h.gold = 0;
poor.set(h.seal(), slotSize);
visit(poor, "day");
console.log({ visits, ticks, waits });
