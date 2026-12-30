import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { stickYaw } from "@dqix/rom/walk";
import { stickButtons } from "@dqix/wire/messages";
import type { RoomRequest } from "@dqix/wire/room";
import { area, quickSave, resumeField } from "@dqix/world/field/trip";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { exportCard, importCard } from "@dqix/world/save";
import type { Route } from "../../../world/test/joined/quests.ts";
import { flags, program, ready, state } from "../../../world/test/kit/reference.ts";
import { Accounts } from "../../src/accounts.ts";
import { snapshot } from "../../src/next/session.ts";
import { type RoomRules, Rooms } from "../../src/next/store.ts";
import { harness } from "./harness.ts";
import { loadRules } from "./strides.ts";

type Move = [heading: number, strides: number];
function steer(c: ReturnType<typeof ready>, heading: number) {
  const camera = c.view.getInt32(c.view.getInt32(state + 0x3b0, true) + 112, true);
  const angle = (Math.round(((heading * 3217 - camera) * 128) / 25736) + 128) % 128;
  const input = { buttons: stickButtons(angle), angle };
  c.frame(input);
  c.frame(input);
  return (stickYaw(angle) + camera + 25736) % 25736;
}

function settle(c: ReturnType<typeof ready>) {
  for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
  if (!c.fieldStep) c.frame({ buttons: 0 });
}

function approach(
  loaded: RoomRules,
  card: Uint8Array,
  moves: Move[],
  control?: "church" | "resident" | "areas" | "gather",
) {
  const reference = program(),
    c = ready(reference, card);
  const word = (a: number) => c.view.getInt32(a, true);
  function original() {
    const body = word(state + 8 + 4 * required(c.memory[state + 0x397c]));
    return [word(body + 68), word(body + 72), word(body + 76), word(body + 84)];
  }
  using t = harness(loaded, card);
  const accounts = new Accounts(t.db);
  const hero = required(accounts.list(accounts.provision(card).id)[0]).id;
  let rooms = t.rooms,
    room = required(rooms.open(hero)),
    tick = 0,
    n = 0;
  const seat = () => required(room.seats[0]);
  const body = () => required(snapshot(room, seat()).seats[0]);
  function act(request?: RoomRequest) {
    if (!request) tick += 33;
    const change = required(rooms.commit(room.revision, request ? [{ request, hero }] : [], tick));
    if (request) expect(required(change.replies.get(hero)).reason).toBeUndefined();
    room = change.room;
  }
  function recover() {
    expect(Bun.deepEquals(rooms.open(hero), room)).toBeTrue();
    rooms = new Rooms(t.db, loaded);
    const recovered = required(rooms.open(hero));
    expect(Bun.deepEquals(recovered, room)).toBeTrue();
    room = recovered;
  }
  const h = Hero.read(seat().slot);
  const trip = () => required(seat().trip ?? undefined);
  const boot = importCard(required(reference.writeQuickSave(c.memory))).hero;
  for (let id = 0; id < 204; id++) expect(h.quest(id), `quest ${id}`).toEqual(boot.quest(id));
  expect(h.questState).toEqual(boot.questState);
  expect(h.questRecords).toEqual(boot.questRecords);
  expect(h.gold).toBe(boot.gold);
  expect(h.bag).toEqual(boot.bag);
  if (control === "gather" || control === "resident" || control === "areas") {
    const saved = importCard(card).hero;
    expect(saved.quick).toBe(control !== "gather");
    expect(saved.spots.some((word) => word >>> 31 && (word >>> 17) & 255)).toBeTrue();
    expect(h.spotSet).toBe(boot.spotSet);
    expect(h.spots).toEqual(boot.spots);
    if (saved.quick) expect(h.spots).toEqual(saved.spots);
    else expect(h.spots).not.toEqual(saved.spots);
  }
  if (control === "gather") {
    // A regular load finishes the first minute pass during the loading screen.
    // The following live updates must not decrement any countdown a second time.
    const clock = () => trip().clock;
    expect(clock().index).toBe(0);
    expect(clock().seconds).toBeCloseTo(99 / 30);
    for (let i = 0; i < 100; i++) {
      c.frame({ buttons: 0 });
      c.frame({ buttons: 0 });
      act();
      if (i === 4) recover();
      expect(clock().index).toBe(0);
    }
    recover();
    expect(clock().seconds).toBeCloseTo(199 / 30);
    const later = importCard(required(reference.writeQuickSave(c.memory))).hero;
    expect(later.spots).toEqual(boot.spots);
    expect(Hero.read(seat().slot).spots).toEqual(later.spots);
    return false;
  }
  if (control === "resident") {
    const game = c.game as typeof c.game & {
      GetNPCManager_0203cf4c(): number;
      FindNPCById_0203df78(manager: number, id: number): number;
    };
    expect(importCard(card).hero.questStage(133)).toBe(0);
    expect(boot.questStage(133)).toBe(1);
    expect(game.FindNPCById_0203df78(game.GetNPCManager_0203cf4c(), 100)).not.toBe(0);
    expect(trip().people.some((p) => p.npc === 100)).toBeTrue();
  }
  const areas: number[] = [];
  for (let a = word(flags + 0x494); a; a = word(a + 0x2c)) areas.push(c.view.getUint16(a, true));
  settle(c);
  for (let i = 0; i < 60; i++) act();
  recover();
  if (control === "resident") expect(trip().people.some((p) => p.npc === 100)).toBeTrue();
  if (control === "areas") {
    expect(areas).toHaveLength(2);
    // Compare the triggered event. A wandering resident can change the stride.
    expect(trip().areas.map((a) => a.id)).toEqual(areas);
    const directions: number[] = [];
    let originalEvent = 0;
    for (let i = 0; i < 160; i++) {
      directions.push(steer(c, 6));
      if (!c.game.party_ready(0)) {
        originalEvent = c.view.getUint16(word(word(state) + 0x3734) + 8, true);
        break;
      }
    }
    expect(originalEvent).toBe(28700);
    for (let i = 0; i < 160 && trip().scene.type === "field"; i++) {
      act({
        type: "walk",
        revision: room.revision,
        id: String(++n),
        steps: 1,
        direction: directions[i] ?? required(directions.at(-1)),
      });
      act();
    }
    expect(trip().scene).toMatchObject({ type: "event", id: originalEvent });
    expect(trip().areas.map((a) => a.id)).toEqual(areas);
    act();
    recover();
    expect(trip().scene).toMatchObject({ type: "event", id: originalEvent });
    expect(trip().areas.map((a) => a.id)).toEqual(areas);
    return false;
  }
  const map = body().map;
  function walk(route: Move[]) {
    const start = body().map;
    for (const [heading, steps] of route) {
      for (let j = 0; j < steps; j++) {
        const direction = steer(c, heading);
        act({ type: "walk", revision: room.revision, id: String(++n), steps: 1, direction });
        act();
        const b = body();
        if (b.map !== start) {
          // The room lands immediately. Let the original finish its transition.
          for (let k = 0; k < 600; k++) {
            c.frame({ buttons: 0 });
            if (k > 130 && c.game.party_ready(0) && c.fieldStep) break;
          }
          for (let k = 0; k < 65; k++) act();
          expect(body().map).toBe(c.view.getUint16(0x20fb3f0, true));
          return;
        }
        expect([b.x, b.y, b.z, b.yaw], `stride ${n}`).toEqual(original());
        if (j === steps - 10 || n === 90) recover();
      }
    }
  }
  if (control === "church") {
    walk([
      [6, 10],
      [7, 10],
      [0, 30],
      [1, 15],
      [0, 18],
    ]);
    expect(body().map).not.toBe(map);
  }
  const before = body().map;
  walk(moves);
  recover();
  return body().map !== before;
}

