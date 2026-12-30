import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import type { MenuAction, MenuState, Trade } from "@dqix/wire/menu";
import { Hero, slotSize } from "@dqix/world/hero";
import { addStack, itemCount } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { BrowserMenu } from "../../../client/src/game/field-menu.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { BUTTONS, loadProgram } from "../../src/console.ts";
import { advanceMenu, openMenu, readMenu } from "../../src/menu.ts";
import { trade } from "../../src/merchant.ts";
import { loadWorld, type World } from "../../src/next/load.ts";
import { field, hold } from "../encounter.ts";
import { book } from "./page-peer.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_PARTY_SAVES = "", DQIX_STORY_SAVES = "" } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES);

// The console leaves seed targeting to its own picker. Compare the
// shared facts here and check the room's seed offers independently below.
function sharedFacts(world: World, menu: MenuState["menu"]) {
  const copy = structuredClone(menu);
  for (const stack of [...copy.bag, ...copy.members.flatMap((m) => m.held)]) {
    if (world.actions.items.get(stack.item)?.effect === 29) stack.use = null;
  }
  return copy;
}

function compareDraws(rom: World["places"]["rom"], original: MenuState["menu"], state: MenuState) {
  const font = (name: string) => ({
    family: "Test",
    weight: 600,
    glyphs: readGlyphs(rom.file(`data/pack_lv5/fi_${name}.bin`), rom.file(`data/pack_lv5/fd_${name}.bin`)),
  });
  const speech = font("me"),
    menuFont = font("s7");
  const views = [original, state.menu].map((menu) => {
    const ui = new BrowserMenu(
      rom,
      menuFont,
      () => {},
      () => {},
      speech,
    );
    ui.receive({ type: "menuState", state: { ...state, menu }, ...(menu.shop ? {} : { afterInput: 0 }) });
    return ui;
  });
  return (key: number) => {
    for (const ui of views) {
      ui.buttons.change(key);
      ui.input();
      ui.buttons.change(0);
      ui.input();
    }
    const [before, after] = views.map((ui) => [
      ui.page,
      ui.picture && Bun.hash(ui.picture.front),
      ui.info && Bun.hash(ui.info.front),
      ui.picture?.letters,
      ui.info?.letters,
    ]);
    expect(Bun.deepEquals(before, after)).toBeTrue();
    return views[1]?.page;
  };
}

compare(
  "the room sends the original party, inventory and status pages in every language",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM, "");
    const { a, b, up, down, right } = BUTTONS;
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, read(join(DQIX_PARTY_SAVES, "p1.sav")), language);
      hold(c, 60);
      c.frame(openMenu);
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) hold(c, 1);
      const original = required(readMenu(c) ?? undefined);
      const card = required(program.writeQuickSave(c.memory));
      using t = book(world, card, language);
      let p = t.attach();
      expect(p.state.open).toBeFalse();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      expect(p.state.open).toBeTrue();
      expect(p.state.language).toBe(language);
      expect(
        Bun.deepEquals(sharedFacts(world, p.state.menu), JSON.parse(JSON.stringify(original))),
      ).toBeTrue();
      const press = compareDraws(program.rom, original, p.state);
      const pages = new Set();
      const caster = original.members.findIndex((m) => m.actions.length > 0);
      expect(caster).toBeGreaterThanOrEqual(0);
      const routes = [
        [0, a, a, up, up, a, right, down, a, b, b, b, b],
        [down, a, a, a, right, down, b, b, b],
        [down, a, a, right, down, b, b],
        [right, down, a, ...Array<number>(caster).fill(down), a, down, b, b],
        [up, a, down, a, down, right],
      ];
      for (const key of routes.flat()) {
        const page = press(key);
        if (!pages.has(page)) {
          // Losing the local stack releases the pause. Reopening must
          // restore the full offer without replaying a pending action.
          const stale = p.state.revision;
          p.stop();
          p = t.attach();
          expect(p.state.open).toBeFalse();
          expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
          expect(p.state.open).toBeTrue();
          expect(p.state.revision).not.toBe(stale);
          expect(p.send({ kind: "closeMenu" }, stale).reason).toBe("stale");
          expect(
            Bun.deepEquals(sharedFacts(world, p.state.menu), JSON.parse(JSON.stringify(original))),
          ).toBeTrue();
          pages.add(page);
        }
      }
      for (const page of [
        "root",
        "items",
        "holders",
        "held",
        "item",
        "equip",
        "slots",
        "grid",
        "attributes",
        "detail",
        "spells",
        "list",
        "misc",
        "tactics",
      ])
        expect(pages.has(page), page).toBeTrue();
      p.stop();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_STORY_SAVES)(
  "story companions keep their fixed stats and cannot be selected",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM, "");
    const c = field(program, read(join(DQIX_STORY_SAVES, "0071948.sav")));
    hold(c, 60);
    c.frame(openMenu);
    for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) hold(c, 1);
    const original = required(readMenu(c) ?? undefined);
    using t = book(world, required(program.writeQuickSave(c.memory)), 1);
    const p = t.attach();
    expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
    expect(p.state.menu.members.some((m) => !m.selectable)).toBeTrue();
    expect(Bun.deepEquals(sharedFacts(world, p.state.menu), JSON.parse(JSON.stringify(original)))).toBeTrue();
    p.stop();
  },
  30000,
);

