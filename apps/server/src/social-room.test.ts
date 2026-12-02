import { mkdirSync } from "node:fs";
import { parseServerMessage } from "@dqix-mmo/protocol";
import {
  ONLINE_LISTED,
  type OnlineNow,
  parseSocialServerMessage,
  type SocialServerMessage,
} from "@dqix-mmo/protocol/social";
import { parseVisitServerMessage, type VisitServerMessage } from "@dqix-mmo/protocol/visit";
import { afterAll, beforeAll, expect, test } from "vitest";
import { unstable_startWorker } from "wrangler";

// Runs the real Worker and Durable Objects locally (no Clerk key: anonymous, by `anon` id).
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

/** A player in the Social room: queues what it's sent, and how it was closed. */
async function connect(anon: string, hero?: string) {
  const ws = new WebSocket(new URL(`api/social/ws?anon=${anon}`, base).href);
  const inbox: SocialServerMessage[] = [];
  const waiters: Array<() => void> = [];
  let closed: number | null = null;
  const wake = () => {
    for (const w of waiters.splice(0)) w();
  };
  ws.onmessage = (e) => {
    const m = parseSocialServerMessage(e.data);
    if (m) inbox.push(m);
    wake();
  };
  ws.onclose = (e) => {
    closed = e.code;
    wake();
  };
  await new Promise((r) => (ws.onopen = r));
  const next = async <T extends SocialServerMessage["t"]>(
    t: T,
    where: (m: Extract<SocialServerMessage, { t: T }>) => boolean = () => true,
  ): Promise<Extract<SocialServerMessage, { t: T }>> => {
    for (;;) {
      const i = inbox.findIndex((m) => m.t === t && where(m as Extract<SocialServerMessage, { t: T }>));
      if (i >= 0) return inbox.splice(i, 1)[0] as Extract<SocialServerMessage, { t: T }>;
      if (closed !== null) throw new Error(`closed (${closed}) waiting for ${t}`);
      await new Promise<void>((r) => waiters.push(r));
    }
  };
  const send = (m: object) => ws.send(JSON.stringify(m));
  const { you } = await next("welcome");
  if (hero) send({ t: "hero", hero: { name: hero, vocation: 11, level: 91 } });
  const notice = (text: string) => next("notice", (m) => m.text === text);
  return { ws, anon, you, next, send, notice };
}

const uid = () => crypto.randomUUID();

test("a player is the same in a Map room and the Social room", async () => {
  const anon = uid();
  const s = await connect(anon);
  const ws = new WebSocket(new URL(`api/maps/77/ws?anon=${anon}`, base).href);
  const welcome = await new Promise((r) => (ws.onmessage = (e) => r(parseServerMessage(e.data))));
  expect(welcome).toMatchObject({ t: "welcome", you: s.you });
  ws.close();
  s.ws.close();
});

test("asks to visit and invites; no; whispers", async () => {
  const a = await connect(uid(), "Ann");
  const b = await connect(uid(), "Bob");
  await new Promise((r) => setTimeout(r, 50)); // heroes in

  a.send({ t: "ask", to: { id: b.you }, kind: "visit" });
  expect(await b.next("ask")).toMatchObject({ from: a.you, hero: { name: "Ann", level: 91 }, kind: "visit" });
  await a.notice("Asked to visit Bob's world.");
  b.send({ t: "answer", from: a.you, yes: false });
  await a.notice("Bob said no.");
  // a No is the end of it: a late yes finds nothing
  b.send({ t: "answer", from: a.you, yes: true });
  await b.notice("That ask has lapsed.");
  b.send({ t: "ask", to: { id: a.you }, kind: "invite" });
  expect(await a.next("ask")).toMatchObject({ from: b.you, kind: "invite" });
  await b.notice("Invited Ann to your world.");
  a.send({ t: "ask", to: { id: uid() }, kind: "visit" });
  await a.notice("They're not online.");

  // Whispers: by id, and by name (any case); the sender gets theirs back.
  const c = await connect(uid(), "Cid");
  await new Promise((r) => setTimeout(r, 50));
  c.send({ t: "whisper", to: { id: a.you }, text: "psst" });
  expect(await a.next("chat")).toMatchObject({ from: { name: "Cid" }, to: { id: a.you }, text: "psst" });
  expect((await c.next("chat")).to.name).toBe("Ann");
  c.send({ t: "whisper", to: { name: "bob" }, text: "yo" });
  expect((await b.next("chat")).text).toBe("yo");
  c.send({ t: "whisper", to: { name: "Zed" }, text: "?" });
  await c.notice("Nobody called Zed is online.");
  for (const x of [a, b, c]) x.ws.close();
});

