/** Run with scripts/bench-load.sh in an isolated container. Count WebSocket bytes
 * on the receiving side, including framing, without spending a core decoding them. */
import { randomBytes } from "node:crypto";
import { mkdirSync, mkdtempSync, readFileSync, rmSync } from "node:fs";
import { connect, type Socket } from "node:net";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { type ClientMessage, DISPLAY_VERSION, FRAME_MS } from "../packages/wire/src/messages.ts";
import { Accounts, openDatabase } from "../server/src/accounts.ts";
import { BUTTONS, loadProgram } from "../server/src/console.ts";
import { Game } from "../server/src/game.ts";
import { fieldHero, modelOf } from "../server/src/ghost.ts";
import { type Socket as Peer, start } from "../server/src/main.ts";
import { crc32, SLOT, sealed } from "../server/src/save.ts";
import { Visit } from "../server/src/visit.ts";
import { probe } from "./load-probe.ts";

const [mode, count, duration, ...flags] = Bun.argv.slice(2);
const players = Number(count),
  size = Number(duration),
  fixed = flags.includes("--ticks"),
  plain = flags.includes("--plain"),
  mixed = flags.includes("--mixed");
if (
  !["solo", "crowd", "party", "field"].includes(mode ?? "") ||
  !Number.isInteger(players) ||
  players < 1 ||
  players > 32 ||
  (mode === "party" && players % 4) ||
  !Number.isSafeInteger(size) ||
  size < 1 ||
  flags.some((f) => f !== "--ticks" && f !== "--mixed" && f !== "--plain") ||
  new Set(flags).size !== flags.length
)
  throw Error(
    "scripts/bench-load.sh [--local] solo|crowd|party|field players duration [--ticks] [--mixed] [--plain]",
  );
const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
if (
  DQIX_PARTY_SAVES !== join(import.meta.dir, "../fixtures") ||
  DQIX_ROM !== join(DQIX_PARTY_SAVES, "game.nds")
)
  throw Error("Run through scripts/bench-load.sh with staged fixtures");
