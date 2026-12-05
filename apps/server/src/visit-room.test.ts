import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { SAVE_SIZE, SLOT, seal } from "@dqix-mmo/protocol/save";
import type { ShadowVisitStart } from "@dqix-mmo/protocol/shadow";
import { parseVisitServerMessage, type VisitServerMessage } from "@dqix-mmo/protocol/visit";
import { expect, test } from "vitest";
import { WebSocket as Ws } from "ws";
import { ADMIN, churchSave, SECRET, type ShadowVisit, until, useWorker } from "./test-worker";

// Every Visit runs with the stand-in shadow host connected (the server's copy of the Visit).
const w = useWorker();

/** A test client that queues what the room sends it, and how it was closed (`headers`: its own, as a page can't but a script could). */
async function connect(code: string, anon?: string, headers?: Record<string, string>) {
  const url = new URL(`api/visits/${code}/ws${anon ? `?anon=${anon}` : ""}`, w.ws).href;
  const ws = (headers ? new Ws(url, { headers }) : new WebSocket(url)) as WebSocket;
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

/** The page's own save (what join carries; the room starts each console from the server's). */
const b64 = (s: Uint8Array) => btoa(String.fromCharCode(...s));
const START = { t: "start", delay: 4, rtc: 1760000000, utcOffset: 3600, wideSide: 43 };

/** A player with a Hero whose shadow session stored `saves` (in order), opened again by their Visit page. */
async function player(name: string, ...saves: Uint8Array<ArrayBuffer>[]) {
  const anon = `${name}-${crypto.randomUUID()}`;
  const api = w.api(anon);
  const hero = await w.visitHero(api, ...saves);
  return { anon, api, hero };
}

/**
 * A Host and a guest in a started Visit, each with a Hero (`card(1)`, and
 * `guestSaves` or `card(2)`), and the stand-in shadow host's side of it.
 */
async function started(code: string, guestSaves = [card(2)], hostHeaders?: Record<string, string>) {
  const a = await player("host", card(1));
  const b = await player("guest", ...guestSaves);
  const host = await connect(code, a.anon, hostHeaders);
  host.send({ t: "join", name: "Adenine", host: true, hero: a.hero });
  await host.next("lobby");
  const guest = await connect(code, b.anon);
  guest.send({ t: "join", name: "Bdenine", host: false, hero: b.hero, language: 2 });
  guest.send({ t: "rtt", ms: 40 });
  for (;;) if ((await host.next("lobby")).players.some((p) => p.rtt === 40)) break;
  host.send(START);
  const hs = await host.next("start");
  const gs = await guest.next("start");
  const v = await w.visitOf(a.hero.id);
  return { a, b, host, guest, hs, gs, v };
}

/** Both PCs past every loading screen (from then on a PC gone is played home by the other). */
async function ready({ host, guest }: Awaited<ReturnType<typeof started>>) {
  guest.send({ t: "in", f: 0, v: [0, 0, 0] });
  await host.next("in");
  host.send({ t: "ready" });
  guest.send({ t: "ready" }); // (a PC gone before every PC is past its loading screen ends it: a test below)
  await new Promise((r) => setTimeout(r, 100));
}

/** A save the game can load (slot 0 sealed), with `mark` at byte 100. */
const card = churchSave;

/** What the stand-in shadow host's side of a Visit got for console k at frame f. */
const relayed = (v: ShadowVisit, k: number, f: number) =>
  until(
    () => v.got,
    (g) => g.some((m) => m.t === "in" && m.k === k && m.f === f),
  );

test("a Visit in another language doesn't start with pages on different engines (an older page runs English)", async () => {
  const host = await connect("LANG1");
  host.send({ t: "join", name: "Adenine", host: true, engine: "new", language: 3 });
  await host.next("lobby");
  const guest = await connect("LANG1");
  guest.send({ t: "join", name: "Bdenine", host: false, engine: "old" }); // (an older page sends no language)
  guest.send({ t: "rtt", ms: 40 });
  for (;;) if ((await host.next("lobby")).players.some((p) => p.rtt === 40)) break;
  host.send(START);
  expect((await host.next("error")).message).toMatch(/same version/);
});

test("a page can't pick the shadow host a Visit room connects to, or its secret", async () => {
  // what the main Worker tells the room (visitRequest), sent by the Host's own client instead
  const spoof = {
    "X-Shadow-Url": "ws://127.0.0.1:9/elsewhere",
    "X-Shadow-Secret": "the page's",
    "X-Shadow-Slot": "s9",
  };
  const { v } = await started("SPOOF", [card(2)], spoof);
  // the stand-in shadow host (the server's SHADOW_URL) got the Visit, with the server's secret
  expect(v.secret).toBe(SECRET);
});

test("the Host starts a Visit: everyone gets every Hero's save and language in console order, then each other's buttons", async () => {
  const { host, guest, hs, gs, v } = await started("PLAY1");
  expect(hs).toMatchObject({ you: 0, delay: 4, rtc: 1760000000, utcOffset: 3600, wideSide: 43 });
  expect(gs.you).toBe(1);
  // DQVC's week is the server's, the same for every console
  expect(hs.dqvcWeek).toBe(dqvcWeek());
  expect(gs.dqvcWeek).toBe(hs.dqvcWeek);
  // Each console from its Hero's save as the server has it, not the page's (the Host's page sent no language: English)
  expect(gs.players).toEqual([
    { name: "Adenine", save: b64(card(1)), language: 1 },
    { name: "Bdenine", save: b64(card(2)), language: 2 },
  ]);
  expect(hs.players).toEqual(gs.players);
  // The server's copy starts from the same saves.
  expect((v.got[0] as ShadowVisitStart).players.map((p) => p.save)).toEqual(gs.players.map((p) => p.save));

  guest.send({ t: "in", f: 0, v: [0, 0, 1, 0xfffffffe] });
  expect(await host.next("in")).toEqual({ t: "in", k: 1, f: 0, v: [0, 0, 1, 0xfffffffe] });
  host.send({ t: "in", f: 0, v: [16] });
  expect(await guest.next("in")).toEqual({ t: "in", k: 0, f: 0, v: [16] });
  // ...and the server's copy gets them all.
  expect(await relayed(v, 1, 0)).toContainEqual({ t: "in", k: 1, f: 0, v: [0, 0, 1, 0xfffffffe] });
  expect(await relayed(v, 0, 0)).toContainEqual({ t: "in", k: 0, f: 0, v: [16] });
  // The air's own "switched off" isn't a player's to send.
  guest.send({ t: "in", f: 4, v: [0xffffffff] });
  expect((await guest.next("error")).message).toBe("bad message");
  // Ending: a player asking to end it goes to the others.
  guest.send({ t: "leaving" });
  expect(await host.next("leaving")).toEqual({ t: "leaving", k: 1 });

  // Fingerprints matching the server's copy's are fine; a third player can't join a started Visit.
  const fp = ["0123456789abcdef", "fedcba9876543210"];
  v.send({ t: "fp", f: 120, h: fp });
  host.send({ t: "fp", f: 120, h: fp });
  guest.send({ t: "fp", f: 120, h: fp });
  const late = await connect("PLAY1");
  expect(await late.closing()).toMatch(/already started/);

  // Someone leaving ends it for everyone, the server's copy too.
  guest.ws.close();
  expect((await host.next("end")).reason).toMatch(/Bdenine left/);
  expect(
    await until(
      () => v.got,
      (g) => g.some((m) => m.t === "end"),
    ),
  ).toContainEqual({ t: "end" });
});

test("a PC that disagrees with the server's copy about another console ends the Visit", async () => {
  const { host, guest, v } = await started("DRIFT");
  // (about its own console it would be caught: shadow.test.ts)
  v.send({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000002"] });
  host.send({ t: "fp", f: 240, h: ["0000000000000001", "0000000000000002"] });
  guest.send({ t: "fp", f: 240, h: ["0000000000000003", "0000000000000002"] });
  for (const p of [host, guest]) expect((await p.next("end")).reason).toMatch(/Out of sync.*Adenine.*240/);
});

test("only the Host starts, and only with someone to play with", async () => {
  const host = await connect("ALONE");
  host.send({ t: "join", name: "Adenine", host: true });
  host.send(START);
  expect((await host.next("error")).message).toMatch(/nobody/);
  const guest = await connect("ALONE");
  guest.send({ t: "join", name: "Bdenine", host: false });
  guest.send(START);
  expect((await guest.next("error")).message).toMatch(/only the Host/);
  const second = await connect("ALONE");
  second.send({ t: "join", name: "Cdenine", host: true });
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

/** A Host with a Hero and a guest joined with `hero` (or none) in a lobby, started: the reason it ends. */
async function refused(code: string, hero?: { id: string; lease: string }, anon?: string) {
  const a = await player("host", card(1));
  const host = await connect(code, a.anon);
  host.send({ t: "join", name: "Adenine", host: true, hero: a.hero });
  await host.next("lobby");
  const guest = await connect(code, anon);
  guest.send({ t: "join", name: "Bdenine", host: false, ...(hero && { hero }) });
  for (;;) if ((await host.next("lobby")).players.length === 2) break;
  host.send(START);
  return (await host.next("end")).reason;
}

test("a Hero still in the prologue (only an auto-save's quick save, no church save) can't go on a Visit", async () => {
  const quick = new Uint8Array(SAVE_SIZE);
  quick[SLOT + 20] = 1; // the intermission byte: a quick save
  quick[SLOT + 21] = 1;
  seal(quick, SLOT);
  const b = await player("prologue", quick);
  expect(await refused("PROLO", b.hero, b.anon)).toMatch(/Bdenine's Hero hasn't saved at a church yet/);
});

test("a player without a Hero can't go on a Visit: the server's copy needs one", async () => {
  expect(await refused("NOHERO")).toMatch(/Bdenine has no Hero/);
});

test("a PC gone after the start: the others play it home, and the server's copy stores its Hero's save", async () => {
  const visit = await started("GONE1", [card(0)]);
  const { b, host, guest, v } = visit;
  await ready(visit);
  guest.ws.close(); // its tab closed
  expect(await host.next("gone")).toEqual({ t: "gone", k: 1, f: 2 });
  // Meanwhile the Hero is held: a reload waits for the Visit's save.
  expect((await w.openHero(b.api, b.hero.id)).res.status).toBe(423);
  // The Host's PC fills its console for the server's copy, which plays it home and stores what it keeps.
  host.send({ t: "fill", k: 1, f: 3, v: [0xbfffe000] });
  expect(await relayed(v, 1, 3)).toContainEqual({ t: "in", k: 1, f: 3, v: [0xbfffe000] });
  const ticket = (v.got[0] as ShadowVisitStart).players[1]?.ticket ?? "";
  expect((await w.storeSave(ticket, card(7))).status).toBe(204);
  v.send({ t: "saved", k: 1 });
  expect(new Uint8Array(await (await b.api(`api/heroes/${b.hero.id}/save`)).arrayBuffer())[100]).toBe(7);
  expect((await w.openHero(b.api, b.hero.id)).res.status).toBe(200);
});

test("a backup the admin puts back during a Visit: the Visit neither holds the Hero nor saves over it", async () => {
  const visit = await started("GONE3", [card(1), card(2)]);
  const { b, host, guest, v } = visit;
  await ready(visit);
  const restore = await fetch(
    new URL(`api/admin/players/anon-${b.anon}/heroes/${b.hero.id}/restore`, w.base),
    {
      method: "POST",
      headers: { "X-Admin-Secret": ADMIN },
    },
  );
  expect(restore.status).toBe(204);
  guest.ws.close();
  expect(await host.next("gone")).toEqual({ t: "gone", k: 1, f: 2 });
  await new Promise((r) => setTimeout(r, 200));
  const open = await w.openHero(b.api, b.hero.id); // not 423: nothing to wait for
  expect(open.res.status).toBe(200);
  expect(new Uint8Array(await open.res.arrayBuffer())[100]).toBe(1);
  // The server's copy played it home, but its Visit's lease is void: nothing stored.
  const ticket = (v.got[0] as ShadowVisitStart).players[1]?.ticket ?? "";
  expect((await w.storeSave(ticket, card(7))).status).toBe(409);
  expect(new Uint8Array(await (await b.api(`api/heroes/${b.hero.id}/save`)).arrayBuffer())[100]).toBe(1);
});

test("a Guest who leaves home and saved: the others hear it left, and the Visit goes on", async () => {
  const visit = await started("LEFT1");
  const { host, guest } = visit;
  await ready(visit);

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
