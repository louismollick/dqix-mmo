/** bun e2e/performance.ts [added round-trip ms=80] [alternate RTT ms]. Use 0 for a local baseline. */
import { DQIX_PARTY_SAVES, DQIX_ROM, E2E_BROWSER, launch, Player, Preview } from "./harness.ts";
import { observe } from "./observe.ts";

import { curves, refusedWalk, walking, walkStats } from "./walking.ts";

const refusal = Bun.argv[3] === "refusal";
const actions = Bun.argv[3] === "buttons";
const curve = actions || Bun.argv[3] === "curves";
const walk = curve || refusal || Bun.argv[3] === "walk";
const rtt = Number(Bun.argv[2] ?? 80);
const maxRtt = walk ? rtt : Number(Bun.argv[3] ?? rtt);
if (
  !Number.isInteger(rtt) ||
  rtt < 0 ||
  !Number.isInteger(maxRtt) ||
  maxRtt < rtt ||
  maxRtt > 500 ||
  Bun.argv.length > 4
)
  throw new Error(
    "Usage: bun e2e/performance.ts [round-trip ms 0-500] [higher round-trip ms up to 500 | walk | refusal | curves | buttons]",
  );
if (!DQIX_ROM || !DQIX_PARTY_SAVES) throw new Error("Set DQIX_ROM and DQIX_PARTY_SAVES");
if (E2E_BROWSER !== "chromium") throw new Error("Use Chromium for the canvas benchmark");

// Playwright's page WebSocket routing misses the game worker. Run this in the worker
// before it connects. Switch delay every second. Each direction has its own queue
// so messages already in flight cannot be overtaken when the delay drops.
function delaySocket(ms: number, high: number, jitter: boolean, refuse: boolean) {
  function direction() {
    const queue: (() => void)[] = [];
    let due = 0;
    return (deliver: () => void) => {
      const now = performance.now();
      // Calibrate the whole trip. The response samples a different
      // bucket from the request. Over a 50 s cycle, delay(t) plus
      // delay(t + delay(t)) gives 112/130/200 ms at p50/p95/p99,
      // with a 400 ms tail, before transport ordering and game ticks.
      const q = (Math.floor(now / 50) * 137 + 159) % 1000;
      const delay = jitter
        ? q < 750
          ? 56
          : q < 992
            ? 65
            : q < 999
              ? 144
              : 335
        : Math.floor(now / 1000) % 2
          ? high
          : ms;
      due = Math.max(due, now + delay);
      queue.push(deliver);
      setTimeout(() => queue.shift()?.(), due - now);
    };
  }
  let rejected = 0;
  const receive = direction();
  const send = direction();
  globalThis.WebSocket = class extends WebSocket {
    constructor(url: string | URL, protocols?: string | string[]) {
      super(url, protocols);
      console.debug("Benchmark socket connected", ms);
      this.addEventListener("message", (event) => {
        if (!event.isTrusted) return;
        event.stopImmediatePropagation();
        receive(() => {
          if (rejected && event.data instanceof ArrayBuffer) {
            // The first two varints are frame and input number. These
            // short trials stay below 128 inputs.
            const bytes = new Uint8Array(event.data);
            const end = bytes.findIndex((v) => v < 128);
            if (bytes[end + 1] === rejected) {
              console.debug("Refused", performance.timeOrigin + performance.now());
              rejected = 0;
            }
          }
          this.dispatchEvent(new MessageEvent("message", { data: event.data }));
        });
      });
    }
    send(data: Parameters<WebSocket["send"]>[0]) {
      // Simulate an unknown obstacle. Keep the receipt and the real
      // server pictures, but give the game no movement for this input.
      if (refuse && typeof data === "string") {
        const input = JSON.parse(data);
        if (input.type === "input" && input.buttons === 16) {
          rejected = input.number;
          data = JSON.stringify({ ...input, buttons: 0 });
        }
      }
      send(() => super.send(data));
    }
  };
}

