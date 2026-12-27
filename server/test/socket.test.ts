import { expect, test } from "bun:test";
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Reader } from "@dqix/wire/bytes";
import { STALE_CLIENT } from "@dqix/wire/messages";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { loadProgram } from "../src/console.ts";
import { start } from "../src/main.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "authenticated sockets preserve taps, resume and reject stale writers",
  async () => {
    const program = loadProgram(DQIX_ROM);
    const db = openDatabase(":memory:");
    const accounts = new Accounts(db);
    const a = accounts.provision(readFileSync(DQIX_BASE_SAVE));
    const other = accounts.provision();
    const hero = accounts.list(a.id)[0]?.id;
    const site = mkdtempSync(join(tmpdir(), "preview-"));
    mkdirSync(join(site, "assets"));
    const build = "/assets/index-current.js";
    writeFileSync(join(site, "index.html"), `<script type="module" src="${build}"></script>`);
    const server = start(program, accounts, { port: 0, site, seats: 4 });
    try {
      const origin = server.url.origin;
      const base = `${origin.replace("http", "ws")}/game?hero=${hero}`;
      const url = `${base}&build=${build}`;
      const login = await fetch(`${origin}/api/session`, {
        method: "POST",
        body: a.code,
        headers: { origin },
      });
      expect(login.status).toBe(204);
      const cookie = login.headers.get("set-cookie")?.split(";")[0] ?? "";
      expect((await fetch(`${origin}/api/heroes`)).status).toBe(401);
      expect(
        (
          await fetch(`${origin}/api/heroes`, {
            method: "POST",
            headers: { cookie, origin: "https://other.invalid" },
          })
        ).status,
      ).toBe(403);
      expect(
        (
          await fetch(`${origin}/api/heroes/${hero}/save`, {
            headers: { cookie: `session=${accounts.signIn(other.code)}` },
          })
        ).status,
      ).toBe(404);
      const moment = `${origin}/api/heroes/${hero}/moment`;
      const post = (url: string, size: number, session = cookie) =>
        fetch(url, {
          method: "POST",
          headers: { cookie: session, origin },
          body: new Uint8Array(size),
        }).then((r) => r.status);
      expect(await post(moment, 1, "")).toBe(401);
      expect(await post(moment, 1, `session=${accounts.signIn(other.code)}`)).toBe(404);
      expect(await post(`${origin}/api/session`, 513)).toBe(413);
      expect(await post(moment, 513)).toBe(400);
      expect(await post(moment, (2 << 20) + 1)).toBe(413);
      expect((await fetch(moment, { headers: { cookie } })).status).toBe(404);
      function connect(address = url) {
        const socket = new WebSocket(address, { headers: { origin, cookie } });
        socket.binaryType = "arraybuffer";
        const frames: { frame: number; number: number }[] = [];
        const closed = new Promise<number>((resolve) => {
          socket.onclose = (e) => resolve(e.code);
        });
        const ready = new Promise<void>((resolve, reject) => {
          socket.onerror = () => reject(new Error("socket error"));
          socket.onmessage = ({ data }) => {
            const r = new Reader(new Uint8Array(data));
            frames.push({ frame: r.number(), number: r.number() });
            resolve();
          };
        });
        return { socket, frames, closed, ready };
      }
      const one = connect();
      await one.ready;
      for (const address of [base, `${base}&build=/assets/index-old.js`]) {
        const stale = connect(address);
        expect(await stale.closed).toBe(STALE_CLIENT);
        expect(stale.frames).toHaveLength(0);
        expect(one.socket.readyState).toBe(WebSocket.OPEN);
      }
      one.socket.send(JSON.stringify({ type: "input", number: 1, buttons: 1 }));
      one.socket.send(JSON.stringify({ type: "input", number: 2, buttons: 0 }));
      for (let i = 0; i < 100 && one.frames.at(-1)?.number !== 2; i++) await Bun.sleep(10);
      expect(one.frames.some((f) => f.number === 1)).toBe(true);
      expect(one.frames.at(-1)?.number).toBe(2);
      const two = connect();
      await two.ready;
      expect(await one.closed).toBe(4002);
      expect(two.frames[0]?.frame).toBeGreaterThan(one.frames.at(-1)?.frame ?? 0);
      expect(two.frames[0]?.number).toBe(0);
      two.socket.send(JSON.stringify({ type: "input", number: 1, buttons: 2 }));
      for (let i = 0; i < 100 && two.frames.at(-1)?.number !== 1; i++) await Bun.sleep(10);
      expect(two.frames.at(-1)?.number).toBe(1);
      // A phone can lose the radio without sending a release or closing the socket.
      const lastButtons = () =>
        db
          .query<{ buttons: number }, []>(
            "SELECT json_extract(pressed, '$.buttons') AS buttons FROM inputs ORDER BY frame DESC LIMIT 1",
          )
          .get()?.buttons;
      expect(lastButtons()).toBe(2);
      for (let i = 0; i < 100 && lastButtons() !== 0; i++) await Bun.sleep(10);
      expect(lastButtons()).toBe(0);
      expect(two.socket.readyState).toBe(WebSocket.OPEN);
      two.socket.close();
      await two.closed;
      const current = () =>
        db.query<{ frame: number }, [string]>("SELECT frame FROM games WHERE hero=?").get(hero ?? "")
          ?.frame ?? 0;
      const paused = current();
      await Bun.sleep(80);
      expect(current()).toBe(paused);
      expect(db.query("SELECT checkpoint FROM games WHERE hero=?").get(hero ?? "")).toEqual({
        checkpoint: paused,
      });
      expect(db.query("SELECT 1 FROM inputs").get()).toBeNull();
      const three = connect();
      await three.ready;
      expect(three.frames[0]).toEqual({ frame: paused + 1, number: 0 });
      three.socket.send("{");
      three.socket.send(JSON.stringify({ type: "input", number: 0, buttons: 1 }));
      three.socket.send(JSON.stringify({ type: "input", number: 1, buttons: 0.5 }));
      three.socket.send(JSON.stringify({ type: "input", number: 1, buttons: 0 }));
      for (let i = 0; i < 100 && three.frames.at(-1)?.number !== 1; i++) await Bun.sleep(10);
      expect(three.frames.at(-1)?.number).toBe(1);
      three.socket.close();
      await three.closed;
      const held = current();
      // A refused seat must not resume a disconnected Hero.
      const active = Array.from({ length: 4 }, () => {
        const account = accounts.provision(readFileSync(DQIX_BASE_SAVE));
        const peer = new URL(url);
        peer.searchParams.set("hero", accounts.list(account.id)[0]?.id ?? "");
        const socket = new WebSocket(peer, {
          headers: { origin, cookie: `session=${accounts.signIn(account.code)}` },
        });
        return new Promise<WebSocket>((resolve, reject) => {
          socket.onmessage = () => resolve(socket);
          socket.onclose = () => reject(new Error("Could not fill all seats"));
        });
      });
      const peers = await Promise.all(active);
      const refused = await fetch(`${origin}/game?hero=${hero}&build=${build}`, {
        headers: { origin, cookie },
      });
      expect(refused.status).toBe(503);
      expect(current()).toBe(held);
      for (const peer of peers) peer.close();
    } finally {
      await server.stop();
      db.close();
      rmSync(site, { recursive: true });
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM)(
  "the server drains a small WAL during play and releases the database on stop",
  async () => {
    const site = mkdtempSync(join(tmpdir(), "wal-"));
    const path = join(site, "play.sqlite");
    mkdirSync(join(site, "assets"));
    const db = openDatabase(path);
    const accounts = new Accounts(db);
    const threshold = () =>
      db.query<{ wal_autocheckpoint: number }, []>("PRAGMA wal_autocheckpoint").get()?.wal_autocheckpoint;
    const original = threshold();
    try {
      const server = start(loadProgram(DQIX_ROM), accounts, { port: 0, site });
      try {
        expect(threshold()).toBeGreaterThan(0);
        const { id } = accounts.provision();
        // With the writer still open, a single account is below the automatic
        // threshold. Only the worker should copy it into the main file.
        for (let i = 0; i < 100 && !readFileSync(path).includes(id); i++) await Bun.sleep(50);
        expect(readFileSync(path).includes(id)).toBe(true);
      } finally {
        await server.stop();
      }
      expect(threshold()).toBe(original);
    } finally {
      db.close();
      rmSync(site, { recursive: true, force: true });
    }
  },
);

test.skipIf(!DQIX_ROM)(
  "the private proxy accepts a Clerk login and revokes its game session on logout",
  async () => {
    const { Clerk } = await import("../src/clerk.ts");
    const { generateKeyPair, SignJWT } = await import("jose");
    const origin = "https://play.invalid";
    const proxySecret = crypto.randomUUID();
    const keys = await generateKeyPair("RS256");
    const login = new Clerk(
      origin,
      `pk_live_${Buffer.from("clerk.play.invalid$").toString("base64url")}`,
      async () => keys.publicKey,
    );
    const accounts = new Accounts(openDatabase(":memory:", "external"));
    const site = mkdtempSync(join(tmpdir(), "external-"));
    mkdirSync(join(site, "assets"));
    const server = start(loadProgram(DQIX_ROM), accounts, { site, port: 0, origin, login, proxySecret });
    try {
      const base = `http://127.0.0.1:${server.url.port}`;
      const headers = { origin, "X-Dqix-Proxy": proxySecret };
      expect((await fetch(`${base}/healthz`)).status).toBe(403);
      expect((await fetch(`${base}/healthz`, { headers })).status).toBe(204);
      expect((await fetch(`${base}/api/session`, { method: "POST", headers })).status).toBe(403);
      const jwt = await new SignJWT({ azp: origin, sid: "active" })
        .setIssuer("https://clerk.play.invalid")
        .setSubject("person")
        .setProtectedHeader({ alg: "RS256" })
        .setNotBefore("0s")
        .setExpirationTime("1m")
        .sign(keys.privateKey);
      const auth = { ...headers, authorization: `Bearer ${jwt}` };
      expect(
        (
          await fetch(`${base}/api/callback`, {
            method: "POST",
            headers: { ...auth, origin: "https://other.invalid" },
          })
        ).status,
      ).toBe(403);
      const response = await fetch(`${base}/api/callback`, { method: "POST", headers: auth });
      expect(response.status).toBe(204);
      const cookie = response.headers.get("set-cookie")?.split(";")[0] ?? "";
      expect(cookie.startsWith("__Host-session=")).toBe(true);
      const session = { headers: { ...headers, cookie } };
      expect(await (await fetch(`${base}/api/heroes`, session)).json()).toEqual([]);
      const out = await fetch(`${base}/api/session`, { ...session, method: "DELETE" });
      expect(out.headers.get("X-Clerk-Sign-Out")).toBe("1");
      expect((await fetch(`${base}/api/heroes`, session)).status).toBe(401);
    } finally {
      await server.stop();
      accounts.db.close();
      rmSync(site, { recursive: true });
    }
  },
);
