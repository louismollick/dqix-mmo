import { expect, spyOn, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { buttonYaw } from "@dqix/rom/walk";
import type { FieldAction, FightRequest, RoomRequest } from "@dqix/wire/room";
import * as battle from "@dqix/world/battle/battle";
import { addPlayTime } from "@dqix/world/clock";
import { updateEvent } from "@dqix/world/event";
import { tickSpots } from "@dqix/world/field/gather";
import { draw } from "@dqix/world/field/loot";
import * as scenes from "@dqix/world/field/scene";
import * as trips from "@dqix/world/field/trip";
import { openingStage, running } from "@dqix/world/fields";
import * as fights from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { giveItem } from "@dqix/world/items";
import { playerId, readOpening, startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { importCard, scriptCard } from "@dqix/world/save";
import { next, probe } from "../../../world/test/battle/probe.ts";
import { call, script } from "../../../world/test/kit/script.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { fieldAction } from "../../src/next/field-input.ts";
import { type RoomRules, Rooms } from "../../src/next/store.ts";
import { loadRules } from "./strides.ts";

type Inputs = {
  init: Omit<Parameters<typeof startGame>[2], "id"> & {
    choice: Parameters<typeof startGame>[1];
    stamp: number;
    ticks: number;
    mac: number;
  };
  birth: number;
  start: number;
  save: number;
  loads: number[];
  cycles: number;
  turns: number[];
  ambient: string[][];
  camera: string[][];
};
type Move = [number, number | "center" | "south"];
type Draws = { draws: [string, string][]; rolls: number[] };

// The original also runs the loading screen, the camera and NPC presentation.
// Only the equal run supplies their external clocks and calls to the generators.
// No fixture can tell the script how long to wait, or supply a rule draw.
function equalInputs(loaded: RoomRules, input: Inputs, p: ReturnType<typeof probe>) {
  const { startFight } = fights,
    { resolve } = battle,
    { changeArea } = scenes,
    { quickSave } = trips;
  const { field } = loaded,
    { advance } = field;
  const draws: Draws["draws"] = [];
  let frames = 0,
    index = 0;
  const seconds = (cycles: number) => Math.floor(cycles / 0x1ff6210);
  let elapsed = seconds(input.start);
  // At each disk load and menu save, charge the elapsed time outside field
  // simulation. The script, movement and daylight always advance on their own.
  function catchUp(h: Hero, t: trips.Trip, cycles: number) {
    const extra = seconds(cycles) - elapsed - Math.floor(frames / 30);
    if (extra < 0) throw Error("Field ran ahead of the external clock");
    elapsed += extra;
    addPlayTime(h, extra);
    for (let i = 0; i < extra * 30; i++) tickSpots(h, t.clock, t.random, 1000 / 30, 0);
  }
  function ambient(seed: number, i: number) {
    const random = { seed };
    for (const _ of required(input.ambient[i])) draw(random);
    return random.seed;
  }
  const hooks = [
    spyOn(field, "advance").mockImplementation((r, tick) => {
      frames++;
      advance.call(field, r, tick);
    }),
    spyOn(scenes, "changeArea").mockImplementation((h, d, area, t, ...args) => {
      catchUp(h, t, required(input.loads[index++]));
      return changeArea(h, d, area, t, ...args);
    }),
    spyOn(trips, "quickSave").mockImplementation((card, h, trip, ...args) => {
      const t = structuredClone(trip);
      catchUp(h, t, input.save);
      return quickSave(card, h, t, ...args);
    }),
    spyOn(fights, "startFight").mockImplementation((seats, caller, c, _, prompt) => {
      const t = required(caller.trip ?? undefined);
      t.random.seed = ambient(t.random.seed, 0);
      const f = startFight(seats, caller, c, BigInt(input.cycles), prompt);
      const seeds = f.battle.encounter.seeds;
      seeds.field = ambient(seeds.field, 1);
      return f;
    }),
    spyOn(battle, "resolve").mockImplementation((rules, b) => {
      const result = resolve({ ...rules, code: p.code }, b, p.attach);
      draws.push(...p.draws);
      const turn = b.round.turns;
      for (const _ of required(input.camera[turn])) result.round.battleSeed = next(result.round.battleSeed);
      const seeds = result.encounter.seeds;
      seeds.field = ambient(seeds.field, turn + 2);
      return result;
    }),
  ];
  return {
    draws,
    finish: () => expect(index).toBe(input.loads.length),
    restore() {
      for (const hook of hooks) hook.mockRestore();
    },
  };
}

type Creation = ReturnType<typeof startGame>;
function play(loaded: RoomRules, initial: Creation, skip: boolean, moves: Move[], cold: boolean) {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db),
      account = accounts.provision(),
      hero = required(accounts.create(account.id)).id;
    let rooms = new Rooms(db, loaded),
      room = rooms.start(hero, initial),
      n = 0,
      tick = Date.now(),
      refused = false,
      waits = 0;
    const seat = () => required(room.seats[0]),
      trip = () => required(seat().trip ?? undefined);
    let rewards: ReturnType<typeof fights.previewRewards>["result"] | undefined;
    function reload() {
      waits++;
      if (!cold) return;
      rooms = new Rooms(db, loaded);
      const reopened = required(rooms.open(hero));
      expect(Bun.deepEquals(reopened, room), `cold room at action ${n}`).toBeTrue();
      room = reopened;
    }
    function act(action?: RoomRequest) {
      if (!action) tick += 33;
      const result = required(rooms.commit(room.revision, action ? [{ hero, request: action }] : [], tick));
      room = result.room;
      if (action) expect(required(result.replies.get(hero)).reason).toBeUndefined();
    }
    function request() {
      return { id: String(++n), revision: room.revision };
    }
    function field(action: FieldAction) {
      act({ ...request(), type: "field", action: required(fieldAction(action)), choice: seat().choice ?? 0 });
    }
    function settle() {
      for (let i = 0; i < 20000; i++) {
        const f = fights.fightFor(room, hero);
        if (f) {
          reload();
          const v = fights.fightView(f, 0);
          const base = { ...request(), prompt: f.prompt };
          let action: FightRequest;
          if (v.phase === "recap") action = { ...base, type: "recap" };
          else if (v.phase === "rewards") {
            rewards = fights.previewRewards(room, required(loaded.field.combat ?? undefined), f).result;
            action = { ...base, type: "reward", action: { kind: "defer" } };
          } else
            action = {
              ...base,
              type: "submitTurn",
              commands: v.members.map((member) => ({
                kind: "attack",
                target: required(v.enemies[0]),
                member,
              })),
            };
          act(action);
          continue;
        }
        if (running(seat())) return;
        const scene = trip().scene,
          s = seat().showing,
          stage = openingStage(seat());
        if (stage && skip) {
          reload();
          field({ kind: "skip", stage });
          continue;
        }
        if (scene.type === "event" && s && s.state.message !== null && !s.state.closing && !s.dismiss) {
          reload();
          field({ kind: "reply", choice: s.question ? "yes" : "continue" });
          continue;
        }
        if (scene.type === "dialogue" && scene.cursor.prompt !== "time") {
          reload();
          const no = scene.cursor.prompt === "yesNo" && seat().map === 4105 && !refused;
          if (no) refused = true;
          field({
            kind: "reply",
            choice: scene.cursor.prompt === "yesNo" ? (no ? "no" : "yes") : "continue",
          });
          continue;
        }
        act();
      }
      throw Error("Opening stalled");
    }
    settle();
    for (const [button, duration] of moves) {
      if (button === 1) {
        field({ kind: "examine" });
        act();
      } else {
        // Line up with the centre of each staircase using the live pose.
        const { x, z } = trip().leader;
        let left =
          duration === "center"
            ? Math.round(Math.abs(x) / 780)
            : duration === "south"
              ? Math.round((87900 - z) / 780) + 4
              : duration;
        while (left > 0 && running(seat())) {
          const steps = Math.min(10, left);
          if (button)
            act({ ...request(), type: "walk", direction: (buttonYaw(button) + 25736) % 25736, steps });
          for (let i = 0; i < steps && running(seat()); i++) act();
          left -= steps;
        }
      }
      settle();
    }
    expect(refused).toBeTrue();
    reload();
    field({ kind: "save" });
    const card = required(accounts.hero(account.id, hero)?.save ?? undefined);
    return { card, rewards: required(rewards), waits };
  } finally {
    db.close();
  }
}

