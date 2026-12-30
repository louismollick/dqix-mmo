import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { buttonYaw } from "@dqix/rom/walk";
import type { FieldAction, FightRequest, RoomRequest } from "@dqix/wire/room";
import { addPlayTime } from "@dqix/world/clock";
import { updateEvent } from "@dqix/world/event";
import { tickSpots } from "@dqix/world/field/gather";

import * as fights from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { giveItem } from "@dqix/world/items";
import { playerId, readOpening, startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { importCard, scriptCard } from "@dqix/world/save";
import { probe } from "../../../world/test/battle/probe.ts";
import { call, script } from "../../../world/test/kit/script.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { fieldAction } from "../../src/next/field-input.ts";
import { snapshot } from "../../src/next/session.ts";
import { type RoomRules, Rooms } from "../../src/next/store.ts";
import { controls, mutationTests } from "./opening-faults.ts";
import { type Inputs, type Observed, observeOpening } from "./opening-proof.ts";
import { loadRules } from "./strides.ts";

type Move = [number, number | "center" | "south"];
type Creation = ReturnType<typeof startGame>;
function play(
  loaded: RoomRules,
  initial: Creation,
  skip: boolean,
  moves: Move[],
  cold: boolean,
  driver: ReturnType<typeof observeOpening>,
  expected: Observed,
  negative = false,
) {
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
    const messages: [number, number][] = [];
    const answers: string[] = [];
    let machine = 0,
      walking = 0,
      talking = false,
      page = 0;
    const dialogue: Observed["dialogue"] = [];
    const timing = driver.timing;
    function body(v = view()) {
      const p = v.seats.find((s) => s.hero === v.you);
      if (
        !p ||
        typeof v.controlled !== "boolean" ||
        ![p.map, p.x, p.y, p.z, p.yaw].every(Number.isInteger) ||
        typeof p.moving !== "boolean"
      )
        throw Error("public navigation");
      return { ...p, z: required(p.z), controlled: v.controlled };
    }
    function walk() {
      const p = body();
      const last = expected.positions[++walking];
      if (timing && last) expect([p.map, p.x, p.z], "public exit pose").toEqual(last);
      act();
    }
    function wait(frames: number) {
      for (let i = 0; i < frames; i++) act();
    }
    const view = () => snapshot(room, seat());
    let rewards: ReturnType<typeof fights.previewRewards>["result"] | undefined;
    function reload() {
      waits++;
      if (!cold) return;
      rooms = new Rooms(db, loaded);
      const reopened = required(driver.replay(() => rooms.open(hero)));
      expect(Bun.deepEquals(reopened, room), `cold room at action ${n}`).toBeTrue();
      room = reopened;
    }
    function act(action?: RoomRequest) {
      if (!action) tick += 33;
      driver.at(tick);
      const result = required(rooms.commit(room.revision, action ? [{ hero, request: action }] : [], tick));
      room = result.room;
      if (action) expect(required(result.replies.get(hero)).reason, "public reply").toBeUndefined();
    }
    function request() {
      return { id: String(++n), revision: room.revision };
    }
    function field(action: FieldAction) {
      act({ ...request(), type: "field", action: required(fieldAction(action)), choice: view().choice ?? 0 });
    }
    function settle() {
      for (let i = 0; i < 20000; i++) {
        const current = view();
        const { fight: v, prompt, skip: stage } = current;
        if (prompt?.kind !== "dialogue") talking = false;
        if (v) {
          reload();
          const base = { ...request(), prompt: v.prompt };
          let action: FightRequest;
          if (v.phase === "recap") action = { ...base, type: "recap" };
          else if (v.phase === "rewards") {
            const fight = required(fights.fightFor(room, hero));
            rewards = fights.previewRewards(room, required(loaded.field.combat ?? undefined), fight).result;
            driver.settle(fight.battle, rewards);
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
          if (!fights.fightFor(room, hero)) driver.landed(trip());
          continue;
        }
        if (body(current).controlled) return;
        if (stage && skip) {
          reload();
          driver.skip(true);
          field({ kind: "skip", stage });
          driver.skip(false);
          continue;
        }
        if (
          ((prompt?.kind === "event" && prompt.message !== undefined) || prompt?.kind === "dialogue") &&
          prompt.prompt !== "time"
        ) {
          if (prompt.kind === "dialogue") {
            if (!talking) {
              talking = true;
              page = 0;
              dialogue.push([body(current).map, prompt.npc, prompt.key, prompt.start]);
            }
            const original = required(expected.dialogue[dialogue.length - 1]);
            expect([body(current).map, prompt.npc, prompt.key], "dialogue identity").toEqual(
              original.slice(0, 3),
            );
            if (timing) {
              wait(timing.dialogue[dialogue.length - 1]?.[page++] ?? 0);
              const speaker = required(trip().people.find((p) => p.npc === prompt.npc)).actor;
              expect([speaker.yaw, speaker.facing], "speaker faces reader").toEqual(
                required(expected.facing[dialogue.length - 1]),
              );
            }
          } else if (timing) wait(timing.replies[`${prompt.id}/${prompt.message}`] ?? 0);
          reload();
          const no =
            prompt.prompt === "yesNo" &&
            ((prompt.kind === "event" && negative) || (body(current).map === 4105 && !refused));
          const choice = prompt.prompt === "yesNo" ? (no ? "no" : "yes") : "continue";
          if (no && prompt.kind === "dialogue") refused = true;
          if (choice !== "continue") answers.push(choice);
          if (prompt.kind === "event") messages.push([prompt.id, required(prompt.message)]);
          field({ kind: "reply", choice });
          continue;
        }
        const state = seat().showing?.state;
        if (
          state &&
          (state.jingleTicks === 80 ||
            state.closing === 3 ||
            state.loadRemaining === 2 ||
            (state.tick > 0 && state.tick % 180 === 0))
        ) {
          reload();
          machine++;
        }
        act();
      }
      throw Error("Opening stalled");
    }
    settle();
    for (const [button, duration] of moves) {
      if (button === 1) {
        field({ kind: "examine" });
        walk();
      } else {
        // Line up with the centre of each staircase using the live pose.
        const { x, z } = body();
        let left =
          duration === "center"
            ? Math.round(Math.abs(x) / 780)
            : duration === "south"
              ? Math.round((87900 - z) / 780) + 4
              : duration;
        while (left > 0 && body().controlled) {
          const steps = Math.min(10, left);
          if (button)
            act({ ...request(), type: "walk", direction: (buttonYaw(button) + 25736) % 25736, steps });
          for (let i = 0; i < steps && body().controlled; i++) walk();
          left -= steps;
        }
      }
      settle();
    }
    expect(refused).toBeTrue();
    expect(dialogue, "first dialogue pages").toEqual(expected.dialogue);
    if (timing) {
      expect(walking, "walking control updates").toBe(required(expected.transfers.at(-1))[2]);
      act({ ...request(), type: "menu", action: { kind: "openMenu" }, choice: view().choice ?? 0 });
      wait(timing.menu);
      reload();
      act({ ...request(), type: "menu", action: { kind: "closeMenu" }, choice: view().choice ?? 0 });
    } else reload();
    expect(body().map, "live return map").toBe(required(expected.transfers.at(-1))[0]);
    driver.save(seat());
    field({ kind: "save" });
    const card = required(accounts.hero(account.id, hero)?.save ?? undefined);
    expect(body().map, "live return map after save").toBe(required(expected.transfers.at(-1))[0]);
    expect(answers).toEqual([negative ? "no" : "yes", "yes", "no", "yes"]);
    return { card, rewards: required(rewards), waits, messages, machine, trip: trip() };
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
  const read = (name: string) => readFileSync(join(root, "../opening-route-4", name));
  const production: Move[] = JSON.parse(read("production.json").toString());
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
    const expected: Observed = JSON.parse(read(`${mode}.observed.json`).toString());
    const skip = mode === "skip";
    function run(initial: Creation, input?: Inputs, negative = false) {
      const proof = observeOpening(loaded, p, input);
      try {
        const result = play(
          loaded,
          initial,
          skip,
          input ? moves : production,
          !!input,
          proof,
          expected,
          negative,
        );
        const shown = expected.messages.filter(([id]) => !skip || id === 1160 || id === 1170);
        if (negative)
          shown.splice(
            shown.findIndex(([id]) => id === 1160),
            shown.filter(([id]) => id === 1160).length,
            ...expected.negative,
          );
        expect(result.messages, "message order").toEqual(shown);
        if (!negative) proof.finish(expected, result.trip);
        return result;
      } finally {
        proof.restore();
      }
    }
    test(`production opening, ${mode} with new identity and seeds`, () => {
      const [seed = 0, hi = 0, lo = 0, mac = 0] = crypto.getRandomValues(new Uint32Array(4));
      const id = playerId(Math.floor(Date.now() / 1000), Math.floor(performance.now() * 524), mac);
      const initial = startGame(
        creation,
        { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
        { id, field: { hi, lo }, random: { seed }, loading: [], seconds: 0 },
      );
      const { card, rewards } = run(initial);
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
      const { card, rewards, waits, machine } = run(initial, input);
      expect(rewards.rolls).toEqual(expected.rolls);
      expect(Buffer.compare(card, read(`${mode}.card`))).toBe(0);
      expect(machine).toBe(skip ? 2 : 73);
      expect(waits - machine).toBe(skip ? 37 : 77);
    }, 60000);
    if (!skip) mutationTests(expected);
    else
      controls(JSON.parse(read("skip.inputs.json").toString()), (input) => {
        const { choice, stamp, ticks, mac, ...rest } = input.init;
        run(startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) }), input);
      });
    if (skip)
      test("the public No answer follows the original alternate lines", () => {
        const { init }: Inputs = JSON.parse(read("skip.inputs.json").toString());
        const { choice, stamp, ticks, mac, ...rest } = init;
        run(startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) }), undefined, true);
      }, 60000);
  }
}
