import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join as path } from "node:path";
import { Hero, slotSize } from "@dqix/world/hero";
import { alone, join, VisitRefusal } from "@dqix/world/room";
import { exportCard, importCard } from "@dqix/world/save";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { loadProgram } from "../../src/console.ts";
import { Game } from "../../src/game.ts";
import { Rooms } from "../../src/next/store.ts";
import { canJoin } from "../../src/online.ts";
import { resumeSlot } from "../../src/save.ts";
import { buy, card, loan, preview, rules } from "./fixture.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "portable admission agrees with the running server",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db),
        program = loadProgram(DQIX_ROM);
      async function boot(file: string) {
        const save = readFileSync(path(DQIX_PARTY_SAVES, file));
        const id = accounts.list(accounts.provision(save).id)[0]?.id;
        const at = resumeSlot(save);
        if (!id || at === null) throw Error("Missing Hero");
        const game = await Game.open(db, program, id, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
        expect(game.console.game.party_ready(0)).toBeTruthy();
        const h = Hero.read(save.subarray(at, at + slotSize));
        return { game, h, room: () => alone(id, h.seal()) };
      }
      const a = await boot("f0.sav"),
        b = await boot("1.sav");
      function compare() {
        let reason: string | undefined;
        try {
          join(a.room(), b.room(), a.game.hasLog && b.game.hasLog, rules.items);
        } catch (e) {
          if (!(e instanceof VisitRefusal)) throw e;
          reason = e.message;
        }
        expect(reason).toBe(canJoin([a.game], b.game));
      }
      compare();
      for (const { game, h } of [a, b]) {
        for (const row of [
          [2, 9],
          [3, 0],
          [3, 1],
          [4, 0],
        ]) {
          game.console.memory.set(row, 0x02108844);
          h.storyRecords.set(row);
          compare();
        }
      }
      for (const chapter of [0, 4, 5]) {
        for (const { game, h } of [a, b]) {
          game.console.view.setUint32(0x020f33d8 + 0x5cb0, chapter, true);
          h.storyIndex = 1;
          h.story = { ...h.story, chapter };
          compare();
        }
      }
    } finally {
      db.close();
    }
  },
  30000,
);

test("a Quick Save cannot replace a church log and host companions keep their seats", () => {
  const db = openDatabase(":memory:");
  try {
    const rooms = new Rooms(db, rules),
      accounts = new Accounts(db);
    for (const hero of ["a", "b", "c", "d"]) {
      preview(accounts, hero, 3);
      if (hero === "a") {
        const save = card(3),
          h = Hero.read(save.subarray(slotSize));
        h.setRoster(0, Uint8Array.of(0, 2));
        save.set(h.seal(), slotSize);
        db.query("UPDATE heroes SET save=? WHERE id=?").run(save, hero);
      }
      rooms.open(hero);
    }
    const save = card(3);
    save[21] = 0;
    db.query("UPDATE heroes SET save=? WHERE id='b'").run(save);
    expect(() => rooms.join("a", "b")).toThrow("church save");
    expect(() => rooms.join("b", "a")).toThrow("church save");
    db.query("UPDATE heroes SET save=? WHERE id='b'").run(card(3));
    rooms.join("a", "b");
    expect(rooms.join("a", "c").seats[2]?.home?.party).toBe(3);
    expect(() => rooms.join("a", "d")).toThrow("free party slot");
    rooms.leave("b");
    expect(rooms.join("a", "d").seats.map((s) => s.home?.party)).toEqual([undefined, 3, 1]);
  } finally {
    db.close();
  }
});

test("guest companions, held items and formation survive both ways out of a restored Visit", () => {
  for (const leaving of ["a", "b"]) {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      for (const id of ["a", "b"]) preview(accounts, id, 4);
      const save = card(4),
        guest = Hero.read(save.subarray(slotSize));
      guest.setRoster(0, Uint8Array.of(3, 0, 1));
      for (const i of guest.order.keys()) {
        guest.held(i).fill(-1);
        guest.held(i)[0] = i + 4;
        guest.party(i).levels[1] = i + 3;
      }
      save.set(guest.seal(), slotSize);
      db.query("UPDATE heroes SET save=? WHERE id='b'").run(save);
      const rooms = new Rooms(db, rules);
      rooms.open("a");
      rooms.open("b");
      rooms.join("a", "b");
      const cold = new Rooms(db, rules);
      const slot = cold.open("b")?.seats[1]?.slot;
      if (!slot) throw Error("Missing guest");
      const visiting = Hero.read(slot);
      expect(Array.from(visiting.order)).toEqual([0]);
      expect(visiting.held(0)[0]).toBe(5);
      expect(visiting.bag.ids[0]).toBe(loan);
      cold.leave(leaving);
      expect(Buffer.compare(cold.open("b")?.seats[0]?.slot ?? new Uint8Array(), guest.seal())).toBe(0);
    } finally {
      db.close();
    }
  }
});

test("admission uses the same backup as recovery when the sealed primary has an unreadable roster", () => {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    for (const id of ["a", "b"]) preview(accounts, id, 4);
    const save = card(2);
    save[21] = 0;
    save[slotSize + 7577] = 0;
    new DataView(save.buffer).setUint32(
      slotSize + 132,
      Bun.hash.crc32(save.subarray(slotSize + 136, slotSize + 28644)),
      true,
    );
    db.query("UPDATE heroes SET backup=save,save=? WHERE id='b'").run(save);
    const rooms = new Rooms(db, rules);
    rooms.open("a");
    expect(rooms.open("b")?.seats[0]?.map).toBe(4);
    expect(rooms.join("a", "b").seats.length).toBe(2);
  } finally {
    db.close();
  }
});

test("a purchase after a damaged quick save uses the same church log as admission", () => {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    const rooms = new Rooms(db, rules, (seat, previous) => {
      const result = exportCard(
        previous,
        Hero.read(seat.slot),
        {
          map: seat.map,
          scene: { type: "field" },
          fight: false,
          visit: "solo",
          controlled: true,
          visible: 1,
        },
        { kind: "quick", spot: { map: seat.map, x: seat.x, y: 1, z: 2, facing: 0 } },
      );
      if (result.kind !== "saved") throw Error(result.reason);
      return result.card;
    });
    const damaged = card(4);
    damaged[slotSize + 136] = 55;
    expect(importCard(damaged).quick).toBeNull();
    for (const hero of ["no-backup", "older-backup"]) {
      preview(accounts, hero, 1);
      db.query("UPDATE heroes SET save=?,backup=? WHERE id=?").run(
        damaged,
        hero === "no-backup" ? null : card(1),
        hero,
      );
      const room = rooms.open(hero);
      if (!room) throw Error("Missing room");
      expect(room.seats[0]?.map).toBe(6);
      const request = buy(room.revision, "order");
      const purchase = rooms.commit(room.revision, [{ hero, request }], 1);
      expect(purchase?.replies.get(hero)?.cursor).toBe(1);
      const row = db.query<{ save: Uint8Array }, [string]>("SELECT save FROM heroes WHERE id=?").get(hero);
      if (!row) throw Error("Missing card");
      expect(Buffer.compare(row.save.subarray(0, slotSize), damaged.subarray(0, slotSize))).toBe(0);
      const { quick } = importCard(row.save);
      expect(quick?.gold).toBe(11);
      expect(quick?.bag.ids[0]).toBe(7);
      expect(quick?.bag.counts[0]).toBe(1);
    }
  } finally {
    db.close();
  }
});