const program = loadProgram(DQIX_ROM);
const dir = mkdtempSync(join(tmpdir(), "load-"));
mkdirSync(join(dir, "assets"));
const db = openDatabase(join(dir, "test.sqlite"));
const accounts = new Accounts(db);
const sockets: Socket[] = [];
let server: ReturnType<typeof start> | undefined;
const frame = db.query<{ frame: number }, [string]>("SELECT frame FROM games WHERE hero=?");
function send(socket: Socket, message: ClientMessage) {
  const bytes = Buffer.from(JSON.stringify(message));
  if (bytes.length > 125) throw Error("Oversized test command");
  const mask = randomBytes(4);
  for (let i = 0; i < bytes.length; i++) bytes[i] = (bytes[i] ?? 0) ^ (mask[i % 4] ?? 0);
  socket.write(Buffer.concat([Buffer.from([129, 128 | bytes.length]), mask, bytes]));
}
// Restore the same starting checkpoint for every copy of a fixture. Each
// socket still opens a separate game and writes its own input journal.
const templates = new Map<string, string>();
async function seed(index: number) {
  const fixture = mode === "party" || mode === "field" ? `f${index % 4}` : "t0";
  const save = readFileSync(join(DQIX_PARTY_SAVES, `${fixture}.sav`));
  // Use real gear from three other character records, then a lightly
  // equipped Hero. Change the private buffer only and reseal both slots.
  const variant = mixed ? index % 5 : 0;
  if (variant) {
    for (const offset of [0, SLOT]) {
      const slot = save.subarray(offset, offset + SLOT);
      const hero = slot.readUInt8(7572);
      if (hero + 3 >= 13 || !sealed(save, offset)) throw Error("Unexpected party fixture");
      const gear = 136 + 572 * hero + 352;
      const source = gear + 572 * variant;
      if (variant === 4) slot.writeUInt32LE(0, gear + 14);
      else slot.copy(slot, gear, source, source + 28);
      slot.writeUInt32LE(crc32(slot.subarray(136, 28644)), 132);
    }
  }
  const key = fixture + variant;
  const { id, code } = accounts.provision(save);
  const hero = accounts.list(id)[0]?.id,
    token = accounts.signIn(code);
  if (!hero || !token) throw Error("No benchmark account");
  const first = templates.get(key);
  if (first) {
    db.query("INSERT INTO games SELECT ?,version,frame,checkpoint,held FROM games WHERE hero=?").run(
      hero,
      first,
    );
    db.query("INSERT INTO snapshots SELECT ?,state FROM snapshots WHERE hero=?").run(hero, first);
    db.query("INSERT INTO profiles SELECT ?,name,level,vocation,updated FROM profiles WHERE hero=?").run(
      hero,
      first,
    );
    db.query("INSERT INTO canvassed SELECT ?,player FROM canvassed WHERE hero=?").run(hero, first);
  }
  const game = await Game.open(db, program, hero, save);
  for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
    game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
  if (!game.console.game.party_ready(0)) throw Error("No field control");
  if (!first) {
    game.checkpoint();
    if (mode !== "party") templates.set(key, hero);
  }
  return { game, token, hero };
}
async function prepare() {
  const users = [];
  for (let i = 0; i < players; ) {
    const host = await seed(i++);
    users.push({ token: host.token, hero: host.hero });
    if (mode !== "party") continue;
    const first = await seed(i++);
    users.push({ token: first.token, hero: first.hero });
    const group = Visit.start(host.game, first.game);
    for (let slot = 2; slot < 4; slot++) {
      const guest = await seed(i++);
      users.push({ token: guest.token, hero: guest.hero });
      for (
        let k = 0;
        k < 1200 && ![...group.seats.values()].every((g) => g.console.game.party_ready(slot));
        k++
      )
        group.advance([]);
      group.join(guest.game);
    }
    for (let f = 0; f < 600; f++) group.advance([]);
  }
  return users;
}
const round = (x: number) => Math.round(x * 100) / 100;
function quantiles(samples: number[]) {
  const values = samples.toSorted((a, b) => a - b);
  const at = (p: number) => round(values[Math.ceil(values.length * p) - 1] ?? 0);
  return { p50: at(0.5), p95: at(0.95), p99: at(0.99), max: at(1) };
}
// A short uncompressed text frame is a FIFO barrier. Exclude its two-byte
// header and payload. The last compressed picture can straddle TCP reads.
function drain(socket: Socket, peer: Peer) {
  const marker = randomBytes(16).toString("hex");
  return new Promise<number>((resolve, reject) => {
    let tail = "";
    const timeout = setTimeout(() => reject(Error("Timed out draining pictures")), 5000);
    function receive(chunk: Buffer) {
      tail = (tail + chunk.subarray(-marker.length).toString("latin1")).slice(-marker.length);
      if (tail !== marker) return;
      clearTimeout(timeout);
      socket.off("data", receive);
      resolve(socket.bytesRead - marker.length - 2);
    }
    socket.on("data", receive);
    peer.send(marker, false);
  });
}

