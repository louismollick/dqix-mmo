import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import type { RoomMessage } from "@dqix/wire/room";
import { fieldStep } from "@dqix/world/field/roam";
import { advanceTime, area, ground, readPlaces } from "@dqix/world/field/trip";
import { fields } from "@dqix/world/fields";
import { Hero, slotSize } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { rules } from "./fixture.ts";

const { DQIX_ROM: path, DQIX_PARTY_SAVES: dir } = process.env;
if (!path || !dir) test.skip("room field", () => {});
else {
  const bytes = readFileSync(path),
    rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const data = readPlaces(rom);
  const loaded = { ...rules, items: data.items, field: fields(data) };
  const original = readFileSync(join(dir, "f0.sav"));
  function setup() {
    const db = openDatabase(":memory:"),
      accounts = new Accounts(db);
    const rooms = new Rooms(db, loaded);
    const timers = new Map<() => void, number>();
    let tick = 100;
    const sessions = new Sessions(rooms, {
      now: () => tick,
      at(due, wake) {
        timers.set(wake, due);
        return () => timers.delete(wake);
      },
    });
    function player(id: string, map = importCard(original).hero.map) {
      const save = new Uint8Array(original),
        h = importCard(save).hero;
      h.gold += id.charCodeAt(0);
      h.map = map;
      save.set(h.seal(), h.quick ? slotSize : 0);
      const { id: account, code } = accounts.provision();
      db.query("INSERT INTO heroes(id, account,updated,save) VALUES(?,?,0,?)").run(id, account, save);
      const events: RoomMessage[] = [];
      const token = required(accounts.signIn(code) ?? undefined);
      const peer = {
        hero: id,
        token,
        send(text: string) {
          expect(db.inTransaction).toBeFalse();
          events.push(JSON.parse(text));
        },
        close() {
          throw Error("Connection closed");
        },
      };
      sessions.connect(peer);
      const send = (action: object) => sessions.receive(peer, JSON.stringify(action));
      send({ type: "online" });
      const open = () => required(new Rooms(db, loaded).open(id));
      const seat = () => required(open().seats.find((s) => s.hero === id));
      const trip = () => required(seat().trip ?? undefined);
      return { id, peer, events, send, open, seat, trip };
    }
    function advance() {
      tick = Math.min(...timers.values());
      if (!Number.isFinite(tick)) throw Error("No field deadline");
      for (const [wake, due] of [...timers])
        if (due <= tick) {
          timers.delete(wake);
          wake();
        }
    }
    return {
      rooms,
      db,
      sessions,
      player,
      advance,
      timers,
      [Symbol.dispose]() {
        sessions.stop();
        db.close();
      },
    };
  }

  for (const count of [1, 3])
    test(`restoring each tick matches independent field drivers with ${count} player(s)`, () => {
      using t = setup();
      const players = Array.from({ length: count }, (_, i) => t.player(String.fromCharCode(97 + i)));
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
}