test("a second tab replaces the first; junk and floods are refused", async () => {
  const anon = uid();
  const a = await connect(anon);
  const a2 = await connect(anon);
  expect(a2.you).toBe(a.you);
  await expect(a.next("ask")).rejects.toThrow("closed (4003)");

  a2.send({ t: "whisper", to: { name: "x" }, text: "x".repeat(500) });
  expect((await a2.next("error")).message).toBe("bad message");
  for (let i = 0; i < 30; i++) a2.send({ t: "answer", from: uid(), yes: false });
  await expect(a2.next("ask")).rejects.toThrow("closed (4004)");
});

/** A player's socket into a Visit room: what it was sent, and why it closed. */
async function visit(code: string, anon: string) {
  const ws = new WebSocket(new URL(`api/visits/${code}/ws?anon=${anon}`, base).href);
  const inbox: VisitServerMessage[] = [];
  let closed: string | null = null;
  let wake = () => {};
  ws.onmessage = (e) => {
    const m = parseVisitServerMessage(e.data);
    if (m) inbox.push(m);
    wake();
  };
  ws.onclose = (e) => {
    closed = e.reason;
    wake();
  };
  await new Promise((r) => {
    ws.onopen = r;
    ws.onerror = r;
  });
  const until = async <T>(get: () => T | undefined): Promise<T> => {
    for (;;) {
      const v = get();
      if (v !== undefined) return v;
      await new Promise<void>((r) => (wake = r));
    }
  };
  return {
    send: (m: object) => ws.send(JSON.stringify(m)),
    /** The newest lobby once `where` holds for it. */
    lobby: (where: (m: Extract<VisitServerMessage, { t: "lobby" }>) => boolean) =>
      until(
        () =>
          inbox.findLast((m) => m.t === "lobby" && where(m)) as
            | Extract<VisitServerMessage, { t: "lobby" }>
            | undefined,
      ),
    closing: () => until(() => closed ?? undefined),
    /** The first Visit chat line not read yet. */
    chat: () =>
      until(() => {
        const i = inbox.findIndex((m) => m.t === "chat");
        return i < 0 ? undefined : (inbox.splice(i, 1)[0] as Extract<VisitServerMessage, { t: "chat" }>);
      }),
    started: () => until(() => inbox.find((m) => m.t === "start")),
    leaving: () =>
      until(
        () =>
          inbox.find((m) => m.t === "leaving") as Extract<VisitServerMessage, { t: "leaving" }> | undefined,
      ),
    /** Why the room ended the Visit. */
    ended: () =>
      until(
        () =>
          (inbox.find((m) => m.t === "end") as Extract<VisitServerMessage, { t: "end" }> | undefined)?.reason,
      ),
    close: () => ws.close(),
  };
}

/** `from` asks `to` (kind), `to` says yes: the code of the Visit each is sent to. */
async function yes(
  from: Awaited<ReturnType<typeof connect>>,
  to: Awaited<ReturnType<typeof connect>>,
  kind: "visit" | "invite",
) {
  from.send({ t: "ask", to: { id: to.you }, kind });
  await to.next("ask", (m) => m.from === from.you);
  to.send({ t: "answer", from: from.you, yes: true });
}

