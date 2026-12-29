import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import type { RoomMessage } from "@dqix/wire/room";
import { encounterGroups } from "@dqix/world/field/encounters";
import { appear } from "@dqix/world/field/monsters";
import { fieldStep } from "@dqix/world/field/roam";
import { advanceTime, area, ground, readPlaces } from "@dqix/world/field/trip";
import { fields } from "@dqix/world/fields";
import { Hero, slotSize } from "@dqix/world/hero";
import { itemCount } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { loan, rules } from "./fixture.ts";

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
      function edit(change: (t: ReturnType<typeof trip>) => void) {
        const { hero, slot, ...state } = seat();
        change(required(state.trip ?? undefined));
        db.query("UPDATE room_seats SET place=? WHERE hero=?").run(JSON.stringify(state), hero);
      }
      return { id, peer, events, send, open, seat, trip, edit };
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
    for (let i = 0; i < 30; i++) t.advance();
    expect(host.trip().tick).toBe(start.tick + 30);
    expect(host.trip().clock.index).toBe((start.clock.index + 30) % 100);
    const after = host.open();
    for (const [i, g] of guests.entries()) {
      const seat = g.seat();
      expect(seat.frames).toBe(0);
      expect(seat.visiting).toBe(0);
      expect(seat.trip?.tick).toBe(start.tick + 30);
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

  test("a held field stops admission and travel and defers the return until everybody is ready", () => {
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
    expect(host.trip().place.id).toBe(initial.place.id);
    expect(guest.trip().place.id).toBe(initial.place.id);
    expect(t.sessions.leave(guest.id)).toBeFalse();
    expect(guest.seat().departing).toBeTrue();
    guest.edit((trip) => {
      trip.pending = null;
    });
    t.sessions.decide(host.open().revision, []);
    expect(host.trip().place.id).toBe(town);
    expect(guest.open().seats.length).toBe(1);
    expect(guest.seat().departing).toBeUndefined();
  });

  function touch(t: ReturnType<typeof setup>) {
    const host = t.player("a"),
      guest = t.player("b", town);
    t.sessions.join(host.id, guest.id);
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
    });
    const p = guest.trip().leader;
    host.edit((trip) => {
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
    return { host, guest };
  }

  test("only the guest touches the host's roaming slot before either moves", () => {
    using t = setup();
    const { host, guest } = touch(t);
    expect(host.seat().contactBy).toBe(guest.id);
    expect(host.trip().pending).toMatchObject({ kind: "contact", slot: 2 });
    expect(guest.trip().monsters).toEqual([]);
    expect(t.sessions.leave(guest.id)).toBeFalse();
    expect(host.open().seats).toHaveLength(2);
  });
}
