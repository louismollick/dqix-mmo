import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { type MenuRequest, slots } from "@dqix/wire/menu";
import type { FieldAction } from "@dqix/wire/room";
import { fieldUse, readField } from "@dqix/world/field";
import { Hero, slotSize } from "@dqix/world/hero";
import { addStack, itemCount } from "@dqix/world/items";
import { readVocations } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { sale, wearChoice } from "@dqix/world/shop";
import { harness } from "./harness.ts";
import { loadRules } from "./strides.ts";

type Player = ReturnType<ReturnType<typeof harness>["player"]>;
function commands(p: Player) {
  const send = (type: string, id: string, action: object) => {
    p.send({ type, id, revision: p.open().revision, action });
    const receipt = p.events.at(-1);
    if (receipt?.type !== "receipt" || receipt.id !== id) throw Error("No receipt");
    return receipt.reason;
  };
  return {
    menu: (id: string, a: MenuRequest["action"]) => send("menu", id, a),
    field: (id: string, a: FieldAction) => send("field", id, a),
    hero: () => Hero.read(p.seat().slot),
  };
}
const { DQIX_ROM: path, DQIX_PARTY_SAVES: saves } = process.env;
if (!path || !saves || !process.env.DQIX_STORY_TRIAL) test.skip("room menus", () => {});
else {
  const { data, lib, loaded } = loadRules(path);
  const field = readField(data.rom, lib.hero);
  const original = read(join(saves, "p1.sav"));
  function card(change?: (h: Hero) => void) {
    const bytes = new Uint8Array(original);
    const h = importCard(bytes).hero;
    h.gold = 999999;
    change?.(h);
    bytes.set(h.seal(), h.quick ? slotSize : 0);
    return bytes;
  }
  test("a field item and spell consume exactly the direct rolls, MP and item through restore", () => {
    const [id] = required(
      [...field.items].find(
        ([id, a]) => a.effect === 2 && !a.party && (data.items.get(id)?.flags ?? 0) & (1 << 19),
      ),
    );
    const item = required(data.items.get(id));
    const spell = required(lib.hero.spells.find((s) => field.spells.get(s.id) === 30));
    using t = harness(
      loaded,
      card((h) => {
        addStack(h, item, 1);
        const m = h.party(0);
        m.vocation = spell.job;
        m.levels[spell.job] = 99;
        m.spells.set(spell.id);
        m.setStat("hp", 1);
        m.setStat("maxHp", 999);
        m.setStat("mp", 99);
      }),
    );
    const p = t.player("a"),
      { menu, hero } = commands(p);
    const expected = hero(),
      random = p.trip().field,
      member = required(expected.order[0]);
    const use = { kind: "use", from: { member: "bag", item: id }, target: member } as const;
    const cast = { kind: "cast", member, action: 30, target: member } as const;
    expect(menu("early", use)).toBe("closed");
    expect(menu("open", { kind: "openMenu" })).toBeUndefined();
    for (const a of [use, cast]) {
      expect(fieldUse(expected, field, random, a)[0]?.kind).not.toBe("refused");
      expect(menu(a.kind, a)).toBeUndefined();
      expect(menu(a.kind, a)).toBeUndefined();
      const slot = expected.seal();
      expect(p.seat().slot.every((x, i) => x === slot[i])).toBeTrue();
      expect(p.trip().field).toEqual(random);
    }
    expect(menu("close", { kind: "closeMenu" })).toBeUndefined();
    expect(p.seat().menu).toBeUndefined();
  });
  test("formation follows member IDs and a rejected skill budget debits nothing", () => {
    using t = harness(
      loaded,
      card((h) => {
        h.flags.set(0x119c);
        h.party(0).remainingSkillPoints = 3;
        h.party(0).skillPoints.fill(0);
      }),
    );
    const p = t.player("a"),
      { menu, field, hero } = commands(p);
    const ids = Array.from(hero().order),
      member = required(ids[0]);
    const tree = required(readVocations(data.rom)[hero().party(0).vocation]?.[0]);
    expect(ids.length).toBeGreaterThan(1);
    expect(menu("open", { kind: "openMenu" })).toBeUndefined();
    expect(field("bad", { kind: "order", ids: ids.map(() => member) })).toBe("choice");
    expect(field("reverse", { kind: "order", ids: ids.reverse() })).toBeUndefined();
    expect(Array.from(hero().order)).toEqual(ids);
    const row = hero().party(ids.length - 1).backRow ? "front" : "back";
    expect(menu("line", { kind: "setLineup", member, row })).toBeUndefined();
    expect(hero().party(ids.length - 1).backRow).toBe(row === "back");
    const spend = (points: number) =>
      field(`spend${points}`, { kind: "allocate", member, choices: [{ tree, points }] });
    expect(spend(4)).toBe("skill");
    expect(spend(2)).toBeUndefined();
    expect(spend(2)).toBeUndefined();
    expect(hero().party(ids.length - 1).remainingSkillPoints).toBe(1);
    expect(hero().party(ids.length - 1).skillPoints[tree]).toBe(2);
  });
  test("only the held shop sells gear, then the menu manages the same equipped piece", () => {
    using t = harness(loaded, card());
    const p = t.player("a"),
      { menu, hero } = commands(p);
    const h = hero();
    const { shop, item, price } = required(
      [...required(loaded.field.desks).shops.values()]
        .flatMap((shop) => [...shop.stock.values()].map((row) => ({ ...row, shop })))
        .find(
          ({ item }) =>
            item.gear &&
            sale(item) &&
            !itemCount(h, item) &&
            !wearChoice(h, data.items, item, 0).refusal &&
            !h.party(h.order.indexOf(0)).equipment.includes(item.id),
        ),
    );
    const order: MenuRequest["action"] = {
      kind: "buy",
      item: item.id,
      count: 1,
      recipient: "bag",
      equip: [0],
    };
    expect(menu("early", order)).toBe("closed");
    p.edit((t) => {
      t.scene = { type: "service", name: "shop", args: [shop.id] };
    });
    expect(menu("purchase", order)).toBeUndefined();
    expect(hero().gold).toBe(h.gold - price);
    expect(menu("leave", { kind: "leaveShop" })).toBeUndefined();
    expect(menu("open", { kind: "openMenu" })).toBeUndefined();
    const slot = required(slots[item.category]);
    expect(menu("off", { kind: "unequip", member: 0, slot })).toBeUndefined();
    expect(itemCount(hero(), item)).toBe(1);
    expect(menu("on", { kind: "equip", member: 0, slot, item: item.id })).toBeUndefined();
    expect(itemCount(hero(), item)).toBe(0);
  });
}
