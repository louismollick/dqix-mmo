import type { Database } from "bun:sqlite";
import assert from "node:assert/strict";
import type { RoomMessage, RoomRequest } from "@dqix/wire/room";
import { RoomClient } from "../../../client/src/room.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { type Peer, Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { SLOT } from "../../src/save.ts";
import { buy, card, loan, portable, preview, rules } from "./fixture.ts";

// Compare every stored byte across process death. Canonicalize fresh UUIDs in
// first-use order so another run can reproduce the trace without fixing secrets.
export function digest(db: Database) {
  const keys = new Map<string, string>();
  const data = [
    "SELECT * FROM rooms ORDER BY rowid",
    "SELECT * FROM room_seats ORDER BY hero",
    "SELECT * FROM room_receipts ORDER BY hero,id",
    "SELECT id,save,backup,updated FROM heroes ORDER BY id",
  ].map((sql) =>
    db
      .query(sql)
      .values()
      .map((row) =>
        row.map((v) =>
          v instanceof Uint8Array ? Buffer.from(Bun.zstdCompressSync(v)).toString("base64") : v,
        ),
      ),
  );
  return JSON.stringify(data).replace(/[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}/g, (id) => {
    if (!keys.has(id)) keys.set(id, String(keys.size));
    return keys.get(id) ?? "";
  });
}

export function draws(seed: number) {
  return (n: number) => {
    seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
    return (seed >>> 8) % n;
  };
}

