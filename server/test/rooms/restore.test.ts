import { expect, test } from "bun:test";
import type { RoomRequest } from "@dqix/wire/room";
import { slotSize } from "@dqix/world/hero";
import { alone, type Choice, join, leave, step } from "@dqix/world/room";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Rooms } from "../../src/next/store.ts";
import { buy, card, portable, preview, rules } from "./fixture.ts";

// Keep one room entirely in memory. The other reads each seat through the
// server's actual JSON place record, sealed slot and receipt journal.
for (const count of process.env.DQIX_DEEP === "1" ? [1, 2, 3, 4] : [1, 4])
  test(`room restore at every decision, movement deadline and return for ${count} player(s)`, () => {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const players = Array.from({ length: count }, (_, i) => String(i + 1));
      const host = "1";
      const open = () => new Rooms(db, rules, portable);
      function start(hero: string) {
        const x = Number(hero) * 11;
        preview(accounts, hero, x);
        const live = alone(hero, card(x).subarray(slotSize));
        expect(open().open(hero)?.seats).toEqual(live.seats);
        return live;
      }
      let live = start(host);
      for (const guest of players.slice(1)) {
        live = join(live, start(guest), true, rules.items);
        expect(open().join(host, guest).seats).toEqual(live.seats);
      }
      const initial = open().open(host);
      if (!initial) throw Error("Missing host");
      const { revision } = initial;
      let cursor = 0;
      function commit(tick: number, request?: (hero: string) => RoomRequest) {
        const decisions = request ? players.map((hero) => ({ hero, request: request(hero) })) : [];
        const actions: Choice[] = decisions.map(({ hero, request: r }) =>
          r.type === "field"
            ? { kind: "field", hero, action: r.action }
            : r.type === "walk"
              ? { kind: "walk", hero, direction: r.direction, steps: r.steps }
              : r.type === "dismissGuest"
                ? { kind: "dismissGuest", hero, number: r.number, equipment: rules.equipment }
                : r.type === "menu"
                  ? r.action.kind === "buy" && !r.action.equip.length
                    ? { kind: "buy", hero, shop: rules.shop, order: r.action }
                    : { kind: "menu", hero, action: r.action }
                  : { kind: "fight", hero, request: r },
        );
        const direct = step(live, actions, tick, rules.field);
        live = direct.room;
        cursor += direct.events.length;
        const saved = open().commit(revision, JSON.parse(JSON.stringify(decisions)), tick);
        if (!saved) throw Error("Lost room");
        expect(saved.events).toEqual(direct.events);
        expect(saved.room).toEqual({ ...live, revision, cursor });
        for (const hero of players) expect(open().open(hero)).toEqual(saved.room);
        if (decisions.length) {
          const replay = open().commit(revision, decisions, tick);
          expect(replay?.events).toEqual([]);
          expect(replay?.room).toEqual(saved.room);
          expect(replay?.replies).toEqual(saved.replies);
          for (const { hero, request } of decisions)
            expect(open().receipt(hero, request.id)).toEqual(saved.replies.get(hero));
        }
      }
      commit(17, (hero) => ({
        type: "walk",
        id: "move",
        revision,
        direction: Number(hero) % 2 ? 1 : 0,
        steps: 6 + Number(hero),
      }));
      commit(116);
      commit(117, (hero) => buy(revision, "paid", Number(hero)));
      commit(150, () => buy(revision, "refused", 99));
      commit(200, (hero) => ({
        type: "walk",
        id: "reverse",
        revision,
        direction: Number(hero) % 2 ? 0 : 1,
        steps: Number(hero) + 1,
      }));
      for (let i = 0; i < 5; i++) commit(217 + i * 100);
      for (const guest of players.slice(1).reverse()) {
        const [remaining, home] = leave(live, guest, rules.items);
        const [saved, returned] = open().leave(guest);
        expect(saved?.seats).toEqual(remaining.seats);
        expect(returned?.seats).toEqual(home.seats);
        expect(open().open(guest)).toEqual(returned);
        expect(open().receipt(guest, "paid")?.revision).toBe(revision);
        live = remaining;
      }
      expect(open().open(host)?.seats).toEqual(live.seats);
    } finally {
      db.close();
    }
  });
