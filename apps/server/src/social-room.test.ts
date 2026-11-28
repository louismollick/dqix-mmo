import { mkdirSync } from "node:fs";
import { parseServerMessage } from "@dqix-mmo/protocol";
import { parseSocialServerMessage, type SocialServerMessage } from "@dqix-mmo/protocol/social";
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

test("invite, accept, Party chat, whisper, leave", async () => {
  const a = await connect(uid(), "Ann");
  const b = await connect(uid(), "Bob");
  await new Promise((r) => setTimeout(r, 50)); // heroes in

  a.send({ t: "invite", to: b.you });
  expect(await b.next("invite")).toMatchObject({ from: a.you, hero: { name: "Ann", level: 91 } });
  await a.notice("Invited Bob.");
  b.send({ t: "accept", from: a.you });
  const party = (await a.next("party")).party;
  expect(party?.leader).toBe(a.you);
  expect(party?.members.map((m) => [m.id, m.hero?.name, m.online])).toEqual([
    [a.you, "Ann", true],
    [b.you, "Bob", true],
  ]);
  await b.next("party");
  await a.notice("Bob joined the Party.");

  b.send({ t: "say", text: "  hi Ann " });
  for (const x of [a, b])
    expect(await x.next("chat")).toMatchObject({
      scope: "party",
      from: { id: b.you, name: "Bob" },
      text: "hi Ann",
    });
  a.send({ t: "say", text: "hi Bob" });
  for (const x of [a, b]) expect((await x.next("chat")).text).toBe("hi Bob");

  // Whispers: by id, and by name (any case); the sender gets theirs back.
  const c = await connect(uid(), "Cid");
  await new Promise((r) => setTimeout(r, 50));
  c.send({ t: "whisper", to: { id: a.you }, text: "psst" });
  expect(await a.next("chat")).toMatchObject({
    scope: "whisper",
    from: { name: "Cid" },
    to: { id: a.you },
    text: "psst",
  });
  expect((await c.next("chat")).to?.name).toBe("Ann");
  c.send({ t: "whisper", to: { name: "bob" }, text: "yo" });
  expect((await b.next("chat")).text).toBe("yo");
  c.send({ t: "whisper", to: { name: "Zed" }, text: "?" });
  await c.notice("Nobody called Zed is online.");
  // Party chat only reaches the Party.
  c.send({ t: "say", text: "me too" });
  await c.notice("You're not in a Party.");

  // Only the leader invites; Bob leaves and the Party of one ends.
  b.send({ t: "invite", to: c.you });
  await b.notice("Only the Party's leader can invite.");
  b.send({ t: "leave" });
  expect((await b.next("party")).party).toBeNull();
  await a.notice("Bob left the Party.");
  expect((await a.next("party", (m) => m.party === null)).party).toBeNull();
  for (const x of [a, b, c]) x.ws.close();
});

test("a Party holds 4; the leader kicks and starts a Visit; a reload keeps your place", async () => {
  const [a, b, c, d, e] = await Promise.all(["A", "B", "C", "D", "E"].map((n) => connect(uid(), n)));
  if (!a || !b || !c || !d || !e) throw new Error("unreachable");
  await new Promise((r) => setTimeout(r, 50));
  for (const x of [b, c, d]) {
    a.send({ t: "invite", to: x.you });
    await x.next("invite");
    x.send({ t: "accept", from: a.you });
    await a.notice(`${x === b ? "B" : x === c ? "C" : "D"} joined the Party.`);
  }
  a.send({ t: "invite", to: e.you });
  await a.notice("The Party is full.");
  b.send({ t: "visit" });
  await b.notice("Only the Party's leader can start a Visit.");

  a.send({ t: "kick", id: d.you });
  await d.notice("You were removed from the Party.");
  expect((await d.next("party", (m) => m.party === null)).party).toBeNull();
  await a.notice("D was removed from the Party.");

  a.send({ t: "visit" });
  const v = await b.next("visit");
  expect(v.host).toBe(a.you);
  expect(v.code).toMatch(/^[A-Z0-9]{8}$/);
  expect((await c.next("visit")).code).toBe(v.code);

  // C reloads: away, then back in the same Party.
  c.ws.close();
  await a.next("party", (m) => m.party?.members.find((x) => x.id === c.you)?.online === false);
  const c2 = await connect(c.anon);
  expect((await c2.next("party")).party?.members.map((m) => m.id)).toEqual([a.you, b.you, c.you]);

  // The leader leaves: the next member leads.
  a.send({ t: "leave" });
  expect((await b.next("party", (m) => m.party?.leader === b.you)).party?.members).toHaveLength(2);
  for (const x of [a, b, c2, d, e]) x.ws.close();
});