test("a yes opens a Visit in the Host's world: only those let in get in, more join until the Start", async () => {
  const [a, b, c] = await Promise.all(["A", "B", "C"].map((n) => connect(uid(), n)));
  if (!a || !b || !c) throw new Error("unreachable");
  await new Promise((r) => setTimeout(r, 50));
  await yes(b, a, "visit"); // B asks to visit A's world: A hosts
  const { code, host: hostId, name } = await a.next("visit");
  expect([hostId, name]).toEqual([a.you, "A"]);
  expect((await b.next("visit")).code).toBe(code);

  const save = btoa("save");
  const host = await visit(code, a.anon);
  host.send({ t: "join", name: "A", host: false, save }); // the room decides who hosts
  expect((await host.lobby((m) => m.players.length === 1)).players[0]?.host).toBe(true);
  const guest = await visit(code, b.anon);
  guest.send({ t: "join", name: "B", host: true, save });
  const lobby = await host.lobby((m) => m.players.length === 2);
  expect(lobby.players.map((p) => p.host)).toEqual([true, false]);
  expect(lobby.invited).toBe(2);

  const stranger = await visit(code, uid());
  expect(await stranger.closing()).toMatch(/only for the players its Host let in/);
  const twice = await visit(code, b.anon);
  expect(await twice.closing()).toMatch(/already in this Visit/);

  // A invites C before the Start: C goes to the same lobby, nobody else is sent anywhere
  await yes(a, c, "invite");
  expect((await c.next("visit")).code).toBe(code);
  expect((await host.lobby((m) => m.invited === 3)).players).toHaveLength(2);

  // Visit chat reaches everyone in the room
  guest.send({ t: "say", text: " hi all " });
  for (const x of [host, guest]) expect(await x.chat()).toMatchObject({ name: "B", text: "hi all" });

  // a Guest whose page drops keeps their place; one who backs out (bye) frees it
  guest.close();
  const back = await visit(code, b.anon);
  back.send({ t: "join", name: "B", host: false, save });
  await host.lobby((m) => m.players.length === 2);
  back.send({ t: "bye" });
  expect((await host.lobby((m) => m.invited === 2 && m.players.length === 1)).players[0]?.name).toBe("A");

  // the Host leaving the lobby (backing out, bye) calls it off
  const other = await visit(code, c.anon);
  other.send({ t: "join", name: "C", host: false, save });
  await host.lobby((m) => m.players.length === 2);
  host.send({ t: "bye" });
  expect(await other.ended()).toMatch(/A left, so the Visit is off/);
  for (const x of [a, b, c]) x.ws.close();
});

test("a yes while the Host's Visit plays opens the next one, for everyone on it and the new player", async () => {
  const [a, b, c] = await Promise.all(["A", "B", "C"].map((n) => connect(uid(), n)));
  if (!a || !b || !c) throw new Error("unreachable");
  await new Promise((r) => setTimeout(r, 50));
  await yes(a, b, "invite");
  const { code } = await a.next("visit");
  await b.next("visit");
  const save = btoa("save");
  const host = await visit(code, a.anon);
  host.send({ t: "join", name: "A", host: true, save });
  const guest = await visit(code, b.anon);
  guest.send({ t: "join", name: "B", host: false, save });
  await host.lobby((m) => m.players.length === 2);
  host.send({ t: "start", delay: 4, rtc: 0, utcOffset: 0, wideSide: 0 });
  await host.started();

  await yes(c, a, "visit");
  const next = await a.next("visit");
  expect(next.code).not.toBe(code);
  expect((await c.next("visit")).code).toBe(next.code);
  // the others hear of it from the Host's page, ending this Visit for that one
  host.send({ t: "leaving", next: next.code });
  expect((await guest.leaving()).next).toBe(next.code);
  const late = await visit(next.code, c.anon);
  late.send({ t: "join", name: "C", host: false, save });
  expect((await late.lobby((m) => m.players.length === 1)).invited).toBe(3);
  // nobody else gets into the playing one
  const stranger = await visit(code, c.anon);
  expect(await stranger.closing()).toMatch(/already started: ask its Host again/);
  for (const x of [host, guest, late]) x.close();
  for (const x of [a, b, c]) x.ws.close();
});

test("who's playing: anyone can see how many and a few Heroes, highest level first, without ids", async () => {
  const a = await connect(uid(), "Lowe");
  const b = await connect(uid(), "Highe");
  const c = await connect(uid()); // online, no Hero picked yet
  // (with their Hero ids, which the list leaves out)
  a.send({ t: "hero", hero: { name: "Lowe", vocation: 0, level: 98, hero: uid() } });
  b.send({ t: "hero", hero: { name: "Highe", vocation: 3, level: 99, title: "saviour", hero: uid() } });
  // The room has both Heroes once a whisper to oneself, sent after, comes back (one socket's messages keep their order).
  for (const p of [a, b]) {
    p.send({ t: "whisper", to: { id: p.you }, text: "here?" });
    await p.next("chat");
  }
  // (the first ask of this run: the server keeps the answer for a while after)
  const now = (await (await fetch(new URL("api/online", base.replace(/^ws/, "http")))).json()) as OnlineNow;
  // (other tests' players may still be leaving: at least these three)
  expect(now.count).toBeGreaterThanOrEqual(3);
  expect(now.heroes.slice(0, 2)).toEqual([
    { name: "Highe", vocation: 3, level: 99, title: "saviour" },
    { name: "Lowe", vocation: 0, level: 98 },
  ]);
  expect(now.heroes.length).toBeLessThanOrEqual(ONLINE_LISTED);
  for (const p of [a, b, c]) p.ws.close();
});
