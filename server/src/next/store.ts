import type { Database } from "bun:sqlite";
import type { Receipt, RoomRequest } from "@dqix/wire/room";
import { Hero, slotSize } from "@dqix/world/hero";
import type { Items } from "@dqix/world/items";
import { releaseVisit } from "@dqix/world/party";
import { alone, type Choice, join, leave, type Room, type Seat, step, VisitRefusal } from "@dqix/world/room";
import type { Shop } from "@dqix/world/shop";
import { hasAdventureLog, resumeSlot, storable, validRosters } from "../save.ts";

const version = 1;
export type SavedRoom = Room & { revision: string; cursor: number };
export type Decision = { hero: string; request: RoomRequest };
type Header = { revision: string; version: number; cursor: number };
type Row = { hero: string; slot: Uint8Array; place: string };
type Card = { save: Uint8Array | null; backup: Uint8Array | null };

export function deadline(room: Room) {
  return Math.min(...room.seats.map((s) => s.walk?.due ?? Infinity));
}

function place({ map, x, home, walk }: Seat) {
  return JSON.stringify({ map, x, home, walk });
}

function restore({ hero, slot, place }: Row, index: number): Seat {
  const { map, x, home, walk }: Omit<Seat, "hero" | "slot"> = JSON.parse(place);
  if (
    !Number.isSafeInteger(map) ||
    !Number.isSafeInteger(x) ||
    (index === 0
      ? home !== null
      : !Number.isSafeInteger(home?.map) ||
        !Number.isSafeInteger(home?.x) ||
        !home ||
        ![1, 2, 3].includes(home.party) ||
        !Array.isArray(home.companions) ||
        home.companions.length > 3 ||
        !Number.isInteger(home.leader) ||
        home.leader < 0 ||
        home.leader > home.companions.length) ||
    (walk !== null &&
      (!Number.isSafeInteger(walk.due) ||
        !Number.isSafeInteger(walk.left) ||
        walk.left < 1 ||
        walk.left > 10 ||
        (walk.direction !== -1 && walk.direction !== 1)))
  )
    throw Error("Invalid place");
  const h = Hero.read(slot);
  if (home) releaseVisit(h, home.companions);
  return { hero, slot, map, x, home, walk };
}

export class Rooms {
  constructor(
    readonly db: Database,
    private shop: Shop & { items: Items },
    // Only the world can supply a portable save at a legal return point.
    private portable?: (seat: Seat, previous: Uint8Array) => Uint8Array | undefined,
  ) {
    db.exec(`
      CREATE TABLE IF NOT EXISTS rooms(
        revision TEXT PRIMARY KEY, version INTEGER NOT NULL, cursor INTEGER NOT NULL, due INTEGER
      );
      CREATE TABLE IF NOT EXISTS room_seats(
        hero TEXT PRIMARY KEY REFERENCES heroes, room TEXT NOT NULL REFERENCES rooms ON DELETE CASCADE,
        seat INTEGER NOT NULL, slot BLOB NOT NULL, place TEXT NOT NULL, UNIQUE(room,seat)
      );
      CREATE TABLE IF NOT EXISTS room_receipts(
        hero TEXT REFERENCES heroes, id TEXT, reply TEXT NOT NULL, PRIMARY KEY(hero,id)
      );
    `);
  }

  protected write<T>(commit: () => T) {
    if (this.db.inTransaction) throw Error("Room commits must own their transaction");
    return this.db.transaction(commit).immediate();
  }

  waiting() {
    return this.db
      .query<{ revision: string; due: number }, []>("SELECT revision,due FROM rooms WHERE due IS NOT NULL")
      .all();
  }

