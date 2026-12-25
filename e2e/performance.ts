/** bun e2e/performance.ts [added round-trip ms=80]. Use 0 for a local baseline. */
import { DQIX_PARTY_SAVES, DQIX_ROM, E2E_BROWSER, launch, Player, Preview } from "./harness.ts";

const rtt = Number(Bun.argv[2] ?? 80);
if (!Number.isInteger(rtt) || rtt < 0 || rtt > 500 || Bun.argv.length > 3)
  throw new Error("Usage: bun e2e/performance.ts [round-trip ms 0-500]");
if (!DQIX_ROM || !DQIX_PARTY_SAVES) throw new Error("Set DQIX_ROM and DQIX_PARTY_SAVES");
if (E2E_BROWSER !== "chromium") throw new Error("Use Chromium for the canvas benchmark");

// Playwright's page WebSocket routing misses the game worker. Run this in the worker
// before it connects. Fixed delays keep messages in order, even during bursts.
function delaySocket(ms: number) {
  globalThis.WebSocket = class extends WebSocket {
    constructor(url: string | URL, protocols?: string | string[]) {
      super(url, protocols);
      console.debug("Benchmark socket connected", ms);
      this.addEventListener("message", (event) => {
        if (!event.isTrusted) return;
        event.stopImmediatePropagation();
        setTimeout(() => this.dispatchEvent(new MessageEvent("message", { data: event.data })), ms);
      });
    }
    send(data: Parameters<WebSocket["send"]>[0]) {
      setTimeout(() => super.send(data), ms);
    }
  };
}

// A muted video observes the actual game canvas, including missed draws. An idle
// requestAnimationFrame loop or a count of received packets would miss those.
async function observe() {
  const canvas = document.querySelector<HTMLCanvasElement>(".game > canvas");
  if (!canvas) throw new Error("No game canvas");
  const video = document.createElement("video");
  video.muted = true;
  video.srcObject = canvas.captureStream();
  await video.play();
  let start = performance.now();
  const frames: number[] = [];
  const frame: VideoFrameRequestCallback = (_, { presentationTime }) => {
    if (presentationTime >= start) frames.push(presentationTime);
    video.requestVideoFrameCallback(frame);
  };
  video.requestVideoFrameCallback(frame);

  // The layout flag can precede the menu itself. Look for its white top edge
  // across the centre of the captured 1280 by 720 picture in this town.
  const strip = document.createElement("canvas");
  strip.width = 32;
  strip.height = 24;
  const pixels = strip.getContext("2d", { willReadFrequently: true });
  if (!pixels) throw new Error("Cannot read the menu border");
  const menuVisible = () => {
    pixels.drawImage(video, 512, 24, 256, 24, 0, 0, 32, 24);
    const data = pixels.getImageData(0, 0, 32, 24).data;
    for (let y = 0; y < 24; y++) {
      let white = 0;
      for (let x = 0; x < 32; x++) {
        const i = (32 * y + x) * 4;
        if (Math.min(data[i] ?? 0, data[i + 1] ?? 0, data[i + 2] ?? 0) > 200) white++;
      }
      if (white >= 28) return true;
    }
    return false;
  };

  // Time both ends in Chromium, excluding Playwright's command round trip.
  const walk: number[] = [];
  const open: number[] = [];
  const close: number[] = [];
  window.addEventListener("keydown", ({ code, timeStamp }) => {
    function time(samples: number[], changed: () => boolean) {
      const check = () => {
        const elapsed = performance.now() - timeStamp;
        if (changed()) samples.push(elapsed);
        else if (elapsed < 1000) requestAnimationFrame(check);
      };
      requestAnimationFrame(check);
    }
    if (code === "Tab" && !menuVisible()) time(open, menuVisible);
    if (code === "Escape" && menuVisible()) time(close, () => !menuVisible());
    if (code === "ArrowLeft" || code === "ArrowRight") {
      const map = document.querySelector<HTMLCanvasElement>(".minimap");
      if (!map) return;
      const before = map.toDataURL();
      time(walk, () => map.toDataURL() !== before);
    }
  });

  return {
    reset() {
      start = performance.now();
      frames.length = walk.length = open.length = close.length = 0;
    },
    count: (action: "walk" | "open" | "close") => ({ walk, open, close })[action].length,
    read: () => ({ ms: performance.now() - start, frames, walk, open, close }),
  };
}

function stats(samples: number[]) {
  const sorted = samples.toSorted((a, b) => a - b);
  const at = (p: number) => Math.round(sorted[Math.ceil(sorted.length * p) - 1] ?? 0);
  return { n: samples.length, p50: at(0.5), p95: at(0.95), max: at(1) };
}

const samples = 10;
const browser = await launch();
const server = new Preview();

async function run(save: "t0" | "f0") {
  const player = await Player.open(browser, save);
  const { page } = player;
  let sockets = 0;
  if (rtt) {
    // Intercepted worker scripts need Chromium's permission to reach loopback.
    await page.context().grantPermissions(["local-network-access"], { origin: server.url });
    page.on("console", (msg) => {
      if (msg.text().startsWith("Benchmark socket connected")) sockets++;
    });
    await page.route(`${server.url}/assets/worker-*.js`, async (route) => {
      const response = await route.fetch();
      await route.fulfill({ response, body: `(${delaySocket})(${rtt / 2});\n${await response.text()}` });
    });
  }
  await player.signIn(server.url, server.account(save).code);
  await player.play();
  const meter = await page.evaluateHandle(observe);
  await player.press("a");
  await player.press("a", 1500);
  async function measure(scene: string, play: () => Promise<void>) {
    await meter.evaluate((m) => m.reset());
    await play();
    const { ms, frames, walk, open, close } = await meter.evaluate((m) => m.read());
    if (rtt && sockets !== 1) throw new Error(`Expected one delayed socket, saw ${sockets}`);
    if (frames.length < 2) throw new Error(`No canvas frames in ${scene}`);
    if (player.errors.length) throw new Error(player.errors.join("\n"));
    const gaps = frames.slice(1).map((t, i) => t - (frames[i] ?? t));
    console.log(
      JSON.stringify({
        scene,
        rtt,
        ms: Math.round(ms),
        fps: Math.round((frames.length * 10000) / ms) / 10,
        gapMs: stats(gaps),
        ...(scene === "walking" && { keyToMinimapMs: stats(walk) }),
        ...(scene === "menus" && { keyToOpenMs: stats(open), keyToCloseMs: stats(close) }),
      }),
    );
  }

  if (save === "t0") {
    // Wait for the captured change, even if the layout switched early.
    const observed = (action: "walk" | "open" | "close", index: number) =>
      player.until(
        `visible ${action} response`,
        async () => (await meter.evaluate((m, key) => m.count(key), action)) === index + 1,
        2,
      );
    // Town keeps random encounters out of the repeated input samples.
    await measure("walking", async () => {
      for (let i = 0; i < samples; i++) {
        await player.hold(550, i % 2 ? "right" : "left");
        await page.waitForTimeout(Math.max(400, 200 + rtt));
        await observed("walk", i);
      }
    });
    await measure("menus", async () => {
      for (let i = 0; i < samples; i++) {
        await player.press("x", Math.max(550, 350 + rtt));
        await observed("open", i);
        if ((await player.layout()) !== "menu") throw new Error("Menu did not open");
        await player.press("b", Math.max(550, 350 + rtt));
        await observed("close", i);
        if ((await player.layout()) !== "field") throw new Error("Menu did not close");
      }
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
  await run("t0");
  await run("f0");
} finally {
  try {
    await browser.close();
  } finally {
    await server.stop();
  }
}
