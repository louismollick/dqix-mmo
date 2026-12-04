import { mkdirSync } from "node:fs";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import { parseVisitServerMessage, type VisitServerMessage } from "@dqix-mmo/protocol/visit";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";
import { heroWithSave } from "./test-heroes";

// Runs the real Worker and Durable Object locally (no Clerk key: anonymous).
let worker: Awaited<ReturnType<typeof unstable_startWorker>>;
let base: string;

beforeAll(async () => {
  mkdirSync("../web/dist", { recursive: true }); // wrangler.jsonc serves the site from there
  worker = await unstable_startWorker({
    config: "wrangler.jsonc",
    bindings: { ADMIN_SECRET: { type: "plain_text", value: "test-admin" } },
    dev: { server: { port: 0 }, inspector: false },
  });
  base = (await worker.url).toString().replace(/^http/, "ws");
}, 60_000);
afterAll(() => worker?.dispose());

/** A test client that queues what the room sends it, and how it was closed. */
async function connect(code: string, anon?: string) {
  const ws = new WebSocket(new URL(`api/visits/${code}/ws${anon ? `?anon=${anon}` : ""}`, base).href);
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
  guest.send({ t: "join", name: "Bdenine", host: false, save: save(2), language: 2 });
  guest.send({ t: "rtt", ms: 40 });
  for (;;) if ((await host.next("lobby")).players.some((p) => p.rtt === 40)) break;
  host.send(START);
  return { host, guest, hs: await host.next("start"), gs: await guest.next("start") };
}

test("a Visit in another language doesn't start with pages on different engines (an older page runs English)", async () => {
  const host = await connect("LANG1");
  host.send({ t: "join", name: "Adenine", host: true, save: save(1), engine: "new", language: 3 });
  await host.next("lobby");
  const guest = await connect("LANG1");
  guest.send({ t: "join", name: "Bdenine", host: false, save: save(2), engine: "old" }); // (an older page sends no language)
  guest.send({ t: "rtt", ms: 40 });
  for (;;) if ((await host.next("lobby")).players.some((p) => p.rtt === 40)) break;
  host.send(START);
  expect((await host.next("error")).message).toMatch(/same version/);
});

