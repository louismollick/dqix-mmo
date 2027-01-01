import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { slots } from "@dqix/wire/menu";
import { alchemy, learnRecipe, type Pot, readRecipes } from "../src/alchemy.ts";
import { day, readDay } from "../src/clock.ts";
import { Hero } from "../src/hero.ts";
import { inventory } from "../src/inventory.ts";
import { addStack, itemCount, readItems } from "../src/items.ts";
import { required } from "../src/records.ts";
import { exportCard, importCard } from "../src/save.ts";
import { advanceStay, bookRoom, church, readInn, teller, wake } from "../src/services.ts";
import { buy, readShops, wearChoice } from "../src/shop.ts";
import { derivedStats, readHeroRules, type Stats } from "../src/stats.ts";
import { abbeyOffer, readAbbey, revocationUnlocked } from "../src/vocations.ts";
import { atCounter, program } from "./kit/reference.ts";
import { deep, restore } from "./restore.ts";

const save = process.env.DQIX_BASE_SAVE;
if (!save || !process.env.DQIX_ROM) test.skip("service restore recordings", () => {});
else {
  const card = readFileSync(save),
    { rom } = program(),
    items = readItems(rom),
    cycle = readDay(rom),
    rules = readHeroRules(rom, items);
  function fresh() {
    const { hero } = importCard(card);
    hero.gold = 54321;
    hero.bank = 13000;
    return hero;
  }
  test("inn tags select a rate table and reception has its own rate", () => {
    expect(readInn(rom, 0)).toEqual(readInn(rom, 1));
    expect(readInn(rom, "reception").pricePerGuest).toBe(3);
    const inns = Array.from(rom.paths.keys()).flatMap((path) => {
      const match = /str_in(\d+)\.gp2$/.exec(path);
      return match ? [readInn(rom, Number(match[1]) + 1)] : [];
    });
    expect(inns.some((i) => i.unattended)).toBeTrue();
    expect(inns.every((i) => Number.isSafeInteger(i.pricePerGuest) && i.pricePerGuest >= 0)).toBeTrue();
    expect(inns.some((i) => typeof i.variant === "number" && i.variant + 1 !== i.pricePerGuest)).toBeTrue();
  });
  test("the revocation option follows the abbey story unlock", () => {
    const h = fresh(),
      data = readAbbey(rom);
    for (const enabled of [false, true]) {
      h.flags.set(0x796, enabled);
      expect(revocationUnlocked(h)).toBe(enabled);
      expect(abbeyOffer(h, data, null).messages[0]).toBe(enabled ? 4 : 2);
      if (!enabled)
        expect(() => abbeyOffer(h, data, { kind: "revocate", member: 0 })).toThrow("Revocation locked");
    }
  });
  test("the teller, merchant and church settle each choice once across returns", () => {
    const live = fresh();
    live.party(0).status.set(1);
    let saved = Hero.read(live.seal());
    function action<T>(run: (hero: Hero) => T) {
      saved = Hero.read(saved.seal());
      const events = run(live);
      expect(run(saved)).toEqual(events);
      expect(saved.seal()).toEqual(live.seal());
      return events;
    }
    for (const choice of [
      { kind: "greet" },
      { kind: "choose", transfer: "deposit" },
      { kind: "deposit", amount: 3000 },
      { kind: "choose", transfer: "withdraw" },
      { kind: "cancel" },
      { kind: "withdraw", amount: 5000 },
      { kind: "withdraw", amount: 30000 },
      { kind: "leave" },
    ] as const)
      action((hero) => teller(hero, choice));
    expect(live.bank).toBe(11000);
    let paid = 0;
    for (const shop of readShops(rom, rules).values()) {
      for (const item of shop.stock.keys()) {
        const events = action((hero) => buy(hero, shop, { item, count: 1, recipient: "bag" }));
        if (events[0]?.kind === "paid") paid++;
        if (!deep && paid) break;
      }
      if (!deep && paid) break;
    }
    expect(paid).toBeGreaterThan(0);
    live.gold = saved.gold = 30303;
    action((hero) => church(hero, rules, { kind: "divination" }));
    const treatment = action((hero) => church(hero, rules, { kind: "purify", member: 0 }));
    expect(treatment.some((e) => e.kind === "cured")).toBeTrue();
    const events = action((hero) =>
      church(hero, rules, {
        kind: "church",
        map: hero.map,
        card,
        boundary: restore(atCounter(hero, "church")),
      }),
    );
    expect(events[0]?.kind).toBe("saved");
  });
  test("equipping a purchase saves the same stats as equipping it from the bag", () => {
    const h = fresh(),
      member = required(h.order[0]),
      m = h.party(0);
    const { shop, item, price } = required(
      [...readShops(rom, rules).values()]
        .flatMap((shop) => [...shop.stock.values()].map((row) => ({ ...row, shop })))
        .find(({ item, price }) => {
          if (!item.gear || !price || 2 * price > h.gold || wearChoice(h, items, item, member).refusal)
            return false;
          const previous = m.equipment[item.gear.slot];
          return previous !== undefined && previous > 0 && previous !== item.id && !itemCount(h, item);
        }),
    );
    const slot = required(slots[item.category]),
      at = required(item.gear).slot,
      previous = required(items.get(required(m.equipment[at]))),
      order = { item: item.id, count: 2, recipient: "bag" } as const;
    const before = h.seal();
    expect(buy(h, shop, { ...order, equip: [member, -1] })).toEqual([{ kind: "refused", reason: "member" }]);
    expect(h.seal()).toEqual(before);
    const manual = Hero.read(before);
    expect(buy(manual, shop, order)[0]?.kind).toBe("paid");
    expect(manual.party(0).equipment).toEqual(m.equipment);
    const keys = Object.keys(derivedStats(m, rules)) as (keyof Stats)[];
    const stats = (hero: Hero) => keys.map((key) => hero.party(0).stat(key));
    expect(stats(manual)).toEqual(stats(h));
    expect(inventory(manual, rules, { kind: "equip", member, slot, item: item.id })[0]?.kind).toBe(
      "equipped",
    );
    const balance = h.gold - 2 * price,
      returned = itemCount(h, previous) + 1;
    expect(buy(h, shop, { ...order, equip: [member, member] })).toEqual([
      { kind: "paid", gold: balance },
      { kind: "equipped", member, slot, item: item.id, previous: previous.id },
      { kind: "received", item: item.id, count: 1, recipient: "bag" },
    ]);
    const saved = Hero.read(h.seal());
    expect(saved.gold).toBe(balance);
    expect(itemCount(saved, previous)).toBe(returned);
    expect(itemCount(saved, item)).toBe(1);
    expect(saved.wardrobeCount).toBe(manual.wardrobeCount);
    expect(saved.party(0).equipment).toEqual(manual.party(0).equipment);
    expect(stats(saved)).toEqual(stats(manual));
    expect(stats(saved)).not.toEqual(stats(Hero.read(before)));
  });
  test("sleep timers survive each tick, payment and recovery cannot repeat", () => {
    for (const until of ["day", "night"] as const) {
      const h = fresh();
      day(h, cycle, { kind: "setTime", time: "day" });
      const stay = bookRoom(h, cycle, 7, until);
      if (stay.kind !== "sleep") throw Error("No booking");
      const other = Hero.read(h.seal());
      let saved = restore(stay);
      while (stay.ticks) {
        saved = restore(saved);
        expect(advanceStay(saved, 1)).toBe(advanceStay(stay, 1));
        expect(saved).toEqual(stay);
      }
      saved = restore(saved);
      expect(wake(other, cycle, saved)).toEqual(wake(h, cycle, stay));
      expect(other.seal()).toEqual(h.seal());
      expect(() => wake(other, cycle, restore(saved))).toThrow("already settled");
    }
  });
  test("a restored pot keeps its roll through confirmation, mixing, save and reveal", () => {
    const recipes = readRecipes(rom);
    const kinds = new Set<boolean>();
    for (const recipe of recipes.values()) {
      const variant = recipe.variant > 0;
      if (recipe.base > 0 || (!deep && kinds.has(variant))) continue;
      // The second draw after cancelling loses with 233 and wins with 709.
      for (const lo of variant && !kinds.has(variant) ? [233, 709] : [233]) {
        const h = fresh();
        for (const part of recipe.ingredients)
          expect(addStack(h, required(items.get(part.item)), part.count)).toBe(part.count);
        learnRecipe(h, recipe);
        const live: Pot = { random: { hi: 17, lo }, pending: null };
        let other = Hero.read(h.seal()),
          saved = restore(live);
        function act(action: Parameters<typeof alchemy>[4]) {
          other = Hero.read(other.seal());
          saved = restore(saved);
          const events = alchemy(h, items, recipes, live, action);
          expect(alchemy(other, items, recipes, saved, action)).toEqual(events);
          expect(saved).toEqual(live);
          expect(other.seal()).toEqual(h.seal());
          return events;
        }
        const start = { kind: "recipe", recipe: recipe.id, count: 1 } as const;
        act(start);
        if (variant) {
          expect(act({ kind: "cancel" })[0]?.kind).toBe("cancelled");
          act(start);
          const boundary = atCounter(h, "alchemy");
          const result = act({ kind: "confirm", card, boundary });
          if (!kinds.has(variant))
            expect(result[0]).toMatchObject({
              kind: "made",
              recipe: lo === 709 ? recipe.variant : recipe.id,
            });
          const expected = exportCard(card, h, boundary, { kind: "alchemy" });
          if (expected.kind !== "saved") throw Error("Cannot save the finished mixture");
          expect(result.find((e) => e.kind === "saved")).toEqual(expected);
        }
        for (let tick = 0; tick < 12; tick++) expect(act({ kind: "tick" })).toEqual([]);
        expect(act({ kind: "tick" }).at(-1)?.kind).toBe("reveal");
        expect(act({ kind: "tick" })).toEqual([{ kind: "refused", reason: "idle" }]);
      }
      kinds.add(variant);
    }
    expect(kinds.size).toBe(2);
  }, 60000);
}
