import { expect, test } from "bun:test";
import { mkdtempSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import type { RoomMessage } from "@dqix/wire/room";
import { RoomClient } from "../../client/src/room.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { start } from "../src/next";
import { type Peer, Sessions } from "../src/next/session.ts";
import { Rooms } from "../src/next/store.ts";
import { buy, card, portable, preview, rules } from "./rooms/fixture.ts";
import { digest, simulate } from "./rooms/simulate.ts";

for (const size of [2, 4]) {
  test(`the network trace with ${size} seats is repeatable`, () => {
    for (const seed of [513, 7, 31, 42, 903]) {
      const run = simulate(":memory:", seed, 0, size === 4);
      expect(run.stats.drops).toBeGreaterThan(0);
      expect(run.stats.doubles).toBeGreaterThan(0);
      expect(simulate(":memory:", seed, 0, size === 4)).toEqual(run);
    }
  });

  test(`kill the process immediately before and after each commit with ${size} seats`, () => {
    const dir = mkdtempSync(join(tmpdir(), "room-crash-"));
    try {
      const seed = 513;
      const { trace } = simulate(":memory:", seed, 0, size === 4);
      expect(trace.length).toBe(size === 4 ? 26 : 15);
      for (const [i, change] of trace.entries())
        for (const side of [-1, 1]) {
          const index = (i + 1) * side,
            path = join(dir, `${index}.sqlite`);
          const result = Bun.spawnSync(
            [
              process.execPath,
              join(import.meta.dir, "rooms/simulate.ts"),
              path,
              String(seed),
              String(index),
              String(size),
            ],
            { timeout: 10000 },
          );
          expect(result.signalCode, result.stderr.toString()).toBe("SIGKILL");
          const db = openDatabase(path);
          try {
            expect(digest(db), `crash ${index}`).toBe(side < 0 ? change.before : change.after);
          } finally {
            db.close();
          }
        }
    } finally {
      rmSync(dir, { recursive: true, force: true });
    }
  }, 60000);
}

test("a failure in the last export rolls back both Heroes, their receipts and the cursor", () => {
  const db = openDatabase(":memory:");
  try {
    const rooms = new Rooms(db, rules, portable);
    const heroes = ["a", "b"];
    for (const hero of heroes) {
      preview(new Accounts(db), hero, 1);
      rooms.open(hero);
    }
    const { revision } = rooms.join("a", "b");
    db.exec(
      "CREATE TRIGGER broken BEFORE UPDATE OF save ON heroes WHEN OLD.id='b' BEGIN SELECT RAISE(ABORT,'broken'); END",
    );
    const before = digest(db);
    const actions = heroes.map((hero) => ({ hero, request: buy(revision, "same") }));
    expect(() => rooms.commit(revision, actions, 1)).toThrow("broken");
    expect(digest(db)).toEqual(before);
    db.exec("DROP TRIGGER broken");
    expect(rooms.commit(revision, actions, 2)?.room.cursor).toBe(2);
    expect(rooms.commit(revision, actions, 3)?.events).toEqual([]);
  } finally {
    db.close();
  }
});

test("a damaged Visit falls back together to a church log and a quick save, leaving other rooms alone", () => {
  const db = openDatabase(":memory:");
  try {
    const rooms = new Rooms(db, rules, portable);
    for (const hero of ["a", "b", "c"]) {
      preview(new Accounts(db), hero, 1, hero !== "a");
      rooms.open(hero);
    }
    const other = rooms.open("c");
    const { revision } = rooms.join("a", "b");
    rooms.commit(revision, [{ hero: "b", request: buy(revision, "paid") }], 1);
    db.exec("UPDATE room_seats SET place='?' WHERE hero='b'");
    expect(rooms.open("a")?.seats.map((s) => s.map)).toEqual([3]);
    expect(rooms.open("b")?.seats.map((s) => s.map)).toEqual([1]);
    expect(rooms.open("c")).toEqual(other);
    expect(rooms.commit(revision, [], 3)).toBeUndefined();
    expect(rooms.receipt("b", "paid")?.revision).toEqual(revision);
    db.query("UPDATE heroes SET backup=save,save=? WHERE id='b'").run(new Uint8Array(20));
    db.exec("UPDATE room_seats SET slot=X'00' WHERE hero='b'");
    const restored = rooms.open("b");
    if (!restored) throw Error("No backup");
    expect(restored.seats[0]?.map).toBe(1);
    rooms.commit(restored.revision, [{ hero: "b", request: buy(restored.revision, "new") }], 2);
    expect(
      db.query<{ backup: Uint8Array }, []>("SELECT backup FROM heroes WHERE id='b'").get()?.backup,
    ).toEqual(Buffer.from(card(1, 1)));
  } finally {
    db.close();
  }
});

test("only signed-in owners can act, validation rejects extra fields and chat respects mutes", () => {
  const db = openDatabase(":memory:");
  const sessions = new Sessions(new Rooms(db, rules));
  try {
    const accounts = new Accounts(db);
    const log: (RoomMessage | number)[] = [];
    const make = (hero: string): Peer => ({
      ...preview(accounts, hero, 3),
      send(text) {
        log.push(JSON.parse(text));
      },
      close(code) {
        log.push(code);
      },
    });
    const a = make("a"),
      b = make("b");
    sessions.connect({ ...a, hero: "b" });
    expect(log).toEqual([4001]);
    sessions.connect(a);
    sessions.connect(b);
    sessions.join("a", "b");
    const snapshot = log.at(-1);
    if (!snapshot || typeof snapshot === "number" || snapshot.type !== "snapshot") throw Error("No snapshot");
    const revision = snapshot.revision;
    log.length = 0;
    for (const bad of [
      { ...buy(revision, "bad"), hero: "b" },
      { type: "walk", revision, id: "bad", direction: 1, steps: 0 },
      { type: "walk", revision, id: "bad", direction: 1, steps: 3.1 },
      { type: "walk", revision, id: "bad", direction: 1, steps: 2, hero: "a" },
    ])
      sessions.receive(a, JSON.stringify(bad));
    expect(log).toEqual([1008, 1008, 1008, 1008]);
    log.length = 0;
    sessions.receive(a, JSON.stringify({ type: "online" }));
    sessions.receive(b, JSON.stringify({ type: "online" }));
    const roster = log.at(-1);
    if (!roster || typeof roster === "number" || roster.type !== "roster") throw Error("No roster");
    log.length = 0;
    const chat = (text: string) =>
      sessions.receive(a, JSON.stringify({ type: "chat", room: roster.room, text }));
    chat("hello");
    chat("https://example.com");
    expect(log.length).toBe(3);
    expect(log.at(-1)).toMatchObject({ type: "notice" });
    db.exec(
      "INSERT INTO protections SELECT b.account,a.account,'a','mute','A' FROM heroes a, heroes b WHERE a.id='a' AND b.id='b'",
    );
    chat("hi");
    expect(log.length).toBe(4);
    accounts.signOut(a.token);
    sessions.receive(a, JSON.stringify(buy(revision, "no")));
    expect(log.at(-1)).toBe(4001);
    expect(sessions.rooms.receipt("a", "no")).toBeUndefined();
  } finally {
    sessions.stop();
    db.close();
  }
});

test("the loopback entry and browser client exchange a snapshot, purchase, receipt and timed step", async () => {
  const db = openDatabase(":memory:");
  const { code, hero } = preview(new Accounts(db), "solo", 1);
  const server = start(new Rooms(db, rules));
  let ws: WebSocket | undefined;
  try {
    const origin = server.url.origin;
    const response = await fetch(new URL("/api/session", origin), {
      method: "POST",
      headers: { origin },
      body: code,
    });
    expect(response.status).toBe(204);
    const cookie = response.headers.get("set-cookie")?.split(";")[0] ?? "";
    ws = new WebSocket(`${origin.replace("http", "ws")}/game?hero=${hero}`, { headers: { origin, cookie } });
    const seen: string[] = [];
    await new Promise<void>((resolve, reject) => {
      if (!ws) throw Error("No socket");
      const client = new RoomClient(hero, (m) => {
        seen.push(m.type === "event" ? m.kind : m.type);
        if (m.type === "snapshot") client.act(buy(m.revision, "order"));
        if (m.type === "receipt" && m.id === "order")
          client.act({ type: "walk", revision: m.revision, id: "step", steps: 1, direction: 1 });
        if (m.type === "event" && m.kind === "moved") resolve();
      });
      ws.onclose = (e) => reject(Error(`Closed: ${e.code}`));
      client.connect(ws);
    });
    expect(seen).toEqual(["snapshot", "purchase", "receipt", "walking", "receipt", "moved"]);
  } finally {
    ws?.close();
    await server.stop();
    db.close();
  }
}, 10000);

test("a full Visit keeps the right homes, receipts and deadlines through a middle departure", () => {
  const db = openDatabase(":memory:");
  try {
    const rooms = new Rooms(db, rules, portable);
    const group = ["a", "b", "c", "d"];
    for (const [i, hero] of [...group, "extra"].entries()) {
      preview(new Accounts(db), hero, i + 1);
      rooms.open(hero);
    }
    for (const guest of group.slice(1)) rooms.join("a", guest);
    const visit = rooms.open("a");
    if (!visit) throw Error("No Visit");
    const { revision } = visit;
    expect(() => rooms.join("a", "extra")).toThrow();
    expect(() => rooms.leave("extra")).toThrow();
    const orders = group.map((hero, i) => ({ hero, request: buy(revision, "shared", i + 1) }));
    expect(rooms.commit(revision, orders, 1)?.room.cursor).toBe(4);
    rooms.commit(
      revision,
      [{ hero: "d", request: { type: "walk", revision, id: "walk", steps: 1, direction: 1 } }],
      2,
    );
    const [remaining] = rooms.leave("c");
    if (!remaining) throw Error("Lost Visit");
    expect(rooms.waiting()).toEqual([{ revision: remaining.revision, due: 102 }]);
    expect(rooms.commit(revision, [], 102)).toBeUndefined();
    expect(rooms.commit(remaining.revision, [], 101)?.events).toEqual([]);
    expect(rooms.commit(remaining.revision, [], 102)?.events).toEqual([{ kind: "moved", hero: "d", x: 2 }]);
    expect(rooms.waiting()).toEqual([]);
    expect(rooms.open("c")?.seats.map((s) => s.x)).toEqual([3]);
    expect(rooms.open("d")?.seats.map((s) => s.hero)).toEqual(["a", "b", "d"]);
    for (const [i, hero] of group.entries()) {
      const row = db.query<{ save: Uint8Array }, [string]>("SELECT save FROM heroes WHERE id=?").get(hero);
      expect(row?.save).toEqual(Buffer.from(card(i + 1, i + 1)));
      expect(rooms.receipt(hero, "shared")?.cursor).toEqual(i + 1);
    }
  } finally {
    db.close();
  }
});
