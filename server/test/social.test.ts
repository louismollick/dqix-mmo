import { expect, test } from "bun:test";
import { mkdirSync, mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { SocialAction, SocialEvent } from "@dqix/wire/social";
import { Decoder } from "@dqix/wire/stream";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { parseMessage } from "../src/input.ts";
import { start } from "../src/main.ts";
import { hostOf } from "../src/visit.ts";

test("chat bounds and recipients cannot be forged", () => {
  const room = "map-1";
  const text = "😄".repeat(160);
  const parse = (data: unknown) => parseMessage(JSON.stringify(data));
  expect(parse({ type: "chat", room, text, from: "other" })).toEqual({ type: "chat", room, text });
  expect(parse({ type: "chat", room, text: `${text}!` })).toBeUndefined();
  expect(parse({ type: "chat", text, to: null })).toBeUndefined();
  expect(parse({ type: "chat", room, text: "\u202e \n" })).toBeUndefined();
  expect(parse({ type: "answer", id: crypto.randomUUID(), accept: 1 })).toBeUndefined();
});

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "chat, invitations, a Visit across socket loss and server restart, and inn privacy",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "social-"));
    mkdirSync(join(root, "assets"));
    const path = join(root, "db");
    const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
    let db = openDatabase(path);
    let accounts = new Accounts(db);
    const serve = () => start(p, accounts, { port: 0, site: root, dictionaries: root });
    let server = serve();
    async function provision(name: string) {
      const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
      const { id, code } = accounts.provision(save);
      const hero = accounts.list(id)[0]?.id;
      if (!hero) throw new Error("Missing Hero");
      const game = await Game.open(db, p, hero, save);
      for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
      expect(game.console.game.party_ready(0)).toBe(1);
      game.checkpoint();
      return { hero, cookie: `session=${accounts.signIn(code)}` };
    }
    function connect({ hero, cookie }: { hero: string; cookie: string }) {
      const origin = server.url.origin;
      const socket = new WebSocket(`${origin.replace("http", "ws")}/game?hero=${hero}`, {
        headers: { origin, cookie },
      });
      socket.binaryType = "arraybuffer";
      const events: SocialEvent[] = [];
      const send = (m: SocialAction) => socket.send(JSON.stringify(m));
      socket.onopen = () => send({ type: "online" });
      const frames: number[] = [];
      const ghosts: number[] = [];
      const decoder = new Decoder(new ArtReader(p.rom));
      socket.onmessage = ({ data }) => {
        if (typeof data === "string") events.push(JSON.parse(data));
        else {
          const picture = decoder.decode(new Uint8Array(data));
          frames.push(picture.frame);
          ghosts.push(picture.ghosts.length);
        }
      };
      const closed = new Promise<void>((resolve) => {
        socket.onclose = () => resolve();
      });
      const wait = async (check: (e: SocialEvent) => boolean) => {
        for (let i = 0; i < 300; i++) {
          const match = events.findIndex(check);
          if (match >= 0) return events.splice(match, 1)[0];
          await Bun.sleep(20);
        }
        throw new Error(`Expected event, got ${JSON.stringify(events)}`);
      };
      return {
        frames,
        ghosts,
        async expectGhosts(count: number) {
          const start = ghosts.length;
          for (let i = 0; i < 120; i++) {
            if (ghosts.length > start && ghosts.at(-1) === count) return;
            await Bun.sleep(20);
          }
          expect(ghosts.slice(start)).toContain(count);
        },
        events,
        send,
        wait,
        close: () => {
          socket.close();
          return closed;
        },
      };
    }
    try {
      const host = await provision("f0"),
        guest = await provision("1"),
        other = await provision("f2");
      await Bun.write(join(root, "0.zip"), "dictionary");
      const dictionary = (index: string, cookie = "") =>
        fetch(new URL(`/api/dictionaries/${index}`, server.url), { headers: { cookie } });
      expect((await dictionary("0")).status).toBe(401);
      expect(await (await dictionary("0", host.cookie)).text()).toBe("dictionary");
      for (const path of ["1", "4", "00", "db"])
        expect((await dictionary(path, host.cookie)).status).toBe(404);
      let a = connect(host),
        b = connect(guest);
      const c = connect(other);
      const local = await a.wait((e) => e.type === "roster" && e.nearby.some((m) => m.id === other.hero));
      await b.wait((e) => e.type === "roster");
      if (local?.type !== "roster") throw new Error("Missing map");
      await Promise.all([a.expectGhosts(1), c.expectGhosts(1), b.expectGhosts(0)]);
      c.send({ type: "inspect", id: host.hero });
      const card = await c.wait((e) => e.type === "card");
      if (card?.type !== "card" || !card.collection) throw new Error("Missing Hero card");
      expect(card.id).toBe(host.hero);
      expect(Object.keys(card.hero).sort()).toEqual(["level", "name", "vocation"]);
      expect(Object.keys(card.collection.maps).sort()).toEqual(["cleared", "held"]);
      expect(card.collection.maps).toMatchObject({ held: expect.any(Number), cleared: expect.any(Number) });
      expect(a.events.some((e) => e.type === "card")).toBe(false);
      // Knowing the id does not permit reading a Hero on a different map.
      b.send({ type: "inspect", id: host.hero });
      await b.wait((e) => e.type === "notice" && e.text.includes("unavailable"));
      expect(b.events.some((e) => e.type === "card")).toBe(false);
      c.send({ type: "privacy", audience: "nobody" });
      await c.wait((e) => e.type === "roster" && e.audience === "nobody");
      await Promise.all([a.expectGhosts(0), c.expectGhosts(0)]);
      a.send({ type: "inspect", id: other.hero });
      await a.wait((e) => e.type === "notice" && e.text.includes("unavailable"));
      expect(a.events.some((e) => e.type === "card")).toBe(false);
      c.send({ type: "inspect", id: other.hero });
      const own = await c.wait((e) => e.type === "card" && e.id === other.hero);
      expect(own?.type === "card" && Array.isArray(own.collection?.maps)).toBe(true);
      c.send({ type: "privacy", audience: "everyone" });
      await Promise.all([a.expectGhosts(1), c.expectGhosts(1)]);
      a.send({ type: "chat", room: local.room, text: "local" });
      await c.wait((e) => e.type === "line" && e.scope === "map" && e.from.id === host.hero);
      b.send({ type: "chat", text: "private", to: { id: host.hero } });
      await a.wait((e) => e.type === "line" && e.scope === "whisper" && e.from.id === guest.hero);
      expect(b.events.some((e) => e.type === "line" && e.scope === "map")).toBe(false);
      a.send({ type: "ask", kind: "invite", to: { id: guest.hero } });
      const ask = await b.wait((e) => e.type === "ask");
      if (ask?.type !== "ask") throw new Error("no invitation");
      c.send({ type: "answer", id: ask.id, accept: true });
      await c.wait((e) => e.type === "notice");
      expect(hostOf(db, guest.hero)).toBeUndefined();
      b.send({ type: "answer", id: ask.id, accept: true });
      const together = (e: SocialEvent) =>
        e.type === "roster" && e.visit.length === 2 && e.visit.every((m) => m.connected);
      const party = await b.wait(together);
      if (party?.type !== "roster") throw new Error("No Visit");
      await a.wait(together);
      expect(hostOf(db, guest.hero)).toBe(host.hero);
      b.send({ type: "chat", room: party.room, text: "visit" });
      await a.wait((e) => e.type === "line" && e.scope === "visit" && e.text === "visit");
      await a.close();
      await b.wait((e) => e.type === "roster" && e.visit[0]?.connected === false);
      expect(c.events.some((e) => e.type === "line")).toBe(false);
      const origin = server.url.origin;
      expect(
        (
          await fetch(`${origin}/api/heroes/${host.hero}`, {
            method: "DELETE",
            headers: { origin, cookie: host.cookie },
          })
        ).status,
      ).toBe(409);
      await c.close();
      const before = b.frames.at(-1) ?? 0;
      a = connect(host);
      await b.wait(together);
      expect(b.frames.at(-1)).toBeGreaterThan(before);
      await Promise.all([a.close(), b.close()]);
      await server.stop();
      db.close();
      db = openDatabase(path);
      accounts = new Accounts(db);
      const frame = (hero: string) =>
        db.query<{ frame: number }, [string]>("SELECT frame FROM games WHERE hero=?").get(hero)?.frame ?? 0;
      const startA = frame(host.hero),
        startB = frame(guest.hero);
      server = serve();
      b = connect(guest);
      a = connect(host);
      const [after] = await Promise.all([a.wait(together), b.wait(together)]);
      if (after?.type !== "roster") throw new Error("No Visit");
      expect(after.room).not.toBe(party.room);
      expect(Math.min((a.frames[0] ?? 0) - startA, (b.frames[0] ?? 0) - startB)).toEqual(1);
      await b.wait((e) => e.type === "roster" && e.nearby.some((m) => m.id === host.hero));
      for (let i = 0; i < 300 && (b.frames.at(-1) ?? 0) < startB + 230; i++) await Bun.sleep(25);
      // Two Heroes in one Visit already see each other through the game.
      expect(a.ghosts.every((count) => count === 0)).toBe(true);
      expect(b.ghosts.every((count) => count === 0)).toBe(true);
      b.send({ type: "leave" });
      b.send({ type: "chat", room: after.room, text: "late private message" });
      await b.wait((e) => e.type === "notice" && e.text.includes("wasn’t sent"));
      expect(b.events.some((e) => e.type === "line")).toBe(false);
      await b.wait((e) => e.type === "roster" && e.visit.length === 0);
      await a.wait((e) => e.type === "roster" && e.visit.length === 0);
      expect(hostOf(db, guest.hero)).toBeUndefined();
      expect(hostOf(db, host.hero)).toBeUndefined();
      await Promise.all([a.close(), b.close()]);

      // Meet at the inn with the audience closed before the second
      // socket connects. A one-way mute also stops both directions.
      const first = await provision("2"),
        second = await provision("3");
      const d = connect(first);
      await d.wait((e) => e.type === "roster");
      d.send({ type: "privacy", audience: "nobody" });
      await d.wait((e) => e.type === "roster" && e.audience === "nobody");
      const f = connect(second);
      await f.wait((e) => e.type === "roster");
      const exchanged = () => db.query("SELECT hero FROM canvassed").all().length;
      const secondOfPlay = async () => {
        const goal = (f.frames.at(-1) ?? 0) + 65;
        for (let i = 0; i < 200 && (f.frames.at(-1) ?? 0) < goal; i++) await Bun.sleep(25);
        expect(f.frames.at(-1) ?? 0).toBeGreaterThanOrEqual(goal);
      };
      await secondOfPlay();
      expect(exchanged()).toBe(0);
      d.send({ type: "protect", id: second.hero, mode: "mute" });
      await d.wait((e) => e.type === "roster" && e.protections.some((x) => x.mode === "mute"));
      d.send({ type: "privacy", audience: "everyone" });
      await d.wait((e) => e.type === "roster" && e.nearby.some((x) => x.id === second.hero));
      await secondOfPlay();
      expect(exchanged()).toBe(0);
      d.send({ type: "protect", id: second.hero, mode: "allow" });
      await d.wait((e) => e.type === "roster" && e.audience === "everyone" && !e.protections.length);
      await secondOfPlay();
      expect(exchanged()).toBe(2);
      await Promise.all([d.close(), f.close()]);
    } finally {
      await server.stop();
      db.close();
      rmSync(root, { recursive: true });
    }
  },
  35000,
);
