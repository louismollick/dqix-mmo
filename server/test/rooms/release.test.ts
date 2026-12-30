import { expect, test } from "bun:test";
import { existsSync, mkdirSync, mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { required } from "@dqix/world/records";
import { generateKeyPair, SignJWT } from "jose";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Clerk } from "../../src/clerk.ts";
import { create, creation } from "../../src/next/create.ts";
import { loadWorld } from "../../src/next/load.ts";
import { play } from "../../src/next/main.ts";
import { Rooms } from "../../src/next/store.ts";
import { backup } from "../../tools/backup.ts";

test("the two servers refuse one another's account databases even with the same provider", () => {
  const dir = mkdtempSync(join(tmpdir(), "room-db-"));
  try {
    const modes = ["live", "roomPreview", "external", "rooms"] as const;
    for (const mode of modes) {
      const path = join(dir, mode);
      const db = openDatabase(path, mode);
      const account = mode === "live" || mode === "roomPreview" ? new Accounts(db).provision() : null;
      db.close();
      for (const other of modes)
        if (mode !== other) expect(() => openDatabase(path, other)).toThrow(/Wrong server|Wrong sign-in/);
      const reopened = openDatabase(path, mode);
      if (account) expect(new Accounts(reopened).signIn(account.code)).toBeTruthy();
      reopened.close();
    }
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
});

const { DQIX_ROM: path, DQIX_STORY_TRIAL: trial } = process.env;
if (!path || !trial) test.skip("room release", () => {});
else {
  test("a room preview backup stays isolated and keeps its preview account", async () => {
    const dir = mkdtempSync(join(tmpdir(), "room-preview-"));
    try {
      const file = join(dir, "rooms.sqlite");
      const db = openDatabase(file, "roomPreview");
      const account = new Accounts(db).provision();
      new Rooms(db, loadWorld(path).room);
      db.close();
      const copy = await backup(file, join(dir, "backup"));
      expect(() => openDatabase(copy.path, "live")).toThrow("Wrong server");
      expect(() => openDatabase(copy.path, "rooms")).toThrow("Wrong sign-in");
      const restored = openDatabase(copy.path, "roomPreview");
      try {
        expect(new Accounts(restored).signIn(account.code)).toBeTruthy();
      } finally {
        restored.close();
      }
    } finally {
      rmSync(dir, { recursive: true, force: true });
    }
  });
  test("external room login, sign-out and backup validate the room before publishing", async () => {
    const world = loadWorld(path, trial);
    const dir = mkdtempSync(join(tmpdir(), "room-release-"));
    const file = join(dir, "rooms.sqlite");
    const db = openDatabase(file, "rooms");
    const rooms = new Rooms(db, world.room);
    mkdirSync(join(dir, "assets"));
    writeFileSync(join(dir, "index.html"), '<script src="/assets/index-test.js"></script>');
    const origin = "https://play.invalid",
      secret = crypto.randomUUID();
    const keys = await generateKeyPair("RS256");
    const login = new Clerk(
      origin,
      `pk_live_${Buffer.from("clerk.play.invalid$").toString("base64url")}`,
      async () => keys.publicKey,
    );
    expect(() => play(world, rooms, dir)).toThrow("Wrong sign-in");
    expect(() => play(world, rooms, dir, 0, login, "short")).toThrow("proxy");
    const server = play(world, rooms, dir, 0, login, secret);
    const base = `http://127.0.0.1:${server.url.port}`;
    try {
      const headers = { origin, "X-Dqix-Proxy": secret };
      expect((await fetch(`${base}/healthz`)).status).toBe(403);
      expect((await fetch(`${base}/healthz`, { headers })).status).toBe(204);
      expect(await (await fetch(`${base}/api/auth`, { headers })).json()).toEqual({ provider: "Clerk" });
      const post = (route: string, h: Record<string, string>) =>
        fetch(base + route, { method: "POST", headers: h });
      expect((await post("/api/session", headers)).status).toBe(403);
      expect((await post("/api/callback", headers)).status).toBe(401);
      const jwt = await new SignJWT({ azp: origin, sid: "active" })
        .setIssuer("https://clerk.play.invalid")
        .setSubject("player")
        .setProtectedHeader({ alg: "RS256" })
        .setNotBefore("0s")
        .setExpirationTime("1m")
        .sign(keys.privateKey);
      const signed = { ...headers, authorization: `Bearer ${jwt}` };
      expect((await post("/api/callback", { ...signed, origin: "https://other.invalid" })).status).toBe(403);
      const result = await post("/api/callback", signed);
      expect(result.status).toBe(204);
      const cookie = required(result.headers.get("set-cookie")?.split(";")[0]);
      expect(cookie.startsWith("__Host-session=")).toBeTrue();
      const session = { ...headers, cookie };
      const response = await post("/api/heroes", session);
      const { id: hero } = (await response.json()) as { id: string };
      expect(
        create(world, rooms, hero, 1, {
          ...required(creation(world, hero, 1).defaults[0]).initial,
          type: "createHero",
          id: crypto.randomUUID(),
          revision: hero,
          name: [6],
        }).reason,
      ).toBeUndefined();
      const room = required(rooms.open(hero));
      const target = join(dir, "copy");
      const copy = await backup(file, target);
      const restore = openDatabase(copy.path, "rooms");
      try {
        expect(Bun.deepEquals(new Rooms(restore, world.room).open(hero), room)).toBeTrue();
      } finally {
        restore.close();
      }
      const out = await fetch(`${base}/api/session`, { method: "DELETE", headers: session });
      expect(out.headers.get("X-Clerk-Sign-Out")).toBe("1");
      expect((await fetch(`${base}/api/heroes`, { headers: session })).status).toBe(401);
      db.query("UPDATE room_seats SET place=?").run("{}");
      const broken = join(dir, "broken");
      await expect(backup(file, broken)).rejects.toThrow();
      expect(existsSync(broken)).toBeFalse();
      expect(db.query("SELECT 1 FROM rooms").get()).toBeTruthy();
    } finally {
      await server.stop();
      db.close();
      rmSync(dir, { recursive: true, force: true });
    }
  });
}
