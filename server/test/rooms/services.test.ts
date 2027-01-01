import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { strings } from "@dqix/rom/strings";
import { validDialogue } from "@dqix/wire/facts";
import { learnRecipe, recipeState } from "@dqix/world/alchemy";
import { Hero, slotSize } from "@dqix/world/hero";
import { addStack, itemCount } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { readInn } from "@dqix/world/services";
import { localized } from "@dqix/world/tables";
import { loadWorld } from "../../src/next/load.ts";
import { book } from "./page-peer.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_PARTY_SAVES = "" } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES);
function prepare() {
  const card = new Uint8Array(read(join(DQIX_PARTY_SAVES, "p1.sav")));
  const h = importCard(card).hero;
  h.gold = 12345;
  h.bank = 3000;
  const hero = h.party(h.order.indexOf(0));
  hero.setStat("hp", 1);
  hero.status.set(1);
  card.set(h.seal(), h.quick ? slotSize : 0);
  return card;
}
function visit(t: ReturnType<typeof book>) {
  let p = t.attach();
  const hero = () => Hero.read(t.seat().slot);
  function page() {
    const d = p.dialogue;
    expect(validDialogue(d)).toBeTrue();
    return d;
  }
  function more(contains?: number) {
    let text = page().page.text;
    for (let i = 0; i < 32 && page().page.end === "next"; i++) {
      expect(p.answer().reason).toBeUndefined();
      text += page().page.text;
    }
    if (contains !== undefined) expect(text.includes(String(contains))).toBeTrue();
    return { ...page(), text };
  }
  function choose(id: string) {
    const row = more().prompt?.options.find((o) => o.id === id);
    expect(row, id).toBeDefined();
    expect(p.answer("unknown").reason).toBe("stale");
    expect(p.answer(id).reason, id).toBeUndefined();
    return row?.label;
  }
  function reconnect() {
    const old = page().page.revision;
    const before = t.seat().slot;
    p.stop();
    p = t.attach();
    expect(p.answer(undefined, old).reason).toBe("stale");
    expect(Bun.deepEquals(before, t.seat().slot)).toBeTrue();
  }
  function wait() {
    expect(!!t.seat().serviceWait).toBeTrue();
    reconnect();
    for (let i = 0; i < 300 && t.seat().serviceWait; i++) t.advance();
    expect(t.seat().serviceWait).toBeUndefined();
  }
  function leave() {
    if (more().prompt) choose("leave");
    if (t.seat().trip?.scene.type === "service") {
      expect(more().page.end).toBe("close");
      expect(p.answer().reason).toBeUndefined();
    }
    expect(t.seat().trip?.scene.type).not.toBe("service");
    p.stop();
  }
  return {
    more,
    hero,
    choose,
    reconnect,
    wait,
    leave,
    get peer() {
      return p;
    },
  };
}
compare(
  "the original teller accepts an over-limit entry, explains the limit and closes without a transfer",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    for (const language of [1, 2, 3, 4, 5]) {
      const card = prepare(),
        h = importCard(card).hero;
      h.bank = 999998000;
      card.set(h.seal(), h.quick ? slotSize : 0);
      using t = book(world, card, language);
      t.service("bank");
      const v = visit(t);
      v.choose("deposit");
      v.choose("maximum");
      const amount = v.more(12000);
      const before = t.seat().slot;
      expect(v.peer.answer("confirm").reason).toBeUndefined();
      expect(v.peer.answer("confirm", amount.page.revision).reason).toBe("stale");
      expect(Bun.deepEquals(before, t.seat().slot)).toBeTrue();
      expect(v.more(1000).page.end).toBe("close");
      v.leave();
    }
  },
  120000,
);

