import { mkdirSync } from "node:fs";
import { parseVisitServerMessage, type VisitServerMessage } from "@dqix-mmo/protocol/visit";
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

/** A test client that queues what the room sends it, and how it was closed. */
async function connect(code: string) {
  const ws = new WebSocket(new URL(`api/visits/${code}/ws`, base).href);
  const inbox: VisitServerMessage[] = [];
  const waiters: Array<() => void> = [];
  let closed: string | null = null;
  const wake = () => {
    for (const w of waiters.splice(0)) w();
  };
  ws.onmessage = (e) => {
    const m = parseVisitServerMessage(e.data);
    if (m) inbox.push(m);
    wake();
  };
  ws.onclose = (e) => {
    closed = e.reason;
    wake();
  };
  await new Promise((r) => (ws.onopen = r));
  const next = async <T extends VisitServerMessage["t"]>(
    t: T,
  ): Promise<Extract<VisitServerMessage, { t: T }>> => {
    for (;;) {
      const i = inbox.findIndex((m) => m.t === t);
      if (i >= 0) return inbox.splice(i, 1)[0] as Extract<VisitServerMessage, { t: T }>;
      await new Promise<void>((r) => waiters.push(r));
    }
  };
  const closing = async () => {
    while (closed === null) await new Promise<void>((r) => waiters.push(r));
    return closed;
  };
  return { ws, next, closing, send: (m: object) => ws.send(JSON.stringify(m)) };
}

const save = (fill: number) => btoa(String.fromCharCode(...new Uint8Array(64).fill(fill)));
const START = { t: "start", delay: 4, rtc: 1760000000, utcOffset: 3600, wideSide: 43 };

/** A Host and a guest in a started Visit. */
async function started(code: string) {
  const host = await connect(code);
  host.send({ t: "join", name: "Adenine", host: true, save: save(1) });
  await host.next("lobby");
  const guest = await connect(code);
  guest.send({ t: "join", name: "Bdenine", host: false, save: save(2) });
  guest.send({ t: "rtt", ms: 40 });
  for (;;) if ((await host.next("lobby")).players.some((p) => p.rtt === 40)) break;
  host.send(START);
  return { host, guest, hs: await host.next("start"), gs: await guest.next("start") };
}

test("the Host starts a Visit: everyone gets every save in console order, then each other's buttons", async () => {
  const { host, guest, hs, gs } = await started("PLAY1");
  expect(hs).toMatchObject({ you: 0, delay: 4, rtc: 1760000000, utcOffset: 3600, wideSide: 43 });
  expect(gs.you).toBe(1);
  expect(gs.players).toEqual([
    { name: "Adenine", save: save(1) },
    { name: "Bdenine", save: save(2) },
  ]);

  guest.send({ t: "in", f: 0, v: [0, 0, 1, 0xfffffffe] });
  expect(await host.next("in")).toEqual({ t: "in", k: 1, f: 0, v: [0, 0, 1, 0xfffffffe] });
  host.send({ t: "in", f: 0, v: [16] });
  expect(await guest.next("in")).toEqual({ t: "in", k: 0, f: 0, v: [16] });
  // The air's own "switched off" isn't a player's to send.
  guest.send({ t: "in", f: 4, v: [0xffffffff] });
  expect((await guest.next("error")).message).toBe("bad message");
  // Ending: who is back in the Quester's Rest goes to the others.
  guest.send({ t: "leaving", here: true });
  expect(await host.next("leaving")).toEqual({ t: "leaving", k: 1, here: true });

  // Matching fingerprints are fine; a third player can't join a started Visit.
  host.send({ t: "fp", f: 120, h: ["0123456789abcdef", "fedcba9876543210"] });
  guest.send({ t: "fp", f: 120, h: ["0123456789abcdef", "fedcba9876543210"] });
  const late = await connect("PLAY1");
  expect(await late.closing()).toMatch(/already started/);

  // Someone leaving ends it for everyone.
  guest.ws.close();
  expect((await host.next("end")).reason).toMatch(/Bdenine left/);
});

test("PCs that disagree about a console end the Visit", async () => {
  const { host, guest } = await started("DRIFT");
  host.send({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000002"] });
  guest.send({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000003"] });
  for (const p of [host, guest]) expect((await p.next("end")).reason).toMatch(/Out of sync.*Bdenine.*240/);
});

test("only the Host starts, and only with someone to play with", async () => {
  const host = await connect("ALONE");
  host.send({ t: "join", name: "Adenine", host: true, save: save(1) });
  host.send(START);
  expect((await host.next("error")).message).toMatch(/nobody/);
  const guest = await connect("ALONE");
  guest.send({ t: "join", name: "Bdenine", host: false, save: save(2) });
  guest.send(START);
  expect((await guest.next("error")).message).toMatch(/only the Host/);
  const second = await connect("ALONE");
  second.send({ t: "join", name: "Cdenine", host: true, save: save(3) });
  expect(await second.closing()).toMatch(/already has a Host/);
  for (const x of [host, guest]) x.ws.close();
});

test("buttons must come in order", async () => {
  const { host, guest } = await started("ORDER");
  guest.send({ t: "in", f: 0, v: [0, 0] });
  await host.next("in");
  guest.send({ t: "in", f: 5, v: [0] }); // frames 2-4 skipped
  for (const p of [host, guest]) expect((await p.next("end")).reason).toMatch(/Bdenine.*out of order/);
});