  #card(hero: string) {
    return this.db
      .query<Card, [string]>("SELECT save,backup FROM heroes WHERE id=? AND deleted IS NULL")
      .get(hero);
  }

  #hasLog(hero: string) {
    const card = this.#card(hero);
    const save = [card?.save, card?.backup].find((data) => data && resumeSlot(data) !== null);
    return !!save && hasAdventureLog(save);
  }

  #new(room: Room): SavedRoom {
    const revision = crypto.randomUUID(),
      due = deadline(room);
    this.db
      .query("INSERT INTO rooms VALUES (?,?,0,?)")
      .run(revision, version, Number.isFinite(due) ? due : null);
    const insert = this.db.query("INSERT INTO room_seats VALUES (?,?,?,?,?)");
    for (const [i, s] of room.seats.entries()) insert.run(s.hero, revision, i, s.slot, place(s));
    return { ...room, revision, cursor: 0 };
  }

  #read(header: Header) {
    const rows = this.db
      .query<Row, [string]>("SELECT hero,slot,place FROM room_seats WHERE room=? ORDER BY seat")
      .all(header.revision);
    try {
      if (
        header.version === version &&
        Number.isSafeInteger(header.cursor) &&
        header.cursor >= 0 &&
        rows.length &&
        rows.length <= 4
      )
        return { revision: header.revision, cursor: header.cursor, seats: rows.map(restore) };
    } catch {
      // A damaged seat invalidates the whole Visit, just like a version mismatch.
    }
    this.db.query("DELETE FROM rooms WHERE revision=?").run(header.revision);
  }

  #find(hero: string) {
    const header = this.db
      .query<Header, [string]>("SELECT r.* FROM rooms r JOIN room_seats ON room=revision WHERE hero=?")
      .get(hero);
    return header && this.#read(header);
  }

  open(hero: string) {
    return this.write(() => {
      const room = this.#find(hero);
      if (room) return room;
      const card = this.#card(hero);
      for (const save of [card?.save, card?.backup]) {
        if (!save) continue;
        const at = resumeSlot(save);
        if (at === null) continue;
        // A quick save can be sealed but unreadable by this build.
        for (const offset of at && hasAdventureLog(save) ? [at, 0] : [at]) {
          let solo: Room;
          try {
            solo = alone(hero, save.subarray(offset, offset + slotSize));
          } catch {
            continue;
          }
          return this.#new(solo);
        }
      }
    });
  }

  // Membership changes start a fresh audience and invalidate delayed commands.
  join(host: string, guest: string) {
    return this.write(() => {
      const a = this.#find(host),
        b = this.#find(guest);
      if (!a || !b || a.seats[0]?.hero !== host) throw new VisitRefusal("Finish the current Visit first.");
      const room = join(a, b, this.#hasLog(host) && this.#hasLog(guest), this.shop.items);
      this.db.query("DELETE FROM rooms WHERE revision IN (?,?)").run(a.revision, b.revision);
      return this.#new(room);
    });
  }

  leave(hero: string) {
    return this.write(() => {
      const before = this.#find(hero);
      if (!before) throw Error("No Visit");
      if (before.seats[0]?.hero === hero) {
        if (before.seats.length === 1) throw Error("No Visit");
        const rooms = before.seats.map((s) =>
          s.home ? leave(before, s.hero, this.shop.items)[1] : { seats: [s] },
        );
        this.db.query("DELETE FROM rooms WHERE revision=?").run(before.revision);
        return rooms.map((room) => this.#new(room));
      }
      const [host, guest] = leave(before, hero, this.shop.items);
      this.db.query("DELETE FROM rooms WHERE revision=?").run(before.revision);
      return [this.#new(host), this.#new(guest)];
    });
  }

  receipt(hero: string, id: string): Receipt | undefined {
    const row = this.db
      .query<{ reply: string }, [string, string]>("SELECT reply FROM room_receipts WHERE hero=? AND id=?")
      .get(hero, id);
    if (row) return JSON.parse(row.reply);
  }

  #save(seat: Seat, tick: number) {
    if (!this.portable) return;
    const card = this.#card(seat.hero);
    const previous = [card?.save, card?.backup].find(
      (data) => data && storable(data, null) && validRosters(data),
    );
    if (!previous) throw Error("Missing card");
    const save = this.portable(seat, new Uint8Array(previous));
    if (!save) return;
    if (!storable(save, previous) || !validRosters(save)) throw Error("Invalid save");
    this.db
      .query("UPDATE heroes SET backup=?,save=?,updated=? WHERE id=?")
      .run(previous, save, tick, seat.hero);
  }

  // A decision may include one choice from each Hero. Re-read inside the write lock,
  // so a delayed timer or an old connection can never replace a newer room.
  commit(revision: string, decisions: readonly Decision[], tick: number) {
    return this.write(() => {
      const header = this.db.query<Header, [string]>("SELECT * FROM rooms WHERE revision=?").get(revision);
      const before = header && this.#read(header);
      if (!before) return;
      const fresh = new Map<string, Receipt>(),
        replies = new Map<string, Receipt>(),
        actions: Choice[] = [];
      for (const { hero, request } of decisions) {
        if (!before.seats.some((s) => s.hero === hero) || replies.has(hero)) throw Error("Invalid seat");
        const old = this.receipt(hero, request.id);
        if (old) {
          replies.set(hero, old);
          continue;
        }
        const reply: Receipt = { type: "receipt", id: request.id, revision, cursor: before.cursor };
        replies.set(hero, reply);
        fresh.set(hero, reply);
        if (request.revision !== revision) reply.reason = "stale";
        else
          actions.push(
            request.type === "menu"
              ? { kind: "buy", hero, shop: this.shop, order: request.action }
              : { kind: "walk", hero, direction: request.direction, steps: request.steps },
          );
      }
      if (decisions.length && !fresh.size) return { room: before, events: [], replies };
      const { room, events } = step(before, actions, tick);
      const cursor = before.cursor + events.length;
      for (const [i, event] of events.entries()) {
        if (event.kind === "moved") continue;
        const reply = replies.get(event.hero);
        if (!reply) throw Error("Missing receipt");
        reply.cursor = before.cursor + i + 1;
        if (event.kind === "purchase" && event.result[0]?.kind === "refused")
          reply.reason = event.result[0].reason;
      }
      for (const [hero, reply] of fresh)
        this.db.query("INSERT INTO room_receipts VALUES (?,?,?)").run(hero, reply.id, JSON.stringify(reply));
      if (events.length) {
        const due = deadline(room);
        this.db
          .query("UPDATE rooms SET cursor=?,due=? WHERE revision=?")
          .run(cursor, Number.isFinite(due) ? due : null, revision);
        for (const [i, s] of room.seats.entries()) {
          const old = before.seats[i];
          if (s.slot !== old?.slot) {
            this.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(s.slot, s.hero);
            this.#save(s, tick);
          }
          if (s.walk !== old?.walk || s.x !== old.x)
            this.db.query("UPDATE room_seats SET place=? WHERE hero=?").run(place(s), s.hero);
        }
      }
      return { room: { ...room, revision, cursor }, events, replies };
    });
  }
}
