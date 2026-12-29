import { expect } from "bun:test";
import type { RoomMessage } from "@dqix/wire/room";
import { slotSize } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Sessions } from "../../src/next/session.ts";
import { type RoomRules, Rooms } from "../../src/next/store.ts";
import { digest } from "./simulate.ts";

// Run the real SQL writes up to the commit boundary, then cut the transaction.
class Interrupted extends Rooms {
  protected override write<T>(commit: () => T): T {
    return super.write(() => {
      commit();
      throw Error("interrupted");
    });
  }
}
export function harness(loaded: RoomRules, original: Uint8Array, interrupt = false) {
  const db = openDatabase(":memory:"),
    accounts = new Accounts(db);
  class Checked extends Rooms {
    override commit(...args: Parameters<Rooms["commit"]>) {
      const before = digest(db);
      expect(() => new Interrupted(db, loaded).commit(...args)).toThrow("interrupted");
      expect(digest(db) === before).toBeTrue();
      const change = super.commit(...args);
      if (change) {
        const first = required(change.room.seats[0]);
        expect(Bun.deepEquals(change.room, new Rooms(db, loaded).open(first.hero))).toBeTrue();
      }
      return change;
    }
  }
  const rooms = interrupt ? new Checked(db, loaded) : new Rooms(db, loaded);
  const timers = new Map<() => void, number>();
  let tick = 100;
  const sessions = new Sessions(rooms, {
    now: () => tick,
    at(due, wake) {
      timers.set(wake, due);
      return () => timers.delete(wake);
    },
  });
  function player(id: string, map = importCard(original).hero.map, card = original) {
    const save = new Uint8Array(card),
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
    const send = (action: object) => {
      const choice = events.findLast((e) => e.type === "snapshot")?.choice;
      const bind =
        "type" in action &&
        (action.type === "field" || action.type === "menu" || action.type === "dismissGuest");
      sessions.receive(peer, JSON.stringify(bind ? { choice, ...action } : action));
    };
    send({ type: "online" });
    const open = () => required(new Rooms(db, loaded).open(id));
    const seat = () => required(open().seats.find((s) => s.hero === id));
    const trip = () => required(seat().trip ?? undefined);
    function edit(change: (t: ReturnType<typeof trip>) => void) {
      const { hero, slot, ...state } = seat();
      change(required(state.trip ?? undefined));
      state.x = required(state.trip ?? undefined).leader.x;
      db.query("UPDATE room_seats SET place=? WHERE hero=?").run(JSON.stringify(state), hero);
    }
    return { id, hero: id, code, peer, events, send, open, seat, trip, edit };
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