compare(
  "an attached teller forgets a draft on reconnect and commits both transfers",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    for (const language of [1, 2, 3, 4, 5]) {
      using t = book(world, prepare(), language);
      t.service("bank");
      const { hero, choose, reconnect, leave, more } = visit(t);
      choose("deposit");
      choose("increase");
      reconnect();
      expect(hero().gold).toBe(12345);
      choose("deposit");
      choose("increase");
      choose("confirm");
      expect(hero().bank).toBe(5000);
      expect(hero().gold).toBe(10345);
      expect(more(5000).page.end).toBe("close");
      reconnect();
      choose("withdraw");
      choose("maximum");
      choose("confirm");
      expect(hero().bank).toBe(0);
      expect(hero().gold).toBe(15345);
      expect(more(5000).page.end).toBe("close");
      reconnect();
      choose("withdraw");
      leave();
    }
  },
  30000,
);
compare(
  "an attached church offers divination, prayer, payment and confession in every language",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    for (const language of [1, 2, 3, 4, 5]) {
      using t = book(world, prepare(), language);
      t.service("church", [0]);
      const { hero, choose, reconnect, wait, leave, more } = visit(t);
      const member = () => {
        const h = hero();
        return h.party(h.order.indexOf(0));
      };
      choose("divination");
      reconnect();
      choose("divination");
      choose("resurrect");
      choose("member-0");
      choose("purify");
      choose("member-0");
      reconnect();
      expect(hero().gold).toBe(12345);
      choose("purify");
      choose("member-0");
      more(5);
      choose("yes");
      expect(hero().gold).toBe(12340);
      expect(member().status.has(1)).toBeTrue();
      wait();
      expect(member().status.has(1)).toBeFalse();
      expect(hero().gold).toBe(12340);
      choose("save");
      choose("yes");
      leave();
    }
  },
  30000,
);
compare(
  "an inn stay charges the displayed rate and completes after reconnect",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    for (const language of [1, 2, 3, 4, 5]) {
      for (const tag of [3, 5, "reception", 15] as const) {
        const card = prepare();
        const h = importCard(card).hero;
        h.dayTimer = tag === 3 ? world.places.cycle.night : world.places.cycle.day;
        card.set(h.seal(), h.quick ? slotSize : 0);
        using t = book(world, card, language);
        if (tag === "reception") t.service(tag);
        else t.service("inn", [tag]);
        const { hero, choose, wait, leave, more } = visit(t);
        const price = readInn(world.places.rom, tag, language).pricePerGuest * h.order.length;
        const numbers =
          more()
            .text.replace(/<[^>]+>/g, "")
            .match(/\d+/g) ?? [];
        expect(numbers.at(-1)).toBe(price ? String(price) : undefined);
        choose("day");
        expect(hero().gold).toBe(h.gold);
        wait();
        expect(more().page.end).toBe("close");
        const rested = hero();
        expect(h.gold - rested.gold).toBe(price);
        expect(rested.party(rested.order.indexOf(0)).stat("hp")).toBeGreaterThan(1);
        leave();
      }
    }
  },
  30000,
);
compare(
  "a party desk registers a companion, calls, orders, benches and dismisses once",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    for (const language of [1, 2, 3, 4, 5]) {
      using t = book(world, prepare(), language);
      t.service("party");
      const desk = visit(t);
      const { hero, choose, reconnect, leave, more } = desk;
      const before = hero();
      const initial = before.standbyCount;
      const first = required(Array.from(before.order).find((id) => id !== 0));
      choose("order");
      choose("member-0");
      choose(`member-${first}`);
      choose("yes");
      expect(hero().order.indexOf(first)).toBe(before.order.indexOf(0));
      choose("standby");
      choose(`member-${first}`);
      expect(hero().order.length).toBe(before.order.length - 1);
      expect(hero().standbyCount).toBe(initial + 1);
      function draft() {
        choose("recruit");
        choose("job-2");
        const { revision, defaults, counter } = desk.peer.creator;
        expect(counter).toBe(desk.peer.dialogue.page.revision);
        return {
          type: "createHero" as const,
          revision,
          id: crypto.randomUUID(),
          ...required(defaults[1]).initial,
          name: [6],
        };
      }
      const stale = draft();
      reconnect();
      expect(desk.peer.register(stale).reason).toBe("stale");
      draft();
      expect(desk.peer.answer("cancel").reason).toBeUndefined();
      expect(hero().standbyCount).toBe(initial + 1);
      const input = draft();
      expect(desk.peer.register({ ...input, name: [255] }).reason).toBe("name");
      expect(desk.peer.register(input).reason).toBeUndefined();
      expect(desk.peer.register(input).reason).toBeUndefined();
      expect(hero().standbyCount).toBe(initial + 2);
      const recruit = hero().standby(initial + 1);
      expect(recruit.vocation).toBe(2);
      expect(recruit.sex).toBe(1);
      reconnect();
      function select(id: number) {
        for (let i = 0; i < 3 && !more().prompt?.options.some((o) => o.id === `standby-${id}`); i++)
          choose("next");
        choose(`standby-${id}`);
      }
      choose("call");
      select(recruit.standbyId);
      choose("yes");
      expect(hero().order.length).toBe(before.order.length);
      expect(hero().standbyCount).toBe(initial + 1);
      const last = required(hero().order.at(-1));
      expect(hero().party(hero().order.indexOf(last)).vocation).toBe(2);
      choose("standby");
      choose(`member-${last}`);
      const waiting = t.seat().slot;
      const dismiss = hero().standby(initial + 1).standbyId;
      choose("dismiss");
      const question = more();
      expect(question.prompt?.options.map((o) => o.id)).toEqual(["yes", "no"]);
      expect(desk.peer.answer("cancel").reason).toBeUndefined();
      expect(desk.peer.answer("yes", question.page.revision).reason).toBe("stale");
      expect(Bun.deepEquals(t.seat().slot, waiting)).toBeTrue();
      choose("dismiss");
      choose("yes");
      select(dismiss);
      choose("no");
      expect(Bun.deepEquals(t.seat().slot, waiting)).toBeTrue();
      choose("dismiss");
      choose("yes");
      select(dismiss);
      choose("yes");
      expect(hero().standbyCount).toBe(initial + 1);
      reconnect();
      expect(hero().standbyCount).toBe(initial + 1);
      leave();
    }
  },
  30000,
);

