import type { Database } from "bun:sqlite";
import type { ExitVisit, Receipt, RoomRequest } from "@dqix/wire/room";
import { type Field, ready } from "@dqix/world/fields";
import { type Fight, fightFor, type Skip } from "@dqix/world/fights";
import { Hero, slotSize } from "@dqix/world/hero";
import { canvass, guestNumber, guests, inInn } from "@dqix/world/inn";
import type { Items } from "@dqix/world/items";
import type { startGame } from "@dqix/world/opening";
import { releaseVisit } from "@dqix/world/party";
import {
  alone,
  type Choice,
  endVisit,
  join,
  leave,
  type Room,
  type Seat,
  step,
  VisitRefusal,
} from "@dqix/world/room";
import { importCard, scriptCard } from "@dqix/world/save";
import type { Shop } from "@dqix/world/shop";
import { personalDetails } from "../disclosure.ts";
import { Friends } from "../friends.ts";
import { storable, validRosters } from "../save.ts";

const version = 7;
export type SavedRoom = Room & { revision: string; cursor: number };
export type Decision = {
  language?: number | undefined;
  hero: string;
  request: RoomRequest | (Skip & { id: string; revision: string });
};
type Header = {
  revision: string;
  version: number;
  cursor: number;
  fight: string | null;
  trail: string | Uint8Array | null;
};
type Stride = number | [tick: number, walks: Extract<Choice, { kind: "walk" }>[]];
type Row = { hero: string; slot: Uint8Array; place: string };
type StoredRow = Omit<Row, "place"> & { place: string | Uint8Array };
type Card = { save: Uint8Array | null; backup: Uint8Array | null };

export function deadline(room: Room) {
  return Math.min(...room.seats.map((s) => s.walk?.due ?? Infinity));
}

function place({ hero: _hero, slot: _slot, ...state }: Seat) {
  return JSON.stringify(state);
}

function unpack(value: string | Uint8Array) {
  return typeof value === "string" ? value : Buffer.from(Bun.zstdDecompressSync(value)).toString();
}
function pack(value: string) {
  return Bun.zstdCompressSync(Buffer.from(value), { level: 1 });
}

// Consecutive frame intervals repeat far more often than wall-clock timestamps.
function strides(data: Header["trail"]): Stride[] {
  if (!data) return [];
  const steps: Stride[] = JSON.parse(unpack(data));
  if (typeof data !== "string") {
    let tick = 0;
    for (const [i, step] of steps.entries()) {
      if (typeof step === "number") steps[i] = tick += step;
      else step[0] = tick += step[0];
    }
  }
  return steps;
}

function packStrides(steps: Stride[]) {
  let previous = 0;
  for (const [i, step] of steps.entries()) {
    const tick = typeof step === "number" ? step : step[0];
    if (typeof step === "number") steps[i] = tick - previous;
    else step[0] = tick - previous;
    previous = tick;
  }
  return pack(JSON.stringify(steps));
}

function restore(row: StoredRow, index: number): Seat {
  const { hero } = row;
  const slot = row.slot.length === slotSize ? row.slot : Bun.zstdDecompressSync(row.slot);
  const place = unpack(row.place);
  const state: Omit<Seat, "hero" | "slot"> = JSON.parse(place);
  const { map, x, home, walk, trip } = state;
  if (
    !Number.isSafeInteger(map) ||
    !Number.isSafeInteger(x) ||
    (trip !== null && (trip.place.id !== map || trip.leader.x !== x || !Number.isSafeInteger(trip.tick))) ||
    (home === null
      ? index !== 0
      : !Number.isSafeInteger(home?.map) ||
        !Number.isSafeInteger(home?.x) ||
        !home ||
        typeof home.world !== "string" ||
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
        !Number.isInteger(walk.direction) ||
        walk.direction < 0 ||
        walk.direction > 25736))
  )
    throw Error("Invalid place");
  const h = Hero.read(slot);
  if (home) releaseVisit(h, home.companions);
  return { ...state, hero, slot };
}

export type RoomRules = {
  field: Field;
  shop: Shop;
  items: Items;
  equipment: Uint8Array;
  letters: readonly string[];
};
export class Rooms {
  // A bounded copy of checkpoint + pending strides. Only commit uses this
  // shortcut. A reconnect always rebuilds from the actual database.
  #hot = new Map<string, { cursor: number; rows: Row[] }>();

