import { expect, test } from "bun:test";
import { appendFileSync, cpSync, mkdirSync, mkdtempSync, readFileSync, rmSync, symlinkSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, relative, resolve } from "node:path";
import { lzOrigin } from "@dqix/wire/art";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { readSnapshot } from "../src/checkpoint.ts";
import { CHECKPOINT_FORMAT, Console, checkpointPackages, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { Party } from "../src/party.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "", DQIX_BUILD } = process.env;
const repo = resolve(import.meta.dir, "../..");

test("checkpoint packages cover the server's transitive sound and ROM imports only", async () => {
  // Include worker entry points as well as main. Bun does not follow new Worker URLs.
  const entries = new Bun.Glob("server/src/**/*.ts").scanSync({ cwd: repo, absolute: true });
  const { metafile } = await Bun.build({
    target: "bun",
    entrypoints: [...entries].filter((file) => !file.endsWith(".test.ts")),
    metafile: true,
  });
  if (!metafile) throw Error("Missing server dependency graph");
  const imported = Object.keys(metafile.inputs)
    .map((file) => relative(repo, resolve(file)))
    .filter((file) => /^packages\/(sound|rom)\/src\//.test(file));
  // Bun erases this type-only import, which describes the driver's state messages.
  const expected = new Set([...imported, "packages/sound/src/messages.ts"]);
  expect(
    checkpointPackages()
      .map(({ path }) => relative(repo, path))
      .sort(),
  ).toEqual([...expected].sort());
});

test.skipIf(!DQIX_ROM)("checkpoint format 3 pins the header, page stride and serialized fields", () => {
  const program = loadProgram(DQIX_ROM);
  const c = new Console(program, { bootTime: 0 });
  c.answer = { type: "pick", id: "a", revision: "b", row: 1 };
  c.fieldMenu = { ticks: 3, ready: true, closing: false };
  c.guests = [{ drawing: Uint32Array.of(7), textures: [] }];
  c.memory[0] = 123;
  const state = Buffer.from(c.state());
  expect(CHECKPOINT_FORMAT).toBe(3);
  // Wire keys saved in origins and the Visit link record are also on disk.
  expect(lzOrigin(0, 7)).toBe(0x10000007);
  expect(lzOrigin(2, 7)).toBe(0x22000007);
  expect(Party.recordBytes).toBe(4 * 0x74);
  expect(state.readUInt32LE(4)).toBe(0);
  expect(state.readUInt32LE(48)).toBe(0);
  expect(state[52]).toBe(123);
  expect(state.subarray(16, 48).toString("hex")).toBe(program.checkpointVersion);
  const start = 48 + state.readUInt32LE(8) * (4 + 0x4000);
  expect(start + state.readUInt32LE(12)).toBe(state.length);
  expect(JSON.parse(state.toString("utf8", start))).toEqual({
    answer: c.answer,
    fieldMenu: c.fieldMenu,
    fieldHistory: { clocks: {} },
    sound: c.sound.state,
    movieClock: c.movieClock,
    origins: c.origins.ranges,
    modelSources: [...c.models.sources],
    textures: c.textures.physical,
    guests: [{ drawing: [7], textures: [] }],
  });
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "SIGTERM preserves a solo game and creation across a server edit, SIGKILL with inputs and a wasm edit reset",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "deploy-"));
    const file = join(root, "game.sqlite");
    const db = openDatabase(file);
    const accounts = new Accounts(db);
    const account = accounts.provision(readFileSync(DQIX_BASE_SAVE));
    const hero = accounts.list(account.id)[0]?.id;
    const fresh = accounts.create(account.id)?.id;
    if (!hero || !fresh) throw Error("Missing Hero");
    const cookie = `session=${accounts.signIn(account.code)}`;
    const src = join(root, "server/src");
    const main = join(src, "main.ts");
    const build = join(root, "build");
    const sockets: WebSocket[] = [];
    let child: Bun.Subprocess | undefined;
    async function start() {
      const proc = Bun.spawn([process.execPath, main], {
        cwd: root,
        env: {
          DQIX_DB: file,
          DQIX_ROM: resolve(DQIX_ROM),
          DQIX_BUILD: build,
          DQIX_SITE: root,
          PORT: "0",
          ...(process.env.DQIX_SHOP && { DQIX_SHOP: resolve(process.env.DQIX_SHOP) }),
        },
        stdout: "pipe",
        stderr: "inherit",
      });
      child = proc;
      let log = "";
      for await (const chunk of proc.stdout) {
        log += new TextDecoder().decode(chunk);
        const url = log.match(/http:\/\/[^\s]+\//)?.[0];
        if (url) return new URL(url).origin;
      }
      throw Error(`Could not start server: ${log}`);
    }
    async function connect(origin: string, id: string) {
      const socket = new WebSocket(`${origin.replace("http", "ws")}/game?hero=${id}`, {
        headers: { origin, cookie },
      });
      sockets.push(socket);
      await new Promise<void>((resolve, reject) => {
        socket.onmessage = () => resolve();
        socket.onclose = (e) => reject(Error(e.reason));
        socket.onerror = () => reject(Error("socket error"));
      });
      return socket;
    }
    async function stop(signal: "SIGTERM" | "SIGKILL" = "SIGTERM") {
      if (!child) throw Error("Server missing");
      child.kill(signal);
      const status = await child.exited;
      if (signal === "SIGTERM") expect(status).toBe(0);
      child = undefined;
    }
    const game = (id: string) =>
      db
        .query<{ version: string; frame: number; checkpoint: number }, [string]>(
          "SELECT version,frame,checkpoint FROM games WHERE hero=?",
        )
        .get(id);
    try {
      mkdirSync(join(root, "assets"));
      cpSync(join(repo, "server/src"), src, { recursive: true });
      mkdirSync(join(root, "packages"));
      for (const name of ["rom", "wire"])
        symlinkSync(join(repo, "packages", name), join(root, "packages", name));
      const sound = join(root, "packages/sound/src");
      cpSync(join(repo, "packages/sound/src"), sound, { recursive: true });
      symlinkSync(join(repo, "server/node_modules"), join(root, "server/node_modules"));
      mkdirSync(build);
      for (const name of ["game.json", "game.wasm"])
        cpSync(join(DQIX_BUILD ?? join(repo, "game/build"), name), join(build, name));
      const first = await start();
      await connect(first, hero);
      await connect(first, fresh);
      await stop();
      expect(db.query("SELECT * FROM inputs").get()).toBeNull();
      const before = game(hero);
      expect(before?.frame).toBeGreaterThan(0);
      expect(before?.checkpoint).toBe(before?.frame);
      const solo = readSnapshot(db, hero);
      const creation = readSnapshot(db, fresh);
      appendFileSync(join(sound, "output.ts"), "\n// browser playback change\n");
      await start();
      expect(game(hero)).toEqual(before);
      await stop();
      appendFileSync(main, "\n// server change\n");
      const second = await start();
      const after = game(hero);
      expect(after?.version).not.toBe(before?.version);
      expect(after?.frame).toBe(before?.frame);
      expect(Buffer.compare(solo, readSnapshot(db, hero))).toBe(0);
      expect(Buffer.compare(creation, readSnapshot(db, fresh))).toBe(0);
      if (!after) throw Error("Missing game");
      const program = { ...loadProgram(DQIX_ROM), version: after.version };
      expect((await Game.open(db, program, fresh, null)).creationRevision).toBeDefined();
      const socket = await connect(second, hero);
      socket.send(JSON.stringify({ type: "input", number: 1, buttons: 16 }));
      for (let i = 0; i < 100 && !db.query("SELECT 1 FROM inputs").get(); i++) await Bun.sleep(10);
      expect(db.query("SELECT 1 FROM inputs").get()).toBeTruthy();
      await stop("SIGKILL");
      appendFileSync(main, "\n// another change\n");
      await start();
      expect(game(hero)).toBeNull();
      expect(game(fresh)).toBeTruthy();
      await stop();
      // A valid wasm custom section changes the build without changing its code.
      appendFileSync(join(build, "game.wasm"), Uint8Array.of(0, 2, 1, 97));
      await start();
      expect(game(fresh)).toBeNull();
      await stop();
    } finally {
      child?.kill("SIGKILL");
      await child?.exited;
      for (const socket of sockets) socket.close();
      db.close();
      rmSync(root, { recursive: true, force: true });
    }
  },
  60000,
);
