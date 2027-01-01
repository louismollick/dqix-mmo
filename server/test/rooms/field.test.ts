import { expect, spyOn, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { BattleUpdate } from "@dqix/wire/battle";
import { commandTick } from "@dqix/wire/battle-events";
import { validField } from "@dqix/wire/field";
import type { MenuRequest } from "@dqix/wire/menu";
import { type ActionReply, FRAME_MS } from "@dqix/wire/messages";
import type { FieldAction, FightRequest, RoomMessage } from "@dqix/wire/room";
import { Decoder } from "@dqix/wire/stream";
import { panelItems } from "@dqix/world/battle/arena";
import { advance, joint, resolve, wait } from "@dqix/world/battle/battle";
import { options as battleOptions, jointMoves } from "@dqix/world/battle/options";
import { settle } from "@dqix/world/battle/rewards";
import { calendar } from "@dqix/world/counters";
import { battleZone, encounterGroups } from "@dqix/world/field/encounters";
import type { Container } from "@dqix/world/field/loot";
import { zone } from "@dqix/world/field/map";
import { appear } from "@dqix/world/field/monsters";
import { fieldStep } from "@dqix/world/field/roam";
import { changeArea, sceneStep } from "@dqix/world/field/scene";
import * as spawning from "@dqix/world/field/spawn";
import { advanceTime, area, arrive, ground, quickSave, resumeField, walk } from "@dqix/world/field/trip";
import { previewRewards } from "@dqix/world/fights";
import { Hero, slotSize } from "@dqix/world/hero";
import { giveItem, itemCount } from "@dqix/world/items";
import { records, required } from "@dqix/world/records";
import { step } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { FieldView } from "../../../client/src/game/field-view.ts";
import { program, ready } from "../../../world/test/kit/reference.ts";
import { restore } from "../../../world/test/restore.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Browser } from "../../src/next/browser.ts";
import { formation } from "../../src/next/encounter.ts";
import { FieldProjection } from "../../src/next/field.ts";
import { start } from "../../src/next/index.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Rooms } from "../../src/next/store.ts";
import { loan, signIn } from "./fixture.ts";
import { harness } from "./harness.ts";
import { digest, draws } from "./simulate.ts";
import { fingerprint, loadRules } from "./strides.ts";

const { DQIX_ROM: path, DQIX_PARTY_SAVES: dir } = process.env;
if (!path || !process.env.DQIX_STORY_TRIAL || !dir) test.skip("room field", () => {});
else {
  const { data, lib, loaded } = loadRules(path);
  const original = readFileSync(join(dir, "f0.sav"));
  const setup = () => harness(loaded, original);
  let browserWorld: ReturnType<typeof loadWorld> | undefined;
  const browserRules = () =>
    (browserWorld ??= loadWorld(required(path), required(process.env.DQIX_STORY_TRIAL)));
  test("a story follower trails four members and survives both kinds of return until dismissed", () => {
    const card = readFileSync(join(dir, "p1.sav"));
    const { hero } = importCard(card);
    const desks = required(loaded.field.desks);
    const group = { visiting: false, size: hero.order.length };
    const seeds = { seed: 37, hi: 2, lo: 9 };
    const projection = new FieldProjection(browserRules().places);
    const room = projection.layout(1300);
    hero.quick = true;
    hero.map = room.id;
    hero.story = { chapter: 4, step: 5, subStep: 1, progress: 35 };
    hero.setPosition({ ...room.layout.start.point, facing: room.layout.start.yaw });
    const trip = required(loaded.field.open(hero, seeds) ?? undefined);
    const script = (map: number) => desks.script(projection.layout(map), { home: null, trip: null }, group);
    const before = hero.seal().slice(136, 0x2ccc); // Members, held items, bags and money.
    const now = calendar(0);
    trip.scene = { type: "event", id: 4080 };
    sceneStep(hero, data, room, trip, script(room.id), { type: "finish", event: 4080 }, now);
    expect(trip.scene).toMatchObject({ type: "field" });
    expect(hero.followerKind).toBe(3);
    expect(hero.order.length).toBe(4);
    expect(trip.companions).toHaveLength(3);
    const extra = required(trip.follower ?? undefined);
    expect(extra.pose).toMatchObject({ x: trip.leader.x, z: trip.leader.z, yaw: 0 });
    const terrain = ground(hero, data, room, trip);
    for (let i = 0; i < 50; i++) walk(hero, trip, room, terrain, [], { yaw: 12868 });
    expect(extra.trail.length).toBeGreaterThan(0);
    expect(extra.pose.z).toBeGreaterThan(required(trip.companions.at(-1)).pose.z);
    expect(
      projection.project(hero, trip, 0, true).actors.find((a) => a.id === "follower")?.activity.motion,
    ).toBe(1);
    const copy = restore(trip);
    expect(copy.follower).toEqual(extra);
    copy.scene = { type: "travel", map: 1308, mode: 0, entry: 0 };
    changeArea(hero, data, projection.layout(1308), copy, script(1308), now);
    expect(copy.follower?.trail).toEqual([]);
    expect(copy.follower?.pose).toMatchObject({ x: copy.leader.x, z: copy.leader.z, yaw: extra.pose.yaw });
    const saved = quickSave(card, hero, copy, "solo");
    if (saved.kind !== "saved") throw Error(saved.reason);
    const restored = required(importCard(saved.card).quick ?? undefined);
    expect(saved.card[slotSize + 0x2ce2]).toBe(3);
    const cold = required(loaded.field.open(restored, seeds) ?? undefined);
    const facts = projection.project(restored, cold, 0, true);
    expect(validField(facts)).toBeTrue();
    expect(facts.contacts?.followers).toHaveLength(3);
    expect(facts.actors.find((a) => a.id === "follower")).toMatchObject({
      body: { kind: "npc", scale: 266 },
      activity: { motion: 0 },
      yaw: 0,
    });
    expect(new FieldView(data.rom).render(facts).roots.has("follower")).toBeTrue();

    // The upstairs map asset and its district archive use different casing.
    const upstairs = projection.layout(1305);
    restored.dayTimer = data.cycle.night;
    cold.scene = { type: "travel", map: upstairs.id, mode: 0, entry: 0 };
    changeArea(restored, data, upstairs, cold, script(upstairs.id), now);
    expect(cold.people.map((p) => p.npc)).toEqual([16]);
    const speaker = required(cold.people[0]).actor.point;
    Object.assign(cold.leader, speaker, { z: speaker.z - 4096, yaw: 0 });
    const upstairsSave = quickSave(saved.card, restored, cold, "solo");
    if (upstairsSave.kind !== "saved") throw Error(upstairsSave.reason);
    const reopened = required(importCard(upstairsSave.card).quick ?? undefined);
    const visit = required(loaded.field.open(reopened, seeds) ?? undefined);
    expect(visit.people.map((p) => p.npc)).toEqual([16]);
    const upstairsFacts = projection.project(reopened, visit, 0, true);
    expect(upstairsFacts.actors.map((a) => a.id)).toEqual(expect.arrayContaining(["npc/0", "follower"]));
    expect(upstairsFacts.contacts?.followers).toHaveLength(3);
    expect(reopened.stepFlags.has(9)).toBeFalse();
    walk(reopened, visit, upstairs, ground(reopened, data, upstairs, visit), [], {
      yaw: null,
      examine: true,
    });
    expect(visit.pending).toMatchObject({ kind: "talk", npc: 16 });
    sceneStep(reopened, data, upstairs, visit, script(upstairs.id), { type: "interact" }, now);
    expect(visit.scene).toMatchObject({ type: "event", id: 4140 });
    expect(reopened.stepFlags.has(9)).toBeTrue();
    expect(reopened.followerKind).toBe(3);
    expect(visit.follower).not.toBeNull();
    expect(visit.companions).toHaveLength(3);
    expect(Bun.deepEquals(reopened.seal().slice(136, 0x2ccc), before)).toBeTrue();

    restored.stepFlags.set(14);
    cold.scene = { type: "travel", map: 1312, mode: 0, entry: 0 };
    changeArea(restored, data, projection.layout(1312), cold, script(1312), now);
    expect(restored.followerKind).toBe(0);
    expect(cold.follower).toBeNull();
    expect(
      projection.project(restored, cold, 0, "stage").actors.some((a) => a.id === "follower"),
    ).toBeFalse();
    expect(Bun.deepEquals(restored.seal().slice(136, 0x2ccc), before)).toBeTrue();
  });

  test("regular and quick starts use the field startup path; guests arrive in the host's field", () => {
    const card = readFileSync(join(dir, "1.sav"));
    const regular = required(importCard(card).log ?? undefined);
    const seed = { seed: 37, hi: 2, lo: 9 };
    const start = Hero.read(regular.seal());
    const held = required(loaded.field.open(start, seed) ?? undefined);
    const saved = quickSave(card, start, held, "solo");
    if (saved.kind !== "saved") throw Error(saved.reason);
    const quick = required(importCard(saved.card).quick ?? undefined);
    const reference = program();
    for (const hero of [regular, quick]) {
      const other = Hero.read(hero.seal());
      const trip = loaded.field.open(hero, seed);
      const direct = resumeField(other, data, area(data, other.map), {
        random: { seed: 37 },
        field: { hi: 2, lo: 9 },
        tick: 0,
        clock: { index: 0, seconds: 60 },
        repel: null,
        cooldown: 0,
      });
      expect(Bun.deepEquals(trip, direct)).toBeTrue();
      // Placement alone doesn't run the cold-start offer pass. Supply only those
      // quest bits from an independent boot and still compare the entire slot.
      const boot = ready(reference, hero.quick ? saved.card : card);
      const expected = importCard(required(reference.writeQuickSave(boot.memory) ?? undefined)).hero;
      for (let id = 0; id < 204; id++) other.setQuest(id, expected.quest(id));
      expect(Buffer.compare(hero.seal(), other.seal())).toBe(0);
    }
    using t = harness(loaded, original);
    const a = t.player("a"),
      b = t.player("b", quick.map, saved.card);
    const home = b.trip();
    t.sessions.join(a.id, b.id);
    expect(b.trip().place.id).toBe(a.trip().place.id);
    expect(b.trip().leader.x).toBe(a.trip().leader.x + 4096);
    expect(b.trip().leader.z).toBe(a.trip().leader.z);
    expect(Bun.deepEquals(b.seat().home?.trip, home)).toBeTrue();
  });
  test("a guest sea encounter restores as a single shared fight", () => {
    using t = setup();
    function sailing(id: string, steps: number) {
      const card = new Uint8Array(original),
        h = importCard(card).hero;
      h.quick = true;
      h.map = 10000;
      h.flags.set(0x2b);
      h.atSea = true;
      h.seaSteps = steps;
      h.sailTo({ x: 0, y: 0, z: 0 }, 0);
      h.setPosition({ x: 0, y: 0, z: 0, facing: 0 });
      card.set(h.seal(), slotSize);
      return t.player(id, h.map, card);
    }
    const host = sailing("a", 80),
      guest = sailing("b", 0);
    t.sessions.join("a", "b");
    t.advance();
    expect(host.open().fights[0]?.heroes).toEqual(["a", "b"]);
    expect(host.trip().pending?.kind).toBe("battle");
    expect(guest.trip().pending?.kind).toBe("battle");
    expect(guest.open().fights[0]?.battle.owner).toBe(1);
    expect(Bun.deepEquals(host.open().fights[0], guest.open().fights[0])).toBeTrue();

    const room = host.open();
    const fight = required(room.fights[0]);
    const trip = required(room.seats[1]?.trip ?? undefined);
    const ship = required(trip.ship ?? undefined);
    const surface = required(ship.pose.surface);
    const maps = data.list.maps;
    const sea = required(maps.get(battleZone(surface[0])));
    const fallback = required(maps.get(0x75a4));
    const backdrop = () => formation(browserRules(), room, 1, fight).begin.map;
    // Distinguish the initiating guest's hull from the host's on restore.
    required(room.seats[0]?.trip?.ship?.pose).surface = undefined;
    expect(sea).not.toBe(fallback);
    expect(backdrop()).toBe(sea);

    trip.leader.surface = surface;
    ship.pose.surface = undefined;
    expect(backdrop()).toBe(fallback);
    trip.ship = null;
    expect(backdrop()).toBe(sea);

    const [id, script] = required(
      [...data.encounters.scripts].find(
        ([, s]) => s.zone > 30000 && maps.has(s.zone) && maps.get(s.zone) !== sea,
      ),
    );
    fight.battle.encounter.script = id;
    expect(backdrop()).toBe(required(maps.get(script.zone)));
  });

  test("red chests belong to the host, including simultaneous use and later Visits", () => {
    const h = importCard(original).hero;
    const eligible = (c: Container) =>
      c.kind === "chest" && !c.lock && c.loot.type === 1 && c.loot.value > 0 && !h.flags.has(c.id + 0x212);
    const [map, name] = required(
      [...data.list.maps].find(([, name]) => data.treasure.maps.get(name)?.some(eligible)),
    );
    const chest = required(data.treasure.maps.get(name)?.find(eligible));
    using t = setup();
    const host = t.player("a", map),
      guest = t.player("b");
    const projection = new FieldProjection(browserRules().places);
    const wallet = Hero.read(guest.seat().slot).gold;
    for (let i = 0; i < 2; i++) {
      t.sessions.join("a", "b");
      for (const p of i ? [guest] : [host, guest]) {
        p.edit((trip) =>
          Object.assign(trip.leader, chest.point, { z: chest.point.z - 4096, yaw: 0, target: 0 }),
        );
        p.send({ type: "field", revision: p.open().revision, id: `look${i}`, action: { kind: "examine" } });
      }
      t.advance();
      expect(guest.trip().pending).toBeNull();
      if (!i) expect(host.trip().pending?.kind).toBe("opening");
      for (let n = 0; n < 55 && host.trip().pending; n++) t.advance();
      expect(Hero.read(host.seat().slot).flags.has(chest.id + 0x212)).toBeTrue();
      expect(Hero.read(guest.seat().slot).flags.has(chest.id + 0x212)).toBeTrue();
      const facts = projection.project(Hero.read(guest.seat().slot), guest.trip(), 0, true);
      expect(facts.place.chests.find((c) => c.id === chest.id && !c.blue)?.closed).toBeFalse();
      expect(t.sessions.leave("b")).toBeTrue();
      expect(Hero.read(guest.seat().slot).flags.has(chest.id + 0x212)).toBeFalse();
      expect(Hero.read(guest.seat().slot).gold).toBe(wallet);
    }
  });

  test("accepting an invitation commits both queued walks before changing membership", () => {
    using t = setup();
    const host = t.player(crypto.randomUUID()),
      guest = t.player(crypto.randomUUID());
    host.send({ type: "ask", kind: "invite", to: { id: guest.id } });
    const ask = required(guest.events.findLast((e) => e.type === "ask"));
    const revisions = [host, guest].map((p) => p.open().revision);
    for (const [i, p] of [host, guest].entries())
      p.send({ type: "walk", revision: revisions[i], id: "step", direction: 0, steps: 5 });
    guest.send({ type: "answer", id: ask.id, accept: true });
    expect(host.open().seats).toHaveLength(2);
    for (const [i, p] of [host, guest].entries()) {
      expect(t.rooms.receipt(p.id, "step")?.revision).toBe(revisions[i]);
      expect(p.events.filter((e) => e.type === "receipt" && e.id === "step")).toHaveLength(1);
    }
  });

  for (const failure of ["FAIL", "ROLLBACK"])
    test(`a field ${failure} rolls back only its room and cannot stop the next tick`, () => {
      using t = setup();
      const a = t.player("a"),
        b = t.player("b"),
        c = t.player("c");
      const start = [a.trip().tick, b.trip().tick, c.trip().tick];
      for (const p of [a, b, c])
        p.send({ type: "walk", revision: p.open().revision, id: "step", steps: 5, direction: 0 });
      expect(t.timers.size).toBe(1);
      t.db.exec(`CREATE TRIGGER broken AFTER UPDATE ON rooms
      WHEN NEW.revision = (SELECT room FROM room_seats WHERE hero='b')
      BEGIN SELECT RAISE(${failure},'broken'); END`);
      const errors = spyOn(console, "error").mockImplementation(() => {});
      try {
        t.advance();
        expect(errors).toHaveBeenCalled();
      } finally {
        errors.mockRestore();
      }
      t.advance();
      for (const p of [a, b, c]) {
        expect(!!t.rooms.receipt(p.id, "step")).toBe(p !== b);
        expect(p.events.filter((e) => e.type === "receipt" && e.id === "step").length).toBe(p === b ? 0 : 1);
        expect(p.open().cursor).toBe(p === b ? 0 : 3);
        expect(p.seat().walk?.left).toBe(p === b ? undefined : 3);
      }
      expect([a.trip().tick, b.trip().tick, c.trip().tick]).toEqual(
        start.map((n, i) => n + (i === 1 ? 0 : 2)),
      );
    });

  for (const count of [1, 3])
    test(`restoring each tick matches independent field drivers with ${count} player(s)`, () => {
      using t = setup();
      const players = Array.from({ length: count }, (_, i) =>
        t.player(String.fromCharCode(97 + i), count === 3 ? town : undefined),
      );
      const direct = players.map((p, i) => {
        const s = p.seat(),
          h = Hero.read(s.slot),
          trip = p.trip(),
          a = area(data, s.map);
        const yaw = i * 6434;
        p.send({ type: "walk", revision: p.open().revision, id: "first", steps: 6, direction: yaw });
        return { h, trip, a, geom: ground(h, data, a, trip), p, yaw };
      });
      let moving = 0;
      for (let i = 0; i < 24; i++) {
        t.advance();
        for (const { h, trip, a, geom, p, yaw } of direct) {
          const ms = i % 3 === 2 ? 34 : 33;
          advanceTime(h, data, trip, 2, ms, true, 0);
          fieldStep(
            h,
            data,
            a,
            trip,
            geom,
            { yaw: i < 6 ? yaw : null },
            { ms, trueMs: ms, ticks: 2, stamp: i * 17500 },
            new Set(),
          );
          if (trip.leader.moving) moving++;
          const s = p.seat();
          expect(Bun.deepEquals(s.trip, trip)).toBeTrue();
          expect(Buffer.compare(s.slot, h.seal())).toBe(0);
        }
      }
      expect(moving).toBeGreaterThan(0);
      for (const p of players) {
        const seen = p.events.findLast((e) => e.type === "ghosts");
        expect(seen?.players.length ?? 0).toBe(count - 1);
        if (seen)
          for (const other of seen.players) {
            expect(Object.keys(other).sort()).toEqual(["hero", "map", "moving", "x", "y", "yaw", "z"]);
            expect(other.hero).not.toBe(p.id);
          }
      }
      for (const p of players) {
        t.sessions.disconnect(p.peer);
      }
      expect(t.timers.size).toBe(0);
    });
  const town = importCard(readFileSync(join(dir, "1.sav"))).hero.map;
  test("the last 29 visible frames and every receipt survive a kill during the next checkpoint", () => {
    const root = mkdtempSync(join(tmpdir(), "room-walk-"));
    try {
      const file = join(root, "walk.sqlite");
      const db = openDatabase(file);
      try {
        const accounts = new Accounts(db),
          rooms = new Rooms(db, loaded);
        for (const hero of ["a", "b", "c", "d"]) {
          const h = importCard(original).hero;
          h.map = town;
          h.gold += hero.charCodeAt(0);
          const card = new Uint8Array(original);
          card.set(h.seal(), h.quick ? slotSize : 0);
          db.query("INSERT INTO heroes(id, account,updated,save) VALUES(?,?,0,?)").run(
            hero,
            accounts.provision().id,
            card,
          );
          rooms.open(hero);
          if (hero !== "a") rooms.join("a", hero);
        }
      } finally {
        db.close();
      }
      const result = Bun.spawnSync([process.execPath, join(import.meta.dir, "strides.ts"), file], {
        timeout: 15000,
      });
      expect(result.signalCode).toBe("SIGKILL");
      const cold = openDatabase(file);
      try {
        expect(cold.query("SELECT 1 FROM rooms WHERE trail IS NOT NULL").get()).toBeTruthy();
        const rooms = new Rooms(cold, loaded);
        const state = required(rooms.open("d"));
        expect(state.cursor).toBe(4 * (59 + 6));
        expect(fingerprint(state)).toBe(result.stdout.toString());
        for (const { hero } of state.seats)
          for (let i = 0; i < 6; i++) expect(rooms.receipt(hero, `move${i * 10}`)).toBeDefined();
      } finally {
        cold.close();
      }
    } finally {
      rmSync(root, { recursive: true, force: true });
    }
  }, 20000);
  test("release cancels remaining strides and the menu stays open through reconnect", () => {
    using t = setup();
    const p = t.player("a", town),
      revision = p.open().revision;
    const viewed: number[] = [];
    const peer = {
      ...p.peer,
      present(room: ReturnType<typeof p.open>) {
        expect(t.db.inTransaction).toBeFalse();
        viewed.push(room.cursor);
      },
    };
    t.sessions.disconnect(p.peer);
    t.sessions.connect(peer);
    const send = (request: object) =>
      t.sessions.receive(
        peer,
        JSON.stringify({
          ...request,
          revision,
          ...("type" in request &&
            request.type !== "walk" && { choice: p.events.findLast((e) => e.type === "snapshot")?.choice }),
        }),
      );
    send({ type: "walk", id: "move", steps: 10, direction: 1200 });
    t.advance();
    expect(p.seat().walk?.left).toBe(9);
    send({ type: "field", id: "stop", action: { kind: "stop" } });
    expect(p.seat().walk).toBeNull();
    send({ type: "menu", id: "pause", action: { kind: "openMenu" } });
    expect(p.seat().menu).toBeTrue();
    t.sessions.disconnect(peer);
    expect(t.timers.size).toBe(0);
    t.sessions.connect(peer);
    expect(t.timers.size).toBe(1);
    send({ type: "menu", id: "resume", action: { kind: "closeMenu" } });
    expect(p.seat().menu).toBeUndefined();
    t.advance();
    expect(viewed).toEqual([0, 1, 2, 3, 4, 4, 5, 6]);
  });
  test("a connected reader keeps the field clock and patrols, with no offline catch-up", () => {
    using t = setup();
    const p = t.player("a", town),
      revision = p.open().revision;
    p.send({ type: "menu", revision, id: "read", action: { kind: "openMenu" } });
    const before = p.seat();
    const held = required(before.trip ?? undefined);
    for (let i = 0; i < 35; i++) t.advance();
    expect(t.db.query("SELECT 1 FROM rooms WHERE trail IS NOT NULL").get()).toBeTruthy();
    t.sessions.disconnect(p.peer);
    expect(t.timers.size).toBe(0);
    const cold = p.seat();
    expect(cold.choice).toBe(before.choice);
    expect(cold.frames).toBe(5);
    expect(Hero.read(cold.slot).playTime).toBe(Hero.read(before.slot).playTime + 1);
    expect(cold.trip?.leader).toEqual(held.leader);
    expect(cold.trip?.tick).toBe(held.tick);
    expect(cold.trip?.clock).not.toEqual(held.clock);
    expect(cold.trip?.people).not.toEqual(held.people);
    t.sessions.connect(p.peer);
    expect(Bun.deepEquals(p.seat(), cold)).toBeTrue();
    t.advance();
    expect(p.seat().frames).toBe(6);
    expect(p.seat().menu).toBeTrue();
  });
  test("four players share time and one field without moving a guest's home", () => {
    using t = setup();
    const host = t.player("a"),
      guests = ["b", "c", "d"].map((id) => t.player(id, town));
    const homes = guests.map((g) => g.trip());
    const before = guests.map((g) => Hero.read(g.seat().slot));
    const wings = required(data.items.get(loan));
    for (const g of guests) t.sessions.join(host.id, g.id);
    const visit = host.open();
    expect(visit.seats.length).toBe(4);
    for (const [i, g] of guests.entries()) {
      expect(g.trip().place.id).toBe(host.trip().place.id);
      expect(itemCount(Hero.read(g.seat().slot), wings, true)).toBe(
        itemCount(required(before[i]), wings, true) + 1,
      );
      g.send({ type: "walk", revision: visit.revision, id: "go", direction: 6434 * i, steps: 6 });
    }
    const start = host.trip();
    t.sessions.disconnect(required(guests[2]).peer);
    const spawn = spyOn(spawning, "spawn");
    try {
      for (let i = 0; i < 30; i++) t.advance();
      expect(spawn.mock.calls.length).toBeGreaterThan(0);
      for (const call of spawn.mock.calls) expect(call[10]).toHaveLength(3);
    } finally {
      spawn.mockRestore();
    }
    expect(host.trip().tick).toBe(start.tick + 30);
    // The regular log finished its initial refill pass before control.
    expect(host.trip().clock.index).toBe(0);
    expect(host.trip().clock.seconds).toBeCloseTo(start.clock.seconds + 1);
    const after = host.open();
    for (const [i, g] of guests.entries()) {
      const seat = g.seat();
      expect(seat.frames).toBe(0);
      expect(seat.visiting).toBe(0);
      expect(seat.trip?.tick).toBe(start.tick + 30);
      expect(seat.trip?.clock).toEqual(visit.seats[i + 1]?.trip?.clock);
      expect(seat.trip?.place.time).toBe(host.trip().place.time);
      expect(seat.trip?.monsters).toEqual([]);
      expect(Bun.deepEquals(seat.home?.trip, homes[i])).toBeTrue();
      expect(Bun.deepEquals(seat.trip?.leader, visit.seats[i + 1]?.trip?.leader)).toBeFalse();
      expect(Hero.read(seat.slot).dayTimer).toBe(required(before[i]).dayTimer);
    }
    expect(Bun.deepEquals(after, host.open())).toBeTrue();
    t.sessions.leave(host.id);
    for (const [i, g] of guests.entries()) {
      const h = Hero.read(g.seat().slot);
      const old = required(before[i]);
      expect(itemCount(h, wings, true)).toBe(itemCount(old, wings, true));
      expect(h.playTime).toBe(old.playTime + 1);
      expect(Bun.deepEquals(g.trip(), homes[i])).toBeTrue();
    }
  });

  function guestVolume(guest: Player) {
    const { music, effects } = Hero.read(guest.seat().slot).volume;
    const volume = { music: music === 1 ? 2 : 1, effects: effects === 5 ? 4 : 5 };
    for (const action of [{ kind: "openMenu" }, { kind: "setVolume", ...volume }, { kind: "closeMenu" }]) {
      guest.send({ type: "menu", revision: guest.open().revision, id: action.kind, action });
      const receipt = required(guest.events.findLast((e) => e.type === "receipt"));
      expect(receipt.id).toBe(action.kind);
      expect(receipt.reason).toBeUndefined();
    }
    expect(Hero.read(guest.seat().slot).volume).toEqual(volume);
    return volume;
  }
  for (const exit of ["guest", "host", "continue"] as const)
    test(`guest return keeps a paid prayer from a cold room on ${exit} exit`, () => {
      using t = setup();
      const host = t.player("a", town),
        guest = t.player("b", town);
      t.sessions.join(host.id, guest.id);
      const h = Hero.read(guest.seat().slot);
      h.party(0).status.set(1);
      h.gold = 12345;
      t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), guest.id);
      guest.edit((trip) => {
        trip.scene = { type: "service", name: "church", args: [] };
      });
      guest.send({
        type: "field",
        id: "pray",
        revision: guest.open().revision,
        action: { kind: "prayer", member: 0, treatment: "purify" },
      });
      expect(t.rooms.receipt(guest.id, "pray")?.reason).toBeUndefined();
      const paid = Hero.read(guest.seat().slot);
      expect(paid.gold).toBe(h.gold - 5);
      expect(paid.party(0).status.has(1)).toBeTrue();
      expect(guest.seat().serviceWait).toBeDefined();
      if (exit === "continue") {
        t.sessions.disconnect(guest.peer);
        const turn = required(host.events.findLast((e) => e.type === "roster")).continueTurn;
        expect(turn).toBeTruthy();
        host.send({ type: "continue", turn });
      } else {
        const rooms = new Rooms(t.db, loaded);
        expect(rooms.leave(exit === "guest" ? guest.id : host.id)).toHaveLength(2);
      }
      for (let i = 0; i < 2; i++) {
        const s = guest.seat();
        expect(s.home).toBeNull();
        expect(s.serviceWait).toBeUndefined();
        const back = Hero.read(s.slot);
        expect(back.gold).toBe(paid.gold);
        expect(back.party(back.order.indexOf(0)).status.has(1)).toBeFalse();
      }
    });
  for (const exit of ["guest", "host"] as const)
    test(`a guest leaving the abbey on ${exit} exit cancels before the job write and finishes it exactly once afterwards`, () => {
      function visit(updates: number) {
        using t = setup();
        const host = t.player("a", town),
          guest = t.player("b", town);
        t.sessions.join(host.id, guest.id);
        const old = Hero.read(guest.seat().slot).party(0).vocation;
        expect(old).not.toBe(1);
        guest.edit((trip) => {
          trip.scene = { type: "service", name: "abbey", args: [] };
        });
        if (updates) {
          guest.send({
            type: "field",
            id: "change",
            revision: guest.open().revision,
            action: { kind: "change", member: 0, job: 1 },
          });
          expect(guest.seat().serviceWait).toBeDefined();
          for (let i = 0; i < updates; i++) t.advance();
          const s = guest.seat();
          expect(Hero.read(s.slot).party(0).vocation).toBe(updates <= 70 ? old : 1);
          if (updates < 187) expect(s.serviceWait).toMatchObject({ elapsed: updates * 2 });
          else expect(s.serviceWait).toBeUndefined();
        }
        const leaving = exit === "guest" ? guest.id : host.id;
        const request = { type: "leave" as const, id: "exit", revision: guest.open().revision };
        expect(new Rooms(t.db, loaded).leave(leaving, request)).toHaveLength(2);
        const s = guest.seat();
        expect(s.serviceWait).toBeUndefined();
        expect(s.home).toBeNull();
        expect(new Rooms(t.db, loaded).leave(leaving, request)).toEqual([]);
        expect(Bun.deepEquals(guest.seat().slot, s.slot)).toBeTrue();
        const h = Hero.read(s.slot),
          m = h.party(h.order.indexOf(0));
        const records = new DataView(h.records.buffer, h.records.byteOffset);
        return {
          job: m.vocation,
          stats: [
            m.stat("hp"),
            m.stat("maxHp"),
            m.stat("mp"),
            m.stat("maxMp"),
            m.stat("attack"),
            m.stat("defense"),
          ],
          changes: [records.getUint32(0x64, true) >>> 22, records.getUint32(0xc0, true) & 1023],
          equipment: [...m.equipment],
          member: m.record,
          held: h.held(h.order.indexOf(0)),
          bag: h.bag,
          wardrobe: h.equipmentBag,
        };
      }
      const before = visit(0),
        complete = visit(187);
      expect(complete.job).toBe(1);
      expect(complete.stats).not.toEqual(before.stats);
      const canceled = visit(70);
      expect(Bun.deepEquals(canceled, before)).toBeTrue();
      const applied = visit(71);
      expect(applied.stats).toEqual(complete.stats);
      expect(applied.changes).toEqual(complete.changes);
      expect(applied.equipment).toEqual(complete.equipment);
      expect(Bun.deepEquals(applied, complete)).toBeTrue();
    }, 120000);

  test("guest return preserves first revocation without copying world flags", () => {
    using t = setup();
    const host = t.player("a", town),
      guest = t.player("b", town);
    const home = Hero.read(guest.seat().slot);
    const job = home.party(home.order.indexOf(0)).vocation;
    const reward = required(data.items.get(required(browserRules().abbey.rewards[job])));
    home.flags.set(0x118b + job, false);
    home.flags.set(0x796, false);
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(home.seal(), guest.id);
    t.sessions.join(host.id, guest.id);
    function revoke(id: string) {
      const h = Hero.read(guest.seat().slot);
      h.flags.set(0x796);
      h.party(h.order.indexOf(0)).levels[job] = 99;
      t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), guest.id);
      guest.edit((trip) => {
        trip.scene = { type: "service", name: "abbey", args: [] };
      });
      guest.send({
        type: "field",
        id,
        revision: guest.open().revision,
        action: { kind: "revocate", member: 0 },
      });
      expect(guest.seat().serviceWait).toBeDefined();
      for (let i = 0; i < 200 && guest.seat().serviceWait; i++) t.advance();
      expect(guest.seat().serviceWait).toBeUndefined();
      return Hero.read(guest.seat().slot);
    }
    const first = revoke("first");
    expect(itemCount(first, reward)).toBe(itemCount(home, reward) + 1);
    expect(t.sessions.leave(guest.id)).toBeTrue();
    const back = Hero.read(guest.seat().slot);
    expect(back.flags.has(0x796)).toBeFalse();
    expect(back.flags.has(0x118b + job)).toBeTrue();
    expect(itemCount(revoke("again"), reward)).toBe(itemCount(first, reward));
  });
  for (const guestMenu of [true, false])
    test(`in a Visit only the ${guestMenu ? "guest" : "host"} opening a menu stops walking`, () => {
      using t = setup();
      const host = t.player("a", town),
        guest = t.player("b", town);
      t.sessions.join(host.id, guest.id);
      const [reader, mover] = guestMenu ? ([guest, host] as const) : ([host, guest] as const);
      const volume = guestVolume(guest);
      const revision = host.open().revision;
      reader.send({ type: "menu", id: "menu", revision, action: { kind: "openMenu" } });
      const pose = reader.trip().leader,
        other = mover.trip().leader;
      mover.send({ type: "walk", id: "go", revision, direction: 6434, steps: 6 });
      for (let i = 0; i < 6; i++) t.advance();
      expect(reader.trip().leader).toEqual(pose);
      expect(Bun.deepEquals(mover.trip().leader, other)).toBeFalse();
      if (guestMenu) {
        t.sessions.disconnect(reader.peer);
        expect(t.sessions.leave(host.id)).toBeTrue();
        expect(guest.seat().menu).toBeUndefined();
        expect(guest.seat().home).toBeNull();
      } else {
        guest.send({ type: "leave", id: "exit", revision });
        expect(host.seat().menu).toBeTrue();
        expect(host.open().seats).toHaveLength(1);
        expect(t.rooms.receipt(guest.id, "exit")?.revision).toBe(revision);
        expect(guest.seat().home).toBeNull();
      }
      expect(Hero.read(guest.seat().slot).volume).toEqual(volume);
    });
  test("a guest uses the host map and takes discoveries and first completions home, leaving world changes behind", () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town);
    const home = Hero.read(guest.seat().slot);
    const local = Hero.read(host.seat().slot);
    local.story = { ...local.story, step: home.story.step + 1 };
    local.spots[0] = 123;
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(local.seal(), host.id);
    const flag = Array.from({ length: 1176 }, (_, i) => 0xc77 + i).find((i) => !home.flags.has(i));
    t.sessions.join(host.id, guest.id);
    const h = Hero.read(guest.seat().slot);
    expect(h.map).toBe(host.seat().map);
    expect(h.story).toEqual(local.story);
    expect(h.spots[0]).toBe(123);
    h.gold += 41;
    h.story = { ...h.story, step: h.story.step + 1 };
    h.setQuestStage(5, (home.questStage(5) + 1) % 4);
    h.questState[0x84] = 17;
    h.questRecords[0] = 1703;
    h.flags.set(required(flag));
    h.flags.set(3, !home.flags.has(3));
    h.dayTimer += 17;
    h.roomMasks = { broken: 5, doors: 2 };
    h.spots[0] = 234;
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), guest.id);
    expect(t.sessions.leave(guest.id)).toBeTrue();
    const back = Hero.read(guest.seat().slot);
    expect(back.story).toEqual(home.story);
    expect(back.questStage(5)).toBe(home.questStage(5));
    expect(back.map).toBe(home.map);
    expect(back.flags.has(3)).toBe(home.flags.has(3));
    expect(back.dayTimer).toBe(home.dayTimer);
    expect(back.roomMasks).toEqual(home.roomMasks);
    expect(back.spots[0]).toBe(home.spots[0]);
    expect(back.flags.has(required(flag))).toBeTrue();
    expect(back.questState[0x84]).toBe(17);
    expect(back.questRecords[0]).toBe(1703);
    expect(back.gold).toBe(home.gold + 41);
  });
  test("an exit transfers just its user while another seat holds a door", () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town),
      other = t.player("c");
    t.sessions.join(host.id, guest.id);
    const initial = host.trip();
    const dest = area(data, town);
    const { point, yaw } = dest.layout.start;
    host.edit((trip) => {
      trip.pending = {
        kind: "travel",
        arrival: { map: town, entry: 0, option: 0, point, yaw, companions: [point] },
      };
    });
    guest.edit((trip) => {
      trip.pending = { kind: "door", targets: [1] };
    });
    expect(() => t.rooms.join(host.id, other.id)).toThrow("Finish any");
    t.advance();
    expect(host.trip().place.id).toBe(town);
    expect(guest.trip().place.id).toBe(initial.place.id);
    expect(t.sessions.leave(guest.id)).toBeTrue();
    expect(guest.seat().home).toBeNull();
    t.sessions.decide(host.open().revision, []);
    expect(host.trip().place.id).toBe(town);
    expect(guest.open().seats.length).toBe(1);
    expect(guest.seat().departing).toBeUndefined();
  });

  // Every noncombat wait is either a seat overlay, a scene, or a field task.
  // Stage just the discriminants inspected by scheduling and departure. The
  // chapter, counter and grotto tests exercise the complete held records.
  for (const [label, overlay, scene, pending] of [
    ["menu", { menu: true }],
    ["examining", { examine: true }],
    ["reward map", { pendingMap: Array(28).fill(0) }],
    ["service", {}, { type: "service", name: "bank", args: [] }],
    ["service timer", { serviceWait: { kind: "sleep" } }, { type: "service", name: "inn", args: [] }],
    ["mix", { serviceWait: { mix: { phase: "confirm" } } }, { type: "service", name: "alchemy", args: [] }],
    ["dialogue", {}, { type: "dialogue", npc: 0, key: 0, cursor: { prompt: "yesNo", start: 0, end: 1 } }],
    [
      "timed dialogue",
      {},
      { type: "dialogue", npc: 0, key: 0, cursor: { prompt: "time", ticks: 4, next: 1 } },
    ],
    ["item", {}, { type: "item" }],
    ["chapter", { showing: { shared: true, state: { message: 1 } } }, { type: "event", id: 1 }],
    ["queued battle", {}, { type: "battle", script: 1 }],
    ["map change", {}, { type: "travel", map: 1, entry: 0, mode: 0 }],
    ["pending travel", {}, undefined, { kind: "travel", arrival: { map: 1, entry: 0 } }],
    ["Zoom", {}, undefined, { kind: "zoom", choice: { kind: "nativeSpell", member: 0, action: 1 } }],
    ["door", {}, undefined, { kind: "door", targets: [1] }],
    ["breaking", {}, undefined, { kind: "breaking", index: 0 }],
    ["opening", {}, undefined, { kind: "opening", index: 0, ticks: 0, delay: 1, lockedMs: 0 }],
    ["release", {}, undefined, { kind: "release", frames: 2 }],
    ["summon", {}, undefined, { kind: "summon", monster: 1, delay: 3 }],
    ["book", {}, undefined, { kind: "reading", frames: 1 }],
    ["transport", {}, undefined, { kind: "cabin" }],
    ["boarding", {}, undefined, { kind: "board", index: 0 }],
    ["shore", {}, undefined, { kind: "shore", map: 1 }],
    ["flight", {}, undefined, { kind: "flight", choice: "land", map: 1 }],
  ] as const)
    test(`every seat can disconnect and every guest can leave during ${label}`, () => {
      for (const exit of ["a", "b", "c", "d", "leave-b", "leave-c", "leave-d"]) {
        using t = setup();
        const host = t.player("a"),
          guests = ["b", "c", "d"].map((id) => t.player(id));
        for (const p of guests) t.sessions.join(host.id, p.id);
        const leaving = exit.startsWith("leave-");
        const waiter = leaving ? host : required([host, ...guests].find((p) => p.id === exit));
        const { slot, hero, ...seat } = waiter.seat();
        const trip = required(seat.trip ?? undefined);
        Object.assign(seat, overlay);
        if (scene) Object.assign(trip, { scene });
        if (pending) Object.assign(trip, { pending });
        t.db.query("UPDATE room_seats SET place=? WHERE hero=?").run(JSON.stringify(seat), hero);
        if (!leaving) t.sessions.disconnect(waiter.peer);
        const go = leaving
          ? required(guests.find((p) => exit === `leave-${p.id}`))
          : waiter === host
            ? required(guests[0])
            : waiter;
        const present = waiter === host ? go : host;
        const turn = present.events.findLast((e) => e.type === "roster")?.continueTurn;
        if (!leaving && turn) present.send({ type: "continue", turn });
        else present.send({ type: "leave", revision: present.open().revision, id: "exit" });
        expect(go.open().seats).toHaveLength(1);
        expect(go.seat().home).toBeNull();
        if (host.open().seats.length > 1) {
          expect(host.open().seats).toHaveLength(3);
          for (const p of guests) if (p !== go) expect(t.sessions.leave(p.id)).toBeTrue();
        }
        expect(host.open().seats).toHaveLength(1);
      }
    });

  // Exercise the held data and the first update after a cold read. The
  // departing seat is distinct from the waiter and the moving Host.
  const waits = [
    "examine",
    "timed dialogue",
    "zoom",
    "board",
    "shore",
    "cabin",
    "flight",
    "breaking",
    "release",
    "summon",
    "travel",
  ] as const;
  for (const [wait, wire] of waits.flatMap(
    (wait) =>
      [
        [wait, false],
        [wait, true],
      ] as const,
  ))
    test(`${wire ? "browser" : "room"} recovery from ${wait} leaves the other field live`, () => {
      using t = harness(loaded, original, true);
      const host = t.player("a", town),
        guest = t.player("b"),
        leaving = t.player("c");
      for (const player of [guest, leaving]) t.sessions.join(host.id, player.id);
      const { slot, hero, ...seat } = guest.seat(),
        h = Hero.read(slot);
      const enter = (map: number) => {
        h.quick = true;
        h.map = seat.map = map;
        const trip = arrive(h, data, area(data, map), required(seat.trip ?? undefined));
        seat.x = trip.leader.x;
        seat.trip = trip;
        return trip;
      };
      const ship = wait === "board" || wait === "shore" || wait === "cabin";
      const port = ship
        ? required(
            [...data.list.authored].find(([name]) =>
              zone(data.rom, data.list, name).features.some(
                (f) => f.data.type === "mooring" && f.data.landing,
              ),
            ),
          )
        : undefined;
      const trip =
        wait === "summon" || wait === "travel"
          ? enter(importCard(original).hero.map)
          : wait === "board"
            ? enter(required(port)[1])
            : wait === "shore" || wait === "cabin"
              ? enter(10000)
              : wait === "flight"
                ? enter(10100)
                : wait === "zoom"
                  ? enter(
                      required(
                        [...data.list.authored.values()].find((id) => data.list.teleport.get(id) === 2),
                      ),
                    )
                  : required(seat.trip ?? undefined);
      const destination = required(data.travel.destinations[0]);
      const wing = required(data.items.get(0x5603));
      const first = area(data, town).layout.start;
      if (wait === "examine") {
        seat.examine = true;
        trip.leader.yaw = trip.leader.target = 0;
        trip.loot = [
          {
            kind: "pot",
            id: 12,
            lock: 0,
            orientation: 0,
            point: { x: trip.leader.x, y: trip.leader.y, z: trip.leader.z + 4096 },
            loot: { type: 1, value: 31 },
          },
        ];
        h.flags.set(0x79e + 12, false);
      }
      if (wait === "timed dialogue") {
        const npc = required(trip.people.find((p) => p.npc !== null)?.npc ?? undefined);
        const file = required(loaded.field.desks)
          .script(area(data, town), seat, { size: 3, visiting: true })
          .talk(npc, h.story.chapter);
        const next = file.getUint32(4, true) + required(required([...records(file)][0]).args.at(-1));
        trip.scene = {
          type: "dialogue",
          npc,
          key: 0,
          quest: null,
          cursor: { prompt: "time", start: 0, end: 0, next, ticks: 4 },
        };
      }
      if (wait === "zoom") {
        for (const d of data.travel.destinations.slice(0, 7)) h.flags.set(0x200 + d.id);
        h.flags.set(0x113a, false);
        giveItem(h, wing, 2);
        trip.pending = {
          kind: "zoom",
          choice: { kind: "nativeItem", from: { member: "bag", item: wing.id } },
        };
      }
      if (port) {
        const index = area(data, port[1]).layout.features.findIndex(
          (f) => f.data.type === "mooring" && f.data.landing,
        );
        const d = required(area(data, port[1]).layout.features[index]).data;
        if (d.type !== "mooring" || !d.landing) throw Error("No port");
        h.flags.set(0x2b);
        h.moveShip({ map: port[1], feature: d.id, x: d.landing.point.x, z: d.landing.point.z });
        if (wait === "board") trip.pending = { kind: "board", index };
        else {
          h.atSea = true;
          h.sailTo(d.landing.point, d.landing.yaw);
          trip.pending = wait === "cabin" ? { kind: "cabin" } : { kind: "shore", map: port[1] };
        }
      }
      if (wait === "flight") trip.pending = { kind: "flight", choice: "land", map: null };
      if (wait === "breaking") {
        trip.loot = [
          { kind: "pot", id: 12, lock: 0, orientation: 0, point: trip.leader, loot: { type: 1, value: 31 } },
        ];
        h.flags.set(0x79e + 12, false);
        trip.pending = { kind: "breaking", index: 0 };
      }
      if (wait === "release") trip.pending = { kind: "release", frames: 2, cooldown: 12 };
      if (wait === "summon") {
        const row = required(
          encounterGroups(data.encounters, seat.map, h.story)
            .flatMap((g) => g.monsters)
            .find((m) => !m.extra && data.species.has(m.id)),
        );
        trip.pending = { kind: "summon", monster: row.id, delay: 3 };
      }
      if (wait === "travel")
        trip.pending = {
          kind: "travel",
          arrival: {
            map: town,
            entry: 0,
            option: 0,
            point: first.point,
            yaw: first.yaw,
            companions: [first.point],
          },
        };
      t.db
        .query("UPDATE room_seats SET slot=?,place=? WHERE hero=?")
        .run(h.seal(), JSON.stringify(seat), hero);
      const held = guest.seat();
      t.sessions.disconnect(guest.peer);
      expect(t.sessions.leave(leaving.id)).toBeTrue();
      expect(Bun.deepEquals(guest.seat(), held)).toBeTrue();
      t.sessions.connect(guest.peer);
      const revision = host.open().revision;
      let id = 0;
      function act(action: FieldAction, refused = false) {
        const key = String(++id);
        guest.send({ type: "field", id: key, revision, action });
        const receipt = required(t.rooms.receipt(hero, key));
        expect(!!receipt.reason).toBe(refused);
        const after = guest.seat();
        guest.send({ type: "field", id: key, revision, action });
        expect(Bun.deepEquals(after, guest.seat())).toBeTrue();
      }
      if (wait === "timed dialogue") act({ kind: "reply", choice: "continue" }, true);
      if (wait === "examine") act({ kind: "examine" }, true);
      if (wait === "board") act({ kind: "reply", choice: "yes" }, true);
      if (wait === "zoom") act({ kind: "zoom", id: 9999 }, true);
      const frames: ReturnType<Decoder["decode"]>[] = [];
      const frame = () => required(frames.at(-1));
      let peer: Browser | undefined;
      if (wire) {
        const browserWorld = browserRules();
        const decoder = new Decoder(new ArtReader(browserWorld.places.rom));
        t.sessions.disconnect(guest.peer);
        peer = new Browser(
          browserWorld,
          t.sessions,
          { hero, token: guest.peer.token, language: 1 },
          (packet) => {
            if (typeof packet !== "string") frames.push(decoder.decode(packet));
          },
          () => {
            throw Error("unexpected browser disconnect");
          },
        );
        t.sessions.connect(peer);
        expect(frame().field?.locked).toBeTrue();
        if (wait === "board") expect(frame().field?.facts.prompt?.kind).toBe(11);
        if (wait === "timed dialogue") expect(frame().scene.dialogue?.page.end).toBe("timer");
      }
      function answer(option: string, action: FieldAction) {
        if (!peer) return act(action);
        let dialogue = required(frame().scene.dialogue ?? undefined);
        while (dialogue.page.end === "next") {
          const revision = dialogue.page.revision;
          peer.receive(JSON.stringify({ type: "advance", revision, id: `${revision}_2` }));
          dialogue = required(frame().scene.dialogue ?? undefined);
          expect(dialogue.page.revision).not.toBe(revision);
        }
        expect(dialogue.prompt?.options.map((o) => o.id)).toContain(option);
        const revision = dialogue.page.revision;
        const id = `${revision}_1`;
        const request = JSON.stringify({ type: "choose", id, revision, option });
        peer.receive(request);
        expect(required(t.rooms.receipt(hero, id)).reason).toBeUndefined();
        const after = guest.seat();
        peer.receive(request);
        expect(Bun.deepEquals(guest.seat(), after)).toBeTrue();
      }
      const before = host.trip();
      host.send({ type: "walk", revision, id: "moving", direction: 6434, steps: 6 });
      t.advance();
      expect(host.trip().tick).toBe(before.tick + 1);
      expect(guest.open().seats.length).toBe(2);
      if (wait === "zoom") {
        const count = () => itemCount(Hero.read(guest.seat().slot), wing);
        const initial = count();
        expect(count()).toBe(initial);
        const cancel = step(
          guest.open(),
          [{ hero, kind: "field", action: { kind: "zoom", id: null } }],
          100,
          loaded.field,
        ).room;
        expect(cancel.seats[1]?.trip?.pending).toBeNull();
        expect(itemCount(Hero.read(required(cancel.seats[1]).slot), wing)).toBe(initial);
        if (peer) {
          for (const option of ["next", "previous"]) {
            const dialogue = required(frame().scene.dialogue ?? undefined),
              revision = dialogue.page.revision;
            expect(dialogue.prompt?.options.map((o) => o.id)).toContain(option);
            peer.receive(JSON.stringify({ type: "choose", id: `${revision}_nav`, revision, option }));
            expect(frame().scene.dialogue?.page.revision).not.toBe(revision);
            expect(count()).toBe(initial);
          }
        }
        answer(`zoom-${destination.id}`, { kind: "zoom", id: destination.id });
        expect(count()).toBe(initial - 1);
        expect(guest.trip().pending?.kind).toBe("travel");
      }
      if (wait === "board") {
        if (peer) peer.receive(JSON.stringify({ type: "input", number: 1, buttons: 1 }));
        else act({ kind: "examine" });
        expect(guest.trip().pending?.kind).toBe("travel");
      }
      if (wait === "shore" || wait === "cabin") {
        answer("no", { kind: "reply", choice: "no" });
        expect(guest.trip().pending).toBeNull();
        expect(Hero.read(guest.seat().slot).ship.atSea).toBeTrue();
      }
      if (wait === "flight") {
        answer("yes", { kind: "reply", choice: "yes" });
        expect(guest.trip().pending).toMatchObject({ choice: "return" });
        answer("no", { kind: "reply", choice: "no" });
        expect(guest.trip().pending).toBeNull();
      }
      if (wait === "examine") {
        expect(guest.seat().examine).toBeUndefined();
        expect(guest.trip().pending?.kind).toBe("breaking");
      }
      if (wait === "travel") expect(guest.seat().map).toBe(town);
      if (wait === "breaking") expect(host.trip().broken).toContain(12);
      if (wait === "summon") expect(guest.open().fights).toHaveLength(0);
      t.advance();
      if (wait === "release") {
        expect(guest.trip().pending).toBeNull();
        expect(guest.trip().promptDelay).toBe(12);
      }
      if (wait === "timed dialogue") {
        const scene = guest.trip().scene;
        if (scene.type !== "dialogue") throw Error("No next page");
        expect(scene.cursor.prompt).not.toBe("time");
      }
      if (wait === "board") expect(guest.seat().map).toBe(10000);
      if (wait === "zoom") expect(guest.seat().map).toBe(destination.landing.map);
      if (wait === "summon") {
        expect(guest.open().fights).toHaveLength(0);
        t.advance();
        t.advance();
        expect(guest.open().fights.map((f) => f.heroes)).toEqual([[hero]]);
      }
      if (wait === "breaking" || wait === "examine") {
        expect(Hero.read(guest.seat().slot).gold).toBe(h.gold + 31);
        expect(guest.trip().broken).toEqual([12]);
      }
      expect(Bun.deepEquals(host.trip().leader, before.leader)).toBeFalse();
      expect(host.seat().map).toBe(town);
      if (peer) {
        expect(frames.length).toBeGreaterThan(1);
        if (wait === "travel" || wait === "zoom" || wait === "board")
          expect(frame().field?.facts.place.id).toBe(guest.seat().map);
        peer.stop();
      }
    });

  function touch(t: ReturnType<typeof setup>, count: 1 | 2 | 4 | "gap" = 2) {
    const host = t.player("a"),
      guest = t.player("b", town);
    const players = [host];
    if (count !== 1) players.push(guest);
    if (count === "gap") {
      const other = t.player("other", town);
      t.sessions.join(host.id, other.id);
      t.sessions.join(host.id, guest.id);
      t.sessions.leave(other.id);
    } else if (count !== 1) t.sessions.join(host.id, guest.id);
    if (count === 4)
      for (const id of ["c", "d"]) {
        const other = t.player(id, town);
        players.push(other);
        t.sessions.join(host.id, other.id);
      }
    const volume = count === "gap" ? guestVolume(guest) : undefined;
    const s = host.seat(),
      h = Hero.read(s.slot);
    const group = required(
      encounterGroups(data.encounters, s.map, h.story).find((g) =>
        g.monsters.some((m) => !m.extra && data.species.has(m.id)),
      ),
    );
    const row = required(group.monsters.find((m) => !m.extra && data.species.has(m.id)));
    guest.edit((trip) => {
      trip.leader.z += 10 * 4096;
      trip.random.seed = 173;
      trip.field = { hi: 73, lo: 19 };
    });
    const p = count === 1 ? host.trip().leader : guest.trip().leader;
    host.edit((trip) => {
      trip.random.seed = 173;
      trip.field = { hi: 73, lo: 19 };
      const m = appear({
        point: { x: p.x + 1, y: p.y, z: p.z },
        yaw: 0,
        node: trip.node,
        group: group.id,
        monster: row.id,
        scale: row.scale,
      });
      trip.monsters = [{ ...m, slot: 2, state: 1, wall: null }];
    });
    t.advance();
    return { volume, host, guest, players };
  }

  test("only the guest touches the host's roaming slot before either moves", () => {
    using t = setup();
    const { host, guest } = touch(t);
    expect(host.open().fights[0]?.battle.owner).toBe(1);
    expect(host.trip().pending).toMatchObject({ kind: "battle", slot: 2 });
    expect(guest.trip().pending).toMatchObject({ kind: "battle", slot: 2 });
    expect(t.sessions.leave(guest.id)).toBeFalse();
    expect(host.open().seats).toHaveLength(2);
  });
  type Player = ReturnType<ReturnType<typeof setup>["player"]>;
  function prompt(p: Player) {
    const m = required(p.events.findLast((e) => e.type === "snapshot"));
    const fight = required(m.fight);
    return { revision: m.revision, prompt: fight.prompt, fight };
  }
  function submit(p: Player, kind: "attack" | "defend" | "flee" | "recap", id: string) {
    const { fight, revision, prompt: key } = prompt(p);
    const base = { revision, prompt: key, id };
    if (kind === "recap" || kind === "flee") return p.send({ ...base, type: kind });
    p.send({
      ...base,
      type: "submitTurn",
      commands: fight.members.map((member) =>
        kind === "attack" ? { member, kind, target: required(fight.enemies[0]) } : { kind, member },
      ),
    });
  }
  function placeContact(p: Player, slot: number) {
    const hero = Hero.read(p.seat().slot);
    const group = required(
      encounterGroups(data.encounters, p.seat().map, hero.story).find((g) =>
        g.monsters.some((m) => !m.extra && data.species.has(m.id)),
      ),
    );
    const row = required(group.monsters.find((m) => !m.extra && data.species.has(m.id)));
    p.edit((t) => {
      t.random.seed = 173;
      t.field = { hi: 73, lo: 19 };
      const { x, y, z } = t.leader;
      const m = appear({
        point: { x: x + 1, y, z },
        yaw: 0,
        node: t.node,
        group: group.id,
        monster: row.id,
        scale: row.scale,
      });
      t.monsters.push({ ...m, slot, state: 1, wall: null, generation: 3 });
    });
  }
  function guestFight(t: ReturnType<typeof setup>, pair: boolean, outsider?: Player) {
    const host = t.player("a"),
      one = t.player(outsider ? crypto.randomUUID() : "b", town),
      two = t.player(outsider ? crypto.randomUUID() : "c", town),
      idle = t.player("d", town);
    for (const p of [one, two, idle]) t.sessions.join(host.id, p.id);
    outsider?.send({ type: "ask", kind: "invite", to: { id: one.id } });
    placeContact(host, 0);
    for (const p of pair ? [one, two] : [one])
      p.edit((trip) => {
        trip.leader.z += 24 * 4096;
        trip.random.seed = 173;
        trip.field = { hi: 73, lo: 19 };
      });
    const { x, y, z } = one.trip().leader;
    host.edit((trip) => {
      required(trip.monsters[0]).point = { x: x + 1, y, z };
    });
    t.advance();
    const before = host.open();
    expect(before.fights.map((f) => f.heroes)).toEqual([pair ? [one.id, two.id] : [one.id]]);
    return { host, one, two, idle, before };
  }
  function browser(t: ReturnType<typeof setup>, p: Player) {
    t.sessions.disconnect(p.peer);
    const events: (RoomMessage | BattleUpdate | ActionReply)[] = [];
    const peer = new Browser(
      browserRules(),
      t.sessions,
      { hero: p.id, token: p.peer.token, language: 1 },
      (packet) => {
        if (typeof packet === "string") events.push(JSON.parse(packet));
      },
      () => {
        throw Error("Unexpected browser close");
      },
    );
    t.sessions.connect(peer);
    const send = (message: object) => peer.receive(JSON.stringify(message));
    send({ type: "online" });
    return {
      send,
      events,
      opening: () => required(events.find((e) => e.type === "battlePrompt")),
      [Symbol.dispose]() {
        peer.stop();
        t.sessions.connect(p.peer);
      },
    };
  }
  function settleEscape(t: ReturnType<typeof setup>, ...players: Player[]) {
    const room = required(players[0]).open(),
      f = required(room.fights[0]);
    f.battle.result = { turns: 1, outcome: "escaped", script: null, lead: f.battle.encounter.lead };
    f.phase = "recap";
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), room.revision);
    for (const p of players) submit(p, "recap", "done");
    expect(required(players[0]).open().fights).toHaveLength(0);
  }
  test("a full weapon stack blocks guest unequip through settlement and return", () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town);
    t.sessions.join(host.id, guest.id);
    const h = Hero.read(guest.seat().slot);
    const id = required(h.party(0).equipment[7]),
      gear = required(data.items.get(id));
    giveItem(h, gear, 99);
    expect(itemCount(h, gear)).toBe(99);
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), guest.id);
    placeContact(host, 0);
    t.advance();
    {
      using now = spyOn(performance, "now").mockReturnValue(1000);
      using peer = browser(t, guest);
      const opening = peer.opening();
      now.mockReturnValue(performance.now() + commandTick(opening.facts ?? []) * FRAME_MS);
      const q = required(opening.prompt ?? undefined),
        member = required(q.order[0]);
      const setup = required(q.members.find((m) => m.id === member)?.setup);
      expect(setup.weapon).toBe(id);
      expect(setup.weapons).toEqual([]);
      peer.send({
        type: "menu",
        revision: q.revision,
        id: "full",
        action: { kind: "unequip", member, slot: "weapon" },
      });
      expect(t.rooms.receipt(guest.id, "full")?.reason).toBe("choice");
    }
    settleEscape(t, host, guest);
    expect(t.sessions.leave(guest.id)).toBeTrue();
    const home = Hero.read(guest.seat().slot);
    expect(itemCount(home, gear)).toBe(99);
    expect(home.party(0).equipment[7]).toBe(id);
  });
  test("a guest leading a solo fight cannot switch their protagonist to AI", () => {
    using t = setup();
    const { one, before } = guestFight(t, false);
    const tactic = Hero.read(one.seat().slot).party(0).tactic;
    {
      using now = spyOn(performance, "now").mockReturnValue(1000);
      using peer = browser(t, one);
      const opening = peer.opening();
      now.mockReturnValue(performance.now() + commandTick(opening.facts ?? []) * FRAME_MS);
      const q = required(opening.prompt ?? undefined),
        member = required(q.members[0]);
      expect(member.id).toBe(1);
      expect(member.setup?.tactic).toBeNull();
      peer.send({
        type: "menu",
        revision: q.revision,
        id: "auto",
        action: { kind: "setTactics", member: member.id, tactic: 0 },
      });
      expect(t.rooms.receipt(one.id, "auto")?.reason).toBe("choice");
      expect(Bun.deepEquals(one.open().fights, before.fights)).toBeTrue();
    }
    settleEscape(t, one);
    expect(t.sessions.leave(one.id)).toBeTrue();
    expect(Hero.read(one.seat().slot).party(0).tactic).toBe(tactic);
  });
  for (const role of ["host", "guest"])
    test(`replayed browser leave cannot end a later Visit as ${role}`, () => {
      using t = setup();
      const host = t.player("a"),
        guest = t.player("b", town);
      t.sessions.join(host.id, guest.id);
      const p = role === "host" ? host : guest;
      using peer = browser(t, p);
      const revision = required(peer.events.findLast((e) => e.type === "roster")?.visitRevision);
      const action = { type: "leave", id: crypto.randomUUID(), revision };
      peer.send(action);
      expect(t.rooms.receipt(p.id, action.id)?.revision).toBe(revision);
      expect(host.open().seats).toHaveLength(1);
      t.sessions.join(host.id, guest.id);
      const fresh = host.open();
      expect(fresh.seats).toHaveLength(2);
      peer.send(action);
      peer.send({ ...action, id: crypto.randomUUID() });
      peer.send({ ...action, revision: fresh.revision });
      peer.send({ type: "leave" });
      expect(host.open().revision).toBe(fresh.revision);
    });
  function portable(t: ReturnType<typeof setup>, p: Player) {
    return required(
      t.db
        .query<{ save: Uint8Array; backup: Uint8Array | null }, [string]>(
          "SELECT save,backup FROM heroes WHERE id=?",
        )
        .get(p.id) ?? undefined,
    );
  }
  function attempts(t: ReturnType<typeof setup>) {
    return t.db.query("SELECT id FROM room_receipts WHERE id LIKE 'save-%'").all().length;
  }
  test("an uninterrupted field return saves the new map and story once without walking", async () => {
    using t = setup();
    const p = t.player("a");
    using _peer = browser(t, p);
    const before = portable(t, p).save;
    const { point, yaw } = area(data, town).layout.start;
    expect(p.seat().map).not.toBe(town);
    p.edit((trip) => {
      trip.pending = {
        kind: "travel",
        arrival: { map: town, entry: 0, option: 0, point, yaw, companions: [point] },
      };
    });
    t.sessions.changed(p.open());
    t.advance();
    expect(p.seat().map).toBe(town);
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(1);
    const first = portable(t, p);
    expect(importCard(first.save).quick?.map).toBe(town);
    expect(Bun.deepEquals(first.backup, before)).toBeTrue();
    p.edit((trip) => {
      trip.scene = { type: "event", id: 1 };
    });
    t.sessions.changed(p.open());
    const h = Hero.read(p.seat().slot);
    h.story = { ...h.story, progress: h.story.progress + 1 };
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), p.id);
    p.edit((trip) => {
      trip.scene = { type: "field" };
    });
    t.advance();
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(2);
    expect(importCard(portable(t, p).save).quick?.story).toEqual(h.story);
  });
  test("equipment waits for menu close, survives interruption and ignores unchanged retries", async () => {
    using t = setup();
    const p = t.player("a", town);
    const { revision } = p.open();
    const h = Hero.read(p.seat().slot);
    const weapon = required(data.items.get(required(h.party(0).equipment[7])));
    const unequip = { kind: "unequip", member: required(h.order[0]), slot: "weapon" } as const;
    function menu(id: string, action: MenuRequest["action"]) {
      const choice = p.seat().choice ?? 0;
      t.sessions.decide(revision, [{ hero: p.id, request: { type: "menu", id, revision, choice, action } }]);
      return required(t.rooms.receipt(p.id, id)).reason;
    }
    {
      using _peer = browser(t, p);
      expect(menu("open", { kind: "openMenu" })).toBeUndefined();
      expect(menu("change", unequip)).toBeUndefined();
      expect(menu("change", unequip)).toBeUndefined();
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(0);
      expect(menu("close", { kind: "closeMenu" })).toBeUndefined();
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(1);
      const saved = importCard(portable(t, p).save).hero;
      expect(itemCount(saved, weapon)).toBe(itemCount(h, weapon) + 1);
      expect(menu("again", { kind: "openMenu" })).toBeUndefined();
      expect(menu("empty", unequip)).toBeDefined();
      expect(menu("done", { kind: "closeMenu" })).toBeUndefined();
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(1);
      expect(menu("wear", { kind: "openMenu" })).toBeUndefined();
      expect(menu("equip", { ...unequip, kind: "equip", item: weapon.id })).toBeUndefined();
      expect(menu("exit", { kind: "closeMenu" })).toBeUndefined();
    }
    using _resume = browser(t, p);
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(2);
    expect(importCard(portable(t, p).save).hero.party(0).equipment[7]).toBe(weapon.id);
  }, 10000);
  test("releasing an interrupted menu saves the field once, even after movement alone", async () => {
    using t = setup();
    const p = t.player("a");
    const { revision } = p.open();
    const start = p.trip().leader;
    p.send({ type: "walk", id: "move", revision, direction: 6434, steps: 4 });
    for (let i = 0; i < 12; i++) t.advance();
    const { x, y, z, yaw } = p.trip().leader;
    expect(x !== start.x || z !== start.z).toBeTrue();

    // The second interruption happens at the already saved spot. Both
    // releases need their own receipt, unlike a clean login in the field.
    for (const n of [1, 2]) {
      p.send({ type: "menu", id: `pause-${n}`, revision, action: { kind: "openMenu" } });
      expect(p.seat().menu).toBeTrue();
      using peer = browser(t, p);
      peer.send({ type: "menus" });
      peer.send({ type: "menus" });
      expect(p.seat().menu).toBeUndefined();
      expect(attempts(t)).toBe(n - 1);
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(n);
      expect(importCard(portable(t, p).save).quick?.position).toEqual({ x, y, z, facing: yaw });
    }
    using clean = browser(t, p);
    clean.send({ type: "menus" });
    t.advance();
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(2);
  }, 10000);
  test("a newer quick save wins during the idle second and a refusal is not polled", async () => {
    using t = setup();
    const p = t.player("a", town);
    const h = Hero.read(p.seat().slot);
    h.gold += 17;
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), p.id);
    using _peer = browser(t, p);
    const before = portable(t, p);
    h.playTime += 60;
    h.gold += 23;
    const newer = quickSave(before.save, h, p.trip(), "solo");
    if (newer.kind !== "saved") throw Error(newer.reason);
    t.db.query("UPDATE heroes SET save=? WHERE id=?").run(newer.card, p.id);
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(1);
    t.advance();
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(1);
    const after = portable(t, p);
    expect(Buffer.compare(after.save, newer.card)).toBe(0);
    expect(after.backup).toEqual(before.backup);
  });
  test("a browser restored mid-scene saves the payout once at first idle without walking", async () => {
    using t = setup();
    const p = t.player("a", town);
    const card = () => portable(t, p).save;
    const before = card();
    const h = Hero.read(p.seat().slot);
    h.gold += 17;
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), p.id);
    p.edit((trip) => {
      trip.scene = { type: "event", id: 1 };
    });
    {
      using _peer = browser(t, p);
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(0);
      expect(Buffer.compare(card(), before)).toBe(0);
      p.edit((trip) => {
        trip.scene = { type: "field" };
      });
      t.advance();
      expect(attempts(t)).toBe(0);
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(1);
      expect(importCard(card()).quick?.gold).toBe(h.gold);
      expect(Buffer.compare(card().subarray(0, slotSize), before.subarray(0, slotSize))).toBe(0);
      t.advance();
      await Bun.sleep(1100);
      expect(attempts(t)).toBe(1);
    }
    using _reconnect = browser(t, p);
    t.advance();
    await Bun.sleep(1100);
    expect(attempts(t)).toBe(1);
  }, 10000);
  test("only the returning solo Hero saves after closing the menu", async () => {
    using t = setup();
    const p = t.player("a", town);
    const clean = t.player("b", town);
    const h = Hero.read(p.seat().slot);
    h.story = { ...h.story, progress: h.story.progress + 1 };
    t.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(h.seal(), p.id);
    const host = t.player("c");
    const guest = t.player("d", town);
    t.sessions.join(host.id, guest.id);
    using visiting = browser(t, guest);
    visiting.send({ type: "input", number: 1, buttons: 16 });
    visiting.send({ type: "input", number: 2, buttons: 0 });
    for (let i = 0; i < 12; i++) t.advance();
    expect(guest.trip().leader.moving).toBeFalsy();
    using _clean = browser(t, clean);
    using _peer = browser(t, p);
    const { revision } = p.open();
    function menu(kind: "openMenu" | "closeMenu") {
      const choice = p.seat().choice ?? 0;
      t.sessions.decide(revision, [
        { hero: p.id, request: { type: "menu", id: kind, revision, choice, action: { kind } } },
      ]);
      expect(required(t.rooms.receipt(p.id, kind)).reason).toBeUndefined();
    }
    menu("openMenu");
    await Bun.sleep(1100);
    expect(t.db.query("SELECT hero FROM room_receipts WHERE id LIKE 'save-%'").all()).toEqual([]);
    menu("closeMenu");
    await Bun.sleep(1100);
    expect(t.db.query("SELECT hero FROM room_receipts WHERE id LIKE 'save-%'").all()).toEqual([
      { hero: p.id },
    ]);
  });
  test("a browser autosave timer cannot cross Visit revisions", async () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town);
    t.sessions.join(host.id, guest.id);
    using peer = browser(t, host);
    peer.send({ type: "input", number: 1, buttons: 16 });
    peer.send({ type: "input", number: 2, buttons: 0 });
    for (let i = 0; i < 12; i++) t.advance();
    expect(host.seat().walk).toBeNull();
    expect(host.trip().leader.moving).toBeFalsy();
    const old = host.open().revision;
    const spy = spyOn(t.sessions, "receive");
    try {
      expect(t.sessions.leave(guest.id)).toBeTrue();
      await Bun.sleep(1100);
      const saves = () =>
        spy.mock.calls.map(([, text]) => JSON.parse(String(text))).filter((m) => m.action?.kind === "save");
      expect(saves().some((m) => m.revision === old)).toBeFalse();
      t.advance();
      await Bun.sleep(1100);
      expect(saves().map((m) => m.revision)).toEqual([host.open().revision]);
    } finally {
      spy.mockRestore();
    }
  });
  function brokenVisit(
    t: ReturnType<typeof setup>,
    map: number,
    kind: "pot" | "barrel",
    id: number,
    seed?: number,
  ) {
    const card = new Uint8Array(original);
    const h = importCard(card).hero;
    const flag = 0x79e + id;
    h.flags.set(flag, false);
    card.set(h.seal());
    const away = h.map;
    const host = t.player("a", map, card),
      guest = t.player("b", map);
    function examine(p: Player) {
      const before = Hero.read(p.seat().slot).gold;
      p.edit((trip) => {
        const c = required(trip.loot.find((c) => c.kind === kind && c.id === id));
        if (seed === undefined) c.loot = { type: 1, value: 31 };
        Object.assign(trip.leader, c.point, { z: c.point.z - 4096, yaw: 0, target: 0 });
      });
      p.send({ type: "field", id: "look", revision: p.open().revision, action: { kind: "examine" } });
      expect(required(t.rooms.receipt(p.id, "look")).reason).toBeUndefined();
      for (let i = 0; i < 4; i++) t.advance();
      return Hero.read(p.seat().slot).gold - before;
    }
    function travel(p: Player, map = away, roll?: number) {
      const { point, yaw } = area(data, map).layout.start;
      p.edit((trip) => {
        if (roll !== undefined) trip.random.seed = roll;
        trip.pending = {
          kind: "travel",
          arrival: { map, entry: 0, option: 0, point, yaw, companions: [point] },
        };
      });
      t.advance();
      expect(p.seat().map).toBe(map);
    }
    // Stage the loss, then let the room settle and load each destination.
    function lose(group: Player[], replies = group) {
      const { revision, fights } = required(group[0]).open();
      const f = required(fights[0]);
      expect(f.heroes).toEqual(group.map((p) => p.id));
      f.battle.result = { outcome: "defeat", lead: f.battle.encounter.lead, turns: 1, script: null };
      if (seed !== undefined) f.battle.encounter.seeds.field = seed;
      f.phase = "recap";
      t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify(fights), revision);
      for (const [i, p] of replies.entries()) {
        const request = { type: "recap", revision, prompt: f.prompt, id: "lost" } as const;
        const { room } = required(t.rooms.commit(revision, [{ hero: p.id, request }], 300 + i));
        expect(room.fights).toHaveLength(i + 1 === replies.length ? 0 : 1);
        const lists = room.seats.map((s) => s.trip?.broken);
        expect(new Set(lists).size).toBe(lists.length);
      }
      for (const p of group) {
        t.sessions.disconnect(p.peer);
        t.sessions.connect(p.peer);
      }
    }
    if (seed !== undefined) travel(host, map, seed);
    return { host, guest, flag, away, examine, travel, lose };
  }
  for (const [map, kind, id] of [
    [100, "pot", 291],
    [4506, "barrel", 42],
  ] as const)
    for (const route of ["occupied", "vacant", "same map", "split"]) {
      test(`defeat return with ${kind} after reload (${route})`, () => {
        using t = harness(loaded, original, true);
        const { host, guest, flag, away, examine, travel, lose } = brokenVisit(t, map, kind, id);
        expect(examine(host)).toBe(31);
        expect(host.trip().broken).toContain(id);
        t.sessions.join(host.id, guest.id);
        expect(guest.trip().broken).toContain(id);
        expect(Hero.read(guest.seat().slot).flags.has(flag)).toBeFalse();
        const ally = route === "split" ? t.player("c", away) : undefined;
        if (ally) t.sessions.join(host.id, ally.id);
        if (route === "same map") {
          // No roaming monsters in the return zone. Stage a local challenge.
          const { hero, slot, ...seat } = guest.seat();
          seat.challenge = { monster: 1 };
          seat.contact = true;
          t.db.query("UPDATE room_seats SET place=? WHERE hero=?").run(JSON.stringify(seat), hero);
          host.edit((trip) => {
            trip.cooldown = 100;
          });
        } else {
          travel(guest);
          if (ally) travel(ally);
          placeContact(guest, 0);
        }
        t.advance();
        if (route === "vacant") travel(host);
        lose(ally ? [guest, ally] : [guest]);
        expect(guest.seat().map).toBe(map);
        expect(Hero.read(guest.seat().slot).flags.has(flag)).toBeFalse();
        if (ally) {
          expect(ally.seat().map).toBe(away);
          expect(ally.trip().broken).not.toContain(id);
        }
        expect(examine(guest)).toBe(route === "vacant" ? 31 : 0);
        expect(guest.trip().broken).toContain(id);
        expect(Hero.read(guest.seat().slot).flags.has(flag)).toBe(route === "vacant");
        expect(Hero.read(host.seat().slot).flags.has(flag)).toBeTrue();
      });
    }
  // 406 has both roaming encounters and a church. Roll the original
  // containers with the same seed on entry and on the local return.
  for (const [kind, id, seed, amount] of [
    ["pot", 508, 182, 2],
    ["barrel", 160, 20, 48],
  ] as const) {
    test(`solo defeat return resets the ${kind} but keeps its spent flag`, () => {
      using t = harness(loaded, original, true);
      const { host, flag, examine, lose } = brokenVisit(t, 406, kind, id, seed);
      expect(examine(host)).toBe(amount);
      placeContact(host, 0);
      t.advance();
      lose([host]);
      expect(host.seat().map).toBe(406);
      expect(host.trip().broken).not.toContain(id);
      expect(Hero.read(host.seat().slot).flags.has(flag)).toBeTrue();
    });
    test(`defeat return keeps the broken ${kind} when the guest alone stays on the map`, () => {
      using t = harness(loaded, original, true);
      const { host, guest, flag, examine, travel, lose } = brokenVisit(t, 406, kind, id, seed);
      expect(examine(host)).toBe(amount);
      t.sessions.join(host.id, guest.id);
      travel(host);
      placeContact(guest, 0);
      t.advance();
      lose([guest]);
      expect(guest.seat().map).toBe(406);
      expect(examine(guest)).toBe(0);
      expect(guest.trip().broken).toContain(id);
      expect(Hero.read(guest.seat().slot).flags.has(flag)).toBeFalse();
    });
    for (const vacant of [false, true])
      test(`staggered defeat returns with ${kind} (vacant ${vacant})`, () => {
        using t = harness(loaded, original, true);
        const { host, guest, flag, examine, travel, lose } = brokenVisit(t, 406, kind, id, seed);
        expect(examine(host)).toBe(amount);
        const ally = t.player("c", 406);
        for (const p of [guest, ally]) t.sessions.join(host.id, p.id);
        travel(host, 4506);
        for (const p of [guest, ally]) {
          travel(p);
          placeContact(p, 0);
          t.advance();
          if (p === ally && vacant) travel(guest, 4506);
          lose([p]);
          expect(p.seat().map).toBe(406);
          expect(Hero.read(p.seat().slot).flags.has(flag)).toBeFalse();
          expect(examine(p)).toBe(p === ally && vacant ? amount : 0);
        }
      });
    for (const joins of ["bc", "cb"])
      for (const answers of ["bc", "cb"])
        test(`defeat return with ${kind} when only one stays (join ${joins}, reply ${answers})`, () => {
          using t = harness(loaded, original, true);
          const { host, guest, flag, examine, travel, lose } = brokenVisit(t, 406, kind, id, seed);
          expect(examine(host)).toBe(amount);
          const ally = t.player("c", 4506);
          const group = joins === "bc" ? [guest, ally] : [ally, guest];
          for (const p of group) t.sessions.join(host.id, p.id);
          travel(host);
          // The first resident owns the roster. B makes contact in either order.
          const owner = required(group[0]);
          ally.edit((trip) => {
            trip.leader.z += 8 * 4096;
          });
          placeContact(owner, 0);
          const { x, y, z } = guest.trip().leader;
          owner.edit((trip) => {
            required(trip.monsters[0]).point = { x: x + 1, y, z };
          });
          t.advance();
          lose(group, answers === "bc" ? [guest, ally] : [ally, guest]);
          expect(guest.seat().map).toBe(406);
          expect(Hero.read(guest.seat().slot).flags.has(flag)).toBeFalse();
          expect(ally.seat().map).toBe(4506);
          expect(ally.trip().broken).not.toContain(id);
          expect(examine(guest)).toBe(0);
          expect(guest.trip().broken).toContain(id);
          expect(Hero.read(guest.seat().slot).flags.has(flag)).toBeFalse();
        });
  }
  test("a break during a separate encounter is still spent after the fighter settles", () => {
    using t = harness(loaded, original, true);
    const { host, one } = guestFight(t, false);
    const room = host.open(),
      f = required(room.fights[0]);
    const flag = 0x79e + 12;
    expect(Hero.read(one.seat().slot).flags.has(flag)).toBeFalse();
    host.edit((trip) => {
      trip.loot = [
        { kind: "pot", id: 12, lock: 0, orientation: 0, point: trip.leader, loot: { type: 1, value: 31 } },
      ];
      trip.pending = { kind: "breaking", index: 0 };
    });
    t.advance();
    expect(one.seat().spent).toContain(flag);
    expect(Hero.read(one.seat().slot).flags.has(flag)).toBeFalse();
    f.battle.result = { turns: 1, outcome: "escaped", script: null, lead: f.battle.encounter.lead };
    f.phase = "recap";
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), room.revision);
    submit(one, "recap", "done");
    expect(one.seat().spent).toBeUndefined();
    expect(Hero.read(one.seat().slot).flags.has(flag)).toBeTrue();
  });
  test("two simultaneous breaks and a reload pay exactly once", () => {
    using t = harness(loaded, original, true);
    const a = t.player("a", town),
      b = t.player("b", town);
    t.sessions.join(a.id, b.id);
    const gold = () => [a, b].reduce((n, p) => n + Hero.read(p.seat().slot).gold, 0);
    const before = gold();
    for (const p of [a, b])
      p.edit((t) => {
        t.loot = [
          { kind: "pot", id: 12, lock: 0, orientation: 0, point: t.leader, loot: { type: 1, value: 31 } },
        ];
        t.pending = { kind: "breaking", index: 0 };
      });
    t.advance();
    expect(gold()).toBe(before + 31);
    for (const p of [a, b]) {
      expect(p.trip().broken).toEqual([12]);
      expect(Hero.read(p.seat().slot).flags.has(0x79e + 12)).toBeTrue();
      p.edit((t) => {
        t.pending = { kind: "breaking", index: 0 };
      });
    }
    t.advance();
    expect(gold()).toBe(before + 31);
  });
  test("a late host leaves both guests' previous participation and the first submitted vote intact", () => {
    using t = setup();
    const { host, one, two } = guestFight(t, true);
    for (const p of [one, two]) submit(p, "defend", "one");
    for (const p of [one, two]) submit(p, "recap", "seen");
    submit(one, "defend", "held");
    const previous = required(one.open().fights[0]);
    expect(previous.battle.alive[0]).toBeGreaterThan(0);
    const { x, y, z } = required(previous.monster).point;
    host.edit((t) => Object.assign(t.leader, { x, y, z: z - 4096 }));
    host.send({ type: "field", id: "join", revision: one.open().revision, action: { kind: "examine" } });
    const joined = required(host.open().fights[0]);
    expect(joined.heroes).toEqual(["a", "b", "c"]);
    expect(joined.battle.alive).toEqual([0, ...previous.battle.alive]);
    expect(joined.answers).toEqual([{ ...required(previous.answers[0]), seat: 1 }]);
    expect(joined.battle.choices).toEqual(previous.battle.choices);
    submit(host, "defend", "new");
    submit(two, "defend", "new");
    expect(one.open().fights[0]?.battle.round.turns).toBe(2);
  });
  test("a host cannot queue an exit during a fight, even when the last guest leaves", () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town);
    t.sessions.join(host.id, guest.id);
    placeContact(host, 0);
    guest.edit((trip) => {
      trip.leader.z += 22 * 4096;
    });
    t.advance();
    const revision = host.open().revision;
    const exit = { type: "leave", id: "host-exit", revision };
    host.send(exit);
    expect(host.seat().departing).toBeUndefined();
    expect(host.events.findLast((e) => e.type === "notice")?.text).toContain("finish");
    expect(t.sessions.leave(guest.id)).toBeTrue();
    const solo = host.open(),
      f = required(solo.fights[0]);
    f.battle.result = { turns: 1, outcome: "escaped", script: null, lead: f.battle.encounter.lead };
    f.phase = "recap";
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), solo.revision);
    submit(host, "recap", "done");
    expect(host.open().fights).toHaveLength(0);
    expect(host.seat().departing).toBeUndefined();
    host.send(exit);
    expect(host.open().seats).toHaveLength(1);
  });
  test("only guests who have returned home receive a home notice", () => {
    using t = setup();
    const { host, one, idle, before } = guestFight(t, false);
    host.send({ type: "leave", revision: before.revision, id: "end" });
    expect(one.events.findLast((e) => e.type === "notice")?.text).toContain("after the battle");
    expect(idle.events.findLast((e) => e.type === "notice")?.text).toContain("back in your own world");
    expect(one.open().fights).toHaveLength(1);
  });
  test("ending a Visit separates an offline fighter, then rejoining waits for their own result", () => {
    using t = harness(loaded, original, true);
    const { host, one, idle, before } = guestFight(t, false);
    const home = required(one.seat().home ?? undefined);
    t.sessions.disconnect(one.peer);
    const exit = { type: "leave", revision: before.revision, id: "end" } as const;
    host.send(exit);
    expect(host.open().seats).toHaveLength(1);
    expect(idle.seat().home).toBeNull();
    expect(host.trip().monsters.some((m) => m.slot === 0 && m.generation === 3)).toBeFalse();
    const isolated = one.open();
    expect(isolated.seats.map((s) => s.hero)).toEqual(["b"]);
    expect(Bun.deepEquals(isolated.seats[0]?.home, home)).toBeTrue();
    expect(Bun.deepEquals(isolated.fights, before.fights)).toBeTrue();
    expect(t.rooms.receipt(host.id, exit.id)?.revision).toBe(before.revision);
    t.sessions.join(host.id, idle.id);
    const fresh = host.open();
    host.send(exit);
    expect(t.rooms.leave(host.id, exit)).toEqual([]);
    expect(() => t.sessions.join(host.id, one.id)).toThrow();
    expect(Bun.deepEquals(host.open(), fresh)).toBeTrue();
    t.sessions.connect(one.peer);
    expect(prompt(one).fight.members).toEqual([1]);
    one.send({ type: "walk", revision: isolated.revision, id: "walk", direction: 0, steps: 1 });
    expect(t.rooms.receipt(one.id, "walk")?.reason).toBe("choice");
    const f = required(one.open().fights[0]);
    f.battle.result = { outcome: "defeat", lead: f.battle.encounter.lead, turns: 1, script: null };
    f.phase = "recap";
    const wallet = Hero.read(one.seat().slot).gold;
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), isolated.revision);
    const request = { type: "recap", revision: isolated.revision, prompt: f.prompt, id: "result" };
    one.send(request);
    expect(one.seat().home).toBeNull();
    expect(Bun.deepEquals(one.trip(), home.trip)).toBeTrue();
    expect(Hero.read(one.seat().slot).gold).toBe(Math.floor(wallet / 2));
    const after = one.open();
    one.send(request);
    expect(Bun.deepEquals(one.open(), after)).toBeTrue();
    expect(Bun.deepEquals(host.open(), fresh)).toBeTrue();
    t.sessions.join(host.id, one.id);
    expect(host.open().seats).toHaveLength(3);
  });
  test("detached allies and outsiders see a battle refusal even after reconnect", () => {
    using t = setup();
    const outsider = t.player(crypto.randomUUID());
    const { host, one, two } = guestFight(t, true, outsider);
    const pending = required(one.events.findLast((e) => e.type === "ask"));
    const ask = (from: Player, to: Player) => from.send({ type: "ask", kind: "invite", to: { id: to.id } });
    ask(one, two);
    expect(one.events.findLast((e) => e.type === "notice")?.text).toContain("same Visit");
    expect(t.sessions.leave(host.id)).toBeTrue();
    t.sessions.disconnect(two.peer);
    t.sessions.connect(two.peer);
    two.send({ type: "online" });
    const answer = one.events.length;
    one.send({ type: "answer", id: pending.id, accept: true });
    expect(one.events.slice(answer).findLast((e) => e.type === "notice")?.text).toContain("battle");
    for (const [from, to] of [
      [one, two],
      [two, outsider],
      [outsider, one],
    ] as const) {
      const start = from.events.length,
        target = to.events.length;
      ask(from, to);
      expect(from.events.slice(start).findLast((e) => e.type === "notice")?.text).toContain("battle");
      expect(to.events.slice(target).some((e) => e.type === "ask")).toBeFalse();
      expect(() => t.sessions.join(from.id, to.id)).toThrow(/battle/);
    }
    expect(one.open().seats.map((s) => s.hero)).toEqual([one.id, two.id]);
    expect(outsider.open().seats).toHaveLength(1);
  });
  test("guests continue an absent ally after the Visit ends and keep separate awards", () => {
    using t = harness(loaded, original, true);
    const { host, one, two } = guestFight(t, true);
    const homes = [one, two].map((p) => p.seat().home?.trip);
    submit(one, "defend", "held");
    t.sessions.disconnect(two.peer);
    expect(t.sessions.leave(host.id)).toBeTrue();
    const split = one.open();
    expect(split.seats.map((s) => s.hero)).toEqual(["b", "c"]);
    expect(split.fights[0]?.answers).toHaveLength(1);
    expect(t.rooms.receipt(one.id, "held")?.reason).toBeUndefined();
    const roster = required(one.events.findLast((e) => e.type === "roster"));
    expect(roster.host).toBeNull();
    expect(roster.visit).toEqual([]);
    expect(roster.visitRevision).toBeUndefined();
    const notices = one.events.filter((e) => e.type === "notice");
    one.send({ type: "leave", id: "detached", revision: split.revision });
    expect(one.events.filter((e) => e.type === "notice")).toEqual(notices);
    expect(roster.continueTurn).toBeTruthy();
    t.sessions.connect(two.peer);
    expect(one.events.findLast((e) => e.type === "roster")?.continueTurn).toBeNull();
    t.sessions.disconnect(two.peer);
    const turn = required(one.events.findLast((e) => e.type === "roster")).continueTurn;
    expect(turn).toBeTruthy();
    expect(turn).not.toBe(roster.continueTurn);
    one.send({ type: "continue", turn });
    const after = one.open(),
      f = required(after.fights[0]);
    expect(f.phase).toBe("recap");
    t.sessions.connect(two.peer);
    const outside = host.open();
    f.battle.result = { outcome: "victory", lead: f.battle.encounter.lead, turns: 1, script: null };
    const starting = [one, two].map((p) => Hero.read(p.seat().slot).gold);
    f.battle.round.gold = 120;
    f.battle.round.goldMultiplier = 1;
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), after.revision);
    for (const p of [one, two]) submit(p, "recap", "accept");
    const round = one.open();
    const expected = previewRewards(
      round,
      required(loaded.field.combat ?? undefined),
      required(round.fights[0]),
    ).result.participants;
    for (const [i, p] of [one, two].entries()) {
      const { revision, prompt: key } = prompt(p);
      const reward = { revision, id: "claim", type: "reward", prompt: key, action: { kind: "defer" } };
      p.send(reward);
      const result = p.open();
      expect(result.fights).toHaveLength(0);
      expect(p.seat().home).toBeNull();
      expect(Bun.deepEquals(p.trip(), homes[i])).toBeTrue();
      expect(Hero.read(p.seat().slot).gold).toBe(required(expected[i]).hero.gold);
      expect(Hero.read(p.seat().slot).gold).toBe(required(starting[i]) + 120);
      p.send(reward);
      expect(Bun.deepEquals(p.open(), result)).toBeTrue();
      expect(Bun.deepEquals(host.open(), outside)).toBeTrue();
      if (!i) expect(two.open().seats.map((s) => s.hero)).toEqual(["c"]);
    }
  });
  test("the host exit receipt and all separated rooms commit across process death", () => {
    using t = setup();
    const { host, before } = guestFight(t, true);
    const root = mkdtempSync(join(tmpdir(), "room-split-"));
    try {
      const old = digest(t.db);
      const files = ["before", "after"].map((side) => {
        const file = join(root, `${side}.sqlite`);
        t.db.query("VACUUM INTO ?").run(file);
        return file;
      });
      t.rooms.leave(host.id, { type: "leave", id: "exit", revision: before.revision });
      const next = digest(t.db);
      for (const [i, file] of files.entries()) {
        const result = Bun.spawnSync(
          [process.execPath, join(import.meta.dir, "strides.ts"), file, i ? "after" : "before"],
          { timeout: 15000 },
        );
        expect(result.signalCode).toBe("SIGKILL");
        const db = openDatabase(file);
        try {
          expect(digest(db) === (i ? next : old)).toBeTrue();
          const rooms = new Rooms(db, loaded);
          expect(rooms.open("b")?.seats.length).toBe(i ? 2 : 4);
          expect(rooms.open("a")?.seats.length).toBe(i ? 1 : 4);
          expect(!!rooms.receipt("a", "exit")).toBe(!!i);
        } finally {
          db.close();
        }
      }
    } finally {
      rmSync(root, { recursive: true });
    }
  }, 40000);
  test("simultaneous contacts on the same field claim distinct monsters in seat order", () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town);
    t.sessions.join(host.id, guest.id);
    placeContact(host, 0);
    guest.edit((trip) => {
      trip.leader.z += 22 * 4096;
      trip.random.seed = 173;
      trip.field = { hi: 73, lo: 19 };
    });
    const p = guest.trip().leader;
    host.edit((trip) => {
      const m = required(trip.monsters[0]);
      trip.monsters.push({ ...m, slot: 1, point: { x: p.x + 1, y: p.y, z: p.z } });
    });
    t.advance();
    const room = guest.open();
    expect(room.fights.map((f) => [f.heroes, f.monster?.slot])).toEqual([
      [["a"], 0],
      [["b"], 1],
    ]);
    expect(prompt(host).fight.members).toEqual([0]);
    expect(prompt(guest).fight.members).toEqual([1]);
    const second = room.fights[1];
    submit(host, "defend", "one");
    expect(host.open().fights[0]?.phase).toBe("recap");
    expect(Bun.deepEquals(guest.open().fights[1], second)).toBeTrue();
    submit(guest, "defend", "two");
    expect(guest.open().fights[1]?.phase).toBe("recap");
    const both = guest.open(),
      later = required(both.fights[1]);
    later.battle.result = { turns: 1, outcome: "escaped", script: null, lead: later.battle.encounter.lead };
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify(both.fights), both.revision);
    submit(guest, "recap", "finish");
    expect(guest.open().fights).toEqual([required(both.fights[0])]);
    expect(guest.trip().pending).toBeNull();
    expect(host.trip().pending?.kind).toBe("battle");
  });
  for (const reused of [false, true])
    test(`return only clears the contacted monster generation (reused ${reused})`, () => {
      using t = setup();
      const host = t.player("a"),
        guest = t.player("b", town);
      t.sessions.join(host.id, guest.id);
      placeContact(host, 0);
      guest.edit((trip) => {
        trip.leader.z += 22 * 4096;
      });
      t.advance();
      const room = host.open(),
        f = required(room.fights[0]);
      expect(f.heroes).toEqual(["a"]);
      const m = required(host.trip().monsters[0]);
      guest.edit((trip) => {
        trip.monsters = [{ ...m, generation: reused ? 4 : 3 }];
      });
      const before = guest.seat().slot;
      f.battle.result = { turns: 1, outcome: "escaped", script: null, lead: f.battle.encounter.lead };
      f.phase = "recap";
      t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), room.revision);
      submit(host, "recap", "done");
      expect(host.open().fights).toHaveLength(0);
      expect(guest.trip().monsters).toHaveLength(Number(reused));
      expect(host.trip().monsters).toEqual(guest.trip().monsters);
      expect(Bun.deepEquals(guest.seat().slot, before)).toBeTrue();
    });
  for (const [first, phase] of [
    ["host", "command"],
    ["guest", "command"],
    ["guest", "recap"],
  ] as const)
    test(`A joins a ${first} battle during ${phase} and walking alone does not`, () => {
      using t = setup();
      const host = t.player("a"),
        guest = t.player("b", town);
      t.sessions.join("a", "b");
      const owner = first === "host" ? host : guest,
        other = first === "host" ? guest : host;
      other.edit((trip) => {
        trip.leader.z += 21 * 4096;
      });
      const p = owner.trip().leader;
      placeContact(host, 0);
      host.edit((trip) => {
        required(trip.monsters[0]).point = { x: p.x + 1, y: p.y, z: p.z };
      });
      t.advance();
      expect(host.open().fights[0]?.heroes).toEqual([owner.id]);
      submit(owner, "defend", "one");
      if (phase === "command") submit(owner, "recap", "see");
      const before = required(host.open().fights[0]);
      expect(before.phase).toBe(phase);
      expect(before.battle.round.turns).toBe(1);
      other.edit((trip) => {
        Object.assign(trip.leader, { x: p.x, y: p.y, z: p.z - 4096 });
      });
      t.advance();
      expect(host.open().fights[0]?.heroes).toEqual([owner.id]);
      const ask = { type: "field", id: "join", revision: host.open().revision, action: { kind: "examine" } };
      other.send(ask);
      other.send(ask);
      const joined = required(other.open().fights[0]);
      expect(joined.heroes).toEqual(["a", "b"]);
      expect(joined.battle.owner).toBe(Number(first === "guest"));
      expect(joined.battle.round.actors.slice(2)).toEqual(before.battle.round.actors.slice(1));
      expect(joined.battle.round.actors[joined.battle.owner]).toEqual(before.battle.round.actors[0]);
      expect(joined.battle.round.publicSeed).toBe(before.battle.round.publicSeed);
      expect(joined.battle.round.battleSeed).toBe(before.battle.round.battleSeed);
      expect(joined.battle.alive[1 - joined.battle.owner]).toBe(0);
      expect(joined.battle.localTurns).toEqual(first === "host" ? [1, 0] : [0, 1]);
      if (phase === "recap") {
        expect(required(joined.battle.before).slice(1)).toEqual(required(before.battle.before));
        const { hp, mp, maxHp, maxMp, status } = required(joined.battle.round.actors[0]);
        expect(joined.battle.before?.[0]).toEqual({ hp, mp, maxHp, maxMp, status });
        submit(host, "recap", "host-see");
        submit(guest, "recap", "guest-see");
      }
      submit(host, "defend", "host");
      submit(guest, "defend", "guest");
      const second = required(host.open().fights[0]).battle;
      expect(second.round.turns).toBe(2);
      expect(second.localTurns).toEqual(first === "host" ? [2, 1] : [1, 2]);
    });
  test("a guest can take their reward home while the host still has a reward page", () => {
    using t = setup();
    const { host, guest } = touch(t);
    const room = host.open(),
      f = required(room.fights[0]);
    f.battle.result = { turns: 1, outcome: "victory", script: null, lead: f.battle.encounter.lead };
    f.battle.round.turns = 1;
    f.battle.localTurns.fill(1);
    f.battle.round.gold = 67;
    f.phase = "recap";
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), room.revision);
    submit(host, "recap", "ok");
    submit(guest, "recap", "ok");
    const request = {
      type: "reward",
      id: "done",
      revision: room.revision,
      prompt: prompt(guest).fight.prompt,
      action: { kind: "defer" },
    };
    const amount = (p: Player) => Hero.read(p.seat().slot).gold;
    const before = [amount(host), amount(guest)];
    guest.send(request);
    expect(guest.trip().pending).toBeNull();
    expect(amount(guest)).toBeGreaterThan(required(before[1]));
    expect(amount(host)).toBe(required(before[0]));
    expect(t.sessions.leave(guest.id)).toBeTrue();
    const gold = amount(guest);
    expect(host.open().fights[0]?.phase).toBe("rewards");
    host.send({ ...request, revision: host.open().revision });
    expect(amount(guest)).toBe(gold);
    expect(amount(host)).toBeGreaterThan(required(before[0]));
    expect(host.open().fights).toEqual([]);
  });
  test("a second map can start a battle while the first is waiting", () => {
    using t = setup();
    const host = t.player("a"),
      guest = t.player("b", town);
    t.sessions.join(host.id, guest.id);
    const other = required(
      [...data.list.maps.keys()].find(
        (id) =>
          id !== host.seat().map &&
          encounterGroups(data.encounters, id, Hero.read(host.seat().slot).story).some((g) =>
            g.monsters.some((m) => !m.extra && data.species.has(m.id)),
          ),
      ),
    );
    const { point, yaw } = area(data, other).layout.start;
    guest.edit((trip) => {
      trip.pending = {
        kind: "travel",
        arrival: { map: other, entry: 0, option: 0, point, yaw, companions: [] },
      };
    });
    t.advance();
    expect(guest.seat().map).toBe(other);
    placeContact(host, 0);
    t.advance();
    const before = host.open().fights[0];
    expect(before?.heroes).toEqual([host.id]);
    placeContact(guest, 0);
    t.advance();
    expect(guest.open().fights.map((f) => f.map)).toEqual([host.seat().map, other]);
    expect(Bun.deepEquals(host.open().fights[0], before)).toBeTrue();
  });
  function withCompanion() {
    const card = new Uint8Array(original);
    const h = importCard(card).hero;
    h.replaceRoster(
      [],
      [0, 2].map((id) => ({ id, member: h.party(0), held: h.held(0) })),
    );
    card.set(h.seal(), h.quick ? slotSize : 0);
    return card;
  }
  test("changing the last manual companion to AI cannot strand a turn", () => {
    using t = harness(loaded, withCompanion());
    const { host } = touch(t, 1);
    const { revision, prompt: key } = prompt(host);
    const f = required(host.open().fights[0]);
    required(f.battle.round.actors[0]).status |= 16;
    const companion = required(f.battle.party.members[1]);
    companion.tactic = 5;
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), revision);
    host.send({
      type: "configure",
      id: "auto",
      revision,
      prompt: key,
      action: { kind: "setTactics", member: companion.id, tactic: 0 },
    });
    expect(required(t.rooms.receipt(host.id, "auto")).reason).toBeUndefined();
    expect(host.open().fights[0]?.phase).toBe("recap");
  });
  test("only the waiting owner can change a battle row or weapon without spending a turn", () => {
    using t = setup();
    const { host, guest } = touch(t);
    const { revision, prompt: first, fight } = prompt(guest);
    const member = required(fight.members[0]);
    const current = () => required(host.open().fights[0]);
    const actor = () => required(current().battle.party.members.find((m) => m.id === member));
    const back = !actor().backRow;
    const action = { kind: "setLineup" as const, member, row: back ? ("back" as const) : ("front" as const) };
    const request = { type: "configure" as const, revision, prompt: first, action, id: "row" };
    host.send(request);
    expect(t.rooms.receipt(host.id, "row")?.reason).toBe("choice");
    guest.send(request);
    expect(required(t.rooms.receipt(guest.id, "row")).reason).toBeUndefined();
    expect(actor().backRow).toBe(back);
    expect(prompt(guest).prompt).not.toBe(first);
    const weapon = required(actor().equipment[7]).item;
    expect(weapon).toBeGreaterThan(0);
    const change = { type: "changeWeapon" as const, revision, member, item: weapon };
    guest.send({ ...change, id: "stale", prompt: first });
    expect(t.rooms.receipt(guest.id, "stale")?.reason).toBe("choice");
    for (const [id, expected] of [
      ["off", -1],
      ["on", weapon],
    ] as const) {
      const request = { ...change, id, prompt: prompt(guest).prompt };
      guest.send(request);
      guest.send(request);
      expect(required(t.rooms.receipt(guest.id, id)).reason).toBeUndefined();
      expect(required(actor().equipment[7]).item).toBe(expected);
      expect(current().answers).toHaveLength(0);
      expect(current().battle.round.turns).toBe(fight.round);
    }
    submit(guest, "defend", "confirm");
    guest.send({ ...request, id: "late", prompt: prompt(guest).prompt });
    expect(t.rooms.receipt(guest.id, "late")?.reason).toBe("choice");
    expect(current().answers).toHaveLength(1);
  });
  test("a dead enemy target leaves the guest answer open for a valid command", () => {
    using t = setup();
    const { host, guest } = touch(t);
    const { fight, revision } = prompt(guest);
    const f = required(host.open().fights[0]),
      b = f.battle;
    const target = required(fight.enemies[0]);
    const defeated = required(b.round.actors[b.party.members.length + target - 192]);
    defeated.hp = 0;
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), revision);
    submit(guest, "attack", "late");
    expect(t.rooms.receipt(guest.id, "late")?.reason).toBe("choice");
    expect(host.open().fights[0]?.answers).toHaveLength(0);
    expect(host.open().fights[0]?.battle.choices).toHaveLength(0);
    submit(guest, "defend", "retry");
    expect(required(t.rooms.receipt(guest.id, "retry")).reason).toBeUndefined();
    expect(host.open().fights[0]?.answers).toHaveLength(1);
  });
  test("a guest selects equipped gear on the manual item page and cannot substitute another item", () => {
    using t = setup();
    const { host, guest } = touch(t);
    const { fight, revision } = prompt(guest);
    const b = required(guest.open().fights[0]).battle;
    const member = required(fight.members[0]),
      actor = required(b.party.members.find((m) => m.id === member));
    const page = panelItems(actor, b.party.itemOrder),
      gear = Math.ceil(actor.held.filter((id) => id > 0).length / 4) * 4;
    const slot = page.findIndex((id, i) => i >= gear && id > 0 && !!lib.itemRow(id)?.readUInt16LE(22));
    expect(slot).toBeGreaterThanOrEqual(gear);
    const item = required(page[slot]);
    function choose(id: string, value: number) {
      guest.send({
        type: "submitTurn",
        id,
        revision,
        prompt: fight.prompt,
        commands: [{ member, kind: "item", slot, id: value, target: member }],
      });
      return required(t.rooms.receipt(guest.id, id));
    }
    expect(choose("wrong", item + 1).reason).toBe("choice");
    expect(host.open().fights[0]?.answers).toHaveLength(0);
    expect(choose("use", item).reason).toBeUndefined();
    expect(host.open().fights[0]?.battle.choices).toEqual([{ kind: "item", slot, target: member, member }]);
  });
  function charge(t: ReturnType<typeof setup>, host: Player, players: Player[]) {
    const room = host.open(),
      fight = required(room.fights[0]);
    const { revision } = room;
    for (const [i, m] of fight.battle.party.members.entries()) {
      const h = Hero.read(required(room.seats[i]).slot);
      h.party(0).vocation = i + 1;
      const { job, joint, coup } = required(lib.party([h]).members[0]);
      Object.assign(m, { job, joint, coup });
      required(fight.battle.round.actors[i]).actionFlags |= 1 << 27;
    }
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([fight]), revision);
    for (const [member, p] of players.entries()) {
      p.send({
        type: "submitTurn",
        id: "charge",
        revision,
        prompt: fight.prompt,
        commands: [
          { member, kind: "coup", target: battleOptions(lib, fight.battle, member).coup?.targets?.[0] },
        ],
      });
      expect(t.rooms.receipt(p.id, "charge")?.reason).toBeUndefined();
    }
    return { fight, revision };
  }

  // Combat waits are per owner. Exercise a drop of every seat and a
  // requested departure by each guest, including an idle host companion.
  for (const phase of ["command", "scripted", "companion", "joint", "recap", "rewards"] as const)
    test(`all absent or departing seats can be continued at ${phase}`, () => {
      const card = phase === "companion" ? withCompanion() : original;
      const size = phase === "companion" ? 2 : 4;
      for (let scenario = 0; scenario < 2 * size - 1; scenario++) {
        using t = harness(loaded, card);
        const { host, players } = touch(t, size);
        const missing = required(players[scenario < size ? scenario : scenario - size + 1]);
        const present = required(players.find((p) => p !== missing));
        const room = host.open(),
          f = required(room.fights[0]),
          revision = room.revision;
        if (phase === "scripted") {
          f.battle.encounter.script = 1;
          t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), revision);
        }
        if (phase === "joint") charge(t, host, players);
        if (phase === "recap") for (const p of players) submit(p, "defend", "ready");
        if (phase === "rewards") {
          f.battle.result = { turns: 1, outcome: "victory", script: null, lead: f.battle.encounter.lead };
          f.phase = "recap";
          t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), revision);
          for (const p of players) submit(p, "recap", "ready");
        }
        const held = required(host.open().fights[0]);
        expect(held.phase).toBe(phase === "scripted" || phase === "companion" ? "command" : phase);
        if (scenario < size) t.sessions.disconnect(missing.peer);
        else missing.send({ type: "leave", id: "exit", revision });
        for (const p of players) {
          if (p === missing) continue;
          const base = { revision, prompt: held.prompt, id: "respond" };
          if (phase === "joint") p.send({ ...base, type: "submitTurn", commands: [], coOp: { id: 0 } });
          else if (phase === "rewards") p.send({ ...base, type: "reward", action: { kind: "defer" } });
          else submit(p, phase === "recap" ? "recap" : "defend", "respond");
          expect(required(t.rooms.receipt(p.id, "respond")).reason).toBeUndefined();
        }
        const turn = required(present.events.findLast((e) => e.type === "roster")).continueTurn;
        expect(turn).toBeTruthy();
        present.send({ type: "continue", turn });
        expect(present.open().fights[0]?.phase).not.toBe(held.phase);
        if (phase === "rewards" && scenario >= size) expect(missing.open().seats).toHaveLength(1);
      }
    });

  // Input rows and winner indices from the four-console runs. 0 is
  // the first option here. The final row keeps the four individual moves.
  for (const [ballots, winner] of [
    [[0, 0, 1], 0],
    [[0, 0, 0, 1], 0],
    [[0, 0, 1, 1], null],
    [[0, 1, 1, 2], 1],
    [[1, 2, 0, 2], 2],
    [[4, 4, 4, 4], null],
  ] as const)
    test(`four charged Heroes vote after the intro: ${ballots.join("")}`, () => {
      using t = setup();
      const { host, players } = touch(t, 4);
      const { fight, revision } = charge(t, host, players);
      const ballot = prompt(host).fight;
      expect(ballot.phase).toBe("joint");
      expect(ballot.prompt).not.toBe(fight.prompt);
      const options = required(ballot.options);
      expect(options).toHaveLength(5);
      expect(options.at(-1)).toBe(0);
      const before = required(host.open().fights[0]).battle;
      const target = (id: number) => jointMoves(lib, before).find((m) => m.id === id)?.targets?.[0];
      const winning = winner === null ? null : required(options[winner]);
      const direct = resolve(
        lib,
        winning === null ? before : joint(before, 0, winning, target(winning) ?? 0),
      );
      const vote = (p: Player, id: number, key = "vote") =>
        p.send({
          type: "submitTurn",
          id: key,
          revision,
          prompt: ballot.prompt,
          commands: [],
          coOp: { id, ...(target(id) !== undefined && { target: required(target(id)) }) },
        });
      vote(host, 4095, "bad");
      expect(t.rooms.receipt(host.id, "bad")?.reason).toBe("choice");
      for (const [i, p] of players.entries()) {
        if (i === ballots.length) {
          t.sessions.disconnect(p.peer);
          host.send({ type: "online" });
          const turn = required(host.events.findLast((e) => e.type === "roster")).continueTurn;
          expect(turn).toBeTruthy();
          host.send({ type: "continue", turn });
          expect(host.open().fights[0]?.phase).toBe("recap");
          break;
        }
        vote(p, required(options[required(ballots[i])]));
        t.sessions.disconnect(p.peer);
        t.sessions.connect(p.peer);
        vote(p, 0);
        expect(t.rooms.receipt(p.id, "vote")?.reason).toBeUndefined();
        expect(prompt(p).fight.phase).toBe(i === 3 ? "recap" : "joint");
      }
      const actual = required(host.open().fights[0]).battle;
      expect(Bun.deepEquals(actual.events, direct.events)).toBeTrue();
      expect(Bun.deepEquals(actual.round, direct.round)).toBeTrue();
    });
  test("Each player commands only their own Hero. A split vote consumes one turn", () => {
    using t = setup();
    const { host, guest } = touch(t);
    const { fight, revision, prompt: key } = prompt(host);
    expect(fight.phase).toBe("command");
    expect(fight.members).toEqual([0]);
    expect(prompt(guest).fight.members).toEqual([1]);
    const old = host.open();
    guest.send({
      type: "submitTurn",
      id: "wrong",
      prompt: key,
      revision,
      commands: [{ member: 0, kind: "defend" }],
    });
    expect(t.rooms.receipt(guest.id, "wrong")?.reason).toBe("choice");
    expect(Bun.deepEquals(old.fights[0], host.open().fights[0])).toBeTrue();
    guest.send({ type: "walk", revision, id: "step", direction: 0, steps: 1 });
    expect(t.rooms.receipt(guest.id, "step")?.reason).toBe("choice");
    submit(guest, "flee", "leave");
    t.sessions.disconnect(guest.peer);
    submit(host, "defend", "stay");
    expect(prompt(host).fight.split).toBeTrue();
    expect(prompt(host).fight.round).toBe(fight.round + 1);
    host.send({ type: "flee", revision, prompt: key, id: "late" });
    expect(t.rooms.receipt(host.id, "late")?.reason).toBe("choice");
    submit(host, "recap", "again");
    const offer = () => required(host.events.findLast((e) => e.type === "roster")).continueTurn;
    const stale = offer();
    expect(stale).toBeTruthy();
    t.sessions.connect(guest.peer);
    guest.send({ type: "online" });
    expect(offer()).toBeNull();
    host.send({ type: "continue", turn: stale });
    expect(prompt(host).fight.phase).toBe("recap");
    t.sessions.disconnect(guest.peer);
    expect(offer()).not.toBe(stale);
    host.send({ type: "continue", turn: offer() });
    expect(prompt(host).fight.phase).toBe("command");
    expect(prompt(host).fight.round).toBe(fight.round + 1);
    submit(host, "defend", "done");
    expect(offer()).toBeTruthy();
    host.send({ type: "continue", turn: offer() });
    expect(host.open().fights[0]?.phase).toBe("recap");
    expect(host.open().fights[0]?.battle.owner).toBe(0);
  });

  test("a vacant party slot survives a fight and two escape votes roll once", () => {
    using t = setup();
    const { host, guest, volume } = touch(t, "gap");
    const f = required(host.open().fights[0]);
    expect(prompt(guest).fight.members).toEqual([2]);
    submit(host, "flee", "first");
    expect(host.open().fights[0]?.battle.fleeResult).toBeNull();
    submit(guest, "flee", "last");
    const result = required(guest.open().fights[0]);
    expect(result.phase).toBe("recap");
    expect(result.battle.guestFleeAttempts).toEqual([0, 1]);
    expect(result.battle.round.turns).toBe(
      f.battle.round.turns + Number(result.battle.result?.outcome !== "escaped"),
    );
    expect(t.sessions.leave(guest.id)).toBeFalse();
    expect(result.battle.result?.outcome).toBe("escaped");
    submit(host, "recap", "done");
    submit(guest, "recap", "done");
    expect(guest.open().seats).toHaveLength(1);
    expect(host.trip().pending).toBeNull();
    expect(Hero.read(guest.seat().slot).volume).toEqual(required(volume));
    expect(guest.trip().place.id).toBe(town);
  });

  for (const count of [1, 4] as const)
    test(`reloading every command and recap matches uninterrupted combat for ${count} player(s)`, () => {
      using t = setup();
      const { host, players } = touch(t, count);
      let live = host.open();
      const { revision } = live;
      let decisions = 0;
      for (let i = 0; i < 80 && live.fights[0]; i++) {
        const current = live.fights[0];
        for (const player of players) {
          if (!live.fights[0] || live.fights[0].prompt !== current.prompt) break;
          const { fight } = prompt(player);
          if (!fight.waiting) continue;
          const basic = { id: `answer${++decisions}`, revision, prompt: fight.prompt };
          const request: FightRequest =
            fight.phase === "rewards"
              ? { ...basic, type: "reward", action: { kind: "defer" } }
              : fight.phase === "recap"
                ? { ...basic, type: "recap" }
                : {
                    ...basic,
                    type: "submitTurn",
                    commands: fight.members.map((member) => ({
                      kind: "attack",
                      target: required(fight.enemies[0]),
                      member,
                    })),
                  };
          const direct = step(
            live,
            [{ kind: "fight", hero: player.id, request }],
            133,
            loaded.field,
            false,
            live.cursor,
          );
          live = { ...direct.room, revision, cursor: live.cursor + 1 };
          player.send(request);
          expect(Bun.deepEquals(live, host.open())).toBeTrue();
        }
      }
      expect(decisions).toBeGreaterThanOrEqual(count * 2);
      expect(live.fights[0]).toBeUndefined();
      expect(live.seats).toHaveLength(count);
    });
  for (const seed of [17, 81, 537, 9742])
    test(`four players retry a fight and field inputs across drops and interrupted commits, seed ${seed}`, () => {
      using t = harness(loaded, original, true);
      const random = draws(seed);
      const { players, host } = touch(t, 4);
      const { revision, seats } = host.open();
      const wings = required(data.items.get(loan));
      const loans = seats.map((s) => itemCount(Hero.read(s.slot), wings, true));
      let sequence = 0,
        drops = 0;
      function retry(p: Player, request: object) {
        const id = String(++sequence);
        const packet = { id, revision, ...request };
        if (random(3) === 0) {
          t.sessions.disconnect(p.peer);
          p.send(packet);
          expect(t.rooms.receipt(p.id, id)).toBeUndefined();
          t.sessions.connect(p.peer);
          drops++;
        }
        p.send(packet);
        t.sessions.flush(revision);
        const receipt = required(t.rooms.receipt(p.id, id));
        expect(receipt.reason).toBeUndefined();
        const saved = host.open();
        if (random(2)) {
          t.sessions.disconnect(p.peer);
          t.sessions.connect(p.peer);
          drops++;
        }
        p.send(packet);
        t.sessions.flush(revision);
        expect(t.rooms.receipt(p.id, id)).toEqual(receipt);
        expect(Bun.deepEquals(host.open(), saved)).toBeTrue();
      }
      let victory = false;
      for (let i = 0; i < 250; i++) {
        const current = host.open().fights[0];
        if (!current) break;
        const waiting = players.filter((p, i) => !current.returned?.[i] && prompt(p).fight.waiting);
        const p = required(waiting[random(waiting.length)]);
        const { fight } = prompt(p);
        if (current.battle.result && current.phase === "rewards" && waiting.length === 1) {
          expect(current.battle.result.outcome).toBe("victory");
          let battle = current.battle;
          while (wait(battle).kind === "action") battle = advance(battle);
          const expected = settle(
            lib,
            battle,
            seats.map((s) => Hero.read(s.slot)),
            required(loaded.field.combat ?? undefined).quests,
          );
          retry(p, { type: "reward", action: { kind: "defer" }, prompt: fight.prompt });
          for (const [j, s] of host.open().seats.entries())
            expect(Buffer.compare(s.slot, required(expected.participants[j]).hero.seal())).toBe(0);
          victory = true;
        } else
          retry(
            p,
            fight.phase === "rewards"
              ? { type: "reward", action: { kind: "defer" }, prompt: fight.prompt }
              : fight.phase === "recap"
                ? { type: "recap", prompt: fight.prompt }
                : {
                    type: "submitTurn",
                    prompt: fight.prompt,
                    commands: fight.members.map((member) =>
                      random(4)
                        ? { member, kind: "attack", target: required(fight.enemies[0]) }
                        : { member, kind: "defend" },
                    ),
                  },
          );
      }
      expect(victory).toBeTrue();
      expect(host.open().fights[0]).toBeUndefined();
      for (let i = 0; i < 34; i++) {
        const p = required(players[random(4)]);
        if (p.seat().menu) retry(p, { type: "menu", action: { kind: "closeMenu" } });
        else if (random(4) === 0) retry(p, { type: "menu", action: { kind: "openMenu" } });
        else retry(p, { type: "walk", direction: random(25736), steps: random(9) + 1 });
        t.advance();
      }
      for (const p of players) if (p.seat().menu) retry(p, { type: "menu", action: { kind: "closeMenu" } });
      expect(drops).toBeGreaterThan(0);
      expect(t.sessions.leave(host.id)).toBeTrue();
      for (const [j, p] of players.entries()) {
        expect(p.open().seats).toHaveLength(1);
        expect(itemCount(Hero.read(p.seat().slot), wings, true)).toBe(required(loans[j]) - Number(j !== 0));
        if (j) expect(Bun.deepEquals(p.trip(), seats[j]?.home?.trip)).toBeTrue();
      }
    }, 60000);
  test("level awards survive reconnect, an invalid build, passing and deferring", () => {
    using t = harness(loaded, original, true);
    const { host, guest, players } = touch(t);
    const combat = required(loaded.field.combat ?? undefined);
    let seq = 0;
    for (let i = 0; i < 80 && !host.open().fights[0]?.battle.result; i++) {
      const before = required(host.open().fights[0]);
      for (const p of players) {
        const { fight } = prompt(p);
        if (fight.waiting && fight.prompt === before.prompt)
          submit(p, fight.phase === "recap" ? "recap" : "attack", String(++seq));
      }
    }
    const before = host.open(),
      f = required(before.fights[0]);
    expect(f.battle.result?.outcome).toBe("victory");
    f.battle.round.experience = 10000000;
    t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([f]), before.revision);
    for (const p of players) submit(p, "recap", "see");
    const page = host.open(),
      key = required(page.fights[0]).prompt;
    const preview = () =>
      previewRewards(host.open(), combat, required(host.open().fights[0])).result.participants;
    const show = preview();
    const hero = required(show[0]).hero,
      m = hero.party(0);
    const tree = required(lib.vocations[m.vocation]?.find((t) => t > 0 && required(m.skillPoints[t]) < 100));
    expect(prompt(host).fight.skillMember).toBe(0);
    expect(prompt(guest).fight.skillMember).toBe(0);
    function reward(p: Player, id: string, action: object) {
      p.send({ type: "reward", id, revision: page.revision, prompt: key, action });
      return required(t.rooms.receipt(p.id, id)).reason;
    }
    const build = { kind: "allocate", member: 0, choices: [{ tree, points: 1 }] };
    expect(reward(host, "wrong", { ...build, member: 1 })).toBe("choice");
    expect(reward(host, "over", { ...build, choices: [{ tree: 0, points: 1 }] })).toBe("choice");
    expect(Bun.deepEquals(host.open().fights[0], page.fights[0])).toBeTrue();
    expect(reward(host, "apply", build)).toBeUndefined();
    t.sessions.disconnect(host.peer);
    t.sessions.connect(host.peer);
    expect(prompt(host).fight.skillMember).toBeUndefined();
    expect(reward(host, "apply", build)).toBeUndefined();
    expect(reward(host, "again", build)).toBe("choice");
    expect(reward(guest, "pass", { kind: "pass", member: 0 })).toBeUndefined();
    const after = preview();
    expect(after[0]?.hero.party(0).remainingSkillPoints).toBe(m.remainingSkillPoints - 1);
    expect(after[1]?.hero.party(0).remainingSkillPoints).toBe(show[1]?.hero.party(0).remainingSkillPoints);
    expect(reward(host, "end", { kind: "defer" })).toBeUndefined();
    expect(Buffer.compare(host.seat().slot, required(after[0]).hero.seal())).toBe(0);
    expect(Buffer.compare(guest.seat().slot, required(before.seats[1]).slot)).toBe(0);
    t.sessions.disconnect(guest.peer);
    host.send({ type: "online" });
    const turn = required(host.events.findLast((e) => e.type === "roster")).continueTurn;
    expect(turn).toBeTruthy();
    host.send({ type: "continue", turn });
    expect(host.open().fights[0]).toBeUndefined();
    for (const [i, s] of host.open().seats.entries())
      expect(Buffer.compare(s.slot, required(after[i]).hero.seal())).toBe(0);
  });
  test("Victory releases each Hero once and preserves earlier awards across a later failed commit", () => {
    using t = setup();
    const { host, guest } = touch(t);
    const { revision } = host.open();
    const players = [host, guest];
    let answers = 0;
    for (let i = 0; i < 80; i++) {
      const saved = required(host.open().fights[0]);
      expect(Bun.deepEquals(saved, guest.open().fights[0])).toBeTrue();
      if (saved.battle.result) break;
      for (const player of players) {
        const { fight } = prompt(player);
        if (fight.prompt !== saved.prompt || !fight.waiting) continue;
        const id = `turn${++answers}`;
        submit(player, fight.phase === "recap" ? "recap" : "attack", id);
        expect(t.rooms.receipt(player.id, id)?.reason).toBeUndefined();
      }
    }
    const before = host.open(),
      f = required(before.fights[0]);
    expect(f.battle.result?.outcome).toBe("victory");
    expect(f.phase).toBe("recap");
    expect(answers).toBeGreaterThanOrEqual(2);
    let b = f.battle;
    while (wait(b).kind === "action") b = advance(b);
    const expected = settle(
      lib,
      b,
      before.seats.map((s) => Hero.read(s.slot)),
      required(loaded.field.combat ?? undefined).quests,
    );
    submit(host, "recap", "done");
    submit(guest, "recap", "done");
    const rewards = required(host.open().fights[0]);
    expect(rewards.phase).toBe("rewards");
    host.send({ type: "reward", action: { kind: "defer" }, revision, id: "defer", prompt: rewards.prompt });
    const prior = guest.open();
    const snapshot = required(host.events.findLast((e) => e.type === "snapshot"));
    expect(snapshot.fight).toBeUndefined();
    expect(!!snapshot.field).toBeTrue();
    expect(prompt(guest).fight.phase).toBe("rewards");
    const last = {
      hero: guest.id,
      request: { type: "reward", action: { kind: "defer" }, id: "last", prompt: rewards.prompt, revision },
    } as const;
    t.db.exec(
      "CREATE TRIGGER broken BEFORE UPDATE OF slot ON room_seats WHEN OLD.hero='b' BEGIN SELECT RAISE(ABORT,'broken'); END",
    );
    expect(() => t.rooms.commit(revision, [last], 300)).toThrow("broken");
    expect(t.rooms.receipt(guest.id, "last")).toBeUndefined();
    expect(Bun.deepEquals(prior, host.open())).toBeTrue();
    t.db.exec("DROP TRIGGER broken");
    t.sessions.disconnect(guest.peer);
    const turn = required(host.events.findLast((e) => e.type === "roster")).continueTurn;
    expect(turn).toBeTruthy();
    t.sessions.connect(guest.peer);
    host.send({ type: "continue", turn });
    expect(host.open().fights[0]?.phase).toBe("rewards");
    guest.send(last.request);
    const after = host.open();
    expect(after.fights[0]).toBeUndefined();
    expect(host.trip().pending).toBeNull();
    expect(host.trip().monsters).toEqual([]);
    expect(host.trip().cooldown).toBe(124);
    for (const [i, s] of after.seats.entries()) {
      expect(Buffer.compare(s.slot, required(expected.participants[i]).hero.seal())).toBe(0);
      expect(Buffer.compare(s.slot, required(before.seats[i]).slot)).not.toBe(0);
    }
    guest.send(last.request);
    expect(Bun.deepEquals(after, guest.open())).toBeTrue();
    expect(guest.events.filter((e) => e.type === "receipt" && e.id === "last")).toHaveLength(2);
    t.advance();
    expect(host.trip().cooldown).toBe(122);
  });
  test("loopback battle resumes from committed commands and offers only absent turns", async () => {
    using t = setup();
    const { host, guest } = touch(t);
    const { revision, prompt: key } = prompt(guest);
    submit(guest, "defend", "guest");
    t.sessions.stop();
    const server = start(new Rooms(t.db, loaded));
    const socket = await signIn(server.url.origin, host);
    const timeout = setTimeout(() => socket.close(), 3000);
    try {
      const reader = new ReadableStream<RoomMessage>({
        start(controller) {
          socket.onmessage = ({ data }) => controller.enqueue(JSON.parse(data));
          socket.onclose = () => controller.close();
        },
      }).getReader();
      async function next() {
        const { value } = await reader.read();
        return required(value);
      }
      const first = await next();
      if (first.type !== "snapshot" || !first.fight) throw Error("Missing fight");
      expect(first.fight.members).toEqual([0]);
      expect(first.fight.prompt).toBe(key);
      socket.send(JSON.stringify({ type: "online" }));
      expect(await next()).toMatchObject({ type: "roster", continueTurn: null });
      const request = {
        type: "submitTurn",
        commands: [{ member: 0, kind: "defend" }],
        revision,
        prompt: key,
        id: "host",
      };
      socket.send(JSON.stringify(request));
      expect(await next()).toMatchObject({ type: "snapshot", fight: { phase: "recap" } });
      expect(await next()).toMatchObject({ type: "receipt", id: "host" });
      socket.send(JSON.stringify(request));
      expect(await next()).toMatchObject({ type: "receipt", id: "host" });
      expect(host.open().fights[0]?.battle.round.turns).toBe(1);
      const recap = required(host.open().fights[0]);
      socket.send(JSON.stringify({ type: "recap", revision, prompt: recap.prompt, id: "ack" }));
      expect(await next()).toMatchObject({ type: "snapshot", fight: { waiting: false } });
      expect(await next()).toMatchObject({ type: "receipt", id: "ack" });
      const offer = await next();
      if (offer.type !== "roster" || !offer.continueTurn) throw Error("Missing continuation");
      socket.send(JSON.stringify({ type: "continue", turn: offer.continueTurn }));
      expect(await next()).toMatchObject({ type: "snapshot", fight: { phase: "command" } });
    } finally {
      clearTimeout(timeout);
      socket.close();
      await server.stop();
    }
  });
}