compare(
  "inventory, equipment and formation changes agree with the console after every receipt",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM, "");
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, read(join(DQIX_PARTY_SAVES, "p1.sav")), language);
      hold(c, 60);
      c.frame(openMenu);
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) hold(c, 1);
      using t = book(world, required(program.writeQuickSave(c.memory)), language);
      let p = t.attach();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      const menu = () => p.state.menu;
      const step = (action: MenuAction, refused = false) => {
        const revision = p.state.revision;
        const id = crypto.randomUUID();
        const before = t.seat().slot;
        advanceMenu(c, action);
        const reply = p.send(action, revision, id);
        expect(c.menuResult === (reply.reason ?? null), action.kind).toBeTrue();
        expect(!!reply.reason, action.kind).toBe(refused);
        const after = t.seat().slot;
        if (refused) expect(Bun.deepEquals(before, after)).toBeTrue();
        expect(
          Bun.deepEquals(sharedFacts(world, menu()), JSON.parse(JSON.stringify(readMenu(c)))),
          action.kind,
        ).toBeTrue();
        expect(p.send(action, revision, id).reason).toBe(reply.reason);
        expect(Bun.deepEquals(after, t.seat().slot)).toBeTrue();
      };
      step({ kind: "itemCategory", page: "important" });
      p.stop();
      p = t.attach();
      expect(p.state.open).toBeFalse();
      expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
      expect(menu().lastItems).toBe("important");
      step({ kind: "itemCategory", page: "everyday" });
      const actor = required(menu().members.find((m) => m.selectable && !m.hero)),
        member = actor.id;
      const gear = required(menu().wardrobe.find((g) => g.stacks.length > 2));
      const { slot } = gear;
      for (const by of ["name", "type"] as const) {
        step({ kind: "sortBag", by });
        step({ kind: "sortGear", member, slot, by });
      }
      step({ kind: "sortGear", member, slot, by: "equippable" });
      const [a, b] = required(menu().wardrobe.find((g) => g.slot === slot)).stacks;
      if (!a || !b) throw Error("Missing stacks");
      const move = { kind: "moveGear", slot, item: a.item, cell: b.cell, to: b.item } as const;
      step(move);
      step(move, true);
      const stack = required(gear.stacks.find((s) => s.discard === 1 || s.discard === 2));
      step({ kind: "discardGear", item: stack.item, slot });
      const piece = required(actor.equipment.find((e) => e.item !== null && !e.cursed));
      if (piece.item === null) throw Error("Missing worn piece");
      step({ kind: "unequip", member, slot: piece.slot });
      step({ kind: "equip", member, slot: piece.slot, item: piece.item });
      const tactic = required(menu().tactics.find((t) => t.id !== actor.tactic)).id;
      step({ kind: "setTactics", member, tactic });
      step({ kind: "setTactics", member: 0, tactic }, true);
      step({ kind: "setLineup", member, row: actor.row === "back" ? "front" : "back" });
      const source = required(menu().bag.find((s) => s.discardable && s.count > 1));
      const from = { member: "bag", item: source.item } as const;
      step({ kind: "discard", from });
      step({ kind: "transfer", from, to: { member, index: 0, item: actor.held[0]?.item ?? null } });
      step({ kind: "organise", member });
      step({ kind: "organise", member: "all" });
      expect(p.send({ kind: "closeMenu" }).reason).toBeUndefined();
      p.stop();
    }
  },
  30000,
);

