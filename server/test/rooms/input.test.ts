import { expect, test } from "bun:test";
import type { RoomInput, RoomMessage } from "@dqix/wire/room";
import { RoomClient } from "../../../client/src/room.ts";
import { buy } from "./fixture.ts";

test("held keys repeat once per step, stop at page changes and stay released through a reconnect", () => {
  const sent: RoomInput[] = [];
  const client = new RoomClient("me", () => {});
  let closed = 0;
  function connect() {
    const read = client.attach({
      send: (text) => sent.push(JSON.parse(text)),
      close: () => {
        closed++;
      },
    });
    return (m: RoomMessage) => read(JSON.stringify(m));
  }
  let receive = connect();
  const revision = crypto.randomUUID();
  const snapshot = {
    type: "snapshot",
    revision,
    cursor: 0,
    you: "me",
    inventory: { gold: 9, bag: [], held: [] },
    seats: [
      { hero: "me", map: 1, x: 4 },
      { hero: "other", map: 1, x: 7 },
    ],
  } satisfies RoomMessage;
  receive(snapshot);
  client.hold(1);
  client.hold(1);
  const step = sent[0];
  if (step?.type !== "walk") throw Error("Expected walk");
  expect(step.direction).toBe(1);
  expect(step.steps).toBe(1);
  receive({ type: "event", kind: "walking", revision, cursor: 1, hero: "me" });
  receive({ type: "receipt", revision, cursor: 1, id: step.id });
  receive({ type: "event", kind: "moved", revision, cursor: 2, hero: "other", x: 6 });
  expect(sent.length).toBe(1);
  client.hold(-1);
  client.release(1);
  const moved = { type: "event", kind: "moved", revision, cursor: 3, hero: "me", x: 5 } satisfies RoomMessage;
  receive(moved);
  receive(moved);
  expect(sent.length).toBe(2);
  expect(sent[1]).toMatchObject({ type: "walk", direction: -1 });
  client.changePage();
  client.hold(-1);
  receive({ ...moved, cursor: 4, x: 4 });
  expect(sent.length).toBe(2);
  client.release(-1);
  client.hold(-1);
  expect(sent.length).toBe(3);
  const old = receive;
  client.drop();
  old({ ...moved, cursor: 5 });
  receive = connect();
  receive({ ...snapshot, cursor: 4 });
  client.hold(-1);
  expect(sent.length).toBe(3);
  client.release(-1);
  const purchase = buy(revision, "paid");
  client.act(purchase);
  receive({ ...moved, cursor: 6 });
  expect(closed).toBe(1);
  receive = connect();
  receive({ ...snapshot, cursor: 5 });
  expect(sent.slice(3)).toEqual([purchase, purchase]);
  receive({ type: "receipt", revision, id: "paid", cursor: 5 });
  client.hold(1);
  client.release(1);
  const last = sent.at(-1);
  if (last?.type !== "walk") throw Error("No resumed input");
  receive({ type: "receipt", revision, cursor: 5, id: last.id });
  receive({ ...moved, cursor: 6 });
  expect(sent.length).toBe(6);
  expect(client.pending).toBeUndefined();
});