  constructor(
    readonly db: Database,
    private rules: RoomRules,
    // Only the world can supply a portable save at a legal return point.
    private portable?: (seat: Seat, previous: Uint8Array) => Uint8Array | undefined,
  ) {
    db.exec(`
      CREATE TABLE IF NOT EXISTS rooms(
        revision TEXT PRIMARY KEY, version INTEGER NOT NULL, cursor INTEGER NOT NULL, due INTEGER, fight TEXT, trail TEXT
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

  grotto(room: SavedRoom) {
    const seat = room.seats[0],
      v = seat?.trip?.grotto,
      caves = this.rules.field.combat?.caves;
    if (!v || !seat || !caves) return;
    const a = caves.level(Hero.read(seat.slot), v);
    return {
      floor: v.number,
      boxes: a.kind === "floor" ? a.floor.chests.length : 0,
      ...(a.kind === "boss" && !a.defeated && { boss: a.monster }),
    };
  }

  waiting() {
    return this.db
      .query<{ revision: string; due: number }, []>("SELECT revision,due FROM rooms WHERE due IS NOT NULL")
      .all();
  }

  // Resume, Visit admission and export must agree even if only one slot is usable.
  #source(hero: string) {
    const card = this.db
      .query<Card, [string]>("SELECT save,backup FROM heroes WHERE id=? AND deleted IS NULL")
      .get(hero);
    for (const save of [card?.save, card?.backup]) {
      if (!save) continue;
      try {
        return { ...importCard(save), save };
      } catch {
        // A sealed card may have an unreadable roster. Try its backup.
      }
    }
  }

  progressChanged(seat: Seat, current: Hero) {
    const saved = this.#source(seat.hero)?.hero;
    if (!saved || saved.playTime > current.playTime) return false;
    // The full slot changes even at rest as clocks and gathering timers advance.
    return (
      seat.map !== saved.map ||
      current.gold !== saved.gold ||
      !Bun.deepEquals(current.story, saved.story) ||
      !Bun.deepEquals(current.bag, saved.bag) ||
      !Bun.deepEquals(current.equipmentBag, saved.equipmentBag) ||
      !Bun.deepEquals(current.importantBag, saved.importantBag)
    );
  }

  #new(room: Room): SavedRoom {
    const revision = crypto.randomUUID(),
      cursor = Math.max(0, ...room.fights.map((f) => f.prompt)),
      due = room.seats[0]?.trip ? Infinity : deadline(room);
    this.db
      .query("INSERT INTO rooms VALUES (?,?,?,?,?,NULL)")
      .run(revision, version, cursor, Number.isFinite(due) ? due : null, JSON.stringify(room.fights));
    const insert = this.db.query("INSERT INTO room_seats VALUES (?,?,?,?,?)");
    for (const [i, s] of room.seats.entries()) insert.run(s.hero, revision, i, s.slot, place(s));
    return { ...room, revision, cursor };
  }

  #checkpoint(room: Room) {
    const save = this.db.query("UPDATE room_seats SET slot=?,place=? WHERE hero=?");
    for (const seat of room.seats) {
      const slot = Bun.zstdCompressSync(seat.slot, { level: 1 });
      save.run(slot.length < slotSize ? slot : seat.slot, pack(place(seat)), seat.hero);
    }
  }

  // Verify a backup without repairing damaged rooms or consuming pending strides.
  verify() {
    if (
      this.db
        .query(`SELECT 1 FROM room_seats s JOIN heroes h ON h.id=s.hero
          WHERE h.deleted IS NOT NULL OR h.save IS NULL OR s.seat !=
          (SELECT count(*) FROM room_seats r WHERE r.room=s.room AND r.seat<s.seat) LIMIT 1`)
        .get()
    )
      throw Error("Invalid room membership");
    for (const header of this.db.query<Header, []>("SELECT * FROM rooms").iterate())
      this.#read(header, strides(header.trail), "verify");
  }

  #read(
    header: Header,
    strides: Stride[],
    mode: "open" | "commit" | "verify" = "open",
  ): SavedRoom | undefined {
    const cache = mode === "commit" && header.trail && this.#hot.get(header.revision);
    if (cache && cache.cursor === header.cursor)
      return {
        revision: header.revision,
        cursor: header.cursor,
        fights: JSON.parse(header.fight ?? "[]"),
        seats: cache.rows.map(({ hero, slot, place }) => ({
          ...JSON.parse(place),
          hero,
          slot: new Uint8Array(slot),
        })),
      };
    const rows = this.db
      .query<StoredRow, [string]>("SELECT hero,slot,place FROM room_seats WHERE room=? ORDER BY seat")
      .all(header.revision);
    try {
      if (
        header.version === version &&
        Number.isSafeInteger(header.cursor) &&
        header.cursor >= 0 &&
        rows.length &&
        rows.length <= 4
      ) {
        const seats = rows.map(restore);
        const fights: Fight[] = JSON.parse(header.fight ?? "[]");
        const occupied = new Set<string>();
        for (const f of fights) {
          if (!f.heroes.length || f.heroes.length !== f.battle.revisions.length) throw Error("Invalid fight");
          for (const [i, hero] of f.heroes.entries()) {
            if (f.returned?.[i]) continue;
            const s = seats.find((s) => s.hero === hero);
            if (
              occupied.has(hero) ||
              s?.map !== f.map ||
              (s.trip?.pending?.kind !== "battle" && s.trip?.pending?.kind !== "travel")
            )
              throw Error("Invalid participant");
            occupied.add(hero);
          }
        }
        if (seats[0]?.home && (fights.length !== 1 || seats.some((s) => !occupied.has(s.hero))))
          throw Error("Invalid guest fight");
        if (seats.some((s) => s.trip?.pending?.kind === "battle" && !occupied.has(s.hero)))
          throw Error("Missing fight");
        let room: Room = { seats, fights };
        for (const stride of strides) {
          const [tick, actions] = typeof stride === "number" ? [stride, []] : stride;
          room = step(room, actions, tick, this.rules.field).room;
          if (room.fights.length !== fights.length) throw Error("Unexpected fight in field replay");
        }
        if (mode === "open" && strides.length) {
          this.#checkpoint(room);
          this.db.query("UPDATE rooms SET trail=NULL WHERE revision=?").run(header.revision);
        }
        return { revision: header.revision, cursor: header.cursor, ...room };
      }
    } catch (error) {
      if (strides.length || mode === "verify") throw error;
      // A damaged seat invalidates the whole Visit, just like a version mismatch.
    }
    if (mode === "verify") throw Error("Invalid room checkpoint");
    this.db.query("DELETE FROM rooms WHERE revision=?").run(header.revision);
  }

  #find(hero: string) {
    const header = this.db
      .query<Header, [string]>("SELECT r.* FROM rooms r JOIN room_seats ON room=revision WHERE hero=?")
      .get(hero);
    return header && this.#read(header, strides(header.trail));
  }

  // Character confirmation owns the outer receipt transaction. A savepoint
  // lets a rejected start roll back both the card and the held opening.
  start(hero: string, { card, trip, hero: created }: ReturnType<typeof startGame>) {
    return this.db
      .transaction(() => {
        if (
          !storable(card, null) ||
          !validRosters(card) ||
          trip.scene.type !== "event" ||
          trip.place.id !== created.map ||
          !Bun.deepEquals(importCard(card).hero.seal(), created.seal())
        )
          throw Error("Invalid opening");
        const { changes } = this.db
          .query(
            "UPDATE heroes SET save=? WHERE id=? AND save IS NULL AND backup IS NULL AND deleted IS NULL",
          )
          .run(card, hero);
        if (!changes) throw Error("Expected an empty Hero slot");
        return this.#new(alone(hero, created.seal(), trip));
      })
      .immediate();
  }

  open(hero: string) {
    return this.write(() => {
      const room = this.#find(hero);
      if (room) return room;
      const source = this.#source(hero);
      if (!source) return;
      // An imported book predates our meeting receipts. A dismissal
      // must not allow the same guest to earn a second credit.
      for (const entry of guests(source.hero))
        if (guestNumber(entry))
          this.db.query("INSERT OR IGNORE INTO canvassed VALUES (?,?)").run(hero, entry.subarray(20, 26));
      const [seed = 0, hi = 0, lo = 0] = crypto.getRandomValues(new Uint32Array(3));
      const trip = this.rules.field.open(source.hero, { seed, hi, lo });
      return this.#new(alone(hero, source.hero.seal(), trip));
    });
  }

  // Both card and meeting receipt become visible together. Read the
  // sender again inside the transaction, never accept a card from a client.
  meet(hero: string, other: string, tick: number) {
    return this.write(() => {
      const room = this.#find(hero),
        sender = this.#find(other);
      const seat = room?.seats[0],
        guest = sender?.seats[0];
      if (
        !seat ||
        !guest ||
        room.seats.length !== 1 ||
        sender.seats.length !== 1 ||
        seat.map !== guest.map ||
        !ready(seat) ||
        !ready(guest) ||
        !inInn(seat.map)
      )
        return;
      const from = Hero.read(guest.slot);
      if (this.db.query("SELECT 1 FROM canvassed WHERE hero=? AND player=?").get(hero, from.playerId)) return;
      let text = "";
      for (const id of from.profile.subarray(8, 65)) {
        if (!id) break;
        text += id === 255 ? " " : (this.rules.letters[id] ?? " ");
      }
      const date = new Date(tick),
        to = Hero.read(seat.slot);
      const greeting = !personalDetails(text) && !new Friends(this.db).includesCode(text);
      if (
        !canvass(to, from, {
          year: date.getUTCFullYear(),
          month: date.getUTCMonth() + 1,
          day: date.getUTCDate(),
          greeting,
        })
      )
        return;
      seat.slot = to.seal();
      this.db.query("INSERT INTO canvassed VALUES (?,?)").run(hero, from.playerId);
      this.db.query("UPDATE room_seats SET slot=? WHERE hero=?").run(seat.slot, hero);
      this.db.query("UPDATE rooms SET cursor=? WHERE revision=?").run(++room.cursor, room.revision);
      this.#save(seat, tick);
      return room;
    });
  }

  // Membership changes start a fresh audience and invalidate delayed commands.
  join(host: string, guest: string) {
    return this.write(() => {
      const a = this.#find(host),
        b = this.#find(guest);
      // An invitation can outlive a Visit or arrive as a queued step starts a fight.
      if ((a && fightFor(a, host)) || (b && fightFor(b, guest)))
        throw new VisitRefusal("Both Heroes must finish their battles first.");
      if (!a || !b || a.seats[0]?.hero !== host) throw new VisitRefusal("Finish the current Visit first.");
      const room = join(
        a,
        b,
        !!this.#source(host)?.log && !!this.#source(guest)?.log,
        this.rules.items,
        this.rules.field,
      );
      this.db.query("DELETE FROM rooms WHERE revision IN (?,?)").run(a.revision, b.revision);
      return this.#new(room);
    });
  }

  #end(revision: string, room: Room) {
    this.db.query("DELETE FROM rooms WHERE revision=?").run(revision);
    return endVisit(room, this.rules.items, this.rules.field.combat?.rules.hero).map((group) =>
      this.#new(group),
    );
  }

  leave(hero: string, request?: ExitVisit) {
    return this.write(() => {
      const before = this.#find(hero);
      if (!before) throw Error("No Visit");
      if (request) {
        if (request.revision !== before.revision || this.receipt(hero, request.id)) return [];
        const reply: Receipt = {
          type: "receipt",
          id: request.id,
          revision: before.revision,
          cursor: before.cursor,
        };
        this.db
          .query("INSERT INTO room_receipts VALUES (?,?,?)")
          .run(hero, request.id, JSON.stringify(reply));
      }
      if (before.seats[0]?.home) return [];
      if (before.seats.length < 2) throw Error("No Visit");
      // Only a fight needs all participants present through settlement.
      // Every other wait belongs to the seat that created it.
      if (fightFor(before, hero)) {
        if (before.seats[0]?.hero === hero) return [];
        const seat = before.seats.find((s) => s.hero === hero);
        if (!seat) throw Error("Missing seat");
        seat.departing = true;
        this.db.query("UPDATE room_seats SET place=? WHERE hero=?").run(place(seat), hero);
        return [];
      }
      if (before.seats[0]?.hero === hero) return this.#end(before.revision, before);
      const [host, guest] = leave(before, hero, this.rules.items, this.rules.field.combat?.rules.hero);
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
    const previous = this.#source(seat.hero)?.save;
    if (!previous) throw Error("Missing card");
    const save = this.portable(seat, new Uint8Array(previous));
    if (!save) return;
    this.#storeCard(seat.hero, previous, save, tick);
  }

  #storeCard(hero: string, previous: Uint8Array, save: Uint8Array, tick: number) {
    if (!storable(save, previous) || !validRosters(save)) throw Error("Invalid save");
    this.db.query("UPDATE heroes SET backup=?,save=?,updated=? WHERE id=?").run(previous, save, tick, hero);
  }

  // Each room gets its own SQLite savepoint. Publish only once the outer
  // transaction has committed, including on ticks when a room fails.
  frame(fields: ReadonlyMap<string, Decision[]>, tick: number) {
    const failed = new Set<string>();
    for (;;) {
      let rolledBack = false;
      try {
        return this.write(() =>
          Array.from(fields, ([revision, walks]) => {
            if (failed.has(revision)) return [undefined];
            try {
              return this.db.transaction(() => {
                const accepted = walks.length ? [this.#commit(revision, walks, tick, true)] : [];
                return [...accepted, this.#commit(revision, [], tick, true)];
              })();
            } catch (error) {
              this.#hot.delete(revision);
              failed.add(revision);
              console.error("Room frame failed", error);
              // RAISE(ROLLBACK) destroys even the outer transaction. Stop
              // before any further writes and replay only the surviving rooms.
              if (!this.db.inTransaction) {
                rolledBack = true;
                throw error;
              }
              return [undefined];
            }
          }),
        );
      } catch (error) {
        this.#hot.clear();
        if (!rolledBack) throw error;
      }
    }
  }

  // A decision may include one choice from each Hero. Re-read inside the write lock,
  // so a delayed timer or an old connection can never replace a newer room.
  commit(revision: string, decisions: readonly Decision[], tick: number) {
    return this.#commit(revision, decisions, tick, false);
  }

  #commit(revision: string, decisions: readonly Decision[], tick: number, nested: boolean) {
    const apply = () => {
      const header = this.db
        .query<Header & { rowid: number }, [string]>("SELECT rowid,* FROM rooms WHERE revision=?")
        .get(revision);
      if (!header) return;
      const trail: Stride[] = strides(header.trail);
      const before = this.#read(header, trail, "commit");
      if (!before) return;
      const fresh = new Map<string, Receipt>(),
        replies = new Map<string, Receipt>(),
        actions: Choice[] = [];
      for (const { hero, request, language } of decisions) {
        const seat = before.seats.find((s) => s.hero === hero);
        if (!seat || replies.has(hero)) throw Error("Invalid seat");
        const old = this.receipt(hero, request.id);
        if (old) {
          replies.set(hero, old);
          continue;
        }
        const reply: Receipt = { type: "receipt", id: request.id, revision, cursor: before.cursor };
        replies.set(hero, reply);
        fresh.set(hero, reply);
        if (
          request.revision !== revision ||
          (seat.trip &&
            (request.type === "field" || request.type === "menu" || request.type === "dismissGuest") &&
            request.choice !== (seat.choice ?? 0))
        )
          reply.reason = "stale";
        else if (
          request.type === "field" &&
          (request.action.kind === "save" || request.action.kind === "confirmMix")
        ) {
          const source = this.#source(hero);
          if (!source) throw Error("Missing card");
          // A newer quick save can arrive while the idle timer is pending.
          if (seat.trip?.scene.type === "field" && source.hero.playTime > Hero.read(seat.slot).playTime)
            reply.reason = "choice";
          else
            actions.push({ hero, kind: request.action.kind, previous: source.save, items: this.rules.items });
        } else
          actions.push(
            request.type === "field"
              ? { kind: "field", hero, action: request.action }
              : request.type === "menu"
                ? request.action.kind === "buy" && !request.action.equip.length
                  ? { kind: "buy", hero, shop: this.rules.shop, order: request.action }
                  : { kind: "menu", hero, action: request.action, language }
                : request.type === "dismissGuest"
                  ? { kind: "dismissGuest", hero, number: request.number, equipment: this.rules.equipment }
                  : request.type === "walk"
                    ? { kind: "walk", hero, direction: request.direction, steps: request.steps }
                    : { kind: "fight", hero, request },
          );
      }
      if (decisions.length && !fresh.size) return { room: before, events: [], replies };
      const { room, events, saves } = step(
        before,
        actions,
        tick,
        this.rules.field,
        !decisions.length,
        before.cursor,
      );
      for (const action of actions)
        if (action.kind === "save" || action.kind === "confirmMix") {
          const card = saves.get(action.hero);
          if (card) this.#storeCard(action.hero, action.previous, card, tick);
        }
      // A newer log paired with a stale Quick Save isn't a valid card.
      // Checkpoint the pending log, then publish both writes atomically.
      if (!decisions.length)
        for (const seat of room.seats) {
          const state = seat.showing?.state;
          if (state?.saveRemaining !== 1 || !state.saveLog) continue;
          const previous = this.#source(seat.hero)?.save;
          if (!previous) throw Error("Missing card");
          const card = scriptCard(previous, state.saveLog);
          this.#storeCard(seat.hero, previous, card, tick);
          saves.set(seat.hero, card);
          delete state.saveLog;
        }
      const cursor = before.cursor + events.length;
      for (const [i, event] of events.entries()) {
        if (event.kind === "moved") continue;
        const reply = replies.get(event.hero);
        if (!reply) throw Error("Missing receipt");
        reply.cursor = before.cursor + i + 1;
        if (event.kind === "answered" && event.examination) reply.examination = event.examination;
        if (event.kind === "refusedGuest") reply.reason = "choice";
        if (event.kind === "refused") reply.reason = event.reason ?? "choice";
        if (event.kind === "purchase" && event.result[0]?.kind === "refused")
          reply.reason = event.result[0].reason;
      }
      for (const [hero, reply] of fresh)
        this.db.query("INSERT INTO room_receipts VALUES (?,?,?)").run(hero, reply.id, JSON.stringify(reply));
      // The final answer, its receipt, the returning Heroes and any
      // remaining fight must become visible in the same transaction.
      if (room.seats[0]?.home && room.seats.some((s) => !fightFor(room, s.hero))) {
        const [first, ...others] = this.#end(revision, room);
        if (!first) throw Error("Empty settlement");
        return { room: first, others, events, replies };
      }
      if (events.length) {
        const due = room.seats[0]?.trip ? Infinity : deadline(room);
        // A field frame is deterministic given the last checkpoint,
        // accepted directions and server timestamps. Persist those before
        // delivery. Bound replay even for someone changing direction rapidly.
        const walks = actions.filter((a) => a.kind === "walk");
        if (
          room.seats[0]?.trip &&
          !room.fights.some((f) => f.arriving) &&
          room.fights.length === before.fights.length &&
          events.every((e) => (e.kind === "moved" && !e.changed) || e.kind === "walking") &&
          trail.length < 180 &&
          // Spread four-second checkpoints across rooms even after a common restart.
          (walks.length || (Math.floor(cursor / room.seats.length) + 60 + 17 * (header.rowid - 1)) % 120)
        ) {
          trail.push(walks.length ? [tick, walks] : tick);
          this.db
            .query("UPDATE rooms SET cursor=?,trail=? WHERE revision=?")
            .run(cursor, packStrides(trail), revision);
          return { room: { ...room, revision, cursor }, events, replies, walking: true };
        }
        this.db
          .query("UPDATE rooms SET cursor=?,due=?,fight=?,trail=NULL WHERE revision=?")
          .run(cursor, Number.isFinite(due) ? due : null, JSON.stringify(room.fights), revision);
        const checkpoint =
          trail.length ||
          (room.seats[0]?.trip &&
            events.some(
              (e) =>
                e.kind === "answered" ||
                e.kind === "dismissed" ||
                e.kind === "purchase" ||
                (e.kind === "moved" && e.changed),
            ));
        if (checkpoint) this.#checkpoint(room);
        for (const [i, s] of room.seats.entries()) {
          const old = before.seats[i];
          if (s.slot !== old?.slot) {
            if (!checkpoint)
              this.db
                .query("UPDATE room_seats SET slot=?,place=? WHERE hero=?")
                .run(s.slot, place(s), s.hero);
            if (!saves.has(s.hero) && (!s.trip || decisions.length)) this.#save(s, tick);
          } else if (!checkpoint && (s.walk !== old.walk || s.x !== old.x)) {
            this.db.query("UPDATE room_seats SET place=? WHERE hero=?").run(place(s), s.hero);
          }
        }
      }
      return { room: { ...room, revision, cursor }, events, replies };
    };
    const change = nested ? apply() : this.write(apply);

    if (change?.walking) {
      if (this.#hot.size >= 256) this.#hot.delete(this.#hot.keys().next().value ?? "");
      const { room } = change;
      this.#hot.set(revision, {
        cursor: room.cursor,
        rows: room.seats.map((s) => ({ hero: s.hero, slot: new Uint8Array(s.slot), place: place(s) })),
      });
    } else this.#hot.delete(revision);
    return change;
  }
}
