import { expect, setSystemTime, test } from "bun:test";
import { mkdirSync, mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { Reader } from "@dqix/wire/bytes";
import type { MenuFact } from "@dqix/wire/facts";
import type { MenuRequest, Trade } from "@dqix/wire/menu";
import type { ActionReply, ClientMessage } from "@dqix/wire/messages";
import type { SocialEvent } from "@dqix/wire/social";
import { MenuStream, type MenuUpdate } from "../../client/src/game/menu-stream.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { battlePrompt, submitTurn } from "../src/battle.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { start } from "../src/main.ts";
import { menuRevision, readMenu, submitMenu } from "../src/menu.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { resumeSlot } from "../src/save.ts";
import { hostOf, Visit } from "../src/visit.ts";
import { readVitals } from "../src/vitals.ts";
import { approachBoss, atGrotto, bossReady, skillListOpen, warp } from "./grotto.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const withParty = test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES);
const { a, up, left, right, down } = BUTTONS;

type ServerEvent = SocialEvent | MenuUpdate;

function world(disk = false) {
  const program = loadProgram(DQIX_ROM);
  const site = mkdtempSync(join(tmpdir(), "disconnect-"));
  mkdirSync(join(site, "assets"));
  const path = disk ? join(site, "play.sqlite") : ":memory:";
  const db = openDatabase(path);
  const accounts = new Accounts(db);
  let server: ReturnType<typeof start> | undefined;
  async function ready(name: string, prepare?: (save: Uint8Array) => Buffer) {
    const source = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
    const save = prepare ? prepare(source) : source;
    const { id, code } = accounts.provision(save);
    const hero = accounts.list(id)[0]?.id;
    if (!hero) throw new Error("Missing Hero");
    const game = await Game.open(db, program, hero, save);
    for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
      game.advance({ buttons: i % 60 < 4 ? a : 0 });
    expect(game.console.game.party_ready(0)).toBe(1);
    return { game, hero, save, code };
  }

  function local() {
    server ??= start(program, accounts, { site, port: 0 });
    return server.url;
  }
  function connect({ hero, code }: Awaited<ReturnType<typeof ready>>, { origin } = local()) {
    const socket = new WebSocket(`${origin.replace("http", "ws")}/game?hero=${hero}`, {
      headers: { origin, cookie: `session=${accounts.signIn(code)}` },
    });
    socket.binaryType = "arraybuffer";
    const send = (message: ClientMessage) => socket.send(JSON.stringify(message));
    const closed = new Promise<number>((resolve) => {
      socket.onclose = (event) => resolve(event.code);
    });
    const stream = new MenuStream();
    const events: ServerEvent[] = [];
    const frames: number[] = [];
    socket.onopen = () => send({ type: "online" });
    socket.onmessage = ({ data }) => {
      if (typeof data === "string") {
        const e: SocialEvent | MenuFact | ActionReply = JSON.parse(data);
        events.push(e.type === "menuOffer" || e.type === "actionReply" ? stream.receive(e) : e);
      } else frames.push(new Reader(new Uint8Array(data)).number());
    };
    async function wait(check: (event: ServerEvent) => boolean) {
      for (let i = 0; i < 500; i++) {
        const index = events.findIndex(check);
        if (index >= 0) return events.splice(0, index + 1).at(-1);
        if (socket.readyState === WebSocket.CLOSED) throw new Error(`Closed: ${await closed}`);
        await Bun.sleep(10);
      }
      throw new Error("Missing server event");
    }
    return {
      send,
      wait,
      frames,
      closed,
      close: () => {
        socket.close();
        return closed;
      },
    };
  }
  const frame = (hero: string) =>
    db.query<{ frame: number }, [string]>("SELECT frame FROM games WHERE hero=?").get(hero)?.frame ?? -1;
  async function leaveAlone(player: Awaited<ReturnType<typeof ready>>, missing: number) {
    const active = connect(player);
    await active.wait((e) => e.type === "roster" && e.visit[missing]?.connected === false);
    active.send({ type: "leave" });
    await active.wait((e) => e.type === "roster" && !e.visit.length);
    await active.close();
  }
  return {
    db,
    program,
    site,
    path,
    ready,
    connect,
    leaveAlone,
    frame,
    async stop() {
      await server?.stop();
      db.close();
      rmSync(site, { recursive: true });
    },
  };
}

withParty(
  "a heartbeat after a stall resumes walking without pressing A again, solo and in both Visit seats",
  async () => {
    const w = world();
    try {
      const solo = await w.ready("t0");
      const host = await w.ready("f0");
      const guest = await w.ready("f1");
      const group = Visit.start(host.game, guest.game);
      for (let i = 0; i < 600; i++) group.advance([]);
      group.checkpoint();
      const seats = [solo, host, guest].map((player) => ({ ...w.connect(player), hero: player.hero }));
      await Promise.all(seats.map((s) => s.wait((e) => e.type === "roster")));
      const held = w.db.query<{ buttons: number }, [string]>(`
        SELECT json_extract(coalesce((SELECT pressed FROM inputs WHERE hero=games.hero
          ORDER BY frame DESC LIMIT 1), held), '$.buttons') AS buttons FROM games WHERE hero=?`);
      const check = async (buttons: number) => {
        const sample = () => seats.map((s) => held.get(s.hero)?.buttons);
        for (let i = 0; i < 50 && !sample().every((n) => n === buttons); i++) await Bun.sleep(10);
        expect(sample()).toEqual([buttons, buttons, buttons]);
      };
      for (const seat of seats) seat.send({ type: "input", number: 1, buttons: left | a });
      await check(left | a);
      await Bun.sleep(1000);
      await check(0);
      for (const seat of seats) seat.send({ type: "heartbeat" });
      // The worker stays alive even if the page stops sampling the stick.
      await Bun.sleep(200);
      expect(seats.map((s) => held.get(s.hero)?.buttons)).toEqual([0, 0, 0]);
      for (const seat of seats) seat.send({ type: "heartbeat", held: true });
      await check(left);
      for (const seat of seats) seat.send({ type: "input", number: 2, buttons: 0 });
      await check(0);
      await Promise.all(seats.map((s) => s.close()));
    } finally {
      await w.stop();
    }
  },
  15000,
);

withParty(
  "a second copy of the host cannot replace a Visit on the same frame",
  async () => {
    const w = world();
    try {
      const host = await w.ready("f0"),
        guest = await w.ready("1"),
        other = await w.ready("2");
      const stale = await Game.open(w.db, w.program, host.hero, host.save);
      Visit.start(host.game, guest.game);
      expect(() => {
        Visit.start(stale, other.game);
      }).toThrow("UNIQUE");
      expect(hostOf(w.db, guest.hero)).toBe(host.hero);
      expect(hostOf(w.db, other.hero)).toBeUndefined();
    } finally {
      await w.stop();
    }
  },
  15000,
);

withParty(
  "another process can write to the database during a Visit",
  async () => {
    const w = world(true);
    try {
      const host = await w.ready("f0"),
        guest = await w.ready("1");
      Visit.start(host.game, guest.game);
      const group = await Visit.open(w.db, w.program, host.hero);
      const write = `import { Database } from "bun:sqlite";
        const db = new Database(${JSON.stringify(w.path)});
        db.exec("PRAGMA busy_timeout=5000; CREATE TABLE other (n)");
        console.log("ready");
        for (;; Bun.sleepSync(1)) db.exec("INSERT INTO other VALUES (1)");`;
      const writer = Bun.spawn([process.execPath, "-e", write], { stdout: "pipe", stderr: "inherit" });
      try {
        await writer.stdout.getReader().read();
        for (let i = 0; i < 600; i++) group.advance([]);
      } finally {
        writer.kill("SIGKILL");
        await writer.exited;
      }
    } finally {
      await w.stop();
    }
  },
  30000,
);

withParty(
  "a Visit survives crashes during join and departure, repeated takeovers and simultaneous loss",
  async () => {
    const w = world(true);
    try {
      const host = await w.ready("f0"),
        guest = await w.ready("1"),
        other = await w.ready("2");
      Visit.start(host.game, guest.game);
      async function crashAfter(play: (url: URL) => Promise<void>) {
        const child = Bun.spawn([process.execPath, join(import.meta.dir, "../src/main.ts")], {
          cwd: w.site,
          env: {
            DQIX_DB: w.path,
            DQIX_SITE: w.site,
            PORT: "0",
            DQIX_ROM: resolve(DQIX_ROM),
            DQIX_BUILD: resolve(process.env.DQIX_BUILD ?? join(import.meta.dir, "../../game/build")),
            ...(process.env.DQIX_SHOP && { DQIX_SHOP: resolve(process.env.DQIX_SHOP) }),
          },
          stdout: "pipe",
          stderr: "inherit",
        });
        try {
          const first = await child.stdout.getReader().read();
          const url = new URL(new TextDecoder().decode(first.value).trim());
          await play(url);
        } finally {
          child.kill("SIGKILL");
          await child.exited;
        }
      }
      await crashAfter(async (url) => {
        const phone = w.connect(guest, url);
        for (let i = 0; i < 500 && !phone.frames.length; i++) await Bun.sleep(10);
        expect(phone.frames[0]).toBe(guest.game.frame + 1);
      });
      const group = await Visit.open(w.db, w.program, host.hero);
      expect(group.host.frame - host.game.frame).toBe(w.frame(guest.hero) - guest.game.frame);
      expect(group.host.console.game.party_field_ready()).toBe(0);
      for (let i = 0; i < 300; i++) group.advance([]);
      expect(group.join(other.game)).toBe(2);
      for (let i = 0; i < 300; i++) group.advance([]);
      await crashAfter(async (url) => {
        const together = (e: ServerEvent) =>
          e.type === "roster" && e.visit.length === 3 && e.visit.every((m) => m.connected);
        let primary = w.connect(host, url),
          visitor = w.connect(guest, url);
        const last = w.connect(other, url);
        await last.wait(together);
        for (let i = 0; i < 3; i++) {
          const next = w.connect(host, url),
            replacement = w.connect(guest, url);
          expect(await Promise.all([primary.closed, visitor.closed])).toEqual([4002, 4002]);
          await Promise.all([next.wait(together), replacement.wait(together)]);
          expect(next.frames[0]).toBeGreaterThan(primary.frames.at(-1) ?? 0);
          expect(replacement.frames[0]).toBeGreaterThan(visitor.frames.at(-1) ?? 0);
          primary = next;
          visitor = replacement;
        }
        await Promise.all([primary.close(), visitor.close(), last.close()]);
        const frames = () => [host, guest, other].map((p) => w.frame(p.hero));
        const stopped = frames();
        await Bun.sleep(80);
        expect(frames()).toEqual(stopped);
        // The socket close handshake can finish before the server commits all three snapshots.
        const pending = w.db.query("SELECT 1 FROM games WHERE frame<>checkpoint");
        for (let i = 0; i < 500 && pending.get(); i++) await Bun.sleep(10);
        expect(pending.get()).toBeNull();
        expect(frames()).toEqual(stopped);
        expect(w.db.query("SELECT 1 FROM inputs").get()).toBeNull();
        const returning = w.connect(guest, url);
        await returning.wait((e) => e.type === "roster" && e.visit.filter((m) => m.connected).length === 1);
        expect(returning.frames[0]).toBe((stopped[1] ?? 0) + 1);
        returning.send({ type: "leave" });
        await returning.wait((e) => e.type === "notice" && e.text.includes("back"));
      });
      expect(hostOf(w.db, guest.hero)).toBeUndefined();
      const remaining = await Visit.open(w.db, w.program, host.hero);
      expect([...remaining.seats.keys()]).toEqual([0, 2]);
      const back = w.connect(host);
      await back.wait((e) => e.type === "roster" && e.visit.length === 2 && e.visit[1]?.connected === false);
      back.send({ type: "leave" });
      await back.wait((e) => e.type === "notice" && e.text === "You ended the Visit.");
      await back.wait((e) => e.type === "roster" && !e.visit.length);
      await back.close();
      for (const player of [host, guest, other]) {
        expect(hostOf(w.db, player.hero)).toBeUndefined();
        const solo = await Game.open(w.db, w.program, player.hero, player.save);
        expect(solo.console.game.party_ready(0)).toBe(1);
      }
    } finally {
      await w.stop();
    }
  },
  30000,
);

function enterBattle(group: Visit) {
  const path = [left, left | up, right | up, right | down, right, right | up, right, up];
  for (let i = 0; i < 600; i++) group.advance([]);
  for (let i = 0; i < 800 && group.host.console.memory[0x02108eac] === 255; i++) {
    const buttons = path[Math.floor(i / 80) % path.length] ?? 0;
    group.advance([{ buttons }, { buttons }]);
  }
}

function rewards({ console: { view } }: Game) {
  const word = (at: number) => view.getUint32(at, true);
  const state = 0x020f33d8;
  const hero = word(word(state + 8 + 4 * word(state + 0x3ac)) + 0x150);
  return { gold: word(state + 0x2a04 + 0xf6c), xp: word(hero + 0x138 + 4 * word(hero + 0x950)) };
}

async function atShop(w: ReturnType<typeof world>, together: boolean) {
  setSystemTime(new Date(1760000000000));
  const merchant = (save: Uint8Array) => warp(save, 1103, -13598, 1802, 0);
  const host = await w.ready("f0", merchant);
  const guest = await w.ready("f1", merchant);
  const visit = Visit.start(host.game, guest.game);
  for (let i = 0; i < 600; i++) visit.advance([]);
  if (together) {
    visit.join((await w.ready("f2", merchant)).game);
    for (let i = 0; i < 600; i++) visit.advance([]);
  }
  for (let i = 0; i < 400; i++) {
    const walk = (steps: number) =>
      i < steps ? right | down : i >= 45 && i < 64 ? right : i > 110 && i % 25 < 4 ? a : 0;
    const hostReady = !together || host.game.console.game.shop_root();
    const guestReady = guest.game.console.game.shop_root();
    if (hostReady && guestReady) return { host, guest, visit };
    visit.advance([{ buttons: hostReady ? 0 : walk(21) }, { buttons: guestReady ? 0 : walk(16) }]);
  }
  throw Error("Did not reach the merchant");
}

withParty(
  "two shoppers sell their last copies independently and the guest equips only their own Hero",
  async () => {
    const w = world();
    try {
      const { host, guest, visit } = await atShop(w, true);
      const c = guest.game.console;
      const before = readMenu(host.game.console);
      const stack = before?.bag.find((s) => s.count === 1 && before.shop?.sales[s.item]);
      if (!stack || !before?.shop) throw Error("Missing test item");
      const { item } = stack;
      // Give the guest's last copy to their Hero so a sale has to name a slot.
      expect(c.game.field_transfer(4, 0, item, 1, 0)).toBe(1);
      const events: MenuUpdate[] = [];
      const stream = new MenuStream();
      const channel = new MenuChannel(guest.game, (event) => {
        if (event.type !== "battlePrompt") events.push(stream.receive(event));
      });
      function offer() {
        const state = events.at(-1)?.state;
        if (!state) throw Error("Missing offer");
        return state;
      }
      const tick = () => {
        visit.advance([{ buttons: 0 }, channel.input({ buttons: 0 }, visit.room)]);
        channel.publish(visit.room);
      };
      for (let i = 0; i < 20; i++) tick();
      function act(action: Trade, revision = offer().revision) {
        const id = crypto.randomUUID();
        channel.receive({ type: "menu", id, revision, action });
        tick();
        const reply = events.at(-1);
        if (reply?.type !== "actionReply" || reply.id !== id) throw Error("Missing receipt");
        return reply.reason;
      }
      const { menu } = offer();
      const gear = menu.shop?.stock.find((r) => r.slot && !r.choices[0]?.refusal);
      const sale = menu.shop?.sales[item];
      if (!gear || !sale) throw Error("Missing guest offers");
      expect(menu.bag.some((s) => s.item === item)).toBeFalse();
      const sell = (member: number): Trade => ({ kind: "sell", from: { member, index: 0, item }, count: 1 });
      expect(act(sell(0))).toBe("choice");
      const current = offer().revision;
      visit.advance([submitMenu({ kind: "sell", from: { member: "bag", item }, count: 1 })]);
      expect(readMenu(host.game.console)?.bag.some((s) => s.item === item)).toBeFalse();
      expect(act(sell(1), current)).toBeUndefined();
      expect(act(sell(1), current)).toBe("stale");
      expect(offer().menu.gold).toBe(menu.gold + sale.price);
      expect(offer().menu.members[0]?.held.map((h) => h.item)).toEqual(
        menu.members[0]?.held.slice(1).map((h) => h.item),
      );
      const buy = (member: number): Trade => ({
        kind: "buy",
        item: gear.item,
        count: 1,
        recipient: "bag",
        equip: [member],
      });
      expect(act(buy(0))).toBe("member");
      const browsing = menuRevision(host.game.console);
      const buying = menuRevision(c);
      expect(act(buy(1))).toBeUndefined();
      expect(menuRevision(c)).not.toBe(buying);
      // A new merchant offer would throw the other shopper back to the greeting.
      for (let i = 0; i < 20; i++) {
        tick();
        expect(menuRevision(host.game.console)).toBe(browsing);
      }
      visit.leave(2);
      expect(act(buy(1))).toBe("stale");
      expect(offer().menu.gold).toBe(menu.gold + sale.price - gear.price);
      expect(offer().menu.members[0]?.equipment.find((e) => e.slot === gear.slot)?.item).toBe(gear.item);
      const after = readMenu(host.game.console);
      expect(after?.gold).toBe(before.gold + sale.price);
      expect(after?.members[0]?.equipment).toEqual(before.members[0]?.equipment);
    } finally {
      setSystemTime();
      await w.stop();
    }
  },
  15000,
);

withParty(
  "a guest buys only for their own Hero while the host tries to end the Visit",
  async () => {
    const w = world();
    try {
      const { host, guest } = await atShop(w, false);
      setSystemTime();
      const leader = w.connect(host),
        buyer = w.connect(guest);
      await leader.wait((e) => e.type === "roster" && !!e.visit[1]?.connected);
      buyer.send({ type: "menus" });
      const offer = await buyer.wait((e) => e.type === "menuState" && !!e.state?.menu.shop);
      if (offer?.type !== "menuState" || !offer.state) throw Error("Missing guest offer");
      leader.send({ type: "leave" });
      const wait = await leader.wait((e) => e.type === "notice");
      expect(wait).toEqual({
        type: "notice",
        text: `Wait for ${guest.game.profile?.name} to finish shopping.`,
      });
      const { menu, revision } = offer.state;
      const row = menu.shop?.stock[0];
      if (!row) throw Error("Missing stock");
      expect(menu.members.map((m) => m.id)).toEqual([1]);
      const action = { kind: "buy" as const, item: row.item, count: 1, equip: [] };
      buyer.send({ type: "menu", revision, id: "other", action: { ...action, recipient: 0 } });
      const denied = await buyer.wait((e) => e.type === "actionReply" && e.id === "other");
      if (denied?.type !== "actionReply" || !denied.state) throw Error("Missing refusal");
      expect(denied.reason).toBe("member");
      const buy: MenuRequest = {
        type: "menu",
        id: "own",
        revision: denied.state.revision,
        action: { ...action, recipient: "bag" },
      };
      buyer.send(buy);
      leader.send({ type: "leave" });
      await leader.wait((e) => e.type === "notice" && e.text.includes("finish shopping"));
      const receipt = await buyer.wait((e) => e.type === "actionReply" && e.id === buy.id);
      if (receipt?.type !== "actionReply" || !receipt.state) throw Error("Missing receipt");
      expect(receipt.reason).toBeUndefined();
      expect(receipt.state.menu.gold).toBe(menu.gold - row.price);
      expect(hostOf(w.db, guest.hero)).toBe(host.hero);
      await buyer.close();
      await leader.wait((e) => e.type === "roster" && e.visit[1]?.connected === false);
      leader.send({ type: "leave" });
      // The purchase is newer than the progress that would go home.
      await leader.wait((e) => e.type === "notice" && e.text.includes("finish shopping"));
      expect(hostOf(w.db, guest.hero)).toBe(host.hero);
      const back = w.connect(guest);
      await back.wait((e) => e.type === "roster" && !!e.visit[1]?.connected);
      back.send({ type: "menus" });
      await back.wait((e) => e.type === "menuState" && !!e.state?.menu.shop);
      back.send(buy);
      const replay = await back.wait((e) => e.type === "actionReply" && e.id === buy.id);
      if (replay?.type !== "actionReply" || !replay.state) throw Error("Missing retry receipt");
      expect(replay.reason).toBeUndefined();
      expect(replay.state.menu.gold).toBe(menu.gold - row.price);
      const count = (bag: typeof menu.bag) => bag.find((s) => s.item === row.item)?.count ?? 0;
      expect(count(replay.state.menu.bag)).toBe(count(menu.bag) + 1);
      await back.close();
      await leader.close();
    } finally {
      setSystemTime();
      await w.stop();
    }
  },
  15000,
);

function multiplayer(game: Game) {
  const at = 0x020f33d8 + 0x7544;
  const { view } = game.console;
  return view.getUint16(at, true) * 3600 + view.getUint8(at + 2) * 60 + view.getUint8(at + 3);
}

for (const missing of [0, 1] as const) {
  const role = missing ? "guest" : "host";
  withParty(
    `a lost ${role} invalidates old turn offers and earns one battle reward`,
    async () => {
      const w = world();
      try {
        setSystemTime(new Date(1760000000000));
        const host = await w.ready("f0"),
          guest = await w.ready("f1");
        const players = [host, guest] as const;
        const present = missing ? 0 : 1;
        const joined = players.map((p) => multiplayer(p.game));
        const before = players.map((p) => rewards(p.game));
        let group = Visit.start(host.game, guest.game);
        enterBattle(group);
        const confirm = (slot: number, i: number) =>
          group.advance(players.map((_, s) => ({ buttons: s === slot && i % 20 < 5 ? a : 0 })));
        for (let i = 0; i < 700 && !group.canSuspend([missing]); i++) confirm(present, i);
        expect(group.canSuspend([missing])).toBe(true);
        setSystemTime();
        const active = w.connect(players[present]);
        const offer = async () => {
          const event = await active.wait((e) => e.type === "roster" && !!e.continueTurn);
          if (event?.type !== "roster" || !event.continueTurn) throw new Error("No offer");
          return event.continueTurn;
        };
        const stale = await offer();
        const gone = w.connect(players[missing]);
        await active.wait((e) => e.type === "roster" && e.visit.every((m) => m.connected) && !e.continueTurn);
        await gone.close();
        const turn = await offer();
        expect(turn).not.toBe(stale);
        const refused = () => active.wait((e) => e.type === "notice" && e.text.includes("changed"));
        active.send({ type: "continue", turn: stale });
        await refused();
        active.send({ type: "continue", turn });
        active.send({ type: "continue", turn });
        await refused();
        await active.close();
        const resume = () => Visit.open(w.db, w.program, host.hero);
        group = await resume();
        expect(group.canSuspend([missing])).toBe(false);
        for (let i = 0; i < 900 && !group.seats.get(present)?.console.game.party_field_ready(); i++)
          confirm(present, i);
        const totals = () => Array.from(group.seats.values(), rewards);
        const earned = totals();
        expect(earned).toEqual(before.map(({ gold, xp }) => ({ gold: gold + 18, xp: xp + 14 })));
        expect(group.seats.get(present)?.console.game.party_field_ready()).toBe(1);
        // Only a missing guest would prevent the other Hero from leaving.
        expect(group.seats.get(missing)?.console.game.party_field_ready()).toBe(missing === 1 ? 1 : 0);
        if (missing) await w.leaveAlone(host, missing);
        else {
          // Leave on the first controllable frame. A stale transfer here used
          // to discard the returning guest's gold and XP from the whole fight.
          group.leave(1);
          group = await resume();
          for (let i = 0; i < 900 && group.seats.size; i++) confirm(missing, i);
          expect(group.seats.size).toBe(0);
        }
        const elapsed: number[] = [];
        for (const [slot, player] of players.entries()) {
          const solo = await Game.open(w.db, w.program, player.hero, player.save);
          elapsed.push(multiplayer(solo) - (joined[slot] ?? 0));
          expect(earned[slot]).toEqual(rewards(solo));
        }
        expect(elapsed[1]).toBeGreaterThan(0);
        expect(Math.max(...elapsed) - Math.min(...elapsed)).toBeLessThanOrEqual(1);
      } finally {
        setSystemTime();
        await w.stop();
      }
    },
    20000,
  );

  for (const prompt of [false, true]) {
    withParty(
      `leaving during the offline ${role}'s inn ${prompt ? "choice" : "dialogue"} makes no decision`,
      async () => {
        const w = world();
        try {
          const host = await w.ready("2"),
            guest = await w.ready("1");
          const before = multiplayer(guest.game);
          const group = Visit.start(host.game, guest.game);
          for (let i = 0; i < 600; i++) group.advance([]);
          // The host hears the special guest announcement before the menu opens.
          const pages = prompt ? 3 : 1;
          for (let i = 0; i < 150 * pages + 250; i++) {
            const buttons = i < 40 ? up : i <= 150 * pages + 4 && i % 150 < 5 ? a : 0;
            group.advance([{ buttons: missing ? 0 : buttons }, { buttons: missing ? buttons : 0 }]);
          }
          const talking = (visit: Visit) => {
            const c = visit.seats.get(missing)?.console;
            if (!c) throw new Error("Missing speaker");
            expect(readVitals(c, true)?.battle).toBe(false);
            expect(readVitals(c)).toBeNull();
            return c.view.getUint32(c.view.getUint32(0x0210781c, true) + 0x9a0, true);
          };
          const message = talking(group);
          expect(message).toBe(prompt ? 3 : 1);
          const active = w.connect(missing ? host : guest);
          await active.wait(
            (e) => e.type === "roster" && !e.continueTurn && e.visit[missing]?.connected === false,
          );
          active.send({ type: "leave" });
          await active.wait((e) => e.type === "roster" && !e.visit.length);
          await active.close();
          if (missing) {
            // The host ended the Visit, so neither the choice nor any
            // transaction in that conversation should have been taken.
            expect(hostOf(w.db, guest.hero)).toBeUndefined();
            const home = await Game.open(w.db, w.program, guest.hero, guest.save);
            // Count the offline conversation too, beyond the last safe field snapshot.
            const elapsed = multiplayer(home) - before;
            expect(elapsed).toBeGreaterThanOrEqual(Math.floor((850 + 150 * pages) / 60));
            expect(elapsed).toBeLessThanOrEqual(Math.ceil((850 + 150 * pages) / 60) + 1);
            expect(home.console.game.party_ready(0)).toBe(1);
            expect(readVitals(home.console)?.members[0]?.level).toBe(
              readVitals(guest.game.console, true)?.members[0]?.level,
            );
            return;
          }
          const resumed = await Visit.open(w.db, w.program, host.hero);
          expect(talking(resumed)).toBe(message);
          expect(resumed.seats.size).toBe(1);
          for (let i = 0; i < 700 && !resumed.seats.get(missing)?.console.game.party_field_ready(); i++) {
            const buttons = i % 30 < 4 ? BUTTONS.b : 0;
            resumed.advance([{ buttons: missing ? 0 : buttons }, { buttons: missing ? buttons : 0 }]);
          }
          expect(resumed.seats.get(missing)?.console.game.party_field_ready()).toBe(1);
        } finally {
          await w.stop();
        }
      },
      15000,
    );
  }
}

for (const [missing, timing] of [
  [0, "before the first command"],
  [1, "before the first command"],
  [0, "after the winning command"],
  [0, "after choosing No"],
  [0, "after choosing Yes"],
  [0, "after the boss levels up"],
] as const) {
  const role = missing ? "guest" : "host";
  const submitted = timing !== "before the first command";
  const leveled = timing === "after the boss levels up";
  const donate = timing === "after choosing Yes" || leveled;
  withParty(
    `a legacy boss can be defeated and left without the missing ${role} ${timing}`,
    async () => {
      const w = world();
      try {
        setSystemTime(new Date(1760000000000));
        const host = await w.ready("f0", (save) => bossReady(atGrotto(save))),
          guest = await w.ready("f1", bossReady);
        const players = [host, guest] as const;
        const present = missing ? 0 : 1;
        const earned = players.map(({ game }, slot) => {
          const { gold, xp } = rewards(game);
          return { gold: gold + 2490, xp: donate && slot === 0 ? xp : xp + 34419 };
        });
        let group = Visit.start(host.game, guest.game);
        approachBoss(group);
        for (const { game } of players) {
          expect(game.console.view.getUint16(0x020fb3f0, true)).toBe(41101);
          expect(readVitals(game.console, true)?.battle).toBe(true);
        }
        const message = ({ console: { view } }: Game) =>
          view.getUint32(view.getUint32(0x0210781c, true) + 0x9a0, true);
        const map = 0x020f33d8 + 0x6450;
        const level = group.host.console.view.getUint8(map + 24);
        if (submitted) {
          // Both play until victory. The guest then waits for the host to release the rewards.
          const word = (at: number) => group.host.console.view.getUint32(at, true);
          const scene = word(word(word(0x020f33d8) + 0x3718) + 0x6ac);
          for (let i = 0; i < 12000 && word(scene + 0xea8) !== 9; i++)
            group.advance(players.map(() => ({ buttons: i % 20 < 4 ? a : 0 })));
          expect(word(scene + 0xea8)).toBe(9);
          if (timing !== "after the winning command") {
            // Once the host dismisses victory, even the text leading up to
            // the donation prompt must wait for the host.
            for (let i = 0; i < 900 && message(group.host) !== 6; i++) {
              const step = word(scene + 0xeac);
              const dismissed = step === 3 && word(word(0x021ffefc)) === 2;
              if (dismissed || step === 4) expect(group.canSuspend([0])).toBe(false);
              group.advance([{ buttons: i % 20 < 4 ? a : 0 }]);
            }
            expect(message(group.host)).toBe(6);
            expect(group.suspend([0])).toBe(false);
            for (let i = 0; i < 60; i++) group.advance([{ buttons: donate && i >= 30 && i < 34 ? up : 0 }]);
            expect(group.suspend([0])).toBe(false);
            // Yes requires a second dismissal before the game updates the map.
            for (let i = 0; i < 240; i++)
              group.advance([{ buttons: i < 4 || (leveled && i >= 150 && i < 154) ? a : 0 }]);
            expect(group.host.console.view.getUint8(map + 24)).toBe(level + Number(leveled));
          }
        }
        for (let i = 0; i < 600; i++)
          group.advance(players.map((_, slot) => ({ buttons: slot !== missing && i % 20 < 4 ? a : 0 })));
        if (submitted) {
          expect(Array.from(group.seats.values(), message)).toEqual([leveled ? 1 : 3, 3]);
        } else {
          const commands = Array.from(group.seats.values(), (g) => readVitals(g.console, true)?.active);
          expect(commands).toEqual(missing ? [-1, 1] : [0, -1]);
        }
        expect(group.canSuspend([missing])).toBe(true);
        setSystemTime();
        const active = w.connect(players[present]);
        const offer = await active.wait((e) => e.type === "roster" && !!e.continueTurn);
        if (offer?.type !== "roster" || !offer.continueTurn) throw new Error("No offer");
        expect(offer.visit[missing]?.connected).toBe(false);
        active.send({ type: "leave" });
        await active.wait((e) => e.type === "notice" && e.text.includes("battles"));
        active.send({ type: "continue", turn: offer.continueTurn });
        active.send({ type: "continue", turn: offer.continueTurn });
        await active.wait((e) => e.type === "notice" && e.text.includes("changed"));
        await active.close();
        const resume = () => Visit.open(w.db, w.program, host.hero);
        group = await resume();
        expect(group.canSuspend([missing])).toBe(false);
        const play = (buttons: number) =>
          group.advance(players.map((_, slot) => ({ buttons: slot === present ? buttons : 0 })));
        let offeredDonation = false;
        let turns = 1;
        for (let i = 0; i < 15000; i++) {
          if (group.canSuspend([missing])) {
            expect(group.suspend([missing])).toBe(true);
            expect(group.suspend([missing])).toBe(false);
            turns++;
          }
          const player = group.seats.get(present);
          if (!player) throw new Error("Missing player");
          if (message(player) === 6 && readVitals(player.console, true)?.battle) {
            expect(group.canSuspend([0])).toBe(false);
            offeredDonation = true;
          }
          if (player.console.game.party_field_ready()) break;
          play(i % 20 < 4 ? a : 0);
        }
        if (submitted) expect(turns).toBe(1);
        else expect(turns).toBeGreaterThan(1);
        // The boss takes XP from seat zero. Only the host may get the offer.
        expect(offeredDonation).toBe(!!missing);
        // The next prompt belongs to the field. Only the online Hero exits it.
        for (let i = 0; i < 180; i++) group.advance([]);
        expect(Array.from(group.seats.values(), message)).toEqual([6, 6]);
        for (let i = 0; i < 120; i++) play(i % 20 < 4 ? BUTTONS.b : 0);
        group = await resume();
        expect(Array.from(group.seats.values(), message)).toEqual(missing ? [0, 6] : [6, 0]);
        expect(Array.from(group.seats.values(), rewards)).toEqual(earned);
        // Only a confirmed donation trades the host's XP for one level.
        expect(group.host.console.view.getUint8(map) & 7).toBe(4);
        expect(group.host.console.view.getUint8(map + 24)).toBe(level + Number(donate));
        const bestTurns = group.host.console.view.getUint16(map + 26, true);
        if (donate) expect(bestTurns).toBe(0);
        else expect(bestTurns).toBeGreaterThan(0);
        await w.leaveAlone(players[present], missing);
        expect(hostOf(w.db, guest.hero)).toBeUndefined();
        expect(earned[1]).toEqual(rewards(await Game.open(w.db, w.program, guest.hero, guest.save)));
        if (missing) {
          expect(hostOf(w.db, host.hero)).toBeUndefined();
          expect(earned[0]).toEqual(rewards(await Game.open(w.db, w.program, host.hero, host.save)));
        } else {
          const soloHost = await resume();
          expect(soloHost.seats.size).toBe(1);
          expect(message(soloHost.host)).toBe(6);
          expect(earned[0]).toEqual(rewards(soloHost.host));
        }
      } finally {
        setSystemTime();
        await w.stop();
      }
    },
    40000,
  );
}

// Put the reference guest one XP short of level 92.
function nearLevel(save: Uint8Array) {
  const copy = Buffer.from(save);
  const offset = resumeSlot(save);
  if (offset === null) throw new Error("Missing save");
  const slot = copy.subarray(offset);
  const hero = 136 + 572 * slot.readUInt8(7572);
  slot.writeUInt32LE(4639408, hero + 0x1c + 4 * slot.readUInt32LE(hero + 0x50));
  slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
  return copy;
}

function skills({ console: { view } }: Game) {
  const word = (at: number) => view.getUint32(at, true);
  const state = 0x020f33d8;
  const hero = word(word(state + 8 + 4 * word(state + 0x3ac)) + 0x150);
  return {
    level: view.getUint16(hero + 0x16c + 2 * word(hero + 0x950), true),
    points: view.getUint16(hero + 0x564, true),
    spent: Array.from(new Uint8Array(view.buffer, hero + 0x464, 27)),
    learned: Array.from(new Uint8Array(view.buffer, hero + 0x8ec, 36)),
  };
}

function accolades({ console: { view, memory } }: Game) {
  const records = 0x020f33d8 + 0x7540;
  return {
    bits: memory.slice(records - 0x3c, records),
    count: view.getUint32(records + 0x10, true) & 0x1ff,
    other: view.getUint32(records + 0x10, true) >>> 9,
  };
}

for (const timing of ["after a winning command", "at skill allocation", "after learning a skill"]) {
  const allocation = timing !== "after a winning command";
  withParty(
    `a guest lost ${timing} keeps all level rewards`,
    async () => {
      const w = world();
      try {
        setSystemTime(new Date(1760000000000));
        const host = await w.ready("f0"),
          guest = await w.ready("f1", nearLevel);
        const before = skills(guest.game);
        const awards = accolades(guest.game);
        const { gold, xp } = rewards(guest.game);
        let group = Visit.start(host.game, guest.game);
        enterBattle(group);
        for (let i = 0; i < 1200; i++) {
          const buttons = i % 20 < 4 ? a : 0;
          group.advance([
            { buttons: host.game.console.game.party_field_ready() ? 0 : buttons },
            { buttons: (allocation ? !skillListOpen(guest.game.console) : i < 420) ? buttons : 0 },
          ]);
        }
        expect(host.game.console.game.party_field_ready()).toBe(1);
        expect(readVitals(guest.game.console, true)?.battle).toBe(true);
        expect(skills(guest.game).level).toBe(before.level + Number(allocation));
        expect(group.canSuspend([])).toBe(false);
        expect(group.canSuspend([0])).toBe(false);
        expect(group.canSuspend([1])).toBe(true);
        let expected = { ...before, level: before.level + 1, points: before.points + 2 };
        if (allocation) {
          expect(skillListOpen(guest.game.console)).toBe(true);
          const adjust = (key: number) => {
            for (let i = 0; i < 24; i++) group.advance([{ buttons: 0 }, { buttons: i < 3 ? key : 0 }]);
          };
          adjust(right);
          expect(group.suspend([1])).toBe(false);
          if (timing === "after learning a skill") {
            for (let i = 1; i < 8; i++) adjust(right);
            adjust(up);
            adjust(a);
            // Only the guest can confirm the pending allocation.
            expect(group.suspend([1])).toBe(false);
            expect(skills(guest.game)).toEqual(expected);
            adjust(a);
            adjust(a);
            for (let i = 0; i < 900; i++) group.advance([]);
            const learned = skills(guest.game);
            expect(learned.points).toBe(expected.points - 8);
            expect(learned.spent).not.toEqual(before.spent);
            expect(learned.learned).not.toEqual(before.learned);
            expected = learned;
            // This allocation earns two accolades after the skill text.
            for (const id of [171, 172]) {
              const byte = id >> 3;
              const mask = 1 << (id & 7);
              const old = awards.bits[byte] ?? 0;
              expect(old & mask).toBe(0);
              awards.bits[byte] = old | mask;
              awards.count++;
            }
          } else adjust(left);
          expect(group.canSuspend([1])).toBe(true);
        }
        setSystemTime();
        const active = w.connect(host);
        const offer = await active.wait((e) => e.type === "roster" && !!e.continueTurn);
        if (offer?.type !== "roster" || !offer.continueTurn) throw new Error("No offer");
        active.send({ type: "continue", turn: offer.continueTurn });
        active.send({ type: "continue", turn: offer.continueTurn });
        await active.wait((e) => e.type === "notice" && e.text.includes("changed"));
        await active.close();
        group = await Visit.open(w.db, w.program, host.hero);
        expect(group.canSuspend([1])).toBe(false);
        for (let i = 0; i < 1000 && !group.seats.get(1)?.console.game.party_field_ready(); i++)
          group.advance([]);
        expect(group.seats.get(1)?.console.game.party_field_ready()).toBe(1);
        await w.leaveAlone(host, 1);
        const home = await Game.open(w.db, w.program, guest.hero, guest.save);
        expect(skills(home)).toEqual(expected);
        expect(accolades(home)).toEqual(awards);
        expect(rewards(home)).toEqual({ gold: gold + 18, xp: xp + 14 });
        const quick = home.console.portable(guest.save);
        if (!quick) throw new Error("Missing Quick Save");
        const loaded = await w.ready("f1", () => Buffer.from(quick));
        expect(skills(loaded.game)).toEqual(expected);
        expect(accolades(loaded.game)).toEqual(awards);
        expect(rewards(loaded.game)).toEqual(rewards(home));
      } finally {
        setSystemTime();
        await w.stop();
      }
    },
    20000,
  );
}

for (const [missing, submitted] of [
  [0, false],
  [0, true],
  [1, false],
  [1, true],
] as const) {
  withParty(
    `a boss wipeout halves gold once and allows departure without the ${missing ? "guest" : "host"}${submitted ? " after the final command" : ""}`,
    async () => {
      const w = world();
      try {
        setSystemTime(new Date(1760000000000));
        const host = await w.ready("f0", atGrotto),
          guest = await w.ready("f1");
        const players = [host, guest] as const;
        const afterWipe = ({ gold, xp }: ReturnType<typeof rewards>) => ({ gold: Math.floor(gold / 2), xp });
        const beforeHost = rewards(host.game);
        const hostResult = afterWipe(beforeHost);
        const guestResult = afterWipe(rewards(guest.game));
        const wipes = (game: Game) =>
          game.console.view.getUint32(0x020f33d8 + 0x7540 + 0x40, true) & 0xffffff;
        const guestWipes = wipes(guest.game);
        let group = Visit.start(host.game, guest.game);
        approachBoss(group);
        const present = missing ? 0 : 1;
        const lost = submitted ? 8265 : 0;
        // A host who already sent the command can stay on the defeat
        // notice. The guest can go home before the host acknowledges it.
        const hostReading = !missing && submitted;
        const ready = () => players[present].game.console.game.party_field_ready();
        let continued = 0;
        for (let i = 0; i < 15000; i++) {
          if (i >= lost && group.canSuspend([missing])) {
            expect(group.suspend([missing])).toBe(true);
            continued++;
          }
          if (i >= 600 && ready() && (!submitted || continued || hostReading)) break;
          const buttons = i % 20 < 4 ? a : 0;
          group.advance(
            players.map((_, slot) => ({
              buttons: slot === present ? (ready() ? 0 : buttons) : i < lost ? buttons : 0,
            })),
          );
        }
        if (submitted) expect(continued).toBe(hostReading ? 0 : 1);
        else expect(continued).toBeGreaterThan(0);
        // The revival queues a short party menu two frames after control first returns.
        for (let i = 0; i < 30; i++) group.advance([]);
        setSystemTime();
        group = await Visit.open(w.db, w.program, host.hero);
        const pendingHost = hostReading ? beforeHost : hostResult;
        expect(Array.from(group.seats.values(), rewards)).toEqual([pendingHost, guestResult]);
        expect(group.seats.get(present)?.console.game.party_field_ready()).toBe(1);
        if (missing) expect(group.seats.get(missing)?.console.game.party_field_ready()).toBe(1);
        await w.leaveAlone(players[present], missing);
        expect(hostOf(w.db, guest.hero)).toBeUndefined();
        const guestHome = await Game.open(w.db, w.program, guest.hero, guest.save);
        expect(rewards(guestHome)).toEqual(guestResult);
        expect(wipes(guestHome)).toBe(guestWipes + 1);
        if (missing) {
          expect(hostOf(w.db, host.hero)).toBeUndefined();
          expect(rewards(await Game.open(w.db, w.program, host.hero, host.save))).toEqual(hostResult);
        } else {
          const resumed = await Visit.open(w.db, w.program, host.hero);
          expect(resumed.seats.size).toBe(1);
          expect(resumed.host.console.game.party_field_ready()).toBe(0);
          expect(rewards(resumed.host)).toEqual(pendingHost);
          for (let i = 0; i < 1000 && resumed.seats.size; i++)
            resumed.advance([{ buttons: i % 20 < 4 ? a : 0 }]);
          expect(resumed.seats.size).toBe(0);
          const home = await Game.open(w.db, w.program, host.hero, host.save);
          expect(rewards(home)).toEqual(hostResult);
        }
      } finally {
        setSystemTime();
        await w.stop();
      }
    },
    40000,
  );
}

async function jointVote(w: ReturnType<typeof world>, missing: number[]) {
  setSystemTime(new Date(1760000000000));
  const host = await w.ready("f0", atGrotto);
  const guest = await w.ready("f1");
  const players = [host, guest, await w.ready("f2"), await w.ready("f3")] as const;
  const visit = Visit.start(host.game, guest.game);
  for (const player of players.slice(2)) {
    for (let i = 0; i < 600; i++) visit.advance([]);
    visit.join(player.game);
  }
  approachBoss(visit);
  // Charge all four Heroes before the first Fight prompt.
  for (const {
    game: { console: c },
  } of players) {
    const word = (at: number) => c.view.getUint32(at, true);
    for (let i = 0; i < 4; i++) {
      const stats = word(word(0x020f33d8 + 8 + 4 * i) + 0x138);
      c.view.setUint8(stats + 0x3b, c.view.getUint8(stats + 0x3b) | 8);
    }
  }
  for (let i = 0; i < 200; i++) visit.advance([]);
  visit.advance(
    players.map(({ game }, member) => {
      const prompt = battlePrompt(game.console);
      if (!prompt) throw Error("No Fight prompt");
      const result = submitTurn(game.console, prompt, { commands: [{ member, kind: "coup" }] });
      if (!("input" in result)) throw Error(result.reason);
      return result.input;
    }),
  );
  for (let i = 0; i < 165; i++) visit.advance([]);
  setSystemTime();
  expect(visit.canSuspend(missing)).toBe(false);
  for (let i = 0; i < 30; i++)
    visit.advance(players.map((_, slot) => ({ buttons: !missing.includes(slot) && i < 4 ? a : 0 })));
  expect(visit.canSuspend(missing)).toBe(true);
  visit.checkpoint();
  return { visit, players };
}

for (const missing of [[0], [1], [1, 3]]) {
  withParty(
    `joint vote resumes only for missing seats ${missing}`,
    async () => {
      const w = world();
      try {
        const { visit } = await jointVote(w, missing);
        expect(visit.suspend(missing)).toBe(true);
        expect(visit.suspend(missing)).toBe(false);
        for (let i = 0; i < 40; i++) visit.advance([]);
        expect(visit.canSuspend(missing)).toBe(false);
        for (let i = 0; i < 1800; i++) visit.advance([]);
        const totals = (game: Game) => readVitals(game.console)?.members.map(({ hp, mp }) => [hp, mp]);
        expect(totals(visit.host)).toHaveLength(4);
        for (const game of visit.seats.values()) {
          expect(!!battlePrompt(game.console)).toBe(true);
          expect(totals(game)).toEqual(totals(visit.host));
        }
        const replay = await Visit.open(w.db, w.program, visit.host.hero);
        for (const [slot, game] of visit.seats) {
          const restored = replay.seats.get(slot);
          if (!restored) throw Error("Missing seat");
          expect(Buffer.compare(game.console.state(), restored.console.state())).toBe(0);
        }
      } finally {
        setSystemTime();
        await w.stop();
      }
    },
    30000,
  );
}

withParty(
  "joint vote rejects stale and concurrent offers after a reconnect",
  async () => {
    const w = world();
    try {
      const { visit, players } = await jointVote(w, [1]);
      // A reconnect even before the next tick cancels an accepted offer.
      expect(visit.suspend([1])).toBe(true);
      visit.reconnect(players[1].game);
      for (let i = 0; i < 30; i++) visit.advance([]);
      expect(visit.canSuspend([1])).toBe(true);
      // Reopening without a single journaled press must offer again.
      expect(visit.suspend([1])).toBe(true);
      const host = w.connect(players[0]);
      const other = w.connect(players[2]);
      const offer = async (socket: typeof host) => {
        const event = await socket.wait(
          (e) =>
            e.type === "roster" && !!e.visit[0]?.connected && !!e.visit[2]?.connected && !!e.continueTurn,
        );
        if (event?.type !== "roster" || !event.continueTurn) throw Error("No joint offer");
        return event.continueTurn;
      };
      const stale = await offer(host);
      const back = w.connect(players[1]);
      await host.wait((e) => e.type === "roster" && !!e.visit[1]?.connected && !e.continueTurn);
      await back.close();
      const turn = await offer(host);
      expect(turn).not.toBe(stale);
      const refused = (socket: typeof host) =>
        socket.wait((e) => e.type === "notice" && e.text.includes("changed"));
      host.send({ type: "continue", turn: stale });
      await refused(host);
      host.send({ type: "continue", turn });
      other.send({ type: "continue", turn });
      await Promise.race([refused(host), refused(other)]);
      await host.wait((e) => e.type === "roster" && !e.continueTurn);
      await Promise.all([host.close(), other.close()]);
    } finally {
      setSystemTime();
      await w.stop();
    }
  },
  30000,
);