compare(
  "item, spell and heal all update the connected menu once and survive a new attachment",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    using t = book(world, read(join(DQIX_PARTY_SAVES, "p1.sav")), 1);
    let p = t.attach();
    const menu = () => p.state.menu;
    const member = () => required(menu().members.find((m) => m.hero));
    expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
    const stack = required(
      menu().bag.find(
        (s) =>
          s.use &&
          !s.use.party &&
          !s.use.disabled &&
          world.actions.items.get(s.item)?.effect === 2 &&
          (world.room.items.get(s.item)?.flags ?? 0) & (1 << 19),
      ),
    );
    const use = { kind: "use", from: { member: "bag", item: stack.item }, target: member().id } as const;
    const before = member();
    expect(p.send({ ...use, target: "party" }).reason).toBe("target");
    expect(member().hp).toBe(before.hp);
    const rev = p.state.revision,
      id = crypto.randomUUID();
    expect(p.send(use, rev, id).reason).toBeUndefined();
    expect(p.send(use, rev, id).reason).toBeUndefined();
    expect(member().hp).toBeGreaterThan(before.hp);
    expect(menu().bag.find((s) => s.item === stack.item)?.count ?? 0).toBe(stack.count - 1);
    const caster = member(),
      action = required(caster.actions.find((a) => !a.disabled && a.id === 30));
    const target = required(menu().members.find((m) => m.hp < m.hpMax && action.targets.includes(m.id)));
    expect(
      p.send({ kind: "cast", member: caster.id, action: action.id, target: target.id }).reason,
    ).toBeUndefined();
    expect(member().mp).toBe(caster.mp - action.cost);
    expect(required(menu().members.find((m) => m.id === target.id)).hp).toBeGreaterThan(target.hp);
    expect(p.send({ kind: "healAll" }).reason).toBeUndefined();
    expect(menu().members.every((m) => m.hp === m.hpMax)).toBeTrue();
    const after = menu();
    expect(p.send({ kind: "healAll" }).reason).toBe("noEffect");
    p.stop();
    p = t.attach();
    expect(Bun.deepEquals(menu(), after)).toBeTrue();
    p.stop();
  },
  30000,
);

const { DQIX_CARTRIDGE = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_CARTRIDGE)(
  "the shop sends the original stock, prices and receipts after reconnect",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM, "");
    const dir = join(DQIX_CARTRIDGE, "field", "shop");
    const original = read(join(dir, "input.sav"));
    const keys = read(join(dir, "controls"), "utf8")
      .split("\n")
      .map((line) => Number.parseInt(line, 10) || 0);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, original, language);
      for (const buttons of keys) {
        c.frame({ buttons });
        if (c.view.getInt32(0x02108d1c, true) > 0 && c.view.getInt16(0x02108d20, true) === 32) break;
      }
      hold(c, 130);
      const initial = required(readMenu(c) ?? undefined);
      const before = required(initial.shop);
      using t = book(world, original, language);
      t.service("shop", [before.id]);
      let p = t.attach();
      const menu = () => p.state.menu;
      expect(p.state.open).toBeTrue();
      expect(Bun.deepEquals(menu().shop, before)).toBeTrue();
      const press = compareDraws(program.rom, initial, p.state);
      const { a, up, down } = BUTTONS;
      for (const key of [0, a, a, a, up, a, a, down]) {
        expect(press(key)).toBe("merchant");
        const old = p.state.revision;
        p.stop();
        p = t.attach();
        expect(p.send({ kind: "leaveShop" }, old).reason).toBe("stale");
        expect(Bun.deepEquals(menu().shop, before)).toBeTrue();
      }
      const goods = required(before.stock.find((s) => !s.slot && s.price * 2 <= menu().gold));

      function step(action: Trade, refused = false) {
        const reason = trade(c, readMenu(c), action);
        const old = t.seat().slot;
        const reply = p.send(action);
        expect((reply.reason ?? null) === reason, action.kind).toBeTrue();
        expect(!!reason).toBe(refused);
        if (refused) expect(Bun.deepEquals(old, t.seat().slot)).toBeTrue();
        const expected = required(readMenu(c) ?? undefined);
        expect(menu().gold).toBe(expected.gold);
        expect(Bun.deepEquals(sharedFacts(world, menu()).bag, expected.bag)).toBeTrue();
        expect(Bun.deepEquals(menu().shop, expected.shop)).toBeTrue();
      }
      step({ kind: "buy", item: goods.item, count: 2, recipient: "bag", equip: [] });
      const obsolete = p.state.revision;
      p.stop();
      p = t.attach();
      expect(p.send({ kind: "leaveShop" }, obsolete).reason).toBe("stale");
      const sale = { kind: "sell", from: { member: "bag", item: goods.item }, count: 1 } as const;
      step(sale);
      step({ ...sale, count: 99 }, true);
      expect(p.send({ kind: "leaveShop" }).reason).toBeUndefined();
      expect(t.seat().trip?.scene.type).not.toBe("service");
      p.stop();
    }
  },
  30000,
);

