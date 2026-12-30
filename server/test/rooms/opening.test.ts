import { expect, test } from "bun:test";
import { openingStage } from "@dqix/world/fields";
import { fightView } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { playerId, readOpening, startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { fieldAction } from "../../src/next/field-input.ts";
import { Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { loadRules } from "./strides.ts";

const { DQIX_ROM: path, DQIX_STORY_TRIAL: story } = process.env;
if (!path || !story) test.skip("opening inside a room", () => {});
else {
  const { data, loaded } = loadRules(path);
  const creation = readOpening(data.rom);
  function create() {
    return startGame(
      creation,
      { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id: playerId(1, 2, 3), random: { seed: 13579 }, field: { hi: 11, lo: 123 }, loading: [], seconds: 1 },
    );
  }
  test("the opening card, held script and outer receipt commit or roll back together", () => {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db),
        account = accounts.provision(),
        hero = required(accounts.create(account.id)).id;
      const rooms = new Rooms(db, loaded),
        opening = create();
      const confirm = db.transaction((fail: boolean) => {
        const room = rooms.start(hero, opening);
        if (fail) throw Error("receipt failed");
        return room;
      });
      expect(() => confirm(true)).toThrow("receipt failed");
      expect(accounts.hero(account.id, hero)?.save).toBeNull();
      expect(rooms.open(hero)).toBeUndefined();
      const room = confirm(false);
      expect(Bun.deepEquals(room, new Rooms(db, loaded).open(hero))).toBeTrue();
      expect(Buffer.compare(required(accounts.hero(account.id, hero)?.save ?? undefined), opening.card)).toBe(
        0,
      );
      expect(() => rooms.start(hero, opening)).toThrow(/empty Hero/);
      expect(Bun.deepEquals(room, rooms.open(hero))).toBeTrue();
      // Earlier inn waits lack the blackout and reload state.
      db.query("UPDATE rooms SET version=4").run();
      expect(required(new Rooms(db, loaded).open(hero)).revision).not.toBe(room.revision);
    } finally {
      db.close();
    }
  });
  test("a held script page keeps scheduling while connected and survives a restart", () => {
    const db = openDatabase(":memory:");
    let now = 0,
      pending: (() => void) | undefined;
    const time = {
      now: () => now,
      at(due: number, wake: () => void) {
        pending = () => {
          now = due;
          wake();
        };
        return () => {
          pending = undefined;
        };
      },
    };
    const rooms = new Rooms(db, loaded);
    let sessions = new Sessions(rooms, time);
    try {
      const accounts = new Accounts(db),
        account = accounts.provision(),
        hero = required(accounts.create(account.id)).id;
      const peer = {
        hero,
        token: required(accounts.signIn(account.code) ?? undefined),
        send() {},
        close() {
          throw Error("Disconnected");
        },
      };
      let room = rooms.start(hero, create());
      for (let i = 0; i < 3000 && !room.seats[0]?.showing?.page; i++) {
        now += 33;
        room = required(rooms.commit(room.revision, [], now)).room;
      }
      const start = required(room.seats[0]);
      expect(start.showing?.page).toBeDefined();
      const elapsed = (s: typeof start) => Hero.read(s.slot).playTime * 30 + (s.frames ?? 0);
      sessions.connect(peer);
      for (let i = 0; i < 157; i++) {
        expect(pending, "connected script page scheduled").toBeDefined();
        required(pending)();
      }
      const live = required(rooms.open(hero)?.seats[0]?.showing);
      sessions.disconnect(peer);
      expect(pending).toBeUndefined();
      sessions.stop();
      now += 60000;
      const cold = new Rooms(db, loaded);
      sessions = new Sessions(cold, time);
      sessions.connect(peer);
      const held = required(cold.open(hero)?.seats[0]);
      expect(held.choice).toBe(start.choice);
      const stage = required(start.showing?.stage);
      // The script waits, but the actor's one-shot finishes and yields to its loop.
      const actor = required(stage.actors?.[3]);
      const clip = required(live.stage?.actors?.[3]?.clip);
      expect(clip.start).toBe(required(actor.clip).start + 43);
      expect(clip.once).toBeFalse();
      const actors = { ...stage.actors, 3: { ...actor, clip } };
      expect(live).toEqual({
        ...required(start.showing),
        cursors: required(live.cursors),
        stage: { ...stage, actors, tick: stage.tick + 157 },
      });
      expect(held.showing).toEqual(live);
      expect(elapsed(held)).toBe(elapsed(start) + 157);
      required(pending)();
      expect(elapsed(required(cold.open(hero)?.seats[0]))).toBe(elapsed(start) + 158);
    } finally {
      sessions.stop();
      db.close();
    }
  });
  test("opening skips stop for battle and for field control and cannot replay a committed chain", () => {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db),
        hero = required(accounts.create(accounts.provision().id)).id;
      const rooms = new Rooms(db, loaded);
      const { revision } = rooms.start(hero, create());
      let tick = 100;
      const open = () => required(new Rooms(db, loaded).open(hero));
      const skip = (stage: "before" | "after", id: string) => {
        const request = {
          type: "field" as const,
          choice: required(open().seats[0]).choice ?? 0,
          id,
          revision,
          action: required(fieldAction({ kind: "skip", stage })),
        };
        const result = required(rooms.commit(revision, [{ hero, request }], ++tick));
        expect(Bun.deepEquals(open(), result.room)).toBeTrue();
        return required(result.replies.get(hero));
      };
      expect(skip("after", "wrong").reason).toBe("choice");
      for (let i = 0; i < 3; i++) {
        tick += 33;
        rooms.commit(revision, [], tick);
      }
      expect(openingStage(required(open().seats[0]))).toBe("before");
      const first = skip("before", "intro");
      expect(first.reason).toBeUndefined();
      expect(skip("before", "intro")).toEqual(first);
      const fight = required(open().fights[0]);
      expect(fight.battle.party.members.map((m) => [m.id, m.npc])).toEqual([
        [0, 0],
        [1, 1],
      ]);
      expect(fightView(fight, 0).members).toEqual([0]);
      for (let i = 0; i < 100; i++) {
        const f = open().fights[0];
        if (!f) break;
        const view = fightView(f, 0);
        const base = { id: String(i), revision, prompt: f.prompt };
        rooms.commit(
          revision,
          [
            {
              hero,
              request:
                view.phase === "rewards"
                  ? { ...base, type: "reward", action: { kind: "defer" } }
                  : view.phase === "recap"
                    ? { ...base, type: "recap" }
                    : {
                        ...base,
                        type: "submitTurn",
                        commands: view.members.map((member) => ({
                          kind: "attack",
                          target: required(view.enemies[0]),
                          member,
                        })),
                      },
            },
          ],
          ++tick,
        );
      }
      expect(Array.from(Hero.read(required(open().seats[0]).slot).order)).toEqual([0]);
      expect(openingStage(required(open().seats[0]))).toBe("after");
      expect(skip("before", "again").reason).toBe("choice");
      const last = skip("after", "land");
      expect(last.reason).toBeUndefined();
      expect(skip("after", "land")).toEqual(last);
      expect(open().seats[0]?.map).toBe(4105);
      expect(open().seats[0]?.trip?.scene.type).toBe("field");
      expect(open().seats[0]?.showing).toBeUndefined();
      expect(skip("after", "replay").reason).toBe("choice");
    } finally {
      db.close();
    }
  });
}
