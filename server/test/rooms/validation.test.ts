import { expect, test } from "bun:test";
import type { RoomMessage } from "@dqix/wire/room";
import type { SocialAction } from "@dqix/wire/social";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { start } from "../../src/next";
import { Rooms } from "../../src/next/store.ts";
import { buy, loan, portable, preview, rules, signIn } from "./fixture.ts";
import { digest } from "./simulate.ts";

async function visit(messagesPerSecond?: number) {
  const db = openDatabase(":memory:");
  const accounts = new Accounts(db);
  const rooms = new Rooms(db, rules, portable);
  const host = preview(accounts, crypto.randomUUID(), 1);
  const guest = preview(accounts, crypto.randomUUID(), 2);
  const old = rooms.open(guest.hero);
  if (!old || !rooms.open(host.hero)) throw Error("Missing room");
  const { revision } = rooms.join(host.hero, guest.hero);
  const server = start(rooms, 0, messagesPerSecond);
  const sockets: WebSocket[] = [];
  const timer = setTimeout(() => {
    for (const socket of sockets) socket.close();
  }, 3000);
  async function connect(account: typeof host) {
    const socket = await signIn(server.url.origin, account);
    sockets.push(socket);
    const reader = new ReadableStream<RoomMessage | number>({
      start(controller) {
        socket.onmessage = ({ data }) => controller.enqueue(JSON.parse(data));
        socket.onclose = ({ code }) => {
          controller.enqueue(code);
          controller.close();
        };
      },
    }).getReader();
    async function next() {
      const { done, value } = await reader.read();
      if (done) throw Error("Connection closed");
      return value;
    }
    const view = await next();
    if (typeof view === "number" || view.type !== "snapshot") throw Error("Missing snapshot");
    expect(view.you).toBe(account.hero);
    expect(view.revision).toBe(revision);
    return { socket, next, view };
  }
  async function close() {
    clearTimeout(timer);
    for (const socket of sockets) socket.close();
    await server.stop();
    db.close();
  }
  try {
    const a = await connect(host),
      b = await connect(guest);
    async function stillPlaying() {
      a.socket.send(JSON.stringify(buy(revision, "host")));
      expect(await a.next()).toMatchObject({
        type: "event",
        kind: "purchase",
        hero: host.hero,
        inventory: { gold: 98, bag: [[7, 1]] },
      });
      expect(await a.next()).toMatchObject({ type: "receipt", id: "host", revision });
    }
    return { db, a, b, revision, previous: old.revision, stillPlaying, [Symbol.asyncDispose]: close };
  } catch (error) {
    await close();
    throw error;
  }
}

test("orders have no Hero field and a rejected order leaves both accounts unchanged", async () => {
  await using room = await visit();
  const { a, b, revision, db } = room;
  const before = digest(db);
  const extended = { ...buy(revision, "extra"), hero: a.view.you };
  b.socket.send(JSON.stringify(extended));
  expect(await b.next()).toBe(1008);
  expect(digest(db)).toBe(before);
  await room.stillPlaying();
});

test("a Visit shows public seats and the owner's inventory only, and ignores profile requests before going online", async () => {
  await using room = await visit();
  const { a, b, revision, db } = room;
  // The guest came from map 2. Neither the home location nor the guest's
  // portable card or Visit inventory is part of the host's snapshot.
  expect(a.view).toEqual({
    type: "snapshot",
    revision,
    cursor: 0,
    you: a.view.you,
    inventory: { gold: 101, bag: [], held: [Array(8).fill(-1)] },
    seats: [
      { hero: a.view.you, map: 1, x: 1 },
      { hero: b.view.you, map: 1, x: 1 },
    ],
  });
  expect(b.view).toEqual({
    ...a.view,
    you: b.view.you,
    inventory: { gold: 102, bag: [[loan, 1]], held: [Array(8).fill(-1)] },
  });
  // Retrying a stored order establishes that the preceding inspection was
  // processed without returning a card, a notice or a new receipt.
  const order = JSON.stringify(buy(room.previous, "barrier"));
  b.socket.send(order);
  const stale = await b.next();
  expect(stale).toEqual({ type: "receipt", id: "barrier", revision, cursor: 0, reason: "stale" });
  const before = digest(db);
  const inspect = { type: "inspect", id: a.view.you } satisfies SocialAction;
  b.socket.send(JSON.stringify(inspect));
  b.socket.send(order);
  expect(await b.next()).toEqual(stale);
  expect(digest(db)).toBe(before);
  await room.stillPlaying();
});

test("a retried order and a delayed solo order cannot charge the guest again", async () => {
  await using room = await visit();
  const { a, b, revision, previous, db } = room;
  const order = JSON.stringify(buy(revision, "first"));
  b.socket.send(order);
  expect(await b.next()).toMatchObject({ type: "event", kind: "purchase", inventory: { gold: 99 } });
  const receipt = await b.next();
  expect(receipt).toEqual({ type: "receipt", id: "first", revision, cursor: 1 });
  expect(await a.next()).toEqual({ type: "event", kind: "private", hero: b.view.you, revision, cursor: 1 });
  const after = digest(db);
  b.socket.send(order);
  expect(await b.next()).toEqual(receipt);
  expect(digest(db)).toBe(after);
  b.socket.send(JSON.stringify(buy(previous, "late")));
  expect(await b.next()).toEqual({ type: "receipt", id: "late", revision, cursor: 1, reason: "stale" });
  b.socket.send(JSON.stringify(buy(revision, "second")));
  expect(await b.next()).toMatchObject({
    type: "event",
    kind: "purchase",
    cursor: 2,
    inventory: { gold: 96 },
  });
  expect(await b.next()).toMatchObject({ type: "receipt", id: "second", cursor: 2 });
  expect(await a.next()).toMatchObject({ kind: "private", cursor: 2 });
  await room.stillPlaying();
});

for (const [label, input] of [
  ["empty", ""],
  ["unfinished JSON", "{"],
  ["wrong type", JSON.stringify({ type: 1 })],
  ["binary", new TextEncoder().encode(JSON.stringify({ type: "online" }))],
  ["unknown field", JSON.stringify({ type: "online", extra: true })],
  ["unknown target field", JSON.stringify({ type: "chat", text: "hello", to: { name: "A", extra: true } })],
  ["over limit", JSON.stringify({ type: "online" }).padEnd(1025)],
] as const) {
  test(`only the connection with an invalid message closes (${label})`, async () => {
    await using room = await visit();
    const before = digest(room.db);
    room.b.socket.send(input);
    const result = await room.b.next();
    if (typeof result !== "number") throw Error(`Expected close, got ${result.type}`);
    if (label === "over limit") expect([1006, 1009]).toContain(result);
    else expect(result).toBe(1008);
    expect(digest(room.db)).toBe(before);
    await room.stillPlaying();
  });
}

test("the message allowance is per connection", async () => {
  // A one-message budget exercises the boundary with two ordinary inputs.
  await using room = await visit(1);
  const { b, revision } = room;
  const before = digest(room.db);
  b.socket.send(JSON.stringify({ type: "online" }));
  b.socket.send(JSON.stringify(buy(revision, "over")));
  expect(await b.next()).toMatchObject({ type: "roster" });
  expect(await b.next()).toBe(1008);
  expect(digest(room.db)).toBe(before);
  await room.stillPlaying();
});