const { DQIX_ROM: path, DQIX_JOINED_TRIAL: base } = process.env;
if (!path || !base || !process.env.DQIX_STORY_TRIAL) test.skip("cold field collision", () => {});
else {
  const { loaded, data } = loadRules(path);
  const read = (name: string) => readFileSync(join(base, "..", name));
  const routes: Route[] = JSON.parse(read("quest-shop-1/quests.inputs.json").toString());
  const card = Buffer.from(required(routes.find((r) => r.name === "b1-0")).start, "base64");
  for (const name of ["party/t0.sav", "player-saves/quest5-before.sav"]) {
    test(`regular import resets the gathering spots once on ${name}`, () => {
      approach(loaded, read(name), [], "gather");
    });
  }
  test("quest setup loads its newly available resident before the first patrol", () => {
    const card = read("story-saves/1110064.sav");
    approach(loaded, card, [], "resident");
    // Rolling the old roster then replacing it would consume extra patrol draws.
    const hero = importCard(card).hero;
    const trip = required(loaded.field.open(hero, { seed: 37, hi: 2, lo: 9 }) ?? undefined);
    const once = resumeField(hero, data, area(data, hero.map), {
      random: { seed: 37 },
      field: { hi: 2, lo: 9 },
      tick: 0,
      clock: { index: 0, seconds: 60 },
      repel: null,
      cooldown: 0,
    });
    expect(trip.random).toEqual(once.random);
    expect(trip.people).toEqual(once.people);
  });
  test("cold entry registers the live areas and crossing starts the original event", () => {
    approach(loaded, read("story-saves/0791592.sav"), [], "areas");
  });
  test("visiting and returning preserve the entry areas of both homes", () => {
    // Give each test player a church log and start on a map with a scripted area.
    using t = harness(loaded, read("party/t0.sav"));
    const host = t.player("a", 109),
      guest = t.player("b", 109);
    const home = guest.trip(),
      current = host.trip();
    expect(home.areas).toHaveLength(1);
    t.sessions.join(host.id, guest.id);
    expect(guest.trip().areas).toEqual([]);
    expect(guest.seat().home?.trip).toEqual(home);
    expect(host.trip()).toEqual(current);
    expect(t.sessions.leave(guest.id)).toBeTrue();
    expect(guest.trip()).toEqual(home);
    expect(host.trip()).toEqual(current);
  });
  for (const quickHost of [true, false]) {
    test(`a Visit borrows only the host's gathering state (quick host ${quickHost})`, () => {
      const log = read("party/t0.sav");
      using t = harness(loaded, log);
      const regular = t.player("a");
      // Pair the regular log with a quick card retaining its populated records.
      const saved = quickSave(log, importCard(log).hero, regular.trip(), "solo");
      if (saved.kind !== "saved") throw Error(saved.reason);
      const quick = t.player("b", regular.trip().place.id, saved.card);
      expect(Hero.read(quick.seat().slot).spots).toEqual(importCard(log).hero.spots);
      const host = quickHost ? quick : regular,
        guest = quickHost ? regular : quick;
      const home = Hero.read(guest.seat().slot).spots;
      const current = Hero.read(host.seat().slot).spots;
      const clock = guest.trip().clock;
      expect(home).not.toEqual(current);
      t.sessions.join(host.id, guest.id);
      expect(Hero.read(guest.seat().slot).spots).toEqual(current);
      for (let i = 0; i < 30; i++) t.advance();
      expect(host.trip().clock.index).toBe(quickHost ? 30 : 0);
      expect(guest.trip().clock).toEqual(clock);
      expect(t.sessions.leave(guest.id)).toBeTrue();
      expect(Hero.read(guest.seat().slot).spots).toEqual(home);
      expect(guest.trip().clock).toEqual(clock);
      expect(host.trip().clock.index).toBe(quickHost ? 30 : 0);
    });
  }
  test("a quick mask and zone setup open each hinge once", () => {
    const hero = importCard(read("story-saves/1164152.sav")).hero;
    const trip = required(loaded.field.open(hero, { seed: 37, hi: 2, lo: 9 }) ?? undefined);
    expect(hero.roomMasks.doors).toBe(3);
    expect(trip.doors.mask).toBe(3);
    expect(trip.doors.opened).toHaveLength(2);
    expect(trip.doors.opened[0]).not.toEqual(trip.doors.opened[1]);
  });
  test("the later town quick start crosses the south exit directly", () => {
    expect(approach(loaded, card, [[0, 150]])).toBeTrue();
  });
  test("the first requested save has the original south approach", () => {
    expect(
      approach(loaded, read("opening-route-4/skip.card"), [
        [7, 70],
        [0, 60],
      ]),
    ).toBeFalse();
  });
  test("the chapter one guard still blocks the south approach", () => {
    // Reach the guard on the original first. The route from the inn passes a
    // wandering resident whose patrol can differ after an import.
    const reference = program(),
      c = ready(reference, read("opening-chapter-1/after.card"));
    settle(c);
    const moves: Move[] = [
      [0, 10],
      [1, 10],
      [0, 10],
      [1, 10],
      [7, 60],
      [5, 20],
      [6, 10],
      [7, 30],
      [6, 10],
      [7, 60],
      [0, 32],
    ];
    for (const [heading, steps] of moves) for (let j = 0; j < steps; j++) steer(c, heading);
    const beforeGuard = required(reference.writeQuickSave(c.memory));
    expect(approach(loaded, beforeGuard, [[0, 67]])).toBeFalse();
  });
  test("a regular church load uses the town's normal arrival before leaving south", () => {
    const h = importCard(card).hero;
    const save = exportCard(
      card,
      h,
      {
        map: h.returnMap,
        scene: { type: "service", name: "church", args: [] },
        fight: false,
        visit: "solo",
        visible: h.order.length,
        controlled: false,
      },
      { kind: "church", map: h.returnMap },
    );
    if (save.kind !== "saved") throw Error(save.reason);
    expect(
      approach(
        loaded,
        save.card,
        [
          [1, 10],
          [0, 25],
          [7, 11],
          [0, 100],
        ],
        "church",
      ),
    ).toBeTrue();
  });
}
