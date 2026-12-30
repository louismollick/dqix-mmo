import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join as path } from "node:path";
import { buttonYaw } from "@dqix/rom/walk";
import { reduce } from "@dqix/world/field/map";
import { enterScene } from "@dqix/world/field/scene";
import { area } from "@dqix/world/field/trip";
import { fightView } from "@dqix/world/fights";
import { Hero, slotSize } from "@dqix/world/hero";
import { partyAction } from "@dqix/world/party";
import { required } from "@dqix/world/records";
import { alone, type Choice, join, leave, step } from "@dqix/world/room";
import type { Chapter } from "../../../world/test/joined/chapter.ts";
import { restore } from "../../../world/test/restore.ts";
import { harness } from "./harness.ts";
import { loadRules } from "./strides.ts";

const { DQIX_JOINED_TRIAL: dir, DQIX_ROM: rom, DQIX_STORY_TRIAL: story } = process.env;
if (!dir || !rom || !story) test.skip("chapter in a room", () => {});
else {
  const { loaded, lib, data } = loadRules(rom);
  const { field } = loaded;
  const source = path(dir, "../joined-chapter-2");
  const run: Chapter = JSON.parse(read(path(source, "chapter.inputs.json"), "utf8"));
  function start(id = "a", guests = 0) {
    const h = Hero.read(Buffer.from(run.start, "base64").subarray(slotSize));
    for (let i = 0; i < guests; i++) partyAction(h, lib.hero, { kind: "standBy", member: 3 - i });
    if (id !== "a") {
      h.gold += 135;
      h.playerId[0] = id.charCodeAt(0);
    }
    const position = required(h.position ?? undefined);
    const layout = area(data, h.map);
    const room = alone(id, h.seal());
    const host = required(room.seats[0]);
    const seed = BigInt(`0x${run.seeds.public}`);
    const script = required(field.desks).script(layout, host, { size: h.order.length, visiting: false });
    host.trip = enterScene(
      h,
      data,
      layout,
      {
        random: { seed: run.seeds.field },
        field: { hi: Number(seed >> 32n), lo: Number(seed & 0xffffffffn) },
        tick: 0,
        clock: { index: 0, seconds: 60 },
        repel: null,
        cooldown: 0,
      },
      script,
      { type: "travel", map: h.map, entry: 0, mode: 0 },
      { year: 2009, month: 1, day: 1, hour: 0, minute: 0 },
      { point: position, yaw: position.facing, entry: 0 },
    ).trip;
    host.slot = h.seal();
    return room;
  }
  test("a Visit needs a free place, the unlock and the same chapter", () => {
    const other = start("b"),
      seat = required(other.seats[0]),
      h = Hero.read(seat.slot);
    expect(() => join(start(), other, true, data.items, field)).toThrow(/free party slot/);
    h.story = { ...h.story, chapter: h.story.chapter + 1 };
    seat.slot = h.seal();
    expect(() => join(start("a", 1), other, true, data.items, field)).toThrow(/different points/);
    h.storyRecords[0] = 1;
    seat.slot = h.seal();
    expect(() => join(start("a", 1), other, true, data.items, field)).toThrow(/access/);
  });
  function interruptedChapter(room: ReturnType<typeof start>) {
    using t = harness(loaded, Buffer.from(run.start, "base64"));
    const a = t.player("a"),
      b = t.player("b");
    // Install both real seats at their first shared message.
    for (const { hero, slot, ...seat } of room.seats)
      t.db.query("UPDATE room_seats SET place=?,slot=? WHERE hero=?").run(JSON.stringify(seat), slot, hero);
    t.db.query("UPDATE room_seats SET room=?,seat=1 WHERE hero='b'").run(a.open().revision);
    t.sessions.disconnect(a.peer);
    t.sessions.disconnect(b.peer);
    t.sessions.connect(b.peer);
    b.send({ type: "online" });
    const turn = required(b.events.findLast((e) => e.type === "roster")).continueTurn;
    expect(turn).toBeTruthy();
    b.send({ type: "continue", turn });
    expect(b.open().seats).toHaveLength(1);
    expect(b.seat().home).toBeNull();
    expect(b.seat().showing).toBeUndefined();
    expect(a.seat().showing?.state.message).toBe(room.seats[0]?.showing?.state.message);
  }

  for (const visit of [0, 1, 3])
    test(`chapter approaches, messages, battle and travel survive a restore at each update (Visit ${visit})`, () => {
      const guest = start("b"),
        home = Hero.read(required(guest.seats[0]).slot);
      let room = visit ? join(start("a", visit), guest, true, data.items, field) : start(),
        tick = 0;
      if (visit === 3) for (const id of ["c", "d"]) room = join(room, start(id), true, data.items, field);
      const host = () => required(room.seats[0]);
      function act(action?: Choice, frame = !action) {
        const result = step(room, action ? [action] : [], ++tick * 33, field, frame, tick);
        expect(result.events[0]?.kind).not.toBe("refused");
        room = result.room;
        for (const s of room.seats) {
          s.trip = restore(s.trip);
          if (s.showing) s.showing = restore(s.showing);
          s.slot = Hero.read(s.slot).seal();
        }
        if (room.fights[0]) room.fights[0] = restore(room.fights[0]);
      }
      function scene() {
        const id = host().trip?.scene;
        if (id?.type !== "event") throw Error("Expected introduction");
        const clip = required(run.scenes[id.id]);
        let messages = 0;
        for (let i = 0; i < 5000; i++) {
          const at = host().trip?.scene;
          if (at?.type !== "event" || at.id !== id.id) break;
          const s = host().showing?.state;
          if (s && s.message !== null && !s.closing) {
            messages++;
            if (visit) {
              expect(host().showing?.shared).toBeTrue();
              if (visit === 1 && messages === 1) interruptedChapter(room);
              const attempt = step(
                room,
                [{ hero: "b", kind: "field", action: { kind: "reply", choice: "continue" } }],
                tick * 33,
                field,
              );
              expect(attempt.events[0]?.kind).toBe("refused");
            }
            act({ hero: "a", kind: "field", action: { kind: "reply", choice: "continue" } });
          }
          act();
        }
        expect(messages).toBe(clip.dismiss.length);
      }
      const expected: { story: string[]; fights: { settlement: { gold: number }[] }[] } = JSON.parse(
        read(path(source, "chapter.observed.json"), "utf8"),
      );
      for (const [index, buttons] of [run.intro, run.approach].entries()) {
        for (const keys of buttons)
          act(
            keys & 240
              ? { hero: "a", kind: "walk", direction: reduce(buttonYaw(keys)), steps: 1 }
              : undefined,
            true,
          );
        act({ hero: "a", kind: "field", action: { kind: "examine" } }, true);
        // A guest may already be at a different exit on the frame the
        // host starts the chapter. Neither can finish until the other moves.
        const exiting = visit === 3 && index === 1 ? required(room.seats[3]?.trip ?? undefined) : null;
        if (exiting) {
          const { point, yaw } = area(data, exiting.place.id).layout.start;
          exiting.pending = {
            kind: "travel",
            arrival: { map: exiting.place.id, entry: 0, option: 0, point, yaw, companions: [point] },
          };
        }
        scene();
        if (exiting) expect(room.seats[3]?.trip?.pending?.kind).toBe("travel");
        expect(room.fights[0]?.battle.encounter.script).toBeTruthy();
        if (visit) {
          expect(room.fights[0]?.heroes).toEqual(["a"]);
          for (let frame = 0; frame < 9; frame++) {
            expect(room.fights[0]?.arriving).toBe(9 - frame);
            act();
          }
          expect(room.fights[0]?.heroes).toEqual(visit === 1 ? ["a", "b"] : ["a", "b", "c", "d"]);
        }
        let won = false;
        for (let i = 0; i < 200 && room.fights[0]; i++) {
          const current = room.fights[0];
          const seat = room.seats.findIndex((_, i) => fightView(current, i).waiting);
          const f = fightView(room.fights[0], seat);
          expect(f.waiting).toBeTrue();
          won ||= f.outcome === "victory";
          const base = { prompt: f.prompt, revision: "one", id: String(tick) };
          act({
            hero: required(room.seats[seat]).hero,
            kind: "fight",
            request:
              f.phase === "rewards"
                ? { ...base, type: "reward", action: { kind: "defer" } }
                : f.phase === "recap"
                  ? { type: "recap", ...base }
                  : {
                      type: "submitTurn",
                      ...base,
                      commands: f.members.map((member) => ({
                        member,
                        kind: "attack",
                        target: required(f.enemies[0]),
                      })),
                    },
          });
        }
        expect(won).toBeTrue();
        expect(room.fights[0]).toBeUndefined();
        expect(
          Buffer.from(Hero.read(host().slot).storyRecords).toString("hex") === expected.story[index],
        ).toBeTrue();
      }
      const prior = host().map;
      act();
      expect(host().map).not.toBe(prior);
      scene();
      if (visit) {
        expect(
          room.seats.every((s) => s.map === host().map && s.trip?.pending?.kind !== "travel"),
        ).toBeTrue();
        const [, away] = leave(room, "b", data.items);
        const back = Hero.read(required(away.seats[0]).slot);
        expect(back.storyRecords).toEqual(home.storyRecords);
        expect(back.map).toBe(home.map);
        expect(back.gold - home.gold).toBe(
          expected.fights.reduce((n, f) => n + required(f.settlement[0]).gold, 0),
        );
        expect(back.order).toEqual(home.order);
      }
    }, 60000);
}