compare(
  "alchemy selects known batches, mixes manually and waits for a rare save after reconnect",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const items = world.places.items,
      recipes = required(world.room.field.desks).recipes;
    const normal = required(
      [...recipes.values()].find(
        (r) =>
          r.base <= 0 && r.variant <= 0 && r.ingredients.length === 1 && required(r.ingredients[0]).count > 1,
      ),
    );
    const rare = required([...recipes.values()].find((r) => r.base <= 0 && r.variant > 0));
    const missing = required(
      [...recipes.values()].find(
        (r) => r.base <= 0 && r.variant <= 0 && r.ingredients.length === 3 && r.id !== normal.id,
      ),
    );
    const first = required(normal.ingredients[0]),
      component = required(items.get(first.item));
    const rarePart = required(rare.ingredients[0]),
      rareItem = required(items.get(rarePart.item));
    for (const language of [1, 2, 3, 4, 5]) {
      const card = prepare(),
        h = importCard(card).hero;
      h.alchemy.fill(0);
      for (const recipe of [normal, rare, missing]) learnRecipe(h, recipe);
      for (const { item, count } of rare.ingredients) addStack(h, required(items.get(item)), count);
      addStack(h, component, first.count * 3);
      card.set(h.seal(), h.quick ? slotSize : 0);
      using t = book(world, card, language);
      t.service("alchemy");
      const v = visit(t);
      const stock = () => itemCount(v.hero(), component, true),
        start = stock();
      const rareStock = () => itemCount(v.hero(), rareItem, true);
      const find = (id: string) => {
        for (let i = 0; i < 500; i++) {
          const d = v.more();
          if (d.prompt?.options.some((o) => o.id === id)) return v.choose(id);
          v.choose("next");
        }
        throw Error("Missing option");
      };
      v.choose("book");
      find(`recipe-${missing.id}`);
      v.more();
      expect(t.seat().serviceWait).toBeUndefined();
      v.reconnect();
      v.choose("book");
      find(`recipe-${normal.id}`);
      v.choose("yes");
      v.choose("increase");
      v.choose("confirm");
      v.choose("no");
      expect(stock()).toBe(start);
      v.reconnect();
      v.choose("book");
      find(`recipe-${normal.id}`);
      v.choose("yes");
      v.choose("increase");
      v.choose("confirm");
      v.choose("yes");
      expect(stock()).toBe(start);
      v.wait();
      expect(stock()).toBe(start - 2 * first.count);
      expect(recipeState(v.hero(), normal.id).made).toBeTrue();
      v.choose("manual");
      v.choose("add");
      find(`item-${first.item}`);
      v.choose("confirm");
      v.choose("mix");
      v.more();
      expect(stock()).toBe(start - 2 * first.count);
      v.reconnect();
      v.choose("manual");
      v.choose("add");
      find(`item-${first.item}`);
      for (let i = 1; i < first.count; i++) v.choose("increase");
      v.choose("confirm");
      v.choose("mix");
      v.choose("yes");
      v.wait();
      expect(stock()).toBe(start - 3 * first.count);
      const beforeRare = rareStock();
      for (const answer of ["no", "yes"]) {
        v.choose("book");
        find(`recipe-${rare.id}`);
        v.choose("yes");
        if (!t.seat().serviceWait) {
          v.choose("confirm");
          v.choose("yes");
        }
        const wait = required(t.seat().serviceWait);
        expect("mix" in wait && wait.mix.phase).toBe("confirm");
        v.reconnect();
        v.choose(answer);
        if (answer === "no") {
          expect(t.seat().serviceWait).toBeUndefined();
          expect(rareStock()).toBe(beforeRare);
        } else {
          expect(rareStock()).toBe(beforeRare - rarePart.count);
          v.wait();
          expect(rareStock()).toBe(beforeRare - rarePart.count);
          expect("mix" in wait && recipeState(v.hero(), wait.mix.result).made).toBeTrue();
        }
      }
      v.leave();
    }
  },
  30000,
);

