import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { buttonYaw } from "@dqix/rom/walk";
import type { MenuRequest } from "@dqix/wire/menu";
import type { FieldAction, RoomRequest } from "@dqix/wire/room";
import { fightFor, previewRewards } from "@dqix/world/fights";
import { Hero, slotSize } from "@dqix/world/hero";
import { giveItem, itemCount, takeItem } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { assignTrick, availableTricks, readTricks } from "@dqix/world/tricks";
import type { Observation, Route } from "../../../world/test/joined/quests.ts";
import { Accounts } from "../../src/accounts.ts";
import { fieldAction } from "../../src/next/field-input.ts";
import { loadWorld } from "../../src/next/load.ts";
import { snapshot } from "../../src/next/session.ts";
import { type RoomRules, Rooms } from "../../src/next/store.ts";
import { type Controls, gatherPair, twoShops, wing } from "./delivery.ts";
import { harness } from "./harness.ts";

const decode = (card: string) => Buffer.from(card, "base64");

function compare(actual: Hero, expected: Hero, quest: number, label: string) {
  expect(actual.quest(quest), label).toEqual(expected.quest(quest));
  expect(actual.map, label).toBe(expected.map);
  expect(actual.itemCount, label).toBe(expected.itemCount);
  expect(actual.wardrobeCount, label).toBe(expected.wardrobeCount);
  // From the party through the last quest record, including every inventory,
  // gold, story flags and other quests. Field clocks and patrols run independently.
  const end = expected.questRecords.byteOffset + expected.questRecords.byteLength;
  const reference = expected.seal();
  const difference = actual
    .seal()
    .subarray(0x88, end)
    .findIndex((b, i) => b !== reference[0x88 + i]);
  expect(difference, `${label} at slot byte ${(0x88 + difference).toString(16)}`).toBe(-1);
}

function compareInventory(actual: Hero, expected: Hero) {
  expect(actual.gold).toBe(expected.gold);
  expect(actual.bag).toEqual(expected.bag);
  expect(actual.equipmentBag).toEqual(expected.equipmentBag);
  expect(actual.importantBag).toEqual(expected.importantBag);
  expect(actual.order).toEqual(expected.order);
  for (const i of expected.order.keys()) {
    expect(actual.held(i)).toEqual(expected.held(i));
    expect(actual.party(i).equipment).toEqual(expected.party(i).equipment);
  }
}

function compareQuest(actual: Hero, original: Hero, quest: number) {
  expect(actual.map).toBe(original.map);
  for (let id = 0; id < 204; id++)
    expect(actual.quest(id), `quest ${id} on route ${quest}`).toEqual(original.quest(id));
  expect(actual.questRecords).toEqual(original.questRecords);
  expect(actual.questState).toEqual(original.questState);
  expect(actual.acceptedQuests.bytes).toEqual(original.acceptedQuests.bytes);
}

