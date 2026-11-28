import { mkdirSync } from "node:fs";
import { parseServerMessage, type ServerMessage } from "@dqix-mmo/protocol";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";

// Runs the real Worker and Durable Object locally (no Clerk key: anonymous).
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;

beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true }); // wrangler.jsonc serves the site from there
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    dev: { server: { port: 0 }, inspector: false },
  });
  base = (await worker.url).toString().replace(/^http/, "ws");
}, 60_000);
afterAll(() => worker?.dispose());

/** A test client that queues what the room sends it. */
async function join(map: number) {
  const ws = new WebSocket(new URL(`api/maps/${map}/ws`, base).href);
  const inbox: ServerMessage[] = [];
  const waiters: Array<() => void> = [];
  ws.onmessage = (e) => {
    const m = parseServerMessage(e.data);
    if (m) inbox.push(m);
    for (const w of waiters.splice(0)) w();
  };
  await new Promise((r) => (ws.onopen = r));
  const next = async <T extends ServerMessage["t"]>(t: T): Promise<Extract<ServerMessage, { t: T }>> => {
    for (;;) {
      const i = inbox.findIndex((m) => m.t === t);
      if (i >= 0) return inbox.splice(i, 1)[0] as Extract<ServerMessage, { t: T }>;
      await new Promise<void>((r) => waiters.push(r));
    }
  };
  return { ws, next, send: (m: object) => ws.send(JSON.stringify(m)) };
}

test("players on a Map see each other move, look, chat and share cards", async () => {
  const a = await join(1234);
  const wa = await a.next("welcome");
  expect(wa.players).toEqual([]);

  const b = await join(1234);
  const wb = await b.next("welcome");
  expect(wb.players.map((p) => p.id)).toEqual([wa.you]);
  expect((await a.next("join")).player.id).toBe(wb.you);

  const look = { name: "Bobbo", vocation: 3, level: 12, appearance: new Array(28).fill(7) };
  b.send({ t: "look", l: look });
  expect((await a.next("look")).l).toEqual(look);

  const s = { x: 100, y: 0, z: -50, facing: 0x4000, pkg: 0, anim: 1, step: 3180 };
  b.send({ t: "state", s });
  expect((await a.next("state")).s).toEqual(s);

  const card = btoa(String.fromCharCode(...new Uint8Array(232).fill(7)));
  b.send({ t: "card", card });
  expect((await a.next("card")).card).toBe(card);

  a.send({ t: "chat", text: "  hi  " });
  const chatB = await b.next("chat");
  expect(chatB.text).toBe("hi");
  expect((await a.next("chat")).id).toBe(wa.you);

  // A third player gets everyone's latest look, position and card at once.
  const c = await join(1234);
  const wc = await c.next("welcome");
  expect(wc.players.find((p) => p.id === wb.you)).toMatchObject({ look, state: s, card });

  b.ws.close();
  expect((await a.next("leave")).id).toBe(wb.you);
  for (const x of [a, c]) x.ws.close();
});

test("a different Map is a different room, and junk is refused", async () => {
  const a = await join(1);
  await a.next("welcome");
  const b = await join(2);
  expect((await b.next("welcome")).players).toEqual([]);
  b.send({ t: "chat", text: "x".repeat(500) });
  expect((await b.next("error")).message).toBe("bad message");
  for (const x of [a, b]) x.ws.close();
});