compare(
  "abbey previews the selected job, refuses unchanged work and restores the ceremony after reconnect",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    for (const language of [1, 2, 3, 4, 5]) {
      const card = prepare(),
        h = importCard(card).hero;
      h.flags.set(0x796);
      const m = h.party(h.order.indexOf(0));
      const job = m.vocation === 1 ? 2 : 1;
      m.levels[job] = 99;
      const revocations = m.revocations[job] ?? 0;
      card.set(h.seal(), h.quick ? slotSize : 0);
      using t = book(world, card, language);
      t.service("abbey");
      const v = visit(t);
      const bank = strings(localized(world.places.rom, "data/bin/menu/str_bank", language, "nat"));
      expect(v.more().prompt?.options.at(-1)).toEqual({ id: "leave", label: bank(2) });
      const host = () => v.hero().party(h.order.indexOf(0));
      function select(kind: "change" | "revocate") {
        v.choose(kind);
        if (h.order.length > 1) v.choose("member-0");
      }
      select("change");
      expect(v.choose("next")).toBe("<r_arrow>");
      expect(v.choose("previous")).toBe("<l_arrow>");
      v.choose(`job-${job}`);
      const preview = v.peer.dialogue.page.text;
      expect(preview.includes("99")).toBeTrue();
      expect(preview.match(/\d+ <r_arrow> \d+/g)).toHaveLength(2);
      expect(host().vocation).toBe(m.vocation);
      v.reconnect();
      select("change");
      v.choose(`job-${job}`);
      v.choose("no");
      expect(host().vocation).toBe(m.vocation);
      select("change");
      v.choose(`job-${job}`);
      v.choose("yes");
      expect(host().vocation).toBe(m.vocation);
      v.wait();
      expect(host().vocation).toBe(job);
      expect(host().stat("hp")).toBe(host().stat("maxHp"));
      expect(host().stat("mp")).toBe(host().stat("maxMp"));
      select("change");
      v.choose(`job-${job}`);
      expect(v.more().prompt?.options.some((o) => o.id === `job-${job}`)).toBeTrue();
      expect(t.seat().serviceWait).toBeUndefined();
      v.reconnect();
      select("revocate");
      v.choose("yes");
      v.wait();
      expect(host().levels[job]).toBe(1);
      expect(host().xp[job]).toBe(0);
      expect(host().revocations[job]).toBe(Math.min(10, revocations + 1));
      select("revocate");
      expect(v.more().prompt?.options.some((o) => o.id === "leave")).toBeTrue();
      expect(t.seat().serviceWait).toBeUndefined();
      v.leave();
    }
  },
  30000,
);

compare(
  "Zoom restores its offer and commits only a confirmed item or spell destination",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const wing = required(world.places.items.get(0x5603));
    for (const language of [1, 2, 3, 4, 5])
      for (const spell of [false, true]) {
        const card = prepare(),
          h = importCard(card).hero;
        const unlocked = world.places.travel.destinations.slice(0, spell ? 1 : 7);
        for (const dest of world.places.travel.destinations)
          h.flags.set(0x200 + dest.id, unlocked.includes(dest));
        addStack(h, wing, 1);
        card.set(h.seal(), h.quick ? slotSize : 0);
        using t = book(world, card, language);
        const v = visit(t);
        const stock = () => itemCount(v.hero(), wing);
        const initial = stock();
        function open() {
          expect(v.peer.send({ kind: "openMenu" }).reason).toBeUndefined();
          expect(
            v.peer.send(
              spell
                ? { kind: "nativeSpell", member: 0, action: 0xca }
                : { kind: "nativeItem", from: { member: "bag", item: wing.id } },
            ).reason,
          ).toBeUndefined();
          expect(t.seat().trip?.pending?.kind).toBe("zoom");
          expect(stock()).toBe(initial);
          expect(v.more().prompt?.options.filter((o) => o.id.startsWith("zoom-")).length).toBe(spell ? 1 : 4);
        }
        open();
        if (!spell) v.choose("next");
        v.reconnect();
        expect(v.peer.answer("zoom-99").reason).toBe("stale");
        expect(v.peer.answer("cancel").reason).toBeUndefined();
        expect(t.seat().trip?.pending).toBeNull();
        expect(stock()).toBe(initial);
        open();
        if (!spell) {
          expect(v.choose("next")).toBe("<r_arrow>");
          expect(v.choose("previous")).toBe("<l_arrow>");
          v.choose("next");
        }
        const dest = required(unlocked.at(-1)),
          revision = v.more().page.revision;
        v.choose(`zoom-${dest.id}`);
        expect(v.peer.answer(`zoom-${dest.id}`, revision).reason).toBe("stale");
        expect(stock()).toBe(initial - (spell ? 0 : 1));
        for (let i = 0; i < 200 && t.seat().map !== dest.landing.map; i++) t.advance();
        expect(t.seat().map).toBe(dest.landing.map);
        v.peer.stop();
      }
  },
  30000,
);