compare("held and bag seeds offer living targets and apply once even across reconnect", () => {
  const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
  const seed = required(
    [...world.room.items.values()].find((item) => world.actions.items.get(item.id)?.id === 421),
  );
  const wing = required(world.room.items.get(0x5603));
  const party = required(
    [...world.room.items.values()].find((item) => {
      const a = world.actions.items.get(item.id);
      return a?.party && a.effect === 2;
    }),
  );
  for (const bag of [true, false]) {
    const card = new Uint8Array(read(join(DQIX_PARTY_SAVES, "p1.sav"))),
      start = importCard(card).hero;
    const holder = start.order.indexOf(0);
    const target = required(Array.from(start.order).find((id) => id !== 0));
    const recipient = start.order.indexOf(target);
    start.party(recipient).status.set(0, false);
    // A fallen party leader may still pass a seed from the bag to a living ally.
    const fallen = required(Array.from(start.order).find((id) => id !== 0 && id !== target));
    start.party(start.order.indexOf(fallen)).status.set(0);
    start.party(start.order.indexOf(fallen)).setStat("hp", 0);
    start.party(holder).status.set(0, bag);
    if (bag) start.party(holder).setStat("hp", 0);
    start.held(holder)[0] = seed.id;
    addStack(start, seed, 1);
    addStack(start, wing, 1);
    addStack(start, party, 1);
    card.set(start.seal(), start.quick ? slotSize : 0);
    using t = book(world, card, 1);
    let p = t.attach();
    const open = () => expect(p.send({ kind: "openMenu" }).reason).toBeUndefined();
    open();
    const held = { member: 0, index: 0, item: seed.id };
    const from = bag ? { member: "bag" as const, item: seed.id } : held;
    const action = { kind: "use" as const, from, target };
    const source = bag
      ? p.state.menu.bag.find((s) => s.item === seed.id)
      : p.state.menu.members.find((m) => m.id === 0)?.held[0];
    expect(source?.use).toBeTruthy();
    expect(source?.use?.targets).toContain(target);
    expect(source?.use?.targets).not.toContain(fallen);
    expect(source?.use?.disabled).toBeNull();
    const carried = p.state.menu.members.find((m) => m.id === 0)?.held[0]?.use;
    expect(carried?.disabled).toBe(bag ? "dead" : null);
    expect(p.state.menu.bag.find((s) => s.item === party.id)?.use).toEqual({
      party: true,
      targets: [],
      disabled: null,
    });
    expect(source?.use?.party).toBeFalse();
    expect(p.state.menu.bag.find((s) => s.item === wing.id)?.use).toBeNull();
    const stale = p.state.revision;
    const old = t.seat().slot;
    p.stop();
    p = t.attach();
    open();
    expect(p.send(action, stale).reason).toBe("stale");
    if (bag) expect(p.send({ ...action, from: held }).reason).toBe("dead");
    expect(p.send({ ...action, target: fallen }).reason).toBe("target");
    expect(p.send({ ...action, target: "party" }).reason).toBe("target");
    expect(p.send({ ...action, from: { member: "bag", item: party.id } }).reason).toBe("target");
    expect(p.send({ ...action, from: { member: "bag", item: wing.id } }).reason).toBe("native");
    expect(Bun.deepEquals(old, t.seat().slot)).toBeTrue();
    const revision = p.state.revision,
      id = crypto.randomUUID();
    expect(p.send(action, revision, id).reason).toBeUndefined();
    p.stop();
    p = t.attach();
    expect(p.send(action, revision, id).reason).toBeUndefined();
    const h = Hero.read(t.seat().slot);
    expect(h.party(recipient).stat("strength")).toBe(start.party(recipient).stat("strength") + 2);
    expect(h.party(holder).stat("strength")).toBe(start.party(holder).stat("strength"));
    expect(itemCount(h, seed)).toBe(itemCount(start, seed) - (bag ? 1 : 0));
    expect(h.held(holder)[0] === seed.id).toBe(bag);
    p.stop();
  }
});