export function simulate(path: string, seed: number, crash = 0, four = false) {
  const db = openDatabase(path);
  const trace: { before: string; after: string }[] = [];
  class Recorder extends Rooms {
    override write<T>(commit: () => T) {
      const before = digest(db);
      const result = super.write(() => {
        const value = commit();
        if (digest(db) !== before && crash === -(trace.length + 1)) process.kill(process.pid, "SIGKILL");
        return value;
      });
      const after = digest(db);
      if (before !== after) {
        trace.push({ before, after });
        if (crash === trace.length) process.kill(process.pid, "SIGKILL");
      }
      return result;
    }
  }

  let tick = 1;
  const timers = new Map<() => void, number>();
  const time = {
    now: () => tick,
    at(due: number, wake: () => void) {
      timers.set(wake, due);
      return () => {
        timers.delete(wake);
      };
    },
  };
  const rooms = new Recorder(db, rules, portable);
  let server = new Sessions(rooms, time);
  const stats = { drops: 0, doubles: 0, packets: 0, reconnects: 0 };
  const random = draws(seed);
  const packets: { delay: number; run: () => void }[] = [];
  function send(run: () => void, drop = false, twice = false) {
    if (drop) {
      stats.drops++;
      return;
    }
    packets.push({ delay: random(10), run });
    if (twice) {
      stats.doubles++;
      packets.push({ delay: random(10), run });
    }
  }
  function drain() {
    for (let i = 0; packets.length && i < 100; i++) {
      stats.packets++;
      packets
        .sort((a, b) => a.delay - b.delay)
        .shift()
        ?.run();
    }
    assert.equal(packets.length, 0);
  }
  function player(hero: string, x: number) {
    const credentials = preview(new Accounts(db), hero, x);

    const received: string[] = [];
    let cursor = 0,
      revision = "",
      closed = false;
    const client = new RoomClient(hero, (m) => {
      if (m.type === "receipt") received.push(m.id);
      if (m.type === "snapshot") {
        assert.equal(m.you, hero);
        if (revision === m.revision) assert.ok(m.cursor >= cursor);
        revision = m.revision;
        cursor = m.cursor;
      }
      if (m.type === "event") {
        assert.equal(m.revision, revision);
        assert.equal(m.cursor, ++cursor);
        if (m.kind === "purchase") assert.equal(m.hero, hero);
      }
    });
    let peer: Peer;
    let dropNext = false,
      dropReplies = 0;
    function connect() {
      closed = false;
      const link: Peer = {
        ...credentials,
        close() {
          closed = true;
        },
        send(text) {
          assert.equal(db.inTransaction, false, "published before commit");
          const m: RoomMessage = JSON.parse(text);
          if (m.type === "receipt") assert.deepEqual(rooms.receipt(hero, m.id), m);
          if (m.type === "event" && m.kind === "purchase") {
            assert.equal(m.hero, hero);
            if (!four && m.cursor === 3) assert.deepEqual(m.result, [{ kind: "refused", reason: "gold" }]);
            else {
              assert.ok(m.result[1]?.kind === "received");
              assert.deepEqual(m.result, [
                { kind: "paid", gold: m.inventory.gold },
                {
                  kind: "received",
                  item: 7,
                  count: four ? 1 : m.cursor <= 2 ? m.inventory.bag.find(([id]) => id === 7)?.[1] : 1,
                  recipient: "bag",
                },
              ]);
            }
          }
          if (m.type === "event" || m.type === "snapshot") {
            const saved = db
              .query<{ cursor: number }, [string]>("SELECT cursor FROM rooms WHERE revision=?")
              .get(m.revision);
            assert.ok(saved && saved.cursor >= m.cursor);
          }
          const drop = m.type === "receipt" && dropReplies > 0;
          if (drop) dropReplies--;
          send(() => receive(text), drop, m.type === "event" && random(2) === 0);
        },
      };
      peer = link;
      const receive = client.attach({
        send(text) {
          send(() => server.receive(link, text), dropNext, true);
          dropNext = false;
        },
        close() {
          closed = true;
        },
      });
      server.connect(link);
    }
    function reconnect() {
      stats.reconnects++;
      server.disconnect(peer);
      connect();
      drain();
    }
    function act(request: RoomRequest, lose = false) {
      const previous = received.length;
      dropNext = lose;
      dropReplies = lose ? 2 : 0;
      client.act(request);
      drain();
      if (lose) {
        assert.ok(client.pending);
        client.retry();
        drain();
        assert.ok(client.pending);
      }
      if (closed || client.pending) reconnect();
      assert.equal(client.pending, undefined);
      assert.deepEqual(received.slice(previous), [request.id]);
    }
    function check(count: number, position: number, number: number, heroes: string[], loanLast = false) {
      const view = client.view;
      assert.ok(view && !closed);
      assert.equal(view.cursor, number);
      assert.equal(view.revision, revision);
      assert.deepEqual(
        view.seats.map((s) => s.hero),
        heroes,
      );
      assert.equal(view.seats.find((s) => s.hero === hero)?.x, position);
      const visiting = heroes.length > 1 && heroes[0] !== hero;
      assert.deepEqual(view.inventory, {
        gold: 100 + x - 3 * count,
        bag: [
          ...(visiting && !loanLast ? [[loan, 1]] : []),
          ...(count ? [[7, count]] : []),
          ...(visiting && loanLast ? [[loan, 1]] : []),
        ],
        held: [Array(8).fill(-1)],
      });
      const row = db
        .query<{ slot: Uint8Array; save: Uint8Array; cursor: number; place: string; room: string }, [string]>(
          "SELECT slot,save,cursor,place,room FROM room_seats JOIN heroes ON hero=id JOIN rooms ON room=revision WHERE hero=?",
        )
        .get(hero);
      assert.ok(row);
      assert.equal(row.cursor, number);
      assert.equal(row.room, revision);
      assert.equal(JSON.parse(row.place).x, position);
      const expected = card(x, count);
      assert.equal(Buffer.compare(row.slot, card(x, count, true, visiting, loanLast).subarray(SLOT)), 0);
      assert.equal(Buffer.compare(row.save, expected), 0);
    }
    connect();
    drain();
    return {
      hero,
      act,
      reconnect,
      check,
      get peer() {
        return peer;
      },
      get revision() {
        return revision;
      },
    };
  }
  try {
    if (four) {
      const team = Array.from({ length: 4 }, (_, i) =>
        Object.assign(player(`hero${i}`, 10 + i), { bought: 0, loanLast: false }),
      );
      const host = team[0];
      assert.ok(host);
      const members = [host.hero];
      const enter = (p: (typeof team)[number]) => {
        server.join(host.hero, p.hero);
        drain();
        p.loanLast = p.bought > 0;
        members.push(p.hero);
      };
      for (const p of team.slice(1)) enter(p);
      let cursor = 0;
      function check() {
        for (const p of team) p.check(p.bought, 10, cursor, members, p.loanLast);
      }
      for (let turn = 0; turn < 12; turn++) {
        const p = team[random(4)];
        assert.ok(p);
        if (turn === 3 || random(5) === 0) {
          server.stop();
          server = new Sessions(rooms, time);
          for (const seat of team) seat.reconnect();
        }
        if (turn === 6 || random(6) === 0) {
          const leaving = team[1 + random(3)];
          assert.ok(leaving);
          server.leave(leaving.hero);
          drain();
          members.splice(members.indexOf(leaving.hero), 1);
          leaving.check(leaving.bought, 10 + team.indexOf(leaving), 0, [leaving.hero]);
          enter(leaving);
          cursor = 0;
        }
        // Every player may use the same id. Replays can straddle room changes.
        const id = `choice${turn}`;
        if (turn === 4 || random(4) === 0) {
          const revision = host.revision;
          server.decide(
            revision,
            team.map((s) => ({ hero: s.hero, request: buy(revision, id) })),
          );
          drain();
          for (const seat of team) {
            seat.bought++;
            seat.reconnect();
          }
          cursor += team.length;
        } else {
          p.act(buy(p.revision, id), turn === 0 || random(2) === 0);
          p.bought++;
          cursor++;
          if (random(2) === 0) p.reconnect();
        }
        check();
      }
      server.leave(host.hero);
      drain();
      for (const [i, p] of team.entries()) {
        p.reconnect();
        p.check(p.bought, 10 + i, 0, [p.hero]);
      }
      return { trace, stats };
    }
    const host = player("host", 10),
      guest = player("guest", 20);
    const both = ["host", "guest"];
    host.check(0, 10, 0, ["host"]);
    guest.check(0, 20, 0, ["guest"]);
    server.join(host.hero, guest.hero);
    drain();
    const visit = host.revision;
    host.check(0, 10, 0, both);
    guest.check(0, 10, 0, both);
    const old = guest.peer;
    guest.reconnect();
    server.receive(old, JSON.stringify(buy(visit, "late")));
    assert.equal(rooms.receipt(guest.hero, "late"), undefined);
    const n = 1 + random(4);
    host.act(buy(visit, "repeat", n), true);
    host.check(n, 10, 1, both);
    guest.check(0, 10, 1, both);
    guest.act(buy(visit, "repeat", 2));
    guest.check(2, 10, 2, both);
    host.check(n, 10, 2, both);
    const receipt = rooms.receipt(host.hero, "repeat");
    assert.deepEqual(receipt, { type: "receipt", id: "repeat", revision: visit, cursor: 1 });
    guest.act(buy(visit, "expensive", 55));
    assert.equal(rooms.receipt(guest.hero, "expensive")?.reason, "gold");
    guest.check(2, 10, 3, both);
    host.check(n, 10, 3, both);
    guest.act({ type: "walk", revision: visit, id: "walk", direction: 0, steps: 2 });
    guest.check(2, 10, 4, both);
    for (let i = 1; i <= 2; i++) {
      const deadline = tick + 33;
      tick += 14;
      server.stop();
      server = new Sessions(rooms, time);
      if (i === 1) {
        host.reconnect();
        guest.reconnect();
      }
      assert.deepEqual([...timers.values()], [deadline]);
      tick = deadline;
      for (const [wake, due] of timers)
        if (due <= tick) {
          timers.delete(wake);
          wake();
        }
      drain();
      if (i === 2) {
        host.reconnect();
        guest.reconnect();
      }
      guest.check(2, 10 - i, 4 + i, both);
      host.check(n, 10, 4 + i, both);
    }
    assert.equal(timers.size, 0);
    // One choice from each Hero in a single transaction, with both exports.
    server.decide(
      visit,
      both.map((hero) => ({ hero, request: buy(visit, "joint") })),
    );
    drain();
    host.reconnect();
    guest.reconnect();
    host.check(n + 1, 10, 8, both);
    guest.check(3, 8, 8, both);
    server.leave(guest.hero);
    drain();
    host.check(n + 1, 10, 0, ["host"]);
    guest.check(3, 20, 0, ["guest"]);
    server.receive(guest.peer, JSON.stringify(buy(visit, "late")));
    drain();
    assert.equal(rooms.receipt(guest.hero, "late")?.reason, "stale");
    host.act(buy(host.revision, "repeat", 5));
    assert.deepEqual(rooms.receipt(host.hero, "repeat"), receipt);
    host.check(n + 1, 10, 0, ["host"]);
    guest.check(3, 20, 0, ["guest"]);
    server.join(host.hero, guest.hero);
    drain();
    const incompatible = host.revision;
    server.stop();
    db.exec("UPDATE rooms SET version=99");
    server = new Sessions(rooms, time);
    guest.reconnect();
    host.reconnect();
    assert.notEqual(host.revision, incompatible);
    assert.notEqual(guest.revision, incompatible);
    host.check(n + 1, 10, 0, ["host"]);
    guest.check(3, 20, 0, ["guest"]);
    assert.deepEqual(rooms.receipt(host.hero, "repeat"), receipt);
    assert.equal(db.query<{ n: number }, []>("SELECT count(*) n FROM room_receipts").get()?.n, 7);
    return { trace, stats };
  } finally {
    server.stop();
    db.close();
  }
}

if (import.meta.main) {
  const [, , path, seed, crash, size] = process.argv;
  if (!path) throw Error("Missing database path");
  const { trace, stats } = simulate(path, Number(seed), Number(crash), size === "4");
  console.log({ commits: trace.length, stats });
}
