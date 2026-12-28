import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { Console, Program } from "../../../server/src/console.ts";
import { advanceMenu } from "../../../server/src/menu.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { type Buy, buy, type PurchaseEvent, readShop } from "../../src/shop.ts";
import { account, compare } from "./compare.ts";
import {
  flags,
  member,
  party,
  play,
  probe,
  program,
  ready,
  record,
  restore,
  state,
  type Trace,
} from "./reference.ts";

// A shop is outside the server's automatic quick-save boundary. Its overlay
// can require ROM reads. Let the original writer use a disposable full console.
function card(p: Program, c: Console) {
  const copy = restore(p, c.state());
  const game = copy.game as typeof copy.game & { _Z17LockResourceMutexv(): void };
  game._Z17LockResourceMutexv();
  assert.equal(game.write_portable(), 1);
  return copy.save.slice();
}

function project(before: Hero, h: Hero, memory: Uint8Array) {
  const c = { view: new DataView(memory.buffer) };
  const change = (at: number, from: ArrayBufferView, to: ArrayBufferView) => {
    const a = new Uint8Array(from.buffer, from.byteOffset, from.byteLength);
    const b = new Uint8Array(to.buffer, to.byteOffset, to.byteLength);
    b.forEach((value, i) => {
      if (a[i] !== value) memory[at + i] = value;
    });
  };
  change(party + 12, before.bag.ids, h.bag.ids);
  change(party + 0x13c, before.bag.counts, h.bag.counts);
  change(party + 0xf6c, Uint32Array.of(before.gold), Uint32Array.of(h.gold));
  change(flags + 0x8c, before.flags.bytes, h.flags.bytes);
  change(state + 0x7504, before.records, h.records);
  for (const [i, id] of before.order.entries()) change(member(c, id) + 0x454, before.held(i), h.held(i));
}

function inputs(t: Trace, h: Hero, shop: number, entry: number, paid: boolean) {
  const c = { view: new DataView(t.before.buffer) };
  const obtained = (c.view.getUint32(entry + 12, true) >>> 12) & 2047;
  const ranges = [
    [party + 12, 0x1c8],
    [party + 0xf6c, 4],
    [party + 0xf78, 5],
    [shop + 0x1030, 6],
    [shop + 0x86c, 2],
    [entry + 8, 8],
    [entry + 24, 6],
    [state + 0x7554, 4],
    [flags + 0x8c + ((obtained + 0xc76) >> 3), 1],
    [flags + 0x8c + (0x1139 >> 3), 1],
    ...Array.from(h.order, (id) => [member(c, id) + 0x56b, 1] as const),
    ...Array.from(h.order, (id) => [member(c, id) + 0x454, 16] as const),
  ] as const;
  const drawing = (name: string | undefined) =>
    name?.startsWith("OpenShopGoldWindow") || name?.startsWith("SetMenuLayoutTextValue");
  return account(t.inputs, (a) => ranges.some(([at, size]) => a >= at && a < at + size), [
    {
      reason: "Active overlay, open menu and cursor checks precede this action",
      matches: (_, r) => r.caller === "shop_buy",
    },
    {
      reason: "Table search, bag pointers and price dispatch are replaced by typed ROM and slot views",
      matches: (a, r) =>
        /^(FindItemData_|BinarySearchItemTable_|GetItemDataId_|GetItemBuyPrice_|GetBagItemCount_)/.test(
          r.caller,
        ) &&
        (a < party + 12 || a >= party + 0x1d4),
    },
    {
      reason: "The active member IDs replace object and stat pointers",
      matches: (_, r) => /^(GetPartyMemberBaseByIndex_|func_02053c6c)/.test(r.caller),
    },
    ...(paid
      ? [
          {
            reason: "Gold window layout, font and tile lookups",
            matches: (_a: number, r: { context: string | undefined }) => !!drawing(r.context),
          },
          {
            reason: "Unchanged fields copied alongside the collection counter",
            matches: (a: number) => a >= state + 0x7540 && a < state + 0x75f0,
          },
          {
            reason: "Temporary item-name and recipient pointers for display",
            matches: (_a: number, r: { caller: string }) =>
              /^(AddItemToBagThenHeldItems_|AddItemToPartyMember_|_ZN9GameState14GetProtagonist)/.test(
                r.caller,
              ),
          },
        ]
      : []),
  ]);
}

// Read the payment and delivery facts independently of the TypeScript action.
function effects(c: Console, t: Trace, root: number): PurchaseEvent[] {
  const result: PurchaseEvent[] = [];
  for (const { name, args } of t.events) {
    const [a, b, d] = args;
    if (name.startsWith("SetMessageNumber") && b === 0 && d !== undefined)
      result.push({ kind: "paid", gold: d });
    if (name.startsWith("AddItemToBag_") && a === party && b !== undefined && d)
      result.push({ kind: "received", item: b, count: d, recipient: "bag" });
    if (name === "AddItemToPartyMember_0207ccf0" && b !== undefined && d)
      result.push({ kind: "received", item: b, count: d, recipient: c.view.getUint8(root + 0x1043) });
  }
  return result;
}