const { DQIX_ROM: path, DQIX_STORY_TRIAL: story, DQIX_JOINED_TRIAL: root } = process.env;
if (!path || !story || !root) test.skip("opening route through Quick Save", () => {});
else {
  const { loaded, data } = loadRules(path);
  const creation = readOpening(data.rom);
  const p = probe(readFileSync(new URL("../../../world/build/rules.wasm", import.meta.url)));
  const read = (name: string) => readFileSync(join(root, "../opening-route-2", name));
  const moves: Move[] = JSON.parse(read("route.json").toString());
  test("script save checkpoints the log before mirroring it on the next poll", () => {
    // The opening does not request this save. The reference invokes 830/831
    // in the first running event, with one normal field update between polls.
    const { init }: Inputs = JSON.parse(read("skip.inputs.json").toString());
    const { choice, stamp, ticks, mac, ...rest } = init;
    const initial = startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) });
    const poll = call(831, 2, 0, 1);
    const { file, state } = script(call(830), poll, poll, poll, poll, poll);
    const rules: RoomRules = {
      ...loaded,
      field: {
        ...loaded.field,
        advance(room) {
          const seat = required(room.seats[0]),
            trip = required(seat.trip ?? undefined);
          const h = Hero.read(seat.slot);
          seat.showing ??= { state, shared: false };
          const event = seat.showing;
          updateEvent(file, event.state, "tick", h);
          tickSpots(h, trip.clock, trip.random, 33, 0);
          if (event.state.tick === 2) addPlayTime(h, 1);
          seat.slot = h.seal();
        },
      },
    };
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db),
        account = accounts.provision(),
        hero = required(accounts.create(account.id)).id;
      let rooms = new Rooms(db, rules),
        room = rooms.start(hero, initial);
      for (const [i, busy] of [undefined, 1, 1, 1, 0, 1].entries()) {
        rooms.commit(room.revision, [], 1000 + i * 33);
        rooms = new Rooms(db, rules);
        room = required(rooms.open(hero));
        const s = required(room.seats[0]?.showing).state;
        expect(s.tick).toBe(i + 1);
        if (busy !== undefined) expect(s.frames[0]?.locals[0]?.bits).toBe(busy);
        const card = required(accounts.hero(account.id, hero)?.save ?? undefined);
        if (i === 2) {
          const log = scriptCard(card, required(s.saveLog));
          const staged = new Uint8Array(card);
          staged.set(log.subarray(0, log.length / 2));
          expect(Buffer.compare(staged, read("event-log.card"))).toBe(0);
        }
        expect(Buffer.compare(card, i < 3 ? initial.card : read("event-mirror.card"))).toBe(0);
      }
    } finally {
      db.close();
    }
  });

  for (const mode of ["skip", "watch"]) {
    test(`production opening, ${mode} with new identity and seeds`, () => {
      const [seed = 0, hi = 0, lo = 0, mac = 0] = crypto.getRandomValues(new Uint32Array(4));
      const id = playerId(Math.floor(Date.now() / 1000), Math.floor(performance.now() * 524), mac);
      const initial = startGame(
        creation,
        { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
        { id, field: { hi, lo }, random: { seed }, loading: [], seconds: 0 },
      );
      const { card, rewards } = play(loaded, initial, mode === "skip", moves, false);
      const saved = required(importCard(card).quick ?? undefined);
      const original = required(importCard(read(`${mode}.card`)).quick ?? undefined);
      const member = initial.hero.party(0),
        job = member.vocation;
      let xp = required(member.xp[job]);
      const award = required(rewards.participants[0]);
      // The reference fight had no item drops. The only player commands
      // between creation and this save are attacks, walking and dialogue.
      for (const event of award.events) {
        if (event.kind === "experience") xp += event.xp;
        if (event.kind === "received")
          expect(
            giveItem(original, required(loaded.items.get(event.item)), event.count, event.recipient),
          ).toEqual([event]);
      }
      expect(saved.party(0).xp[job]).toBe(xp);
      expect(saved.gold).toBe(initial.hero.gold + award.gold);
      expect(saved.party(0).stat("hp")).toBe(award.hero.party(0).stat("hp"));
      expect(saved.map).toBe(original.map);
      expect(saved.position).toEqual(original.position);
      expect(saved.story).toEqual(original.story);
      expect(saved.storyRecords).toEqual(original.storyRecords);
      expect(saved.storyCounters).toEqual(original.storyCounters);
      expect(saved.flags.bytes).toEqual(original.flags.bytes);
      expect(saved.acceptedQuests.bytes).toEqual(original.acceptedQuests.bytes);
      expect(saved.questState).toEqual(original.questState);
      expect(saved.questRecords).toEqual(original.questRecords);
      expect(saved.bag).toEqual(original.bag);
      expect(saved.importantBag).toEqual(original.importantBag);
      expect(saved.equipmentBag).toEqual(original.equipmentBag);
      expect(saved.held(0)).toEqual(original.held(0));
      expect(saved.party(0).equipment).toEqual(original.party(0).equipment);
    }, 60000);
    test(`equal opening, ${mode} through the first requested Quick Save, cold and muted`, () => {
      const input: Inputs = JSON.parse(read(`${mode}.inputs.json`).toString());
      const { choice, stamp, ticks, mac, ...rest } = input.init;
      const initial = startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) });
      expect(Buffer.compare(initial.card, read(`${mode}.start`))).toBe(0);
      const driver = equalInputs(loaded, input, p);
      try {
        const { card, rewards, waits } = play(loaded, initial, mode === "skip", moves, true);
        driver.finish();
        const expected: Draws = JSON.parse(read(`${mode}.observed.json`).toString());
        expect(Bun.deepEquals(expected.draws, driver.draws), "rule draws and callers").toBeTrue();
        expect(rewards.rolls).toEqual(expected.rolls);
        expect(Buffer.compare(card, read(`${mode}.card`))).toBe(0);
        expect(waits).toBe(mode === "skip" ? 37 : 77);
      } finally {
        driver.restore();
      }
    }, 60000);
  }
}
