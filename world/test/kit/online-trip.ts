import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { SHOP, shopDay } from "../../../server/src/shop.ts";
import { addPlayTime } from "../../src/clock.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { readItems } from "../../src/items.ts";
import { buyOnline, onlineMenu, onlineStock, restock } from "../../src/shop.ts";
import { readHeroRules } from "../../src/stats.ts";
import { act } from "../../src/story.ts";
import { observe } from "./instrument.ts";
import { menuTrace } from "./menu-script.ts";
import { counterStory, party, probe, ready } from "./reference.ts";

const directory = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
const source = probe(
  /QueueDQVC|^func_ov017_021ba810|^AppendText_02042058|^StartScriptEntry_|^ResumeScript_|^CallScriptNative_|^QueueMenuScriptEntry_|^OpenDQVCScreen_|^CloseDQVCScreen_/,
);
const p = source.p,
  items = readItems(p.rom, p.modules),
  rules = readHeroRules(p.rom, items);
const catalog = [...items.values()].filter((i) => i.category === 8 && i.id > 0);
const sales = Array.from({ length: 52 }, (_, i) =>
  catalog.slice(i, i + 6).map(({ id }): [number, number, number] => [id, 5, 10]),
);
p.sales = sales;
const friday = Date.UTC(2025, 0, 3, 8);
// This quick save faces the online merchant. Both visits begin with
// a normal talk input and end only after the farewell releases control.
const input = readFileSync(join(directory, "player-saves/four-gladiators.sav"));
const story = counterStory(p, "R01Q0");
const npc = 211;
const script = story.talk(npc);
function visit(save: Uint8Array, boot: number, previous?: ReturnType<typeof onlineMenu>) {
  const purchase = !previous;
  const c = ready(p, save, boot / 1000);
  const g = c.game as typeof c.game & {
    trace: WebAssembly.Global;
    observer: WebAssembly.Table;
  };
  const cycles = () => c.view.getBigUint64(g.gHost.value, true);
  // The host RTC counts cycles. The save writer reads the DS timer in
  // units of 64 cycles with its own divider, relative to the boot stamp.
  const seconds = () => Number(cycles() / 33513982n);
  const playSeconds = () => Number(((cycles() >> 6n) << 6n) / 0x1ff6210n);
  const now = () => boot + seconds() * 1000;
  // Let field placement and the first pass of gathering timers settle.
  for (let i = 0; i < 260; i++) c.frame({ buttons: 0 });
  const before = c.portable(null);
  assert(before);
  const h = Hero.read(before.subarray(slotSize));
  const calendar = { year: 2025, month: 1, day: 3, hour: purchase ? 7 : 8, minute: purchase ? 59 : 0 };
  const talk = act(h, story, { type: "field" }, { type: "talk", npc }, calendar);
  const scene = talk.scene;
  assert(scene.type === "service" && scene.name === "onlineShop" && scene.farewell);
  assert.deepEqual(talk.effects, [{ type: "resetDialogue", npc }, scene]);
  const start = playSeconds();
  const entries: number[] = [];
  let tick = 0,
    queued = 0,
    file = 0,
    farewell = -1,
    opened = 0,
    paid = 0,
    closed = 0;
  const trace = menuTrace(c, p.rom.file("data/menu/auction.stb"), true);
  observe(g.observer, (i, a, b, n, kind) => {
    if (kind === -2 || kind === -3) trace.step(source.names[i] ?? "", a, b, n, kind);
    if (kind !== -2) return;
    const name = source.names[i];
    if (name?.includes("QueueDQVC")) queued = tick;
    if (name?.startsWith("func_ov017_021ba810") && n === npc) {
      assert(queued);
      assert.equal(
        Buffer.compare(
          c.memory.subarray(a, a + b),
          new Uint8Array(script.buffer, script.byteOffset, script.byteLength),
        ),
        0,
      );
      file = a;
    }
    if (file && name?.startsWith("AppendText_02042058") && b >= file && b < file + script.byteLength)
      farewell = b - file;
    if (name?.startsWith("OpenDQVCScreen_")) {
      assert(queued && tick > queued && farewell >= 0);
      opened = now();
    }
    if (name?.startsWith("CloseDQVCScreen_")) closed = tick;
    if (name?.startsWith("QueueMenuScriptEntry_")) {
      entries.push(b);
      if (b === 0x2364) paid = now();
    }
  });
  g.trace.value = 1;
  for (tick = 1; tick <= 2400; tick++) {
    const cancel = purchase ? entries.includes(0x2384) : entries.includes(0x387);
    c.frame({ buttons: tick % 15 === 0 ? (cancel ? 2 : 1) : 0, day: shopDay(now()) });
    if (closed && g.party_ready(0)) break;
  }
  assert(closed && tick <= 2400);
  assert(opened);
  const events = restock(h, sales, opened, c.playerId);
  assert.equal(events.length, 1);
  const menu = onlineMenu(h, opened);
  const row = onlineStock(h)[0];
  assert(row);
  assert.equal(row.item, c.view.getInt16(SHOP + 4, true));
  const action = { item: row.item, count: 1, recipient: "bag" } as const;
  if (purchase) {
    assert(opened < friday && paid >= friday);
    const result = buyOnline(h, rules, structuredClone(menu), action);
    const change = result[0];
    assert(change?.kind === "stock");
    assert.deepEqual(result, [
      { kind: "stock", item: row.item, remaining: c.view.getUint8(SHOP + 8) & 127, message: change.message },
      { kind: "paid", gold: c.view.getUint32(party + 0xf6c, true) },
      { kind: "received", ...action },
    ]);
    assert.deepEqual(entries, [
      2,
      0x2486 + menu.members.length,
      0x387,
      0x5e,
      0x236a,
      change.message,
      0x2384,
      0x38d,
      0x384,
    ]);
  } else {
    assert(opened >= friday);
    assert.deepEqual(entries, [2, 0x2486 + menu.members.length, 0x387, 0x384]);
    assert.deepEqual(buyOnline(h, rules, previous, action), [{ kind: "refused", reason: "closed" }]);
  }
  const returned = act(
    h,
    story,
    structuredClone(scene),
    { type: "return", service: "onlineShop" },
    { ...calendar, hour: 8, minute: 0 },
  );
  assert.deepEqual(returned.effects, [{ type: "message", npc, key: 130, offset: farewell }]);
  assert(returned.scene.type === "dialogue");
  const done = act(
    h,
    story,
    returned.scene,
    { type: "reply", choice: "continue" },
    { ...calendar, hour: 8, minute: 0 },
  );
  assert.equal(done.scene.type, "field");
  addPlayTime(h, playSeconds() - start);
  const expected = before.slice();
  expected.set(h.seal(), slotSize);
  const actual = c.portable(null);
  assert(actual);
  const diff = actual.findIndex((byte, i) => expected[i] !== byte && i > slotSize + 135);
  assert.equal(Buffer.compare(actual, expected), 0, `card differs at ${(diff - slotSize).toString(16)}`);
  assert(trace.counts.commands > 0);
  return { card: expected, menu, tick, entries, counts: trace.counts };
}
const first = visit(input, friday - 29000);
const second = visit(first.card, friday + 1000, first.menu);
assert(second.menu.until > first.menu.until);
console.log({
  visits: 2,
  commands: first.counts.commands + second.counts.commands,
  waits: first.counts.waits + second.counts.waits,
  ticks: first.tick + second.tick,
  entries: first.entries.length + second.entries.length,
});
