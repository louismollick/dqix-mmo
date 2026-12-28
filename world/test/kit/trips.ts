import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { advanceMenu } from "../../../server/src/menu.ts";
import { readFacilities } from "../../src/facilities.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { buy, readShops, sell } from "../../src/shop.ts";
import { act, type StoryData, triggers } from "../../src/story.ts";
import { party, play, program, ready, restore } from "./reference.ts";

const directory = process.env.DQIX_CARTRIDGE;
if (!directory) throw Error("Set DQIX_CARTRIDGE");
const path = join(directory, "field/shop");
const controls = readFileSync(join(path, "controls"), "utf8")
  .trim()
  .split("\n")
  .map((line) => ({ buttons: Number(line.split(" ")[0]) & 4095 }));
const p = program(),
  shops = readShops(p.rom);
// This route ends at a merchant in the second chapter. Let the original
// trigger and conversation select the shop again after every cold reload.
const dir = process.env.DQIX_STORY_TRIAL;
assert(dir);
const talk = namedArchive(p.rom.file("data/scenario/M01B0.gp2"));
const trigger = unfold(p.rom.file("data/scenario/triggerM01.bin"))[0]?.()[0];
assert(trigger);
const story: StoryData = {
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
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
let steps = 0;
function visit(save: Uint8Array, first: boolean) {
  const entering = Hero.read(save.subarray(slotSize));
  const result = act(entering, story, { type: "field" }, { type: "talk", npc: 19 }, now);
  const scene = result.scene;
  assert(scene.type === "service" && scene.name === "shop" && scene.counter);
  assert.deepEqual(result.effects, [scene]);
  assert.equal(Buffer.compare(entering.seal(), save.subarray(slotSize)), 0);
  const c = ready(p, save);
  play(c, first ? controls : controls.slice(160), () => !!c.game.shop_root());
  const root = c.game.shop_root();
  assert(root);
  const id = scene.args[0];
  assert(id !== undefined);
  assert.equal(id, c.view.getUint16(root + 0x1034, true));
  const shop = shops.get(id);
  assert(shop);
  const card = () => {
    const copy = restore(p, c.state());
    const g = copy.game as typeof copy.game & { _Z17LockResourceMutexv(): void };
    g._Z17LockResourceMutexv();
    assert.equal(g.write_portable(), 1);
    return copy.save.slice();
  };
  const expected = card(),
    h = Hero.read(expected.subarray(slotSize));
  const offer = Array.from(shop.stock.values()).find(
    (row) => row.item.category === 8 && row.price > 0 && row.price * 2 <= h.gold,
  );
  assert(offer);
  const item = offer.item.id,
    member = h.order[0];
  assert(member !== undefined);
  function compare() {
    expected.set(h.seal(), slotSize);
    assert.equal(Buffer.compare(card(), expected), 0);
    steps++;
  }
  const index = h.held(0).findIndex((id) => id < 0);
  assert(index >= 0);
  for (const recipient of ["bag", member] as const) {
    const action = { kind: "buy", item, count: 1, recipient, equip: [] } as const;
    const events = buy(h, shop, action);
    advanceMenu(c, { ...action, equip: [] });
    assert.equal(c.menuResult, null);
    assert.deepEqual(events, [
      { kind: "paid", gold: c.view.getUint32(party + 0xf6c, true) },
      { kind: "received", item, count: 1, recipient },
    ]);
    compare();
  }
  for (const from of [
    { member, index, item },
    { member: "bag", item },
  ] as const) {
    const action = { kind: "sell", from, count: 1 } as const;
    const events = sell(h, shop, action);
    advanceMenu(c, action);
    assert.equal(c.menuResult, null);
    assert.deepEqual(events, [
      { kind: "credited", gold: c.view.getUint32(party + 0xf6c, true) },
      { kind: "lost", item, count: 1, recipient: from.member },
    ]);
    compare();
  }
  const rejected = { kind: "sell", from: { member, index, item }, count: 1 } as const;
  advanceMenu(c, rejected);
  assert(c.menuResult);
  assert.deepEqual(sell(h, shop, rejected), [{ kind: "refused", reason: c.menuResult }]);
  compare();
  const closed = act(h, story, structuredClone(scene), { type: "return", service: "shop" }, now);
  assert.equal(closed.scene.type, "field");
  assert.equal(Buffer.compare(h.seal(), expected.subarray(slotSize)), 0);
  return expected;
}
export function trips() {
  let save: Uint8Array = readFileSync(join(path, "input.sav"));
  for (let i = 0; i < 3; i++) save = visit(save, i === 0);
  const cold = ready(p, save);
  assert.equal(cold.view.getUint32(party + 0xf6c, true), Hero.read(save.subarray(slotSize)).gold);
  console.log({ visits: 3, steps });
  return save;
}
if (import.meta.main) trips();