try {
  const users = await prepare();
  Bun.gc(true);
  server = start(program, accounts, { port: 0, site: dir, seats: Math.max(4, players) });
  const { host, origin, port } = server.url;
  for (const { hero, token } of users) {
    const socket = connect(Number(port), "127.0.0.1");
    sockets.push(socket);
    socket.setNoDelay(true);
    socket.write(
      [
        `GET /game?display=${DISPLAY_VERSION}&poses=${plain ? 0 : 1}&hero=${hero} HTTP/1.1`,
        `Host: ${host}`,
        `Origin: ${origin}`,
        `Cookie: session=${token}`,
        "Connection: Upgrade",
        "Upgrade: websocket",
        "Sec-WebSocket-Version: 13",
        `Sec-WebSocket-Key: ${randomBytes(16).toString("base64")}`,
        "Sec-WebSocket-Extensions: permessage-deflate; client_max_window_bits",
        "",
        "",
      ].join("\r\n"),
    );
    await new Promise<void>((ok, bad) => {
      let header = "";
      function handshake(data: Buffer) {
        header += data.toString("latin1");
        if (!header.includes("\r\n\r\n")) return;
        socket.off("data", handshake);
        if (!/^HTTP\/1.1 101 /.test(header) || !/sec-websocket-extensions:.*permessage-deflate/i.test(header))
          bad(Error("Upgrade or compression failed"));
        else ok();
      }
      socket.on("data", handshake);
      socket.once("error", bad);
      socket.once("close", () => bad(Error("Closed on upgrade")));
    });
    socket.resume();
    if (mode !== "solo") send(socket, { type: "online" });
  }
  const frames = () => users.map((u) => frame.get(u.hero)?.frame ?? 0);
  const baseline = frames();
  let seats: { peer: Peer; socket: Socket; held: number; number: number }[] = [];
  let tick = 0;
  let failure: unknown;
  const warmup = fixed ? 480 : 240;
  const work: number[] = [],
    gaps: number[] = [],
    checkpointWork: number[] = [];
  let previousEnd = 0;
  let begin = 0;
  let done = false;
  const check = () => {
    if (failure) throw failure;
    if (sockets.some((s) => s.destroyed)) throw Error("Disconnected during load");
  };
  const drainAll = () => Promise.all(seats.map(({ socket, peer }) => drain(socket, peer)));
  function move(phase: number) {
    seats.forEach((seat, i) => {
      const buttons = (phase + i * 7) % 48 < 24 ? BUTTONS.right : BUTTONS.left;
      if (seat.held === buttons) return;
      seat.held = buttons;
      const input = { type: "input", number: ++seat.number, buttons } as const;
      // Wall mode uses real inbound packets. Equal work must place each edge
      // on the same tick regardless of network scheduling and CPU saturation.
      if (!fixed) send(seat.socket, input);
      else if (!seat.peer.data.controls.queue(input)) throw Error("Rejected test input");
    });
  }
  const deadline = performance.now() + 120000;
  probe.tick = (connected, advance) => {
    if (failure || done || (!begin && tick === warmup)) return;
    try {
      if (!seats.length) {
        const ready = users.map((u) => connected.get(u.hero));
        if (!ready.every((p): p is Peer => !!p?.data.game && (mode === "solo" || !!p.data.online))) return;
        seats = ready.map((peer, i) => {
          const socket = sockets[i];
          if (!socket) throw Error("Missing test socket");
          return { peer, socket, held: 0, number: 0 };
        });
      }
      const start = performance.now();
      const before = probe.checkpoints;
      if (fixed) move(tick);
      advance();
      tick++;
      const end = performance.now();
      if (begin) {
        work.push(end - start);
        gaps.push(end - previousEnd);
        if (probe.checkpoints !== before) checkpointWork.push(end - start);
        done = fixed ? tick === warmup + size : end - begin >= size * 1000;
      }
      previousEnd = end;
    } catch (error) {
      failure = error;
    }
  };
  const connecting = performance.now();
  let heartbeat = connecting;
  async function poll() {
    check();
    const now = performance.now();
    if (fixed && now - heartbeat >= 2000) {
      for (const s of sockets) send(s, { type: "heartbeat" });
      heartbeat = now;
    }
    if (!fixed) move(Math.floor((now - connecting) / FRAME_MS));
    await Bun.sleep(5);
  }
  while (tick < warmup) {
    if (performance.now() > deadline) throw Error("Timed out starting all Heroes");
    await poll();
  }
  const startFrames = frames();
  if (startFrames.some((f, i) => f - (baseline[i] ?? 0) !== warmup)) throw Error("Unequal warmup");
  // Verify the visible meshes/materials, not just distinct bytes in a save.
  // Keep the content and its hashes private. A battle may hide field models.
  const looks = new Set<bigint>();
  for (const { peer } of seats.slice(0, 5)) {
    const c = peer.data.game?.console;
    if (!c) throw Error("Missing console");
    const source = fieldHero(c);
    const model = source && modelOf(source.words, c);
    if (model) looks.add(Bun.hash(Buffer.concat([...model.lists.values(), ...model.textures.values()])));
  }
  if (mixed && mode === "crowd" && looks.size !== Math.min(players, 5))
    throw Error("Missing expected town appearances");
  await drainAll();
  const startBytes = sockets.map((s) => s.bytesRead);
  let bytes = startBytes;
  const rates: number[] = [],
    ticks: number[] = [];
  let peak = process.memoryUsage.rss();
  let previous = startFrames;
  probe.checkpoints = 0;
  probe.pictures = 0;
  probe.projections = 0;
  probe.missingArt = 0;
  probe.ghosts = 0;
  probe.animated = 0;
  const cpu = process.cpuUsage();
  begin = performance.now();
  previousEnd = begin;
  let last = begin;
  while (!done) {
    await poll();
    const stamp = performance.now();
    if (stamp - last >= 1000 || done) {
      peak = Math.max(peak, process.memoryUsage.rss());
      if (stamp - last >= 500 || !ticks.length) {
        const current = frames();
        ticks.push(Math.min(...current.map((v, i) => (1000 * (v - (previous[i] ?? 0))) / (stamp - last))));
        rates.push(
          ...sockets.map((s, i) => ((s.bytesRead - (bytes[i] ?? 0)) * 1000) / (stamp - last) / 1024),
        );
        previous = current;
        bytes = sockets.map((s) => s.bytesRead);
        last = stamp;
      }
    }
  }
  check();
  const endBytes = await drainAll();
  const elapsed = (previousEnd - begin) / 1000;
  const spent = process.cpuUsage(cpu);
  const cpuSeconds = (spent.user + spent.system) / 1e6;
  const played = frames().map((f, i) => f - (startFrames[i] ?? 0));
  const delivered = endBytes.map((b, i) => b - (startBytes[i] ?? 0));
  if (fixed && (played.some((n) => n !== size) || probe.pictures !== players * size))
    throw Error("Incomplete fixed run: check backpressure and server errors");
  if (!probe.pictures || played.some((n) => !n) || delivered.some((n) => n <= 0))
    throw Error("No delivered game frames");
  if (fixed && probe.checkpoints < Math.floor(size / 3600) * players)
    throw Error("Missing periodic checkpoints");
  if (probe.projections !== (plain ? probe.ghosts : 0)) throw Error("Unexpected server projection count");
  if (fixed && mode === "crowd" && probe.ghosts !== players * (players - 1) * size)
    throw Error("Incomplete crowd");
  const ratesAtFullSpeed = played.map((n, i) => ((delivered[i] ?? 0) * 1000) / (FRAME_MS * n * 1024));
  console.log(
    JSON.stringify({
      mode,
      local: process.env.DQIX_LOAD_LOCAL === "1",
      players,
      mixed,
      plain,
      serverProjections: probe.projections,
      warmupLooks: looks.size,
      clock: fixed ? "ticks" : "wall",
      warmup,
      seconds: round(elapsed),
      ticksPlayed: Math.min(...played),
      maxTicks: Math.max(...played),
      pictures: probe.pictures,
      missingArt: probe.missingArt,
      ghostsPerPicture: round(probe.ghosts / probe.pictures),
      animated: probe.animated,
      ordinary: probe.ghosts - probe.animated,
      minHz: round(Math.min(...played) / elapsed),
      windowsHz: quantiles(ticks),
      slowestWindow: round(Math.min(...ticks)),
      workMs: quantiles(work),
      gapMs: quantiles(gaps),
      checkpoints: probe.checkpoints,
      checkpointTicks: checkpointWork.length,
      checkpointTickMs: checkpointWork.length ? quantiles(checkpointWork) : null,
      cpu: round(cpuSeconds / elapsed),
      cpuSeconds: round(cpuSeconds),
      cpuUsPerPlayerTick: round((cpuSeconds * 1e6) / played.reduce((a, b) => a + b)),
      peakMiB: round(peak / 2 ** 20),
      processPeakMiB: round(process.resourceUsage().maxRSS / 1024),
      downBytes: delivered.reduce((a, b) => a + b),
      downKiB: quantiles(rates),
      simulatedKiB: quantiles(ratesAtFullSpeed),
      meanKiB: round(ratesAtFullSpeed.reduce((sum, rate) => sum + rate, 0) / players),
    }),
  );
} finally {
  for (const socket of sockets) socket.destroy();
  await server?.stop();
  db.close();
  rmSync(dir, { recursive: true });
}
