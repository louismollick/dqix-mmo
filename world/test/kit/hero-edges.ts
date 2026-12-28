import assert from "node:assert/strict";
import { Hero } from "../../src/hero.ts";
import { inventory } from "../../src/inventory.ts";
import { itemCount } from "../../src/items.ts";
import { register } from "../../src/party.ts";
import { readHeroRules } from "../../src/stats.ts";
import { assignTrick, readTricks } from "../../src/tricks.ts";
import { field } from "./items.ts";

const { h, items, p } = field();
const rules = readHeroRules(p.rom, items);
const order = readTricks(p.rom, p.modules),
  trick = order[0];
assert(trick !== undefined);
assert.deepEqual(assignTrick(h, order, h.tricks.length, trick), { kind: "refused", reason: "trick" });

for (const guest of [true, false]) {
  const hero = Hero.read(h.seal());
  const before = hero.standbyCount;
  const id = register(hero, hero.party(0), guest);
  assert(id >= 0);
  assert.equal(hero.standby(before).record[0], id | (guest ? 128 : 0));
}

const ordinary = [...items.values()].filter((i) => i.category === 8 && !itemCount(h, i));
const piece = ordinary.find((i) => !(i.flags & (1 << 20)));
assert(piece);
const locked = ordinary.find((i) => i.flags & (1 << 20));
assert(locked);
const held = h.held(0);
held.fill(-1);
held.set([piece.id, locked.id, piece.id]);
const organise = () => inventory(h, rules, { kind: "organise", member: 0 });
const ids = h.bag.ids.slice();
h.bag.ids.fill(locked.id);
const full = h.seal();
assert.deepEqual(organise(), [{ kind: "refused", reason: "full" }]);
assert.equal(Buffer.compare(h.seal(), full), 0);
h.bag.ids.set(ids);
assert.equal(organise().length, 2);
assert.equal(itemCount(h, piece), 2);
assert.deepEqual([...held], [locked.id, -1, -1, -1, -1, -1, -1, -1]);
console.log({ seats: 2, protectedInCatalogue: items.has(locked.id) });
