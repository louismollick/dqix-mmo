// Run only against fresh temporary files. The isolated rehearsal has no network
// route to Clerk, so use a one-use signing key with the real callback verifier.
import assert from "node:assert/strict";
import { copyFileSync, mkdtempSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { BattlePrompt, BattleUpdate } from "@dqix/wire/battle";
import { commandTick } from "@dqix/wire/battle-events";
import { type ActionReply, type ClientMessage, FRAME_MS } from "@dqix/wire/messages";
import { Decoder } from "@dqix/wire/stream";
import { required } from "@dqix/world/records";
import { generateKeyPair, SignJWT } from "jose";
import { openDatabase } from "../src/accounts.ts";
import { Clerk } from "../src/clerk.ts";
import { create, creation } from "../src/next/create.ts";
import { loadWorld } from "../src/next/load.ts";
import { play } from "../src/next/main.ts";
import { Rooms } from "../src/next/store.ts";

const rom = required(process.env.DQIX_ROM);
const site = required(process.env.DQIX_SITE);
const world = loadWorld(rom);
const host = "play.invalid",
  origin = `https://${host}`;
const key = `pk_live_${Buffer.from("clerk.play.invalid$").toString("base64url")}`;
const headers = { host, origin };

async function prepare(file: string) {
  const keys = await generateKeyPair("RS256");
  const login = new Clerk(origin, key, async () => keys.publicKey);
  const db = openDatabase(file, "rooms");
  const rooms = new Rooms(db, world.room);
  const server = play(world, rooms, site, 0, login);
  const base = server.url.origin;
  try {
    const jwt = await new SignJWT({ azp: origin, sid: "rehearsal" })
      .setIssuer(`https://clerk.${host}`)
      .setSubject("operator")
      .setProtectedHeader({ alg: "RS256" })
      .setNotBefore("0s")
      .setExpirationTime("1m")
      .sign(keys.privateKey);
    const callback = await fetch(`${base}/api/callback`, {
      method: "POST",
      headers: { ...headers, authorization: `Bearer ${jwt}` },
    });
    assert.equal(callback.status, 204);
    const cookie = required(callback.headers.get("set-cookie")?.split(";")[0]);
    assert(cookie.startsWith("__Host-session="));
    const heroes: string[] = [];
    for (const battle of [true, false]) {
      const response = await fetch(`${base}/api/heroes`, { method: "POST", headers: { ...headers, cookie } });
      assert.equal(response.status, 200);
      const { id: hero } = (await response.json()) as { id: string };
      heroes.push(hero);
      assert(
        !create(world, rooms, hero, 1, {
          ...required(creation(world, hero, 1).defaults[0]).initial,
          type: "createHero",
          id: crypto.randomUUID(),
          revision: hero,
          name: [6],
        }).reason,
      );
      let room = required(rooms.open(hero));
      if (battle) {
        const { revision } = room;
        room = required(
          rooms.commit(
            revision,
            [
              {
                hero,
                request: {
                  type: "field",
                  id: "skip",
                  revision,
                  choice: room.seats[0]?.choice ?? 0,
                  action: { kind: "skip", stage: "before" },
                },
              },
            ],
            1,
          ),
        ).room;
        assert.equal(room.fights[0]?.phase, "command");
      } else {
        for (let i = 0; i < 3000 && !room.seats[0]?.showing?.page; i++)
          room = required(rooms.commit(room.revision, [], i * 33)).room;
        assert(room.seats[0]?.showing?.page);
      }
    }
    return { base, heroes, cookie };
  } finally {
    await server.stop();
    db.close();
  }
}

function state(path: string, heroes: string[]) {
  const db = openDatabase(path, "rooms");
  try {
    const rooms = new Rooms(db, world.room);
    const saved = heroes.map((id) => required(rooms.open(id)));
    assert.equal(saved[0]?.fights[0]?.phase, "command");
    assert(saved[1]?.seats[0]?.showing?.page);
    const cards = db.query("SELECT id,save,backup FROM heroes ORDER BY id").all();
    const receipts = db.query("SELECT * FROM room_receipts ORDER BY hero,id").all();
    const creations = db.query("SELECT * FROM creations ORDER BY hero").all();
    assert.equal(cards.length, heroes.length);
    assert.equal(creations.length, heroes.length);
    assert(receipts.length);
    return { saved, cards, receipts, creations };
  } finally {
    db.close();
  }
}

// Decode the same prompts a client sees. Only act on the two restored copies.
async function checkPrompt(socket: WebSocket, battle: boolean, resume: boolean) {
  const decoder = new Decoder(new ArtReader(world.places.rom));
  let id: string | undefined;
  socket.binaryType = "arraybuffer";
  let prompt: BattlePrompt | null = null;
  let readyAt = 0;
  await new Promise<void>((resolve, reject) => {
    const timeout = setTimeout(
      () => reject(Error(`No ${battle ? "battle" : "story"} prompt or reply`)),
      15000,
    );
    function done(error?: unknown) {
      clearTimeout(timeout);
      socket.onmessage = null;
      socket.onclose = null;
      if (error) reject(error);
      else resolve();
    }
    socket.onclose = () => done(Error("Game closed"));
    socket.onmessage = async ({ data }) => {
      try {
        if (typeof data === "string") {
          const message: BattleUpdate | ActionReply = JSON.parse(data);
          if (!id && message.type === "battlePrompt") {
            prompt = message.prompt;
            if (message.facts?.length) {
              const tick = commandTick(message.facts);
              assert(tick > 0);
              readyAt = performance.now() + tick * FRAME_MS;
            }
          }
          if (message.type === "actionReply" && id && message.id === id) {
            assert(resume);
            assert.equal(message.reason, undefined);
            done();
          }
          return;
        }
        if (id) return;
        const { scene } = decoder.decode(new Uint8Array(data));
        let action: ClientMessage;
        if (battle) {
          assert(prompt);
          assert.deepEqual(prompt.order, [0]);
          assert.equal(prompt.members.length, 2);
          assert.equal(prompt.enemies.length, 3);
          action = {
            type: "submitTurn",
            id: "defend",
            revision: prompt.revision,
            commands: [{ member: 0, kind: "defend" }],
          };
        } else {
          assert.equal(scene.skip, "before");
          assert.equal(scene.screen, "dialogue");
          const page = required(scene.dialogue?.page);
          assert(page.text.length > 0);
          action = { type: "advance", id: `${page.revision}_0`, revision: page.revision };
        }
        id = action.id;
        if (!resume) return done();
        // The restored opening replays the announcement before accepting commands.
        if (battle) {
          assert(readyAt > 0);
          const wait = readyAt - performance.now();
          if (wait > 0) await Bun.sleep(Math.ceil(wait));
        }
        socket.send(JSON.stringify(action));
      } catch (error) {
        done(error);
      }
    };
  });
}

// Use the operator's CLI for every copy. Its verification world is released
// on exit, before the next backup or restored server starts.
async function backup(source: string, directory: string) {
  const child = Bun.spawn([process.execPath, join(import.meta.dir, "backup.ts"), source, directory], {
    stdout: "pipe",
    stderr: "inherit",
  });
  const path = (await new Response(child.stdout).text()).trim();
  assert.equal(await child.exited, 0);
  assert.equal(path, join(directory, "preview.sqlite"));
  return path;
}

async function rehearse(dir: string) {
  const file = join(dir, "rooms.sqlite");
  const { base, heroes, cookie } = await prepare(file);
  const initial = state(file, heroes);
  async function run(db: string, crash: boolean) {
    const child = Bun.spawn([process.execPath, join(import.meta.dir, "../src/next/main.ts")], {
      env: {
        DQIX_ROM: rom,
        DQIX_SITE: site,
        DQIX_PLAY_DB: db,
        DQIX_ORIGIN: origin,
        CLERK_PUBLISHABLE_KEY: key,
        PORT: new URL(base).port,
      },
      stdout: "inherit",
      stderr: "inherit",
    });
    const sockets: WebSocket[] = [];
    try {
      for (let i = 0; i < 200; i++) {
        if (
          await fetch(`${base}/healthz`, { headers }).then(
            (r) => r.status === 204,
            () => false,
          )
        )
          break;
        if (child.exitCode !== null || i === 199) throw Error("Room server failed to start");
        await Bun.sleep(100);
      }
      assert.equal((await fetch(`${base}/api/session`, { method: "POST", headers })).status, 403);
      const response = await fetch(`${base}/api/heroes`, { headers: { ...headers, cookie } });
      assert.equal(response.status, 200);
      const build = response.headers.get("X-Client-Build");
      assert(build);
      assert.equal((await fetch(base + build, { headers })).status, 200);
      for (const [i, hero] of heroes.entries()) {
        const url = new URL("/game", base);
        url.protocol = "ws:";
        url.search = new URLSearchParams({ hero, language: "1", build }).toString();
        const socket = new WebSocket(url, { headers: { ...headers, cookie } });
        sockets.push(socket);
        await checkPrompt(socket, i === 0, !crash);
      }
      assert(sockets.every((s) => s.readyState === WebSocket.OPEN));
      if (crash) {
        // Exercise the online backup too. Both rooms must already be live,
        // even though the story clock will continue to advance after this copy.
        await backup(file, join(dir, "online"));
        assert(sockets.every((s) => s.readyState === WebSocket.OPEN));
        child.kill("SIGKILL");
      }
    } finally {
      if (child.signalCode === null && child.exitCode === null && !child.killed) child.kill();
      await child.exited;
      for (const socket of sockets) socket.close();
    }
    if (crash) assert.equal(child.signalCode, "SIGKILL");
    else assert.equal(child.exitCode, 0);
  }
  await run(file, true);
  const crashed = await backup(file, join(dir, "crashed"));
  for (const [label, source] of [
    ["online", join(dir, "online", "preview.sqlite")],
    ["crashed", crashed],
  ] as const) {
    const restored = await backup(source, join(dir, `${label}-restore`));
    // Opening a room can replay and checkpoint strides. Inspect a copy so
    // the real server is the first reader of the restored database.
    const inspection = join(dir, `${label}-inspection.sqlite`);
    copyFileSync(restored, inspection);
    const expected = state(label === "online" ? source : file, heroes);
    const actual = state(inspection, heroes);
    assert(Bun.deepEquals(expected.saved, actual.saved), "Changed room after restore");
    for (const key of ["cards", "receipts", "creations"] as const)
      assert(
        Bun.deepEquals(initial[key], actual[key]) && Bun.deepEquals(expected[key], actual[key]),
        `Changed ${key}`,
      );
    await run(restored, false);
    console.log(
      `Restored ${label} backup. Same session, rooms, portable cards and receipts. Defend and advance accepted.`,
    );
  }
}

const dir = mkdtempSync(join(tmpdir(), "room-rehearsal-"));
try {
  await rehearse(dir);
} finally {
  rmSync(dir, { recursive: true, force: true });
}