test("a second tab replaces the first; junk and floods are refused", async () => {
  const anon = uid();
  const a = await connect(anon);
  const a2 = await connect(anon);
  expect(a2.you).toBe(a.you);
  await expect(a.next("party")).rejects.toThrow("closed (4003)");

  a2.send({ t: "say", text: "x".repeat(500) });
  expect((await a2.next("error")).message).toBe("bad message");
  for (let i = 0; i < 30; i++) a2.send({ t: "leave" });
  await expect(a2.next("party")).rejects.toThrow("closed (4004)");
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
    /** Why the room ended the Visit. */
    ended: () =>
      until(
        () =>
          (inbox.find((m) => m.t === "end") as Extract<VisitServerMessage, { t: "end" }> | undefined)?.reason,
      ),
    close: () => ws.close(),
  };
}

test("a Party's Visit: only its members get in, the leader hosts, a member who says no isn't waited for", async () => {
  const [a, b, c] = await Promise.all(["A", "B", "C"].map((n) => connect(uid(), n)));
  if (!a || !b || !c) throw new Error("unreachable");
  await new Promise((r) => setTimeout(r, 50));
  for (const x of [b, c]) {
    a.send({ t: "invite", to: x.you });
    await x.next("invite");
    x.send({ t: "accept", from: a.you });
    await a.notice(`${x === b ? "B" : "C"} joined the Party.`);
  }
  a.send({ t: "visit" });
  const { code } = await a.next("visit");
  await b.next("visit");

  const save = btoa("save");
  const host = await visit(code, a.anon);
  host.send({ t: "join", name: "A", host: false, save }); // the room decides who hosts
  expect((await host.lobby((m) => m.players.length === 1)).players[0]?.host).toBe(true);
  const guest = await visit(code, b.anon);
  guest.send({ t: "join", name: "B", host: true, save });
  const lobby = await host.lobby((m) => m.players.length === 2);
  expect(lobby.players.map((p) => p.host)).toEqual([true, false]);
  expect(lobby.invited).toBe(3);

  const stranger = await visit(code, uid());
  expect(await stranger.closing()).toMatch(/only for the Party/);
  const twice = await visit(code, b.anon);
  expect(await twice.closing()).toMatch(/already in this Visit/);

  c.send({ t: "visit-decline", code });
  expect((await host.lobby((m) => m.invited === 2)).players).toHaveLength(2);
  for (const x of [host, guest]) x.close();
  for (const x of [a, b, c]) x.ws.close();
});

test("a Party's Visit ends when nobody else is coming", async () => {
  const [a, b] = await Promise.all(["A", "B"].map((n) => connect(uid(), n)));
  if (!a || !b) throw new Error("unreachable");
  await new Promise((r) => setTimeout(r, 50));
  a.send({ t: "invite", to: b.you });
  await b.next("invite");
  b.send({ t: "accept", from: a.you });
  await a.notice("B joined the Party.");
  a.send({ t: "visit" });
  const { code } = await a.next("visit");
  await b.next("visit");

  const host = await visit(code, a.anon);
  host.send({ t: "join", name: "A", host: true, save: btoa("save") });
  await host.lobby((m) => m.players.length === 1);
  b.send({ t: "visit-decline", code });
  expect(await host.ended()).toMatch(/Nobody else is coming/);
  for (const x of [a, b]) x.ws.close();
});
