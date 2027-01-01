import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { angle } from "@dqix/rom/contact";
import { string } from "@dqix/rom/strings";
import type { FieldAction } from "@dqix/wire/room";
import { learnRecipe, readRecipes, recipeState } from "@dqix/world/alchemy";
import { area, quickSave } from "@dqix/world/field/trip";
import { Hero, slotSize } from "@dqix/world/hero";
import { addStack, itemCount } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { readInn } from "@dqix/world/services";
import { counter } from "../../src/next/counter.ts";
import { loadWorld } from "../../src/next/load.ts";
import { harness } from "./harness.ts";
import { draws } from "./simulate.ts";

type Player = ReturnType<ReturnType<typeof harness>["player"]>;
function send(p: Player, id: string, action: FieldAction) {
  p.send({ type: "field", id, revision: p.open().revision, action });
}
function approach(p: Player, index: number) {
  p.edit((t) => {
    const { actor, placement } = required(t.people[index]);
    const [x = 0, z = 0, u = 0, v = 0] = required(placement.trigger[0]);
    Object.assign(t.leader, { x: (x + u) >> 1, z: (z + v) >> 1 });
    t.leader.yaw = t.leader.target = angle(actor.point.x - t.leader.x, actor.point.z - t.leader.z);
  });
  send(p, "examine", { kind: "examine" });
}
const { DQIX_CARTRIDGE: dir, DQIX_ROM: path, DQIX_PARTY_SAVES: saves } = process.env;
if (!dir || !path || !saves || !process.env.DQIX_STORY_TRIAL) test.skip("service desks", () => {});
else {
  const world = loadWorld(path, process.env.DQIX_STORY_TRIAL);
  const { room: loaded, places: data } = world;
  const card = read(join(saves, "1.sav"));
  function character(id: number) {
    const copy = new Uint8Array(card);
    const h = importCard(copy).hero;
    h.gold = 12345 + id;
    h.playerId[0] = id;
    copy.set(h.seal(), h.quick ? slotSize : 0);
    return copy;
  }
  for (const rare of [false, true])
    test(
      rare
        ? "a rare result commits with one card and receipt before reveal"
        : "manual mixing survives a pause and consumes ingredients once",
      () => {
        const recipes = readRecipes(data.rom);
        const recipe = required([...recipes.values()].find((r) => r.base <= 0 && r.variant > 0 === rare));
        const input = character(6),
          h = importCard(input).hero;
        for (const { item, count } of recipe.ingredients) addStack(h, required(data.items.get(item)), count);
        if (rare) learnRecipe(h, recipe);
        input.set(h.seal(), h.quick ? slotSize : 0);
        using t = harness(loaded, input);
        const p = t.player("a");
        const player = () => Hero.read(p.seat().slot);
        const first = required(recipe.ingredients[0]),
          component = required(data.items.get(first.item));
        const count = () => itemCount(player(), component, true),
          initial = count();
        const card = () =>
          required(
            t.db
              .query<{ save: Uint8Array; backup: Uint8Array | null }, []>(
                "SELECT save,backup FROM heroes WHERE id='a'",
              )
              .get() ?? undefined,
          );
        const before = card().save;
        const start: FieldAction = rare
          ? { kind: "recipe", recipe: recipe.id, count: 1 }
          : { kind: "manual", ingredients: recipe.ingredients };
        send(p, "early", start);
        expect(t.rooms.receipt(p.id, "early")?.reason).toBe("choice");
        p.edit((t) => {
          t.scene = { type: "service", name: "alchemy", args: [] };
        });
        if (rare) {
          send(p, "ask", start);
          send(p, "cancel", { kind: "cancelMix" });
          expect(p.seat().serviceWait).toBeUndefined();
          expect(count()).toBe(initial);
        }
        send(p, "make", start);
        send(p, "make", start);
        expect(t.rooms.receipt(p.id, "make")?.reason).toBeUndefined();
        const wait = p.seat().serviceWait;
        if (!wait || !("mix" in wait)) throw Error("Not mixing");
        const result = wait.mix.result;
        expect(wait.mix.phase).toBe(rare ? "confirm" : "mix");
        expect(count()).toBe(initial);
        send(p, "exit", { kind: "close" });
        expect(t.rooms.receipt(p.id, "exit")?.reason).toBe("choice");
        if (rare) {
          expect(t.timers.size).toBe(1);
          t.advance();
          expect(p.seat().serviceWait).toEqual(wait);
          expect(count()).toBe(initial);
          expect(JSON.stringify(p.events).includes('"result":')).toBeFalse();
          send(p, "confirm", { kind: "confirmMix" });
          send(p, "confirm", { kind: "confirmMix" });
          expect(t.rooms.receipt(p.id, "confirm")?.reason).toBeUndefined();
          expect(Buffer.compare(required(card().backup ?? undefined), before)).toBe(0);
          expect(recipeState(importCard(card().save).hero, result).made).toBeTrue();
          expect(count()).toBe(initial - first.count);
        }
        for (let i = 0; i < 12; i++) t.advance();
        expect(p.seat().serviceWait).toBeDefined();
        t.sessions.disconnect(p.peer);
        t.sessions.connect(p.peer);
        t.advance();
        expect(p.seat().serviceWait).toBeUndefined();
        expect(recipeState(player(), result).made).toBeTrue();
        expect(count()).toBe(initial - first.count);
        send(p, "again", { kind: "confirmMix" });
        expect(t.rooms.receipt(p.id, "again")?.reason).toBe("choice");
        expect(count()).toBe(initial - first.count);
        if (!rare) expect(Buffer.compare(card().save, before)).toBe(0);
      },
    );
  test("a staffed change applies at the original update, survives a pause and locks the desk through recovery", () => {
    using t = harness(loaded, character(5));
    const p = t.player("a");
    const member = 0;
    const owner = () => {
      const h = Hero.read(p.seat().slot);
      return h.party(h.order.indexOf(member));
    };
    const original = owner().vocation;
    const job = original === 1 ? 2 : 1;
    const change = { kind: "change", member, job } as const;
    send(p, "early", change);
    expect(t.rooms.receipt(p.id, "early")?.reason).toBe("choice");
    p.edit((t) => {
      t.scene = { type: "service", name: "abbey", args: [] };
    });
    send(p, "same", { ...change, job: original });
    expect(t.rooms.receipt(p.id, "same")?.reason).toBe("choice");
    send(p, "change", change);
    expect(p.seat().serviceWait).toBeDefined();
    for (let i = 0; i < 70; i++) t.advance();
    expect(owner().vocation).toBe(original);
    t.advance();
    expect(owner().vocation).toBe(job);
    send(p, "leave", { kind: "close" });
    expect(t.rooms.receipt(p.id, "leave")?.reason).toBe("choice");
    t.sessions.disconnect(p.peer);
    t.sessions.connect(p.peer);
    send(p, "change", change);
    for (let i = 71; i < 187; i++) t.advance();
    expect(p.seat().serviceWait).toBeUndefined();
    expect(owner().stat("hp")).toBe(owner().stat("maxHp"));
    expect(owner().stat("mp")).toBe(owner().stat("maxMp"));
    send(p, "end", { kind: "close" });
    expect(p.trip().scene.type).toBe("field");
  });
  test("a scripted pickup can only be taken once and other residents still talk", () => {
    const input = character(3);
    const h = importCard(input).hero;
    h.quick = true;
    h.map = 204;
    h.story = { ...h.story, chapter: 11, step: 5, subStep: 1 };
    h.flags.set(324, false);
    const { point, yaw } = area(data, h.map).layout.start;
    h.setPosition({ ...point, facing: yaw });
    input.set(h.seal(), slotSize);
    using t = harness(loaded, input);
    const p = t.player("a");
    const item = required(data.items.get(13608));
    const count = (player: Player) => itemCount(Hero.read(player.seat().slot), item);
    const before = count(p);
    const index = p.trip().people.findIndex((a) => a.npc === 231);
    approach(p, index);
    t.advance();
    expect(p.trip().scene).toMatchObject({ type: "event", id: 0xcf1c });
    const flags = required(p.trip().people[index]).actor.flags;
    expect(flags & 0x8000).toBe(0);
    for (let i = 0; i < 90 && !p.seat().showing?.page; i++) t.advance();
    expect(count(p)).toBe(before);
    send(p, "continue", { kind: "reply", choice: "continue" });
    for (let i = 0; i < 90 && p.trip().scene.type === "event"; i++) t.advance();
    expect(p.trip().scene.type).toBe("field");
    expect(p.trip().prompt).toBeNull();
    expect(required(p.trip().people[index]).actor.flags).toBe(flags | 0x8000);
    expect(Hero.read(p.seat().slot).flags.has(324)).toBeTrue();
    expect(count(p)).toBe(before + 1);
    function repeat(player: Player, id: string) {
      send(player, id, { kind: "examine" });
      t.advance();
      expect(required(t.rooms.receipt(player.id, id)).reason).toBeUndefined();
      expect(player.trip().scene.type).toBe("field");
      expect(player.trip().prompt).toBeNull();
      expect(count(player)).toBe(before + 1);
    }
    repeat(p, "immediate");
    for (let i = 0; i < 60; i++) t.advance();
    repeat(p, "delayed");
    const taken = p.open();
    t.sessions.disconnect(p.peer);
    t.sessions.connect(p.peer);
    expect(p.open()).toEqual(taken);
    repeat(p, "reconnected");

    const saved = quickSave(input, Hero.read(p.seat().slot), p.trip(), "solo");
    if (saved.kind !== "saved") throw Error(saved.reason);
    const nearest = importCard(saved.card).hero.nearestNpcId;
    expect(p.trip().people.some((a) => a.npc === nearest && !(a.actor.flags & 0x8000))).toBeTrue();
    const cold = t.player("b", h.map, saved.card);
    expect(cold.trip().people.some((a) => a.npc === 231)).toBeFalse();
    repeat(cold, "cold");

    p.edit((trip) => {
      const { actor } = required(trip.people.find((a) => a.npc === 118));
      Object.assign(trip.leader, actor.point, { z: actor.point.z - 5120, yaw: 0, target: 0 });
    });
    send(p, "talk", { kind: "examine" });
    t.advance();
    expect(p.trip().scene).toMatchObject({ type: "dialogue", npc: 118 });
  });
  test("a quick save stores the latest position, preserves the log and advances the backup once", () => {
    using t = harness(loaded, character(3));
    const p = t.player("a");
    const card = () =>
      required(
        t.db
          .query<{ save: Uint8Array; backup: Uint8Array | null }, []>(
            "SELECT save,backup FROM heroes WHERE id='a'",
          )
          .get() ?? undefined,
      );
    const before = card().save;
    p.send({ type: "walk", revision: p.open().revision, id: "step", direction: 0, steps: 4 });
    for (let i = 0; i < 4; i++) t.advance();
    p.send({ type: "menu", revision: p.open().revision, id: "pause", action: { kind: "openMenu" } });
    send(p, "save", { kind: "save" });
    send(p, "save", { kind: "save" });
    const after = card(),
      quick = required(importCard(after.save).quick ?? undefined);
    expect(Buffer.compare(required(after.backup ?? undefined), before)).toBe(0);
    expect(Buffer.compare(before.subarray(0, slotSize), after.save.subarray(0, slotSize))).toBe(0);
    const { x, y, z, yaw: facing } = p.trip().leader;
    expect(quick.position).toEqual({ x, y, z, facing });
    expect(quick.map).toBe(p.seat().map);
    expect(t.rooms.receipt("a", "save")?.reason).toBeUndefined();
    p.send({ type: "menu", revision: p.open().revision, id: "resume", action: { kind: "closeMenu" } });
    const q = t.player("b");
    t.sessions.join(p.id, q.id);
    send(p, "together", { kind: "save" });
    send(q, "together", { kind: "save" });
    expect(t.rooms.receipt("a", "together")?.reason).toBe("choice");
    expect(t.rooms.receipt("b", "together")?.reason).toBe("choice");
    expect(Buffer.compare(card().save, after.save)).toBe(0);
  });
  test("four players bank independently during a Visit, including lost replies and retries", () => {
    using t = harness(loaded, character(1), true);
    const host = t.player("a");
    const players = [host];
    for (const id of ["b", "c", "d"]) {
      const guest = t.player(id, host.seat().map, character(players.length + 1));
      t.sessions.join(host.id, guest.id);
      players.push(guest);
    }
    const before = players.map((p) => Hero.read(p.seat().slot)),
      paid = new Map<string, number>();
    const random = draws(148);
    const visitor = required(players[1]);
    approach(visitor, 8);
    t.advance();
    expect(visitor.trip().scene).toMatchObject({ type: "service", name: "bank" });
    const waiting = visitor.trip(),
      start = host.trip();
    host.send({ type: "walk", revision: host.open().revision, id: "walking", direction: 0, steps: 4 });
    for (let i = 0; i < 4; i++) t.advance();
    expect(Bun.deepEquals(host.trip().leader, start.leader)).toBeFalse();
    expect(visitor.trip().tick).toBe(waiting.tick);
    expect(host.events.some((e) => e.type === "snapshot" && e.prompt)).toBeFalse();
    for (const p of players) if (p !== visitor) approach(p, 8);
    t.advance();
    for (const p of players) expect(p.trip().scene).toMatchObject({ type: "service", name: "bank" });
    for (let i = 0; i < 16; i++) {
      const p = required(players[random(4)]);
      const action = { kind: "deposit", amount: 1000 } as const;
      const key = String(i);
      send(p, key, action);
      expect(required(t.rooms.receipt(p.id, key)).reason).toBeUndefined();
      paid.set(p.id, (paid.get(p.id) ?? 0) + 1000);
      t.sessions.disconnect(p.peer);
      expect(t.timers.size).toBe(1);
      t.advance();
      t.sessions.connect(p.peer);
      send(p, key, action);
    }
    expect(paid.size).toBe(4);
    for (const p of players) send(p, "close", { kind: "close" });
    expect(t.sessions.leave(host.id)).toBeTrue();
    for (const [i, p] of players.entries()) {
      const h = Hero.read(p.seat().slot),
        old = required(before[i]);
      expect(h.gold).toBe(old.gold - required(paid.get(p.id)));
      expect(h.bank).toBe(old.bank + required(paid.get(p.id)));
    }
  });
  for (const away of ["host", "guest"])
    test(`an absent ${away} at the bank cannot trap the other player`, () => {
      using t = harness(loaded, character(3));
      const host = t.player("a"),
        guest = t.player("b");
      const [visitor, present] = away === "host" ? [host, guest] : [guest, host];
      t.sessions.join(host.id, guest.id);
      approach(visitor, 8);
      t.advance();
      send(visitor, "paid", { kind: "deposit", amount: 1000 });
      const paid = Hero.read(visitor.seat().slot);
      t.sessions.disconnect(visitor.peer);
      const turn = required(present.events.findLast((e) => e.type === "roster")).continueTurn;
      expect(turn).toBeTruthy();
      present.send({ type: "continue", turn });
      expect(guest.open().seats).toHaveLength(1);
      expect(guest.seat().home).toBeNull();
      expect(guest.trip().scene.type).toBe("field");
      expect(Hero.read(visitor.seat().slot).gold).toBe(paid.gold);
      expect(Hero.read(visitor.seat().slot).bank).toBe(paid.bank);
    });

  test("a delayed bank transfer cannot apply to the next visit to the same counter", () => {
    using t = harness(loaded, character(3));
    const p = t.player("a");
    approach(p, 8);
    t.advance();
    const old = {
      type: "field",
      revision: p.open().revision,
      choice: p.seat().choice,
      id: "delayed",
      action: { kind: "deposit", amount: 1000 },
    };
    send(p, "close", { kind: "close" });
    send(p, "again", { kind: "examine" });
    t.advance();
    expect(p.trip().scene).toMatchObject({ type: "service", name: "bank" });
    const gold = Hero.read(p.seat().slot).gold;
    p.send(old);
    expect(t.rooms.receipt(p.id, old.id)?.reason).toBe("stale");
    expect(Hero.read(p.seat().slot).gold).toBe(gold);
    send(p, "now", { kind: "deposit", amount: 1000 });
    expect(Hero.read(p.seat().slot).gold).toBe(gold - 1000);
  });

  test("an actual bank counter binds the owner's choice, retry and private balance", () => {
    using t = harness(loaded, character(3));
    const p = t.player("a"),
      other = t.player("b");
    send(p, "remote", { kind: "deposit", amount: 1000 });
    expect(t.rooms.receipt(p.id, "remote")?.reason).toBe("choice");
    approach(p, 8);
    t.advance();
    expect(p.trip().scene).toMatchObject({ type: "service", name: "bank" });
    const old = Hero.read(p.seat().slot);
    for (let i = 0; i < 2; i++) send(p, "save", { kind: "deposit", amount: 1000 });
    const h = Hero.read(p.seat().slot);
    expect(h.bank).toBe(old.bank + 1000);
    expect(h.gold).toBe(old.gold - 1000);
    expect(other.events.some((e) => e.type === "snapshot" && e.prompt)).toBeFalse();
    send(p, "done", { kind: "close" });
    expect(p.trip().scene.type).toBe("field");
  });
  test("a booked stay survives disconnect and charges only when the wait ends", () => {
    const save = new Uint8Array(read(join(dir, "field/inn/input.sav")));
    const { hero } = importCard(save);
    for (let i = 2; i < hero.order.length; i++) hero.party(i).setStat("hp", 0);
    save.set(hero.seal(), hero.quick ? slotSize : 0);
    using t = harness(loaded, save);
    const p = t.player("a");
    approach(p, 2);
    t.advance();
    const scene = p.trip().scene;
    if (scene.type !== "service" || scene.name !== "inn") throw Error("Expected inn counter");
    const h = Hero.read(p.seat().slot);
    const { npc, offset } = required(scene.counter);
    const story = required(loaded.field.desks).script(area(data, h.map), p.seat(), {
      size: h.order.length,
      visiting: false,
    });
    const file = story.talk(npc, h.story.chapter);
    const line = string(new Uint8Array(file.buffer, file.byteOffset, file.byteLength), offset);
    const price = 2 * readInn(data.rom, required(scene.args[0])).pricePerGuest;
    for (const language of [1, 2, 3, 4, 5]) {
      const offer = counter(world, h, scene, undefined, language, String, undefined);
      if (language === 1)
        expect(offer.text).toBe(required(line.split("<INN=")[0]).replace("<val_2>", String(price)));
      expect(offer.text.replace(/<[^>]+>/g, "").match(/\d+/g)).toEqual([String(price)]);
    }
    send(p, "sleep", { kind: "stay", until: "day" });
    expect(p.seat().serviceWait).toBeTruthy();
    for (let i = 0; i < 31 + 90; i++) t.advance();
    t.sessions.disconnect(p.peer);
    t.sessions.connect(p.peer);
    expect(Hero.read(p.seat().slot).gold).toBe(h.gold);
    t.advance();
    expect(Hero.read(p.seat().slot).gold).toBe(h.gold - price);
    for (let i = 0; i < 45; i++) t.advance();
    expect(p.seat().serviceWait).toBeUndefined();
    send(p, "sleep", { kind: "stay", until: "day" });
    expect(p.seat().serviceWait).toBeUndefined();
  });
  test("a canvassed guest can be dismissed only at the inn desk, once", () => {
    using t = harness(loaded, character(1));
    const p = t.player("a"),
      q = t.player("b", p.seat().map, character(2));
    const room = required(t.rooms.meet(p.id, q.id, 100));
    t.sessions.changed(room);
    const number = required(p.events.findLast((e) => e.type === "snapshot")?.guests?.[0]);
    const dismiss = { type: "dismissGuest", revision: room.revision, number };
    p.send({ ...dismiss, id: "remote" });
    expect(t.rooms.receipt(p.id, "remote")?.reason).toBe("choice");
    approach(p, 13);
    t.advance();
    expect(p.trip().scene).toMatchObject({ type: "service", name: "reception" });
    const previous = Hero.read(p.seat().slot);
    p.send({ ...dismiss, id: "here" });
    expect(t.rooms.receipt(p.id, "here")?.reason).toBeUndefined();
    send(p, "done", { kind: "close" });
    expect(Hero.read(p.seat().slot).occupants).toBe(previous.occupants - 1);
    expect(t.rooms.meet(p.id, q.id, 200)).toBeUndefined();
  });
}