function* play(loaded: RoomRules, route: Route, acquire?: (controls: Controls, items: number[]) => void) {
  const start = decode(route.start);
  using t = harness(loaded, start);
  const accounts = new Accounts(t.db);
  let rooms = t.rooms,
    n = 0,
    tick = 0;

  // Provision directly so the test player's usual starting gold adjustment never runs.
  function open(card: Uint8Array) {
    const { id } = accounts.provision(card);
    const hero = required(accounts.list(id)[0]).id;
    return { id, hero, room: required(rooms.open(hero)) };
  }
  let { id, hero, room } = open(start);
  const seat = () => required(room.seats[0]);
  const view = () => snapshot(room, seat());
  function act(request?: RoomRequest) {
    if (!request) tick += 33;
    const result = required(rooms.commit(room.revision, request ? [{ hero, request }] : [], tick));
    room = result.room;
    if (request) expect(required(result.replies.get(hero)).reason, request.id).toBeUndefined();
  }
  function request() {
    return { id: String(++n), revision: room.revision, choice: view().choice ?? 0 };
  }
  function field(action: FieldAction) {
    act({ ...request(), type: "field", action: required(fieldAction(action)) });
  }
  function menu(action: MenuRequest["action"]) {
    act({ ...request(), type: "menu", action });
  }
  // Keep the walk's expected inventory on a detached copy. Only a
  // confirmed encounter reward or a distinct pickup may change it.
  let carried: Hero | undefined;
  function step(direction?: number) {
    if (direction !== undefined)
      act({ id: String(++n), revision: room.revision, type: "walk", direction, steps: 1 });
    act();
    // Resolve any contact on the way without choosing a formation or a roll.
    for (let i = 0; i < 60; i++) {
      const v = view().fight;
      if (!v) return;
      const base = { id: String(++n), revision: room.revision, prompt: v.prompt };
      if (v.phase === "recap") act({ ...base, type: "recap" });
      else if (v.phase === "rewards") {
        const expected = required(carried);
        const fight = required(fightFor(room, hero));
        const { round } = fight.battle;
        const { result } = previewRewards(room, required(loaded.field.combat ?? undefined), fight);
        expected.gold += Math.trunc(Math.fround(Math.fround(round.gold) * round.goldMultiplier));
        for (const e of required(result.participants[0]).events)
          if (e.kind === "received")
            giveItem(expected, required(loaded.items.get(e.item)), e.count, e.recipient);
        act({ ...base, type: "reward", action: { kind: "defer" } });
        compareInventory(Hero.read(seat().slot), expected);
      } else
        act({
          ...base,
          type: "submitTurn",
          commands: v.members.map((member) => ({ kind: "attack", target: required(v.enemies[0]), member })),
        });
    }
    throw Error("Encounter did not finish");
  }

  // Each gathering record has eight active marker bits starting at bit 17.
  const picked = new Set<number>();
  function pickup(itemId: number) {
    const item = required(loaded.items.get(itemId));
    const before = Hero.read(seat().slot);
    const examine = { ...request(), type: "field", action: { kind: "examine" } } as const;
    act(examine);
    act();
    recover();
    const collected = room;
    act(examine);
    expect(Bun.deepEquals(room, collected), "retry after pickup").toBeTrue();
    const after = Hero.read(seat().slot);
    const expected = required(carried);
    compareInventory(before, expected);
    giveItem(expected, item, 1);
    compareInventory(after, expected);
    expect(itemCount(after, item, true)).toBe(itemCount(before, item, true) + 1);
    const removed: number[] = [];
    for (const [i, word] of before.spots.entries()) {
      const cleared = ((word & ~required(after.spots[i])) >>> 17) & 255;
      for (let j = 0; j < 8; j++) if (cleared & (1 << j)) removed.push(8 * i + j);
    }
    expect(removed).toHaveLength(1);
    const marker = required(removed[0]);
    expect(picked.has(marker)).toBeFalse();
    picked.add(marker);

    // Check a separate cold return at the pickup without changing this walk.
    field({ kind: "save" });
    const retry = open(required(accounts.hero(id, hero)?.save ?? undefined));
    const { revision } = retry.room;
    const player = required(retry.room.seats[0]);
    expect(Hero.read(player.slot).spots).toEqual(after.spots);
    const requestAgain = { ...examine, revision, choice: player.choice ?? 0 };
    const again = required(rooms.commit(revision, [{ hero: retry.hero, request: requestAgain }], tick));
    expect(required(again.replies.get(retry.hero)).reason).toBeUndefined();
    const next = required(rooms.commit(revision, [], tick + 33));
    const retried = Hero.read(required(next.room.seats[0]).slot);
    compareInventory(retried, after);
    expect(retried.spots[Math.floor(marker / 8)]).toBe(after.spots[Math.floor(marker / 8)]);
  }
  function recover() {
    expect(Bun.deepEquals(rooms.open(hero), room), "reconnect").toBeTrue();
    rooms = new Rooms(t.db, loaded);
    const recovered = required(rooms.open(hero));
    expect(Bun.deepEquals(recovered, room), "recover active room").toBeTrue();
    room = recovered;
  }

  for (const [index, { action, minute }] of route.steps.entries()) {
    tick = Math.max(tick, Date.UTC(2009, 0, 1, 0, minute));
    const a = Array.isArray(action) ? { kind: "acquire" as const, basket: action } : action;
    switch (a.kind) {
      case "acquire": {
        const items = a.basket.map((x) => {
          if (x.kind !== "buy" || x.count !== 1) throw Error("Expected single purchases");
          return x.item;
        });
        if (acquire === gatherPair) carried = Hero.read(seat().slot);
        required(acquire)({ view, field, menu, step, pickup }, items);
        if (carried) compareInventory(Hero.read(seat().slot), carried);
        break;
      }
      case "talk": {
        field({ kind: "examine" });
        act();
        let answered = 0,
          given = 0,
          spoke = false;
        for (let i = 0; i < 200 && !view().controlled; i++) {
          const p = view().prompt;
          if (p?.kind === "dialogue" && p.prompt !== "time") {
            expect(p.npc).toBe(route.npc);
            spoke = true;
            const choice =
              p.prompt === "page" || p.prompt === "close" ? "continue" : required(a.answers[answered++]);
            field({ kind: "reply", choice });
          } else if (p?.kind === "item") {
            recover();
            field({ kind: "give", ...required(a.item) });
            given++;
          } else act();
        }
        expect(spoke).toBeTrue();
        expect(view().controlled).toBeTrue();
        expect(answered).toBe(a.answers.length);
        expect(given).toBe(Number(!!a.item));
        break;
      }
      case "walk":
        for (const buttons of a.buttons) {
          if (buttons & 240) {
            const direction = (buttonYaw(buttons) + a.camera + 25736) % 25736;
            act({ id: String(++n), revision: room.revision, type: "walk", direction, steps: 1 });
          }
          if (buttons & 1) field({ kind: "examine" });
          act();
        }
        break;
      case "gesture": {
        field({ kind: "gesture", slot: null });
        expect(view().controlled).toBeFalse();
        for (let i = 0; i < 4; i++) {
          act();
          expect(view().prompt).toBeUndefined();
          expect(view().controlled).toBeFalse();
        }
        recover();
        field({ kind: "gesture", slot: a.slot });
        act();
        let event = false;
        for (let i = 0; i < 1600 && !view().controlled; i++) {
          const p = view().prompt;
          if (p?.kind === "event") {
            if (!event) recover();
            event = true;
            if (p.message !== undefined && p.prompt !== "time") {
              field({ kind: "reply", choice: "continue" });
              continue;
            }
          }
          act();
        }
        expect(event).toBe(!!a.event);
        expect(view().controlled).toBeTrue();
        break;
      }
      case "counter":
        field({ kind: "examine" });
        act();
        expect(view().prompt).toMatchObject({ kind: "service", name: "shop", busy: false });
        recover();
        menu({ kind: "buy", item: a.item, count: 1, recipient: "bag", equip: [] });
        menu({ kind: "leaveShop" });
        break;
      case "equip":
        menu({ kind: "openMenu" });
        menu(a);
        menu({ kind: "closeMenu" });
        break;
      case "reload": {
        field({ kind: "save" });
        recover();
        const card = required(accounts.hero(id, hero)?.save ?? undefined);
        expect(importCard(card).quick).toBeTruthy();
        ({ id, hero, room } = open(card));
        tick = 0;
        break;
      }
      default:
        throw Error(`Unexpected quest step ${a.kind}`);
    }
    recover();
    const { x, y, z, yaw } = required(view().seats[0]);
    yield {
      index,
      actual: Hero.read(seat().slot),
      kind: a.kind,
      pose: [x, y, z, yaw],
    };
  }
}

