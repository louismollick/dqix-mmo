import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { BUTTONS } from "../../../server/src/console.ts";
import { addPlayTime } from "../../src/clock.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { teller } from "../../src/services.ts";
import { act } from "../../src/story.ts";
import { observe } from "./instrument.ts";
import { counterStory, party, probe, ready, state } from "./reference.ts";

const directory = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
const source = probe(
  /^UpdateBankGreeting_|^RunBankMenu_|^RunBankAmountEntry_|^SetMessageNumber_|^SetMessageString_|StringList9GetStringEi|^func_ov003_02169938/,
);
const story = counterStory(source.p, "R01Q0");
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
const input = readFileSync(join(directory, "player-saves/four-gladiators.sav"));
const npc = 212;
const script = story.talk(npc);
let visits = 0,
  ticks = 0,
  transfers = 0,
  refusals = 0;

function visit(card: Uint8Array, choice: "deposit" | "withdraw" | "leave" | "cancel", thousands = 1) {
  const c = ready(source.p, card);
  const g = c.game as typeof c.game & {
    _ZN9GameState14GetProtagonistEv(state: number): number;
    func_0206f550(tags: number, src: number, dest: number): number;
    QueueFacilityTask_0206f6cc(tags: number, index: number): number;
    trace: WebAssembly.Global;
    observer: WebAssembly.Table;
  };
  for (let i = 0; i < 260; i++) c.frame({ buttons: 0 });
  const before = c.portable(null);
  assert(before);
  const h = Hero.read(before.subarray(slotSize));
  // Send the bank dialogue key directly. The field encounter that chooses
  // this speaker is separate from the native counter task.
  story.rows = [
    {
      row: 1,
      map: h.map,
      min: 0,
      max: 999999,
      kind: 0,
      conditions: [],
      actions: [{ code: 118, value: npc, extra: [80 << 16] }],
    },
  ];
  const { scene } = act(h, story, { type: "field" }, { type: "talk", npc }, now);
  assert(scene.type === "service" && scene.name === "bank" && scene.counter);
  const tags = 0x810000,
    file = 0x820000;
  c.memory.set(new Uint8Array(script.buffer, script.byteOffset, script.byteLength), file);
  assert.equal(g.func_0206f550(tags, file + scene.counter.offset, 0x830000), 1);
  assert.equal(c.memory[tags], scene.counter.tags[0]?.tag);
  const seconds = () => Number(((c.view.getBigUint64(g.gHost.value, true) >> 6n) << 6n) / 0x1ff6210n);
  const start = seconds();
  const labels = new Set<number>();
  const protagonist = c.view.getUint32(g._ZN9GameState14GetProtagonistEv(state) + 0x134, true);
  assert(protagonist);
  type Cue = ["message" | "gold", number] | ["parameter", number | "hero"];
  const cues: Cue[] = [];
  let root = 0,
    menu = false,
    amount = false,
    entered = 0,
    maximum = 0,
    tick = 0;
  observe(g.observer, (i, a, b, n, k) => {
    if (k !== -2) return;
    const name = source.names[i];
    if (name?.startsWith("UpdateBankGreeting_")) root = a;
    if (!root) return;
    if (name?.startsWith("RunBankMenu_")) menu = true;
    if (name?.startsWith("RunBankAmountEntry_")) {
      amount = true;
      maximum = c.view.getUint32(a + 0x4f8, true);
    }
    if (name?.includes("StringList9GetStringEi") && a === root + 0x64) {
      // The same table provides the three menu labels, cursor icons and
      // number formatting. Record labels once, and compare every line.
      if (b < 3) labels.add(b);
      else if (b >= 1000) cues.push(["message", b]);
      else assert(b >= 100 && b <= 102);
    }
    if (name?.startsWith("SetMessageNumber_")) cues.push(["parameter", n]);
    if (name?.startsWith("SetMessageString_")) {
      assert.equal(n, protagonist);
      cues.push(["parameter", "hero"]);
    }
    if (name?.startsWith("func_ov003_02169938")) cues.push(["gold", b]);
  });
  g.trace.value = 1;
  assert.equal(g.QueueFacilityTask_0206f6cc(tags, 0), 0);
  for (tick = 1; tick <= 2200; tick++) {
    let buttons: number = 0;
    if (tick % 15 === 0) {
      buttons = BUTTONS.a;
      if (menu && c.memory[root + 0x4ec] === 2) {
        if (choice === "withdraw" && c.memory[root + 0x4ed] !== 1) buttons = BUTTONS.down;
        if (choice === "leave") buttons = BUTTONS.b;
      }
      if (amount && entered < thousands) {
        if (entered && tick % 60 !== 0) buttons = 0;
        else {
          buttons = choice === "cancel" ? BUTTONS.b : BUTTONS.up;
          entered++;
        }
      }
    }
    c.frame({ buttons });
    if (menu && g.party_ready(0)) break;
  }
  g.trace.value = 0;
  assert(tick <= 2200);
  const events = teller(h, { kind: "greet" });
  if (choice === "leave") events.push(...teller(h, { kind: "leave" }));
  else {
    const transfer = choice === "cancel" ? "deposit" : choice;
    const request = teller(h, { kind: "choose", transfer });
    events.push(...request);
    const last = request.at(-1);
    if (last?.kind === "amount") {
      assert.equal(maximum, last.maximum);
      events.push(
        ...teller(h, choice === "cancel" ? { kind: "cancel" } : { kind: transfer, amount: 1000 * thousands }),
      );
    } else assert(!entered);
  }
  assert.equal(events.at(-1)?.kind, "close");
  const expectedCues: Cue[] = [];
  for (const event of events) {
    if (event.kind === "message") {
      // The greeting appends the salutation before setting the name.
      // All other lines receive their parameters before the lookup.
      if (event.key === 1000) expectedCues.push(["message", event.key]);
      if (event.value !== undefined) expectedCues.push(["parameter", event.value]);
      if (event.key !== 1000) expectedCues.push(["message", event.key]);
    }
    if (event.kind === "menu") assert.deepEqual([...labels], [0, 1, 2]);
    if (event.kind === "purse") expectedCues.push(["parameter", event.gold]);
    if (event.kind === "refused") refusals++;
    if (event.kind === "deposit" || event.kind === "withdraw") {
      expectedCues.push(["gold", event.kind === "deposit" ? -event.amount : event.amount]);
      transfers++;
    }
  }
  assert.deepEqual(cues, expectedCues);
  assert.equal(c.view.getUint32(party + 0xf6c, true), h.gold);
  assert.equal(c.view.getUint32(party + 0xf68, true), h.bank);
  assert.equal(
    act(h, story, structuredClone(scene), { type: "return", service: "bank" }, now).scene.type,
    "field",
  );
  addPlayTime(h, seconds() - start);
  const expected = before.slice();
  expected.set(h.seal(), slotSize);
  const actual = c.portable(null);
  assert(actual);
  assert.equal(Buffer.compare(actual, expected), 0);
  visits++;
  ticks += tick;
  return expected;
}
function funds(gold: number, balance: number) {
  const card = Uint8Array.from(input);
  const h = Hero.read(card.subarray(slotSize));
  h.gold = gold;
  h.bank = balance;
  card.set(h.seal(), slotSize);
  return card;
}
const deposit = visit(funds(12762, 5000), "deposit");
const withdrawal = visit(deposit, "withdraw");
visit(withdrawal, "leave");
visit(withdrawal, "cancel");
visit(funds(300, 0), "deposit");
visit(funds(2000, 999999000), "deposit");
visit(funds(2500, 0), "withdraw");
visit(funds(9999000, 2000), "withdraw");
visit(funds(5000, 1000), "withdraw");
visit(funds(5000, 999998000), "deposit", 2);
assert.equal(transfers, 3);
assert.equal(refusals, 5);
console.log({ visits, ticks, transfers, refusals });
