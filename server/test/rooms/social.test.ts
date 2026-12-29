import { expect, setSystemTime, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { RoomMessage, RoomSocial } from "@dqix/wire/room";
import type { SocialEvent } from "@dqix/wire/social";
import { Hero, slotSize } from "@dqix/world/hero";
import { canvass, innEquipment } from "@dqix/world/inn";
import { readItems } from "@dqix/world/items";
import { RoomClient } from "../../../client/src/room.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { loadProgram } from "../../src/console.ts";
import { Game } from "../../src/game.ts";
import type { Socket } from "../../src/main.ts";
import { type Peer, Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { Online } from "../../src/online.ts";
import { card, preview, rules } from "./fixture.ts";

function setup(data = rules) {
  const db = openDatabase(":memory:"),
    accounts = new Accounts(db);
  let tick = Date.now();
  const timers = new Map<() => void, number>();
  const server = new Sessions(new Rooms(db, data), {
    now: () => tick,
    at(due, wake) {
      timers.set(wake, due);
      return () => {
        timers.delete(wake);
      };
    },
  });
  function advance(ms = 6000) {
    tick += ms;
    for (const [wake, due] of timers)
      if (due <= tick) {
        timers.delete(wake);
        wake();
      }
    return tick;
  }
  function connect(credentials: { hero: string; token: string }) {
    const events: RoomMessage[] = [];
    const client = new RoomClient(credentials.hero, (m) => events.push(m));
    const peer: Peer = {
      ...credentials,
      send(text) {
        expect(db.inTransaction).toBeFalse();
        receive(text);
      },
      close(code) {
        throw Error(`Closed ${code}`);
      },
    };
    const receive = client.attach({
      send: (text) => server.receive(peer, text),
      close() {
        throw Error("Unexpected gap");
      },
    });
    server.connect(peer);
    client.social({ type: "online" });
    const last = <T extends RoomMessage["type"]>(type: T) => {
      const message = events.findLast((e): e is Extract<RoomMessage, { type: T }> => e.type === type);
      if (!message) throw Error(`Missing ${type}`);
      return message;
    };
    return {
      peer,
      client,
      events,
      last,
      id: peer.hero,
      send: (a: RoomSocial | { type: "leave" }) => client.social(a),
    };
  }
  return {
    db,
    accounts,
    server,
    advance,
    connect,
    player: (map = 1) => connect(preview(accounts, crypto.randomUUID(), map)),
    close() {
      server.stop();
      expect(timers.size).toBe(0);
      db.close();
    },
  };
}

test("a delayed or repeated departure cannot end a different Visit", () => {
  const t = setup();
  try {
    const host = t.player(),
      guest = t.player(2),
      other = t.player(3);
    t.server.join(host.id, guest.id);
    const leave = { type: "leave", revision: guest.last("snapshot").revision, id: "exit" } as const;
    guest.send(leave);
    expect(t.server.rooms.receipt(guest.id, "exit")?.revision).toBe(leave.revision);
    t.server.join(other.id, guest.id);
    const revision = guest.last("snapshot").revision;
    guest.send(leave);
    guest.send({ ...leave, id: "late" });
    guest.send({ ...leave, revision });
    expect(guest.client.view?.seats.map((s) => s.hero)).toEqual([other.id, guest.id]);
  } finally {
    t.close();
  }
});

test("four seats, a blocked candidate, a fifth Hero, offline guests and a host departure", () => {
  const t = setup();
  try {
    const host = t.player(),
      a = t.player(2),
      b = t.player(3),
      c = t.player(4),
      d = t.player(5);
    function invite(guest: typeof a) {
      t.advance();
      host.send({ type: "ask", kind: "invite", to: { id: guest.id } });
      guest.send({ type: "answer", id: guest.last("ask").id, accept: true });
    }
    invite(a);
    a.send({ type: "protect", mode: "block", id: b.id });
    host.send({ type: "ask", kind: "invite", to: { id: b.id } });
    expect(b.events.some((e) => e.type === "ask")).toBeFalse();
    a.send({ type: "protect", mode: "allow", id: b.id });
    invite(b);
    invite(c);
    invite(d);
    expect(d.last("notice").text).toBe("This Visit is full.");
    expect(host.last("notice")).toEqual(d.last("notice"));
    expect(host.client.view?.seats.length).toBe(4);
    b.send({ type: "leave" });
    expect(b.client.view?.seats).toEqual([{ hero: b.id, x: 3, map: 3 }]);
    invite(b);
    t.server.disconnect(c.peer);
    expect(host.last("roster").visit.find((s) => s.id === c.id)?.connected).toBeFalse();
    host.send({ type: "leave" });
    const back = t.connect(c.peer);
    for (const [i, p] of [host, a, b, back, d].entries()) {
      expect(p.client.view?.seats).toEqual([{ hero: p.id, x: i + 1, map: i + 1 }]);
      expect(p.last("roster").visit.length).toBe(0);
    }
    expect(a.last("notice").text).toContain("host ended");
    expect(host.last("notice").text).toContain("You ended");
  } finally {
    t.close();
  }
});

test("invitations belong to two connections, expire at 60 seconds and recheck visibility", () => {
  const t = setup();
  try {
    const a = t.player(),
      b = t.player(),
      c = t.player();
    const ask = () => a.send({ type: "ask", kind: "invite", to: { id: b.id } });
    ask();
    const { id } = b.last("ask");
    c.send({ type: "answer", id, accept: true });
    t.advance(59999);
    expect(b.events.some((e) => e.type === "dismiss")).toBeFalse();
    t.advance(1);
    expect(b.last("dismiss").id).toBe(id);
    b.send({ type: "answer", id, accept: true });
    expect(b.last("notice").text).toContain("no longer");
    ask();
    b.send({ type: "privacy", audience: "nobody" });
    expect(b.last("dismiss").id).toBe(b.last("ask").id);
    b.send({ type: "privacy", audience: "everyone" });
    ask();
    t.server.disconnect(a.peer);
    expect(b.last("dismiss").id).toBe(b.last("ask").id);
    t.connect(a.peer);
    b.send({ type: "answer", id: b.last("ask").id, accept: true });
    expect(b.client.view?.seats.length).toBe(1);
  } finally {
    t.close();
  }
});

test("map and whisper delivery, personal details, mutes, blocking and burst credit", () => {
  const t = setup();
  try {
    const a = t.player(),
      b = t.player(),
      c = t.player(2);
    const chat = (text: string) => a.send({ type: "chat", text, room: a.last("roster").room });
    const whisper = () => a.send({ type: "chat", text: "hello", to: { id: c.id } });
    const lines = (p: typeof a) => p.events.filter((e) => e.type === "line").map((e) => e.scope);
    chat("hello");
    whisper();
    chat("https://example.com");
    chat(a.last("roster").code);
    a.send({ type: "chat", to: { name: "a" }, text: "hello" });
    expect(a.last("notice").text).toContain("More than one");
    b.send({ type: "protect", mode: "mute", id: a.id });
    chat("hello");
    chat("blocked");
    expect(a.last("notice").text).toContain("wait");
    expect(lines(a)).toEqual(["map", "whisper", "map"]);
    expect(lines(b)).toEqual(["map"]);
    expect(lines(c)).toEqual(["whisper"]);
    t.advance(1000);
    c.send({ type: "protect", mode: "block", id: a.id });
    whisper();
    expect(a.last("notice").text).toContain("unavailable");
    expect(lines(c)).toEqual(["whisper"]);
    t.advance(7000);
    const before = lines(a).length;
    for (let i = 0; i < 7; i++) chat("😄".repeat(160));
    expect(a.last("line").text).toBe("😄".repeat(160));
    expect(lines(a).length - before).toBe(6);
    t.advance(999);
    chat("early");
    t.advance(1);
    chat("still early");
    expect(lines(a).length - before).toBe(6);
    t.advance(1000);
    chat("refilled");
    expect(a.last("line").text).toBe("refilled");
  } finally {
    t.close();
  }
});

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "replay both invitation directions, chat and returns against Online",
  async () => {
    const program = loadProgram(DQIX_ROM);
    const t = setup({
      ...rules,
      items: readItems(program.rom, program.modules),
      letters: program.letters,
      equipment: innEquipment(program.modules),
    });
    try {
      const sockets = new Map<string, Socket>(),
        online = new Online(sockets, t.accounts);
      async function boot(file: string) {
        const save = readFileSync(join(DQIX_PARTY_SAVES, file));
        const { id, code } = t.accounts.provision(save);
        const hero = t.accounts.list(id)[0]?.id,
          token = t.accounts.signIn(code);
        if (!hero || !token) throw Error("Missing Hero");
        const game = await Game.open(t.db, program, hero, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
        expect(game.console.game.party_ready(0)).toBeTruthy();
        const events: SocialEvent[] = [];
        const socket = {
          data: { hero, token, game, credit: 6, lastSocial: Date.now(), encoder: { invalidateDrawing() {} } },
          send(text: string) {
            events.push(JSON.parse(text));
            return 1;
          },
          close() {
            throw Error("Original stopped");
          },
        } as unknown as Socket;
        sockets.set(hero, socket);
        online.receive(socket, { type: "online" });
        const p = t.connect({ hero, token });
        return { p, socket, events };
      }
      const a = await boot("1.sav"),
        b = await boot("2.sav");
      online.refresh();
      const c = await boot("3.sav"),
        d = await boot("f0.sav"),
        full = await boot("f1.sav");
      const players = [a, b, c, d, full];
      function compare() {
        for (const { p, events, socket } of players) {
          function facts(messages: (SocialEvent | RoomMessage)[]) {
            return messages.flatMap((m): unknown[] => {
              if (m.type === "ask" || m.type === "dismiss") return [{ ...m, id: 0 }];
              return m.type === "line" || m.type === "notice" ? [m] : [];
            });
          }
          // Never print player data on comparison failure.
          expect(Bun.deepEquals(facts(p.events), facts(events))).toBeTrue();
          expect(p.client.view?.seats.length).toBe(socket.data.visit?.seats.size || 1);
        }
      }
      function run(who: typeof a, action: RoomSocial, elapsed = 6000) {
        setSystemTime(new Date(t.advance(elapsed)));
        const { p, socket, events } = who;
        let original = action;
        if (action.type === "answer") {
          const ask = events.findLast((e) => e.type === "ask");
          if (!ask) throw Error("Missing reference request");
          original = { ...action, id: ask.id };
        }
        if (action.type === "chat" && "room" in action && action.room === p.last("roster").room)
          original = {
            ...action,
            room: socket.data.visit?.room ?? events.findLast((e) => e.type === "roster")?.room ?? "",
          };
        online.receive(socket, original);
        p.send(action);
        compare();
      }
      const invite = { type: "ask", kind: "invite", to: { id: b.p.id } } as const;
      run(a, { type: "chat", text: "hello", room: a.p.last("roster").room });
      run(b, { type: "chat", text: "hello", to: { id: a.p.id } });
      run(b, { type: "chat", text: "https://example.com", to: { id: a.p.id } });
      for (const elapsed of [7000, 0, 0, 0, 0, 0, 0, 999, 1, 1000])
        run(a, { type: "chat", text: "hello", to: { id: b.p.id } }, elapsed);
      run(a, invite);
      run(a, invite);
      run(b, { type: "answer", id: b.p.last("ask").id, accept: false });
      run(a, invite);
      setSystemTime(new Date(t.advance(60000)));
      online.refresh();
      compare();
      run(b, { type: "answer", id: b.p.last("ask").id, accept: true });
      for (const hostEnds of [false, true]) {
        const sender = hostEnds ? b : a,
          receiver = hostEnds ? a : b;
        const before = a.p.last("roster").room;
        run(sender, hostEnds ? { ...invite, kind: "visit", to: { id: a.p.id } } : invite);
        run(receiver, { type: "answer", id: receiver.p.last("ask").id, accept: true });
        const visit = a.socket.data.visit;
        if (!visit) throw Error("No Visit");
        for (let i = 0; i < 800; i++) visit.advance([]);
        run(a, { type: "chat", text: "hello", room: before });
        run(a, { type: "chat", text: "hello", room: a.p.last("roster").room });
        run(a, invite);
        if (hostEnds) {
          for (const next of [c, d, full]) {
            run(a, { ...invite, to: { id: next.p.id } });
            run(next, { type: "answer", id: next.p.last("ask").id, accept: true });
            if (next !== full) for (let i = 0; i < 800; i++) visit.advance([]);
          }
          expect(visit.seats.size).toBe(4);
          expect(full.p.client.view?.seats.length).toBe(1);
        }
        // The reference keeps an ending host until its final frame.
        const actor = hostEnds ? a : b;
        online.receive(actor.socket, { type: "leave" });
        actor.p.send({ type: "leave" });
        for (let i = 0; i < 800 && visit.seats.size; i++) visit.advance([]);
        if (!visit.seats.size) delete a.socket.data.visit;
        compare();
      }
    } finally {
      setSystemTime();
      t.close();
    }
  },
  30000,
);

function innPlayer(t: ReturnType<typeof setup>, n: number, visitors = 0) {
  const credentials = preview(t.accounts, crypto.randomUUID(), 2);
  const save = card(2),
    h = Hero.read(save.subarray(slotSize));
  h.map = 0xc3b5;
  h.profile.set([n, 0, 2], 8);
  h.playerId.fill(n);
  h.canvassed = n + 7;
  h.guestTotal = n + 11;
  const visitor = Hero.read(card(3).subarray(slotSize));
  for (let id = 2; id < 2 + visitors; id++) {
    visitor.playerId.fill(id);
    expect(canvass(h, visitor, { year: 2026, month: 7, day: 1, greeting: false })).toBeTrue();
  }
  save.set(h.seal(), slotSize);
  t.db.query("UPDATE heroes SET save=? WHERE id=?").run(save, credentials.hero);
  return t.connect(credentials);
}

test("two waiting visitors fill two free places on successive inn ticks", () => {
  const t = setup();
  try {
    const owner = innPlayer(t, 1, 28);
    innPlayer(t, 30);
    innPlayer(t, 31);
    t.advance(1000);
    expect(owner.client.view?.guests).toHaveLength(29);
    expect(owner.client.view?.guests?.[0]).toBe(41);
    t.advance(999);
    expect(owner.client.view?.guests).toHaveLength(29);
    t.advance(1);
    expect(owner.client.view?.guests).toHaveLength(30);
    expect(owner.client.view?.guests?.slice(0, 2)).toEqual([42, 41]);
  } finally {
    t.close();
  }
});

test("a full inn restarts exchanges when a dismissal makes room for a waiting visitor", () => {
  const t = setup();
  try {
    const owner = innPlayer(t, 1, 30);
    innPlayer(t, 32);
    t.advance(1000);
    t.advance(1000);
    expect(owner.client.view?.guests).toHaveLength(30);
    owner.client.act({
      type: "dismissGuest",
      revision: owner.last("snapshot").revision,
      number: 13,
      id: "free",
    });
    t.advance(999);
    expect(owner.client.view?.guests).toHaveLength(29);
    t.advance(1);
    expect(owner.client.view?.guests).toHaveLength(30);
    expect(owner.client.view?.guests).toContain(43);
    expect(owner.client.view?.guests).not.toContain(13);
  } finally {
    t.close();
  }
});

test("dismissing an imported guest preserves the original meeting receipt", () => {
  const t = setup();
  try {
    const owner = innPlayer(t, 1, 1);
    expect(owner.client.view?.guests).toEqual([13]);
    owner.client.act({
      type: "dismissGuest",
      revision: owner.last("snapshot").revision,
      number: 13,
      id: "free",
    });
    const visitor = innPlayer(t, 2);
    t.advance(1000);
    expect(visitor.client.view?.guests).toEqual([14]);
    expect(owner.client.view?.guests).toEqual([]);
  } finally {
    t.close();
  }
});

test("the inn respects both mutes, strips contact details and remembers dismissal after reopening", () => {
  const data = { ...rules, letters: ["", "@", "x"] };
  const t = setup(data);
  try {
    const a = innPlayer(t, 1),
      b = innPlayer(t, 2);
    const read = (id: string) => {
      const slot = new Rooms(t.db, data).open(id)?.seats[0]?.slot;
      if (!slot) throw Error("Missing guestbook");
      return Hero.read(slot);
    };
    a.send({ type: "protect", mode: "mute", id: b.id });
    t.advance();
    expect(read(a.id).occupants + read(b.id).occupants).toBe(0);
    a.send({ type: "protect", mode: "allow", id: b.id });
    t.db.exec(
      "CREATE TRIGGER broken BEFORE UPDATE OF slot ON room_seats BEGIN SELECT RAISE(ABORT,'disk error'); END",
    );
    expect(() => t.server.rooms.meet(a.id, b.id, 1)).toThrow("disk error");
    expect(t.db.query("SELECT * FROM canvassed").all()).toHaveLength(0);
    t.db.exec("DROP TRIGGER broken");
    t.advance(1000);
    expect(a.client.view?.guests).toEqual([13]);
    expect(b.client.view?.guests).toEqual([14]);
    expect(read(a.id).guestbook[116]).toBe(2);
    expect(read(b.id).guestbook[116]).toBe(0);
    expect(t.db.query("SELECT * FROM canvassed").all()).toHaveLength(2);
    const request = {
      type: "dismissGuest",
      revision: a.last("snapshot").revision,
      number: 13,
      id: "dismiss",
    } as const;
    a.client.act(request);
    a.client.act(request);
    expect(a.client.view?.guests).toEqual([]);
    expect(a.events.filter((e) => e.type === "event" && e.kind === "dismissed")).toHaveLength(1);
    a.client.act({ ...request, id: "again" });
    expect(a.last("receipt").reason).toBe("choice");
    t.server.stop();
    const cold = new Rooms(t.db, data);
    expect(cold.meet(a.id, b.id, 10000)).toBeUndefined();
    expect(read(a.id).occupants).toBe(0);
    expect(read(a.id).canvassed).toBe(9);
    expect(read(b.id).occupants).toBe(1);
  } finally {
    t.close();
  }
});

test("the total message budget refills and includes repeated online handshakes", () => {
  const t = setup();
  try {
    const codes: number[] = [];
    const peer = {
      ...preview(t.accounts, crypto.randomUUID(), 2),
      send() {},
      close(code: number) {
        codes.push(code);
      },
    };
    t.server.connect(peer);
    for (let i = 0; i < 120; i++) t.server.receive(peer, '{"type":"online"}');
    t.advance(100);
    for (let i = 0; i < 12; i++) t.server.receive(peer, '{"type":"online"}');
    expect(codes).toEqual([]);
    t.server.receive(peer, '{"type":"online"}');
    expect(codes).toEqual([1008]);
  } finally {
    t.close();
  }
});

test("chat, nearby level and Visit roster follow member zero behind a companion", () => {
  const t = setup();
  try {
    const credentials = preview(t.accounts, crypto.randomUUID(), 2);
    const save = card(2),
      h = Hero.read(save.subarray(slotSize));
    h.setRoster(1, Uint8Array.of(2, 0));
    const leader = h.party(0),
      hero = h.party(1);
    leader.nameGlyphs.set([19, 0]);
    leader.vocation = 1;
    leader.levels[1] = 27;
    hero.nameGlyphs.set([20, 0]);
    hero.vocation = 3;
    hero.levels[3] = 16;
    save.set(h.seal(), slotSize);
    t.db.query("UPDATE heroes SET save=? WHERE id=?").run(save, credentials.hero);
    const host = t.connect(credentials),
      guest = t.player(2);
    const identity = { id: host.id, name: "C" };
    expect(guest.last("roster").nearby).toEqual([{ ...identity, level: 16, title: null }]);
    host.send({ type: "chat", text: "hello", room: host.last("roster").room });
    expect(guest.last("line").from).toEqual(identity);
    host.send({ type: "ask", kind: "invite", to: { id: guest.id } });
    expect(guest.last("ask").from).toEqual(identity);
    guest.send({ type: "answer", id: guest.last("ask").id, accept: true });
    expect(guest.last("roster").visit[0]).toEqual({ ...identity, connected: true });
    t.server.disconnect(host.peer);
    expect(guest.last("roster").visit[0]).toEqual({ ...identity, connected: false });
  } finally {
    t.close();
  }
});
