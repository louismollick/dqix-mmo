/** bun e2e/capacity.ts [players=2] [seconds=15] [machineUSDPerHour]
 * Separate worlds on the same map, with nearby players enabled. No browser or rendering.
 */
import { execFileSync } from "node:child_process";
import { readFileSync } from "node:fs";
import { Rom } from "../packages/rom/src/rom.ts";
import { ArtReader } from "../packages/wire/src/art.ts";
import { type ClientMessage, FRAME_MS } from "../packages/wire/src/messages.ts";
import { Decoder } from "../packages/wire/src/stream.ts";
import { BUTTONS } from "../server/src/console.ts";
import { DQIX_PARTY_SAVES, DQIX_ROM, Preview } from "./harness.ts";

const [players = 2, seconds = 15, hourly] = Bun.argv.slice(2).map(Number);
if (
  !Number.isInteger(players) ||
  players < 1 ||
  players > 8 ||
  !Number.isInteger(seconds) ||
  seconds < 1 ||
  (hourly !== undefined && (!Number.isFinite(hourly) || hourly < 0)) ||
  Bun.argv.length > 5
)
  throw new Error("Usage: bun e2e/capacity.ts [players 1-8] [whole seconds] [machine USD/hour]");
if (!DQIX_ROM || !DQIX_PARTY_SAVES) throw new Error("Set DQIX_ROM and DQIX_PARTY_SAVES");

const bytes = readFileSync(DQIX_ROM);
const art = new ArtReader(new Rom((offset, length) => bytes.subarray(offset, offset + length)));
const preview = new Preview();
// The browser types in e2e hide Bun's overload for setting request headers.
const ClientSocket = WebSocket as typeof WebSocket &
  (new (
    url: string,
    options: Bun.WebSocketOptions,
  ) => WebSocket);

function connect(index: number) {
  const { id, code } = preview.account(`f${index % 4}`);
  const hero = preview.accounts.list(id)[0]?.id;
  const token = preview.accounts.signIn(code);
  if (!hero || !token) throw new Error("Could not provision a player");
  const origin = preview.url;
  const socket = new ClientSocket(`${origin.replace("http", "ws")}/game?hero=${hero}`, {
    headers: { origin, cookie: `session=${token}` },
  });
  const send = (message: ClientMessage) => socket.send(JSON.stringify(message));
  const decoder = new Decoder(art);
  const stats = { frames: 0, withGhosts: 0, battle: 0, input: 0 };
  let number = 0;
  let held = 0;
  function play(data: ArrayBuffer) {
    const { frame, input, scene, ghosts } = decoder.decode(new Uint8Array(data));
    const started = scene.hero || stats.frames > 0;
    // Confirm through startup and encounters. Stagger reversals to keep nearby Heroes moving.
    const confirm = frame % 24 < 4 ? BUTTONS.a : 0;
    const walk = (stats.frames + index * 7) % 48 < 24 ? BUTTONS.right : BUTTONS.left;
    const buttons = !started || scene.vitals?.battle ? confirm : walk;
    if (buttons !== held) {
      held = buttons;
      send({ type: "input", buttons, number: ++number });
    }
    if (!started) return;
    stats.frames++;
    stats.input = input;
    if (ghosts.length) stats.withGhosts++;
    if (scene.vitals?.battle) stats.battle++;
  }
  let failure: unknown;
  socket.binaryType = "arraybuffer";
  socket.onopen = () => send({ type: "online" });
  socket.onmessage = ({ data }) => {
    if (typeof data === "string") return;
    try {
      play(data);
    } catch (error) {
      failure = error;
      socket.close();
    }
  };
  return {
    socket,
    read() {
      if (failure) throw failure;
      if (socket.readyState >= WebSocket.CLOSING) throw new Error(`Player ${index + 1} disconnected`);
      return { ...stats };
    },
  };
}

// Cumulative CPU time (minutes:seconds on macOS, hours:minutes:seconds on Linux), RSS in KiB.
function sample(pid: string) {
  const [time, rss] = execFileSync("ps", ["-p", pid, "-o", "time=,rss="], { encoding: "utf8" })
    .trim()
    .split(/\s+/);
  if (!time || !rss) throw new Error("Missing server statistics");
  const cpu = time.split(":").reduce((seconds, part) => seconds * 60 + Number(part), 0);
  return { cpu, mib: Number(rss) / 1024, at: performance.now() };
}

const clients: ReturnType<typeof connect>[] = [];
try {
  await preview.start();
  const pid = String(preview.pid);
  for (let i = 0; i < players; i++) clients.push(connect(i));
  const deadline = performance.now() + 90_000;
  while (!clients.every((c) => c.read().frames >= 120)) {
    if (performance.now() > deadline) throw new Error("Timed out warming up field play");
    await Bun.sleep(100);
  }

  const start = sample(pid);
  const before = clients.map((c) => c.read());
  let peak = start.mib;
  let end = start;
  for (let second = 1; second <= seconds; second++) {
    await Bun.sleep(Math.max(0, start.at + second * 1000 - performance.now()));
    for (const c of clients) c.read();
    end = sample(pid);
    peak = Math.max(peak, end.mib);
  }
  const elapsed = (end.at - start.at) / 1000;
  const round = (n: number) => Number(n.toFixed(2));
  const results = clients.map((c, i) => {
    const a = before[i];
    const b = c.read();
    if (!a || b.input <= a.input) throw new Error(`Player ${i + 1} stopped acknowledging input`);
    const frames = b.frames - a.frames;
    return {
      fps: round(frames / elapsed),
      frames,
      inputs: b.input - a.input,
      framesWithGhosts: b.withGhosts - a.withGhosts,
      battleFrames: b.battle - a.battle,
    };
  });
  console.log(
    JSON.stringify(
      {
        players,
        seconds: round(elapsed),
        targetFps: round(1000 / FRAME_MS),
        totalFps: round(results.reduce((sum, p) => sum + p.frames, 0) / elapsed),
        serverCpuCores: round((end.cpu - start.cpu) / elapsed),
        serverPeakSampledRssMiB: round(peak),
        machineUSDPerHour: hourly,
        usdPerActivePlayerHour: hourly === undefined ? undefined : hourly / players,
        results,
      },
      null,
      2,
    ),
  );
} finally {
  for (const c of clients) c.socket.close();
  await preview.stop();
}
