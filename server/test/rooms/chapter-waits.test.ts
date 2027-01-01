import { expect, spyOn, test } from "bun:test";
import { chapters, type Showing } from "@dqix/world/chapters";
import { scheduled } from "@dqix/world/counters";
import { page } from "@dqix/world/dialogue";
import * as events from "@dqix/world/event";
import { area, arrive } from "@dqix/world/field/trip";
import { music, playing } from "@dqix/world/music";
import { startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { alone } from "@dqix/world/room";
import { act } from "@dqix/world/story";

import { call, script } from "../../../world/test/kit/script.ts";
import { loadWorld } from "../../src/next/load.ts";
import { personalPrompt } from "../../src/next/prompt.ts";
import { Talk } from "../../src/next/talk.ts";

const { DQIX_ROM: path, DQIX_STORY_TRIAL: story } = process.env;
if (!path || !story) test.skip("chapter windows and waits", () => {});
else {
  const world = loadWorld(path, story);
  const desks = required(world.room.field.desks);
  const group = { size: 1, visiting: false };
  function opening() {
    const initial = startGame(
      world.opening(1),
      { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id: new Uint8Array(6), field: { hi: 0, lo: 2 }, random: { seed: 3 }, loading: [], seconds: 0 },
    );
    const seat = required(alone("a", initial.hero.seal(), initial.trip).seats[0]);
    const place = area(world.places, seat.map);
    return { ...initial, seat, place };
  }

  test("NPC countdown ticks keep one reveal, then offer a fresh reply on the fully shown line", () => {
    const { hero, trip, seat, place } = opening();
    const file = new DataView(new TextEncoder().encode("A<SE_1>B<TIME=6><PAD_WAIT_NOCUR>\0").buffer);
    const data = { ...desks.script(place, seat, group), talk: () => file };
    const hook = spyOn(desks, "script").mockReturnValue(data);
    try {
      const talk = new Talk(world, 1);
      expect(talk.show(hero, seat, place, 1, 0)).toBeUndefined();
      trip.scene = {
        type: "dialogue",
        npc: 1,
        key: 0,
        quest: null,
        cursor: required(page(file, data.controls, 0, true, true)),
      };
      const show = (frame: number) => required(talk.show(hero, seat, place, 1, frame));
      seat.choice = 1;
      const first = show(1);
      expect(first.page.end).toBe("timer");
      expect(first.position).toBe(0);
      expect(first.page.sounds).toHaveLength(1);
      const restored = required(new Talk(world, 1).show(hero, structuredClone(seat), place, 1, 0));
      expect(restored.page.text).toBe(first.page.text);
      expect(restored.position).toBe(first.limit);
      expect(restored.page.end).toBe("timer");
      const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
      for (let i = 1; i <= 3; i++) {
        seat.choice = i;
        expect(show(i)).toBe(first);
        expect(talk.answer(first.page.revision, "advance")).toBeUndefined();
        trip.scene = act(hero, data, structuredClone(trip.scene), { type: "wait", ticks: 2 }, now).scene;
      }
      seat.choice = 4;
      const held = show(4);
      expect(held.page.text).toBe(first.page.text);
      expect(held.page.end).toBe("close");
      expect(held.position).toBe(first.limit);
      expect(held.waiting).toBeTrue();
      expect(talk.answer(first.page.revision, "advance")).toBeUndefined();
      expect(talk.answer(held.page.revision, "advance")).toEqual({ kind: "reply", choice: "continue" });
      seat.choice++;
      expect(show(5).page.revision).not.toBe(held.page.revision);
      expect(talk.answer(held.page.revision, "advance")).toBeUndefined();
    } finally {
      hook.mockRestore();
    }
  });

  test("a timed quest page survives a restart and holds its text until the pad wait", () => {
    const { hero, trip, seat, place } = opening();
    const id = 20745;
    trip.scene = { type: "event", id };
    const chapter = chapters(
      world.places.rom,
      1,
      desks.script(place, seat, group).controls,
      world.places.cycle,
    );
    const { state, file } = script(
      call(400, 3, 1, 109),
      ...Array.from({ length: 92 }, () => call(405, 2, 0, 1)),
    );
    const { updateEvent } = events;
    const hook = spyOn(events, "updateEvent").mockImplementation((_, ...args) => updateEvent(file, ...args));
    try {
      let showing: Showing = { state, shared: false };
      const next = () => {
        showing = chapter.play(id, showing, hero, world.battle.hero, "solo", trip, false);
        seat.showing = showing;
      };
      next();
      const talk = new Talk(world, 1);
      const first = required(talk.show(hero, seat, place, 1, 0));
      expect(first.page.end).toBe("timer");
      for (let i = 0; i < 90; i++) {
        expect(showing.page?.ticks).toBe(180 - i * 2);
        expect(scheduled(seat)).toBeTrue();
        expect(personalPrompt(seat)).toEqual({ kind: "event", id, message: 109, prompt: "time" });
        expect(desks.respond(seat, place, { kind: "reply", choice: "continue" }, 0, group)).toBeFalse();
        if (i === 4 || i === 41) {
          showing = JSON.parse(JSON.stringify(showing));
          const restored = required(new Talk(world, 1).show(hero, structuredClone(seat), place, 1, 0));
          expect(restored.position).toBe(Math.min(2 * i, first.limit));
          expect(restored.waiting).toBe(2 * i >= first.limit);
        }
        next();
      }
      expect(scheduled(seat)).toBeFalse();
      expect(personalPrompt(seat)).toEqual({ kind: "event", id, message: 109, page: 1 });
      const ready = required(talk.show(hero, seat, place, 1, 90));
      expect(ready.page.end).toBe("close");
      const held = required(new Talk(world, 1).show(hero, structuredClone(seat), place, 1, 1));
      expect(held.position).toBe(held.limit);
      expect(held.waiting).toBeTrue();
      expect(ready.page.text === first.page.text).toBeTrue();
      expect(desks.respond(seat, place, { kind: "reply", choice: "continue" }, 0, group)).toBeTrue();
    } finally {
      hook.mockRestore();
    }
  });

  test("browser replies use the same event question as the room snapshot", () => {
    const { hero, trip, seat, place } = opening();
    const id = 1160;
    trip.scene = { type: "event", id };
    const { state } = script(call(405, 2, 0, 1));
    state.message = 210;
    seat.showing = {
      state,
      shared: false,
      page: { start: 0, end: 0, next: 0, prompt: "yesNo", ticks: 0, index: 0 },
    };
    expect(personalPrompt(seat)).toEqual({ kind: "event", id, message: 210, prompt: "yesNo" });
    const talk = new Talk(world, 1);
    const offer = required(talk.show(hero, seat, place, 1, 0));
    expect(offer.prompt?.options.map((o) => o.id)).toEqual(["yes", "no"]);
    for (const choice of ["yes", "no"] as const)
      expect(talk.answer(offer.page.revision, choice)).toEqual({ kind: "reply", choice });
    expect(talk.answer(offer.page.revision, "cancel")).toEqual({ kind: "reply", choice: "no" });
    const guest = required(talk.show(hero, seat, place, 1, 0, true));
    expect(guest.prompt).toBeUndefined();
    expect(guest.page.end).toBe("timer");
  });

  test("default and explicit event results select different quest finish triggers", () => {
    for (const result of [undefined, 1]) {
      const { hero, seat, trip } = opening();
      hero.map = 400;
      hero.story = { chapter: 19, step: 1, subStep: 1, progress: 1 };
      hero.flags.set(112);
      const id = 20863,
        place = area(world.places, hero.map);
      seat.trip = arrive(hero, world.places, place, trip);
      seat.map = hero.map;
      seat.trip.scene = { type: "event", id, offerIds: [186] };
      const { state, file } = script([3, 1, 0, 15, 0, 0]);
      state.entries = [];
      if (result !== undefined) state.eventResult = result;
      seat.showing = { state, shared: false };
      const { updateEvent } = events;
      const hook = spyOn(events, "updateEvent").mockImplementation((_, ...args) =>
        updateEvent(file, ...args),
      );
      try {
        desks.progress(seat, hero, required(seat.trip ?? undefined), place, 0, group);
      } finally {
        hook.mockRestore();
      }
      expect(hero.flags.has(112)).toBe(result === 1);
      expect(hero.questState[0]).toBe(result ?? 0);
    }
  });

  test("queued event jingles include the fade only when a sound slot is occupied", () => {
    // Original manager idles on frame 444 with a playing or paused slot,
    // frame 396 after stop or preparation without playback.
    for (const [command, frames] of [
      [714, 444],
      [735, 444],
      [721, 396],
      [713, 396],
    ] as const) {
      const { hero, trip, seat, place } = opening();
      seat.music = { tick: 0, from: 0, song: command === 714 ? 0 : 1 };

      const { file, state } = script(
        call(command, 3, 1, 0),
        call(720, 3, 1, 59),
        ...Array.from({ length: frames / 2 }, () => call(725, 2, 0, 1)),
      );
      seat.showing = { state, shared: false };
      const { updateEvent } = events;
      const hook = spyOn(events, "updateEvent").mockImplementation((_, ...args) =>
        updateEvent(file, ...args),
      );
      try {
        desks.progress(seat, hero, trip, place, 0, group);
        const occupied = frames === 444;
        expect(state.musicSlot).toBe(occupied);
        // A listener whose folded stage disagrees cannot change the room wait.
        seat.showing.stage = { tick: 0, sound: { song: { id: occupied ? 0 : 1, tick: 0 } } };
        seat.music = music(world.places, seat, false, false, 0, true);
        expect(playing(seat.music)).toBe(occupied);
        for (let i = 0; i <= frames / 2; i++) {
          desks.progress(seat, hero, trip, place, i * 33, group);
          const live = required(seat.showing).state;
          if (i) expect(live.frames[0]?.locals[0]?.bits).toBe(Number(i < frames / 2));
          if (live.jingleTicks === 80) seat.showing = JSON.parse(JSON.stringify(seat.showing));
        }
      } finally {
        hook.mockRestore();
      }
    }
  });
}
