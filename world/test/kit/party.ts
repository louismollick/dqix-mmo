import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Hero, slotSize } from "../../src/hero.ts";
import { partyAction, releaseVisit, reserveVisit } from "../../src/party.ts";
import { readHeroRules } from "../../src/stats.ts";
import { member, party, program, ready, state } from "./reference.ts";

const cartridge = process.env.DQIX_CARTRIDGE;
if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
const p = program(),
  rules = readHeroRules(p.rom);
const c = ready(p, readFileSync(join(cartridge, "field/inn/input.sav")));
for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
const g = c.game as typeof c.game & {
  UpdateCallUpPattyMember_ov003_021669f0(menu: number): number;
  SetOwnPartyOrder_02011468(state: number, count: number, ids: number): void;
  func_ov003_02166f40(menu: number): void;
  func_ov003_021668fc(menu: number): void;
  GetPattyMemberLimit_ov003_02160c58(menu: number, max: number, free: number): void;
};
const menu = 0x810000;
const card = () => {
  const save = p.writeQuickSave(c.memory);
  assert(save);
  return save;
};
const start = card();
let h = Hero.read(start.subarray(slotSize));
let steps = 0;
function check(name: string) {
  const expected = start.slice(),
    after = card();
  expected.set(h.seal(), slotSize);
  if (Buffer.compare(expected, after)) {
    const diff = [];
    for (let i = 0; i < after.length; i++)
      if (expected[i] !== after[i] && diff.length < 25)
        diff.push([(i - slotSize).toString(16), expected[i], after[i]]);
    throw Error(
      JSON.stringify({
        name,
        diff,
        order: [...h.order],
        original: Array.from(Hero.read(after.subarray(slotSize)).order),
      }),
    );
  }
  steps++;
}
assert.equal(h.order.length, 4);
const order = Array.from(h.order);
for (const a of order)
  for (const b of order)
    for (const d of order) {
      const first = [a, b, d];
      if (new Set(first).size < 3) continue;
      const ids = [...first, ...order.filter((x) => !first.includes(x))];
      const result = partyAction(h, rules, { kind: "order", ids });
      assert.equal(result[0]?.kind, "ordered");
      c.memory.set(ids, menu);
      g.SetOwnPartyOrder_02011468(state, 4, menu);
      check("order");
    }
partyAction(h, rules, { kind: "order", ids: order });
c.memory.set(order, menu);
g.SetOwnPartyOrder_02011468(state, 4, menu);
check("restore");
const seats = reserveVisit(h);
assert.equal(seats.length, 3);
assert.deepEqual(Array.from(h.order), [0]);
releaseVisit(h, JSON.parse(JSON.stringify(seats)));
check("visit");
for (const memberId of [1, 2, 3]) {
  const at = member(c, memberId);
  const item = Array.from(rules.items.values()).find((i) => i.category === 8);
  assert(item);
  c.view.setInt16(at + 0x454, item.id, true);
  h.held(h.order.indexOf(memberId))[0] = item.id;
  g.GetPattyMemberLimit_ov003_02160c58(menu, menu + 2, menu + 4);
  assert.equal(8 + h.extraStandbySlots, c.view.getUint16(menu + 2, true));
  assert.equal(h.standbyCount, c.memory[party + 0x2c8c]);
  const events = partyAction(h, rules, { kind: "standBy", member: memberId });
  const event = events.at(-1);
  assert(event?.kind === "waiting");
  c.view.setUint16(menu + 0x482, memberId, true);
  g.func_ov003_02166f40(menu);
  check("standby");
  const ov = p.modules.find((m) => m.name === "ov003");
  assert(ov);
  c.memory.set(ov.bytes, ov.base);
  c.view.setUint16(menu + 0x480, event.standby, true);
  // Let the reference choose a free seat, then skip the brightness tween.
  const snapshot = c.state();
  const waiting = h.seal();
  c.memory[menu + 0x4bc] = 0;
  assert.equal(g.UpdateCallUpPattyMember_ov003_021669f0(menu), 0);
  const seat = c.view.getInt8(menu + 0x4a2);
  c.restore(snapshot);
  c.memory[menu + 0x4a2] = seat;
  c.memory[menu + 0x4bc] = 1;
  let frames = 0;
  while (!g.UpdateCallUpPattyMember_ov003_021669f0(menu) && frames++ < 100) c.frame({ buttons: 0 });
  assert(frames < 100);
  // Let an independent idle control supply the concurrent field timers.
  // Never read from the outcome of joining to construct the expected save.
  const called = c.state();
  c.restore(snapshot);
  for (let i = 0; i < frames; i++) c.frame({ buttons: 0 });
  const idle = card();
  for (let i = 136; i < slotSize; i++)
    if (waiting[i] !== idle[slotSize + i])
      assert(i >= 0x3400 && i < 0x35d8, `Unexpected change while idle ${i.toString(16)}`);
  h = Hero.read(idle.subarray(slotSize));
  c.restore(called);
  assert.deepEqual(partyAction(h, rules, { kind: "call", standby: event.standby }), [
    { kind: "called", member: seat, standby: event.standby },
  ]);
  check("call");
  c.restore(snapshot);
  h = Hero.read(waiting);
  g.func_ov003_021668fc(menu);
  assert.equal(partyAction(h, rules, { kind: "dismiss", standby: event.standby }).at(-1)?.kind, "dismissed");
  check("dismiss");
}
console.log({ steps });