test("the Host starts a Visit: everyone gets every save and language in console order, then each other's buttons", async () => {
  const { host, guest, hs, gs } = await started("PLAY1");
  expect(hs).toMatchObject({ you: 0, delay: 4, rtc: 1760000000, utcOffset: 3600, wideSide: 43 });
  expect(gs.you).toBe(1);
  // DQVC's week is the server's, the same for every console
  expect(hs.dqvcWeek).toBe(dqvcWeek());
  expect(gs.dqvcWeek).toBe(hs.dqvcWeek);
  // (the Host's page sent no language: English)
  expect(gs.players).toEqual([
    { name: "Adenine", save: save(1), language: 1 },
    { name: "Bdenine", save: save(2), language: 2 },
  ]);

  guest.send({ t: "in", f: 0, v: [0, 0, 1, 0xfffffffe] });
  expect(await host.next("in")).toEqual({ t: "in", k: 1, f: 0, v: [0, 0, 1, 0xfffffffe] });
  host.send({ t: "in", f: 0, v: [16] });
  expect(await guest.next("in")).toEqual({ t: "in", k: 0, f: 0, v: [16] });
  // The air's own "switched off" isn't a player's to send.
  guest.send({ t: "in", f: 4, v: [0xffffffff] });
  expect((await guest.next("error")).message).toBe("bad message");
  // Ending: a player asking to end it goes to the others.
  guest.send({ t: "leaving" });
  expect(await host.next("leaving")).toEqual({ t: "leaving", k: 1 });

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

/**
 * A Visit whose guest has a Hero on the server (`card`, then `saved` if
 * given, so `card` is its backup), past every loading screen. Returns the
 * guest's account requests, its Hero and the two clients.
 */
async function guestVisit(code: string, card: Uint8Array<ArrayBuffer>, saved?: Uint8Array<ArrayBuffer>) {
  const http = base.replace(/^ws/, "http");
  const anon = `gone-${crypto.randomUUID()}`;
  const api = (path: string, init?: RequestInit) => fetch(new URL(`${path}?anon=${anon}`, http), init);
  const hero = await heroWithSave(api, card);
  const lease = (await api(`api/heroes/${hero.id}/open`, { method: "POST" })).headers.get("X-Lease") ?? "";
  if (saved)
    await api(`api/heroes/${hero.id}/save`, { method: "PUT", body: saved, headers: { "X-Lease": lease } });

  const host = await connect(code);
  host.send({ t: "join", name: "Adenine", host: true, save: save(1) });
  await host.next("lobby");
  const guest = await connect(code, anon);
  guest.send({ t: "join", name: "Bdenine", host: false, save: save(2), hero: { id: hero.id, lease } });
  for (;;) if ((await host.next("lobby")).players.length === 2) break;
  host.send(START);
  await host.next("start");
  await guest.next("start");
  guest.send({ t: "in", f: 0, v: [0, 0, 0] });
  await host.next("in");
  host.send({ t: "ready" });
  guest.send({ t: "ready" }); // (a PC gone before every PC is past its loading screen ends it: a test below)
  await new Promise((r) => setTimeout(r, 100));
  return { anon, api, hero, host, guest };
}

/** A save the game can load (slot 0 sealed), with `mark` at byte 100. */
function card(mark: number): Uint8Array<ArrayBuffer> {
  const c = new Uint8Array(SAVE_SIZE);
  c[21] = 1;
  c[100] = mark;
  seal(c, 0);
  return c;
}

test("a Hero still in the prologue (only an auto-save's quick save, no church save) can't go on a Visit", async () => {
  const http = base.replace(/^ws/, "http");
  const anon = `prologue-${crypto.randomUUID()}`;
  const api = (path: string, init?: RequestInit) => fetch(new URL(`${path}?anon=${anon}`, http), init);
  const quick = new Uint8Array(SAVE_SIZE);
  quick[SLOT + 20] = 1; // the intermission byte: a quick save
  quick[SLOT + 21] = 1;
  seal(quick, SLOT);
  const hero = await heroWithSave(api, quick);
  const lease = (await api(`api/heroes/${hero.id}/open`, { method: "POST" })).headers.get("X-Lease") ?? "";
  const host = await connect("PROLO");
  host.send({ t: "join", name: "Adenine", host: true, save: save(1) });
  await host.next("lobby");
  const guest = await connect("PROLO", anon);
  guest.send({ t: "join", name: "Bdenine", host: false, save: save(2), hero: { id: hero.id, lease } });
  for (;;) if ((await host.next("lobby")).players.length === 2) break;
  host.send(START);
  expect((await host.next("end")).reason).toMatch(/Bdenine's Hero hasn't saved at a church yet/);
});

test("a PC gone after the start: the others play it home, and its Hero gets the save they send", async () => {
  const { api, hero, host, guest } = await guestVisit("GONE1", card(0));
  guest.ws.close(); // its tab closed
  expect(await host.next("gone")).toEqual({ t: "gone", k: 1, f: 2 });
  // Meanwhile the Hero is held: a reload waits for the Visit's save.
  expect((await api(`api/heroes/${hero.id}/open`, { method: "POST" })).status).toBe(423);
  // The Host's PC played it home and sends what it keeps.
  host.send({ t: "save", k: 1, save: btoa(String.fromCharCode(...card(7))) });
  for (let i = 0; i < 20; i++) {
    const r = await api(`api/heroes/${hero.id}/save`);
    if (new Uint8Array(await r.arrayBuffer())[100] === 7) break;
    await new Promise((r) => setTimeout(r, 50));
  }
  expect(new Uint8Array(await (await api(`api/heroes/${hero.id}/save`)).arrayBuffer())[100]).toBe(7);
  expect((await api(`api/heroes/${hero.id}/open`, { method: "POST" })).status).toBe(200);
});

test("a backup the admin puts back during a Visit: the Visit neither holds the Hero nor saves over it", async () => {
  const { anon, api, hero, host, guest } = await guestVisit("GONE3", card(1), card(2));
  const restore = await fetch(
    new URL(`api/admin/players/anon-${anon}/heroes/${hero.id}/restore`, base.replace(/^ws/, "http")),
    {
      method: "POST",
      headers: { "X-Admin-Secret": "test-admin" },
    },
  );
  expect(restore.status).toBe(204);
  guest.ws.close();
  expect(await host.next("gone")).toEqual({ t: "gone", k: 1, f: 2 });
  await new Promise((r) => setTimeout(r, 200));
  const open = await api(`api/heroes/${hero.id}/open`, { method: "POST" }); // not 423: nothing to wait for
  expect(open.status).toBe(200);
  expect(new Uint8Array(await open.arrayBuffer())[100]).toBe(1);
  host.send({ t: "save", k: 1, save: btoa(String.fromCharCode(...card(7))) });
  await new Promise((r) => setTimeout(r, 200));
  expect(new Uint8Array(await (await api(`api/heroes/${hero.id}/save`)).arrayBuffer())[100]).toBe(1);
});

test("a Guest who leaves home and saved: the others hear it left, and the Visit goes on", async () => {
  const { host, guest } = await started("LEFT1");
  guest.send({ t: "in", f: 0, v: [0, 0, 0] });
  await host.next("in");
  host.send({ t: "ready" });
  guest.send({ t: "ready" });
  await new Promise((r) => setTimeout(r, 100));

  guest.send({ t: "bye" }); // its game is home and its save stored
  expect(await host.next("gone")).toEqual({ t: "gone", k: 1, f: 2, left: true });
  const ended = await Promise.race([host.next("end"), new Promise((r) => setTimeout(() => r(null), 300))]);
  expect(ended).toBeNull();
});

test("a PC gone while another still loads ends the Visit (its console may not be at the same point everywhere)", async () => {
  const { host, guest } = await started("GONE2");
  host.send({ t: "ready" }); // the guest's PC isn't yet
  await new Promise((r) => setTimeout(r, 100));
  guest.ws.close();
  expect((await host.next("end")).reason).toMatch(/Bdenine left/);
});