function stats(samples: number[]) {
  const sorted = samples.toSorted((a, b) => a - b);
  if (!sorted.length) throw new Error("Missing benchmark samples");
  const at = (i: number) => sorted[Math.floor(i)] ?? 0;
  const n = sorted.length;
  const median = (at(n / 2) + at((n - 1) / 2)) / 2;
  return {
    n,
    p50: Math.round(median),
    p95: Math.round(at(Math.ceil(0.95 * n) - 1)),
    max: Math.round(at(n - 1)),
  };
}

const samples = 10;
const browser = await launch();
const server = new Preview();

async function run(save: "t0" | "f0") {
  const player = await Player.open(browser, save);
  const { page } = player;
  let sockets = 0;
  if (maxRtt) {
    // Intercepted worker scripts need Chromium's permission to reach loopback.
    await page.context().grantPermissions(["local-network-access"], { origin: server.url });
    page.on("console", (msg) => {
      if (msg.text().startsWith("Benchmark socket connected")) sockets++;
    });
    await page.route(`${server.url}/assets/worker-*.js`, async (route) => {
      const response = await route.fetch();
      await route.fulfill({
        response,
        body: `(${delaySocket})(${rtt / 2}, ${maxRtt / 2}, ${walk && rtt === 112}, ${refusal});\n${await response.text()}`,
      });
    });
  }
  await player.signIn(server.url, server.account(save).code);
  await player.play();

  await player.press("a");
  await player.press("a", 1500);
  if (curve) {
    console.log(JSON.stringify({ save, rtt, ...(await curves(player, actions)) }));
    await page.context().close();
    return;
  }
  if (refusal) {
    console.log(JSON.stringify({ save, rtt, trials: await refusedWalk(player) }));
    await page.context().close();
    return;
  }
  if (walk) {
    const result = await walking(player, save === "t0");
    if (maxRtt && sockets !== 1) throw Error("Delay socket missing");
    console.log(JSON.stringify({ save, rtt, ...walkStats(result, save === "t0"), ...result }));
    await page.context().close();
    return;
  }
  const meter = await page.evaluateHandle(observe, save === "t0");
  async function measure(scene: string, play: () => Promise<void>) {
    await meter.evaluate((m, name) => m.reset(name), scene);
    await play();
    const {
      ms,
      newMapAt,
      blackout,
      frames,
      moves,
      open,
      firstOpenMissed,
      close,
      selection,
      revertedKeys,
      missed,
    } = await meter.evaluate((m) => m.read());
    if (
      (scene === "walking" && moves.length !== 2 * samples) ||
      (scene === "wall" && moves.length !== samples) ||
      moves.some((move) => !move.held)
    )
      throw new Error(`Missing presses or releases in ${scene}`);
    const turning = moves.filter((_, i) => i % 2 === 0);
    const straight = moves.filter((_, i) => i % 2 === 1);
    if (
      scene === "walking" &&
      turning.some((move, i) => move.final <= 0 || move.map === undefined || move.key !== straight[i]?.key)
    )
      throw new Error("Cannot verify a same-facing start without completing the preceding turn");
    function travel(attempts: typeof moves) {
      const timing = (key: "center" | "scroll" | "map") => {
        const times = attempts.flatMap((m) => m[key] ?? []);
        return times.length ? stats(times) : null;
      };
      return {
        heldMs: stats(attempts.map((m) => m.held)),
        keyToCenterChangeMs: timing("center"),
        keyToSceneryMs: timing("scroll"),
        keyToMinimapMs: timing("map"),
        rejected: attempts.filter((m) => m.final <= 0 || m.map === undefined).length,
        poseReversions: attempts.filter((m) => m.reverted).length,
        // Horizontal scenery offsets sampled at one quarter of display resolution.
        correctionPx: stats(attempts.map((m) => 4 * m.correction)),
        overshootPx: stats(attempts.map((m) => 4 * (m.peak - m.final))),
        oppositePx: stats(attempts.map((m) => 4 * m.wrongWay)),
      };
    }
    if (maxRtt && sockets !== 1) throw new Error(`Expected one delayed socket, saw ${sockets}`);
    if (frames.length < 2) throw new Error(`No canvas frames in ${scene}`);
    if (player.errors.length) throw new Error(player.errors.join("\n"));
    const gaps = frames.slice(1).map((t, i) => t - (frames[i] ?? t));
    console.log(
      JSON.stringify({
        scene,
        rtt,
        ...(maxRtt !== rtt && { maxRtt }),
        ms: Math.round(ms),
        fps: Math.round((frames.length * 10000) / ms) / 10,
        gapMs: stats(gaps),
        ...(scene === "transition" && {
          keyToNewMapMs: Math.round(newMapAt),
          blackoutMs: Math.round(blackout),
        }),
        ...(scene === "walking" && {
          turning: travel(turning),
          sameFacing: travel(straight),
        }),
        ...(scene === "wall" && {
          attempts: moves.length,
          blocked: moves.filter((m) => m.final === 0 && m.map === undefined).length,
          sceneryDriftPx: stats(moves.map((m) => 4 * Math.max(m.peak, m.wrongWay))),
        }),
        ...(scene === "menus" && {
          missedTaps: missed.length,
          menuReversions: revertedKeys.length,
          ...(missed.length && { missed }),
          ...(revertedKeys.length && { revertedKeys }),
          firstOpenMs: firstOpenMissed || open[0] === undefined ? null : Math.round(open[0]),
          firstOpenMissed,
          keyToOpenMs: stats(open),
          repeatOpenMs: stats(open.slice(1)),
          keyToCursorMs: stats(selection),
          keyToCloseMs: stats(close),
        }),
      }),
    );
  }

  if (save === "t0") {
    // Start against a gatepost. The first short press turns the Hero and
    // moves partway across the gate. Let them stop before walking straight
    // toward the opposite post, so a quick turn cannot hide slow travel.
    await player.hold(550, "right");
    await page.waitForTimeout(700 + maxRtt);
    await measure("walking", async () => {
      for (let i = 0; i < samples; i++) {
        const direction = i % 2 ? "right" : "left";
        await player.hold(130, direction);
        await page.waitForTimeout(650 + maxRtt);
        await player.hold(550, direction);
        await page.waitForTimeout(400 + maxRtt);
      }
    });
    // Last walk ended against the right wall. Keep trying to go through it.
    await measure("wall", async () => {
      for (let i = 0; i < samples; i++) await player.press("right", Math.max(350, maxRtt + 200));
    });
    // A jitter burst can deliver a press and release in the same game
    // tick. Count taps that failed to stick, then retry once to continue.
    async function tap(key: "x" | "down" | "up" | "b") {
      const pause = key === "x" || key === "b" ? Math.max(550, 350 + maxRtt) : Math.max(350, 200 + maxRtt);
      for (let attempt = 0; attempt < 2; attempt++) {
        await player.press(key, pause);
        if (await meter.evaluate((m) => m.settled())) return;
      }
      throw new Error(`No lasting visible response to ${key}`);
    }
    await measure("menus", async () => {
      for (let i = 0; i < samples; i++) {
        await tap("x");
        if ((await player.layout()) !== "menu") throw new Error("Menu did not open");
        await tap("down");
        await tap("up");
        await tap("b");
        if ((await player.layout()) !== "field") throw new Error("Menu did not close");
      }
    });
    // Walk through the south gate and wait for a lit frame with a new location.
    await measure("transition", async () => {
      await player.hold(2100, "down");
      await player.until("field outside town", () => meter.evaluate((m) => m.arrived()), 10);
    });
  } else {
    await measure("field", () => page.waitForTimeout(3000));
    if (!(await player.inField())) throw new Error("Left the field during the idle sample");
    await player.findBattle();
    await player.confirmUntil(() => player.vitals().locator(".pc.on").isVisible(), 30);
    await measure("battle", () => player.confirmUntil(() => player.inField(), 90));
  }
  await page.context().close();
}

try {
  await server.start();
  if (!curve && !refusal) await run("t0");
  await run("f0");
} finally {
  try {
    await browser.close();
  } finally {
    await server.stop();
  }
}