function check(loaded: RoomRules, route: Route, observed: Pick<Observation, "card" | "movement">[]) {
  expect(observed).toHaveLength(route.steps.length);
  for (const { index, actual, kind, pose } of play(loaded, route)) {
    const step = required(observed[index]);
    if (kind === "walk") expect(pose).toEqual(required(step.movement?.at(-1)));
    const expected = importCard(decode(step.card)).hero;
    compare(actual, expected, route.quest, `${route.name} ${index} ${kind}`);
  }
}

const { DQIX_ROM: path, DQIX_JOINED_TRIAL: dir } = process.env;
if (!path || !dir || !process.env.DQIX_STORY_TRIAL) test.skip("room quests", () => {});
else {
  const { room: loaded, places } = loadWorld(path, process.env.DQIX_STORY_TRIAL);
  const read = (name: string) => JSON.parse(readFileSync(join(dir, "..", name), "utf8"));
  const untouched: Record<number, string[]> = read("quest-starts-1/untouched.json");
  const routes: Route[] = read("quest-exchange-1/quests.inputs.json");
  const observed: Observation[][] = read("quest-exchange-1/quests.observed.json");
  test("an imported card trades two held items across a repeat and two cold starts", () => {
    const route = required(routes[0]);
    expect(untouched[route.quest]).toContain(Bun.SHA256.hash(decode(route.start), "hex"));
    check(loaded, route, required(observed[0]));
  });
  // In the original, both hand-ins still consume one item and complete even
  // with no room for the coin. Each balance has its own original replay.
  for (const balance of [9_999_998, 9_999_999]) {
    test(`repeat exchange starting with ${balance} gold`, () => {
      const route = required(routes[0]);
      const start = decode(route.start);
      const h = required(importCard(start).quick ?? undefined);
      h.gold = balance;
      start.set(h.seal(), slotSize);
      const cards: string[] = read(`quest-wallet-1/${balance}.json`);
      check(
        loaded,
        { ...route, start: start.toString("base64") },
        cards.map((card) => ({ card })),
      );
    });
  }
  test("a cold save between acceptance and the item picker keeps the active objective", () => {
    const route = required(routes[0]);
    const [decline, accept, , reload] = route.steps;
    const steps = [required(decline), required(accept), required(reload)];
    const original = required(observed[0]);
    const active = required(original[1]);
    expect(importCard(decode(active.card)).hero.questStage(route.quest)).toBe(2);
    check(loaded, { ...route, steps }, [required(original[0]), active, active]);
  });

  const [walk]: Route[] = read("quest-walk-1/quests.inputs.json");
  const [market]: Observation[][] = read("quest-walk-1/quests.observed.json");
  test("walk to the shop, buy, return, equip and turn in only once", () => {
    const route = required(walk),
      reference = required(market);
    expect(untouched[route.quest]).toContain(Bun.SHA256.hash(decode(route.start), "hex"));
    // Speak again after the cold import. A completed one-time quest cannot pay twice.
    const handIn = required(route.steps.at(-2));
    check(loaded, { ...route, steps: [...route.steps, handIn] }, [...reference, required(reference.at(-1))]);
  });
  const limits: Route[] = read("quest-equipment-1/quests.inputs.json");
  const results: Observation[][] = read("quest-equipment-1/quests.observed.json");
  for (const [i, count] of [98, 99].entries()) {
    test(`market reward with a stack of ${count}`, () => {
      // Only take the starting card from the limit case. Its recording supplied
      // the gear, so use the full market walk and its own price and quest dates.
      const route = required(walk),
        start = required(limits[i]).start;
      const reference = required(results[i]);
      const award = required(reference.at(-2)).effects.find((e) => e.type === "inventory");
      if (award?.type !== "inventory") throw Error("Missing reward");
      const item = required(loaded.items.get(award.id));
      expect(itemCount(importCard(decode(start)).hero, item)).toBe(count);
      expect(award.delta).toBe(99 - count);
      for (const { index, actual } of play(loaded, { ...route, start })) {
        const original = importCard(decode(required(required(market)[index]).card)).hero;
        expect(actual.quest(route.quest)).toEqual(original.quest(route.quest));
        expect(actual.questRecords).toEqual(original.questRecords);
        expect(actual.gold).toBe(original.gold);
        const offset = index - route.steps.length;
        if (offset < -2) expect(itemCount(actual, item)).toBe(count);
        else {
          const limit = importCard(decode(required(reference.at(offset)).card)).hero;
          expect(actual.bag).toEqual(limit.bag);
          expect(actual.equipmentBag).toEqual(limit.equipmentBag);
          expect(itemCount(actual, item)).toBe(99);
        }
      }
    });
  }

  const shops: Route[] = read("quest-shop-1/quests.inputs.json");
  const receipts: Observation[][] = read("quest-shop-1/quests.observed.json");
  for (const count of [0, 98, 99]) {
    test(`three-item delivery from two live shops, reward stack ${count}`, () => {
      const i = shops.findIndex((r) => r.name === `b5-${count}`);
      const route = required(shops[i]),
        reference = required(receipts[i]);
      const start = decode(route.start);
      if (!count) expect(untouched[route.quest]).toContain(Bun.SHA256.hash(start, "hex"));
      const reward = required(reference.at(-2)).effects.find((e) => e.type === "inventory" && e.delta >= 0);
      if (reward?.type !== "inventory") throw Error("Missing reward");
      const prize = required(loaded.items.get(reward.id));
      expect(itemCount(importCard(start).hero, prize)).toBe(count);
      // The next offer from this resident is a different quest. Decline it.
      const decline = required(route.steps[0]);
      for (const { index, actual, kind } of play(
        loaded,
        { ...route, steps: [...route.steps, decline] },
        twoShops,
      )) {
        const original = importCard(
          decode(required(reference[Math.min(index, reference.length - 1)]).card),
        ).hero;
        if (index < 3) compare(actual, original, route.quest, kind);
        else {
          // The reference bought the same basket at a staged counter. The
          // ordinary trip also advances the story and spends two travel items.
          compareQuest(actual, original, route.quest);
          expect(actual.story).toEqual({ ...original.story, chapter: 4, step: 1 });
          const bag = original.bag;
          const slot = bag.ids.indexOf(wing);
          bag.counts[slot] = required(bag.counts[slot]) - 2;
          compareInventory(actual, original);
          expect(itemCount(actual, prize)).toBe(kind === "acquire" ? count : Math.min(count + 1, 99));
        }
      }
    });
  }

  for (const count of [0, 98, 99]) {
    test(`gather two deliveries, turn in one per cold start, reward stack ${count}`, () => {
      const i = shops.findIndex((r) => r.name === `b1-${count}`);
      const route = required(shops[i]),
        reference = required(receipts[i]);
      const start = decode(route.start);
      if (!count) expect(untouched[route.quest]).toContain(Bun.SHA256.hash(start, "hex"));
      const handIn = required(reference[4]).effects;
      const cost = handIn.find((e) => e.type === "inventory" && e.delta === -1);
      const award = handIn.find((e) => e.type === "inventory" && e.delta >= 0);
      if (cost?.type !== "inventory" || award?.type !== "inventory") throw Error("Missing delivery");
      const ingredient = required(loaded.items.get(cost.id)),
        prize = required(loaded.items.get(award.id));
      const initial = importCard(start).hero;
      expect(itemCount(initial, prize)).toBe(count);
      expect(itemCount(initial, ingredient, true)).toBe(0);
      // Leave right after accepting. The walk uses the minute the recorded
      // shopper spent waiting. On repeat we already have the second item.
      const indices = [0, 1, 2, 3, 4, 5, 6, 7, 10, 11];
      const steps = indices.map((j) => {
        const s = required(route.steps[j]);
        return j === 2 || j === 3 ? { ...s, minute: 0 } : s;
      });
      let previous = initial;
      for (const { index, actual, kind } of play(loaded, { ...route, steps }, gatherPair)) {
        const j = required(indices[index]);
        const original = importCard(decode(required(reference[j]).card)).hero;
        if (j < 3) compare(actual, original, route.quest, kind);
        else {
          compareQuest(actual, original, route.quest);
          const deliveries = Number(j >= 4) + Number(j >= 10);
          expect(itemCount(actual, ingredient, true)).toBe(2 - deliveries);
          expect(itemCount(actual, prize)).toBe(itemCount(original, prize));
          expect(itemCount(actual, prize)).toBe(Math.min(99, count + deliveries));
          expect(actual.story).toEqual(original.story);
          if (kind !== "acquire") {
            // Apply just the original hand-in costs and capped reward on
            // top of this player's own loot, never the shopper's balance.
            if (j === 4 || j === 10) {
              takeItem(previous, ingredient, 1, true);
              if (itemCount(previous, prize) < 99) giveItem(previous, prize, 1);
            }
            compareInventory(actual, previous);
          }
        }
        previous = actual;
      }
    });
  }

  const [gesture]: Route[] = read("quest-gesture-1/quests.inputs.json");
  const order = readTricks(places.rom);
  for (const control of ["untouched", "wrong", "chain", "limit"] as const) {
    test(`gesture unlock, repeat after cold reload and counters (${control})`, () => {
      const route = required(gesture);
      const reference: string[] = read(`quest-gesture-room-1/${control}.json`);
      const start = decode(route.start);
      expect(untouched[route.quest]).toContain(Bun.SHA256.hash(start, "hex"));
      const h = importCard(start).hero;
      const before = availableTricks(h, order);
      const counters = [
        [0x64, 12],
        [0xb8, 0],
      ] as const;
      const count = (hero: Hero) =>
        counters.map(([at, shift]) => (Buffer.from(hero.records).readUInt32LE(at) >>> shift) & 1023);
      expect(count(h)).toEqual([0, 0]);
      // Only up is equipped on the original card. Left can play a different
      // trick, and down can chain it with the requested one in second place.
      if (control === "wrong" || control === "chain") {
        const other = required(before.find((id) => id > 0 && id !== h.tricks[0]));
        expect(assignTrick(h, order, control === "wrong" ? 1 : 3, other).kind).toBe("trick");
        if (control === "chain") expect(assignTrick(h, order, 4, required(h.tricks[0])).kind).toBe("trick");
      }
      if (control === "limit") {
        const b = Buffer.from(h.records.buffer, h.records.byteOffset);
        for (const [at, shift] of counters) b.writeUInt32LE((b.readUInt32LE(at) | (1022 << shift)) >>> 0, at);
      }
      if (control !== "untouched") start.set(h.seal(), slotSize);
      const [decline, accept, retry, perform, reload] = route.steps;
      const step = required(perform),
        action = step.action;
      if (Array.isArray(action) || action.kind !== "gesture") throw Error("Missing gesture");
      const use = (slot: number) => ({
        ...step,
        action: { kind: "gesture" as const, slot, area: action.area },
      });
      const steps = [
        required(decline),
        required(accept),
        required(retry),
        use(1),
        control === "chain" ? { ...step, action: { ...action, slot: 3 } } : step,
        required(reload),
        use(action.slot),
      ];
      expect(reference).toHaveLength(steps.length);
      for (const { index, actual, kind } of play(loaded, {
        ...route,
        start: start.toString("base64"),
        steps,
      })) {
        const expected = importCard(decode(required(reference[index]))).hero;
        compare(actual, expected, route.quest, kind);
        // The one-time reward is a new trick, with no item or wallet change.
        expect(availableTricks(actual, order)).toHaveLength(before.length + Number(index >= 4));
        expect(count(actual)).toEqual(count(expected));
      }
    });
  }
}