const cartridge = process.env.DQIX_CARTRIDGE;
if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
const dir = join(cartridge, "field/shop");
const plain = program();
const source = probe(
  /OpenShopGoldWindow|SetMenuLayoutTextValue|AddItemToPartyMember_0207ccf0$|SetFlag_|AddItemToBag_|SetMessageNumber/,
);
const { p } = source;
const save = readFileSync(join(dir, "input.sav"));
const c = ready(p, save);
const controls = readFileSync(join(dir, "controls"), "utf8")
  .trim()
  .split("\n")
  .map((line) => ({ buttons: Number(line.split(" ")[0]) & 4095 }));
const ticks = play(c, controls, () => !!c.game.shop_root());
const root = c.game.shop_root();
assert(root, "Did not open shop");
const shop = readShop(p.rom, c.view.getUint16(root + 0x1034, true));
const stock = new Map<number, number>();
for (let i = 0; i < c.view.getUint8(root + 0x835); i++) {
  const item = c.view.getUint16(root + 0x848 + 2 * i, true);
  const entry = c.game.shop_item(item);
  if ((c.view.getUint8(entry + 8) & 15) === 8) stock.set(item, c.game.shop_price(entry));
}
assert.deepEqual(
  Array.from(shop.stock, ([id, row]) => [id, row.price]),
  Array.from(stock),
);
const item = c.view.getUint16(root + 0x848, true);
const entry = c.game.shop_item(item),
  price = c.game.shop_price(entry);
const start = card(p, c);
const slot = start.subarray(slotSize);
const before = Hero.read(slot);
const checkpoint = c.state();
const server = ready(plain, save);
play(server, controls.slice(0, ticks));
const plainCheckpoint = server.state();
assert.equal(Buffer.compare(checkpoint, plainCheckpoint), 0, "controls replay without probes");
assert.equal(Buffer.compare(start, card(plain, server)), 0, "initial card");

// These choices are rejected by the server before entering shop_buy.
for (const action of [
  { item: -1, count: 1, recipient: "bag" },
  { item, count: 0, recipient: "bag" },
  { item, count: c.game.shop_capacity(entry) + 1, recipient: "bag" },
  { item, count: 1, recipient: -1 },
] as const) {
  server.restore(plainCheckpoint);
  advanceMenu(server, { kind: "buy", ...action, equip: [] });
  assert(server.menuResult);
  const hero = Hero.read(slot);
  assert.deepEqual(buy(hero, shop, action), [{ kind: "refused", reason: server.menuResult }]);
  assert.equal(Buffer.compare(slot, hero.seal()), 0);
  assert.equal(Buffer.compare(start, card(plain, server)), 0);
}

const refusal = Math.floor(before.gold / price) + 1;
assert(refusal <= c.game.shop_capacity(entry));
const recipient = before.order[0];
assert(recipient !== undefined);
const cases: Buy[] = [
  { item, count: 1, recipient: "bag" },
  { item, count: refusal, recipient: "bag" },
  { item, count: 2, recipient },
];
for (const action of cases) {
  c.restore(checkpoint);
  const hero = Hero.read(slot);
  const events = buy(hero, shop, action);
  const t = record(source, c, () =>
    c.game.shop_buy(action.item, action.count, action.recipient === "bag" ? -1 : action.recipient, 0),
  );
  server.restore(plainCheckpoint);
  advanceMenu(server, { kind: "buy", ...action, equip: [] });
  const paid = server.menuResult === null;
  assert.equal(paid, action.count !== refusal);
  assert.equal(t.result, +paid);
  assert.deepEqual(t.draws, []);
  const observed = effects(c, t, root);
  if (!paid) assert.deepEqual(observed, []);
  assert.deepEqual(events, paid ? observed : [{ kind: "refused", reason: server.menuResult }]);
  const reads = inputs(t, before, root, entry, paid);
  const sp = c.game.__stack_pointer.value;
  const memory = compare(t, c.memory, (m) => project(before, hero, m), [
    {
      reason: "Menu retains the last selected item, quantity and recipient",
      matches: (a, r) =>
        r.caller === "shop_buy" && ((a >= root + 0x103a && a < root + 0x103d) || a === root + 0x1043),
    },
    ...(paid
      ? [
          { reason: "Released call stack", matches: (a: number) => a >= sp - 4096 && a < sp },
          {
            reason: "Gold window redraw, amount checked as an event",
            matches: (a: number, r: { context: string | undefined }) =>
              !!r.context &&
              /^(OpenShopGoldWindow|SetMessageNumber|SetMenuLayoutTextValue)/.test(r.context) &&
              (a < state || a >= 0x2115200),
          },
        ]
      : []),
  ]);
  const expected = start.slice();
  expected.set(hero.seal(), slotSize);
  const actual = card(plain, server);
  assert.equal(Buffer.compare(card(p, c), actual), 0, "instrumented call vs server action");
  assert.equal(Buffer.compare(actual, expected), 0, "complete card");
  console.log({
    ticks,
    paid,
    toBag: action.recipient === "bag",
    inputs: t.inputs.size,
    writes: t.writes.size,
    reads,
    memory,
    coverage: t.coverage,
  });
  if (paid && action.recipient === "bag") {
    const cold = ready(p, expected);
    const original = ready(plain, actual);
    assert.equal(Buffer.compare(cold.state(), original.state()), 0, "cold reload");
    assert.equal(cold.view.getUint32(party + 0xf6c, true), hero.gold);
    assert.equal(
      cold.view.getUint8(party + 0x13c + hero.bag.ids.indexOf(item)),
      hero.bag.counts[hero.bag.ids.indexOf(item)],
    );
    console.log("cold reload matched");
  }
}
