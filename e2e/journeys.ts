import { afterEach, beforeEach, expect, test } from "bun:test";
import { cpSync, readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import type { Browser } from "playwright-core";
import type { BattleUpdate } from "../packages/wire/src/battle.ts";
import { FRAME_MS } from "../packages/wire/src/messages.ts";
import { battlePrompt, submitTurn } from "../server/src/battle.ts";
import { BUTTONS, loadProgram } from "../server/src/console.ts";
import { Conversation } from "../server/src/dialogue.ts";
import { Game } from "../server/src/game.ts";
import { clientEntry } from "../server/src/main.ts";
import { complete, hasQuickSave, SLOT, summarize } from "../server/src/save.ts";
import { readVitals } from "../server/src/vitals.ts";
import { encounter, field, hold } from "../server/test/encounter.ts";
import { stageDialogue, stageTurn } from "../server/test/rooms/staging.ts";
import { importCard } from "../world/src/save.ts";
import { DQIX_PARTY_SAVES, DQIX_ROM, E2E_BROWSER, launch, Player, Preview } from "./harness.ts";
import { chat, meet, visit } from "./social.ts";

if (!DQIX_ROM || !DQIX_PARTY_SAVES) throw new Error("Set DQIX_ROM and DQIX_PARTY_SAVES");
let server: Preview;
let browser: Browser;
beforeEach(async () => {
  server = new Preview();
  await server.start();
  browser = await launch();
});
afterEach(async () => {
  try {
    await browser?.close();
  } finally {
    await server.stop();
  }
});

test("the homepage paints with its fonts on first load and refresh", async () => {
  const { page } = await Player.open(browser, "fonts");
  await page.route("**/*.woff2", async (route) => {
    await Bun.sleep(300);
    await route.continue();
  });
  await page.addInitScript(() => {
    const firstFrame = () => {
      if (!document.querySelector(".wordmark")) return requestAnimationFrame(firstFrame);
      const ready = ["Nunito Variable", "Pixelify Sans Variable", "Bree Serif"].every((name) =>
        document.fonts.check(`16px "${name}"`),
      );
      document.documentElement.dataset.fontsReady = String(ready);
    };
    requestAnimationFrame(firstFrame);
  });
  await page.goto(server.url);
  for (const refresh of [false, true]) {
    if (refresh) await page.reload();
    const html = page.locator("html[data-fonts-ready]");
    expect(await html.getAttribute("data-fonts-ready")).toBe("true");
  }
});

test("create a named Hero and win the first battle with a story companion", async () => {
  const account = server.account();
  const p = await Player.open(browser, "create");
  const { page } = p;
  await p.signIn(server.url, account.code);
  await page.getByRole("button", { name: "New Hero" }).click();
  await page.getByLabel("Character creation").waitFor();
  for (let i = 0; i < 7; i++) await p.press("a", 50);
  await p.press("b", 50);
  await p.press("a", 50);
  // r, u, n, correct the last letter and confirm at 1280 by 720.
  for (const [x, y] of [
    [880, 340],
    [995, 340],
    [995, 417],
    [880, 340],
    [1120, 475],
    [840, 340],
    [1178, 475],
  ] as const) {
    await page.mouse.click(x, y, { delay: 100 });
    await page.waitForTimeout(80);
  }
  await p.shot("name");
  // Observe the actual worker-to-worklet deliveries across the first
  // picture. Only a room takes ownership of the creation music here.
  const worker = page.workers().find((w) => w.url().includes("/assets/worker-"));
  if (!worker) throw Error("Missing game worker");
  await worker.evaluate(() => {
    const sound: string[] = [];
    Reflect.set(globalThis, "creationSound", sound);
    MessagePort.prototype.postMessage = new Proxy(MessagePort.prototype.postMessage, {
      apply(post, port, args) {
        const messages = args[0]?.messages;
        if (messages)
          for (const m of messages) {
            if (messages.length === 1 && m.type === "stop" && m.player === 0) sound.push("stop");
            if (m.type === "state" || (m.type === "prepare" && m.archive === "bgm")) sound.push("score");
          }
        return Reflect.apply(post, port, args);
      },
    });
  });
  await p.press("a");
  await p.until("named Hero", async () => !!server.accounts.list(account.id)[0]?.summary, 45);
  await page.getByRole("button", { name: "Skip", exact: true }).waitFor();
  const sound = await worker.evaluate(() => Reflect.get(globalThis, "creationSound") as string[]);
  const next = process.env.E2E_SERVER === "next";
  expect(sound.slice(0, next ? 2 : 1)).toEqual(next ? ["stop", "score"] : ["score"]);
  await page.getByRole("button", { name: "Heroes", exact: true }).click();
  await page.getByRole("button", { name: /rune.*Lv 1\b/ }).waitFor();
  expect(server.accounts.list(account.id)).toHaveLength(1);
  const playing = page.waitForEvent("worker");
  await page.getByRole("button", { name: "Play", exact: true }).click();
  const game = await playing;
  // Measure both directions on the game socket's own clock. WebKit can
  // omit received worker frames from Playwright's page socket events.
  type Timing = { announced: number; submitted: number; replaced: boolean };
  await game.evaluate((frameMs) => {
    const timing: Timing = { announced: 0, submitted: 0, replaced: false };
    Reflect.set(globalThis, "battleTiming", timing);
    const send = WebSocket.prototype.send;
    let socket: WebSocket | undefined;
    WebSocket.prototype.send = function (data) {
      if (!socket) {
        socket = this;
        this.addEventListener("message", ({ data }) => {
          if (typeof data !== "string" || timing.announced) return;
          const update = JSON.parse(data) as BattleUpdate;
          if (update.type !== "battlePrompt" || update.facts?.[0]?.kind !== "begin") return;
          const clear = update.facts.find((f) => f.kind === "clear");
          if (clear) timing.announced = performance.now() + clear.tick * frameMs;
        });
      } else if (this !== socket) timing.replaced = true;
      if (typeof data === "string" && JSON.parse(data).type === "submitTurn")
        timing.submitted ||= performance.now();
      send.call(this, data);
    };
  }, FRAME_MS);
  const timing = () => game.evaluate(() => Reflect.get(globalThis, "battleTiming") as Timing);
  const skip = page.getByRole("button", { name: "Skip", exact: true });
  async function skipScene() {
    await skip.click();
    await page.getByRole("dialog").getByRole("button", { name: "Skip" }).click();
    await skip.waitFor({ state: "hidden" });
  }
  await skipScene();
  await p.until("first battle", () => p.inBattle(), 30);
  await p.confirmUntil(async () => !!(await timing()).submitted, 30);
  if (next) {
    const { announced, submitted, replaced } = await timing();
    expect(replaced).toBeFalse();
    expect(announced).toBeGreaterThan(0);
    expect(submitted).toBeGreaterThanOrEqual(announced);
  }
  await p.shot("first-battle");
  await p.confirmUntil(() => skip.isVisible(), 90);
  await skipScene();
  await p.until("field after victory", () => p.inField(), 30);
  await p.shot("first-field");
  expect(p.errors).toEqual([]);
});

for (const crash of ["before", "after"] as const)
  test(`reconnect after a crash ${crash} committing creation`, async () => {
    const account = server.account();
    const p = await Player.open(browser, "create-reconnect", { hasTouch: true });
    const { page } = p;
    await p.signIn(server.url, account.code);
    await page.evaluate(() => {
      Worker.prototype.postMessage = new Proxy(Worker.prototype.postMessage, {
        apply(post, worker, args) {
          const [message] = args;
          if (message.type === "input" && message.touch) document.body.dataset.pen = "sent";
          return Reflect.apply(post, worker, args);
        },
      });
    });
    const sent: string[] = [];
    page.on("websocket", (socket) =>
      socket.on("framesent", ({ payload }) => {
        if (typeof payload === "string") {
          const message = JSON.parse(payload);
          if (message.type === "createHero") sent.push(message.id);
        }
      }),
    );
    const worker = page.waitForEvent("worker");
    await page.getByRole("button", { name: "New Hero" }).click();
    await page.getByLabel("Character creation").waitFor();
    const tap = (button: string) => page.locator(`[data-button=${button}]`).tap();
    for (let i = 0; i < 8; i++) await tap("a");
    await page.touchscreen.tap(880, 340);
    expect(await page.locator("body").getAttribute("data-pen")).toBeNull();
    // From the first letter, wrap left and follow the last column to OK.
    // Playwright's touchscreen only taps, so drag the on-screen stick with the mouse.
    const stick = await page.locator(".stick-rest").boundingBox();
    if (!stick) throw new Error("Missing stick");
    const x = stick.x + stick.width / 2;
    const y = stick.y + stick.height / 2;
    for (const direction of ["down", "left", "down", "down", "down"]) {
      await page.mouse.move(x, y);
      await page.mouse.down();
      await page.mouse.move(direction === "left" ? x - 35 : x, direction === "down" ? y + 35 : y);
      await page.mouse.up();
    }
    await tap("a");
    await page.waitForTimeout(100);
    // Drop the request or suppress its reply. The next worker has a clean socket.
    await (await worker).evaluate((when) => {
      const send = WebSocket.prototype.send;
      WebSocket.prototype.send = function (data) {
        if (typeof data === "string" && JSON.parse(data).type === "createHero") {
          this.onmessage = null;
          if (when === "before") return;
        }
        send.call(this, data);
      };
    }, crash);
    await tap("a");
    const committed = async () => !!server.accounts.list(account.id)[0]?.summary;
    if (crash === "after") await p.until("creation commit", committed, 10);
    await server.crash();
    await page.getByText("Reconnecting…").waitFor();
    expect(await committed()).toBe(crash === "after");
    await server.start();
    await p.until("recovered Hero", committed, 20);
    await p.until("resumed story", async () => server.storyResumed(), 20);
    expect(sent).toHaveLength(1);
    expect(server.db.query("SELECT id FROM creations").all()).toEqual([{ id: sent[0] }]);
    expect(p.errors).toEqual([]);
  });

test("stale creation reloads the scene and Back leaves the first page", async () => {
  const account = server.account();
  const p = await Player.open(browser, "stale-creation");
  const { page } = p;
  await p.signIn(server.url, account.code);
  const sockets = gameSockets(p);
  const worker = page.waitForEvent("worker");
  await page.getByRole("button", { name: "New Hero" }).click();
  await page.getByLabel("Character creation").waitFor();
  for (let i = 0; i < 8; i++) await p.press("a", 50);
  await page.mouse.click(1178, 475);
  await (await worker).evaluate(() => {
    const send = WebSocket.prototype.send;
    WebSocket.prototype.send = function (data) {
      if (typeof data === "string" && JSON.parse(data).type === "createHero")
        data = JSON.stringify({ ...JSON.parse(data), revision: "0".repeat(36) });
      send.call(this, data);
    };
  });
  await p.press("a", 100);
  await page.getByText("Reconnecting…").waitFor();
  await page.getByText("Reconnecting…").waitFor({ state: "hidden" });
  expect(sockets).toHaveLength(2);
  await p.press("b");
  await page.getByText("Adventure log").waitFor();
  expect(server.db.query("SELECT * FROM creations").get()).toBeNull();
  expect(p.errors).toEqual([]);
});

test("walk, open and close the menu, fight and return to the field", async () => {
  const p = await Player.open(browser, "solo");
  await p.signIn(server.url, server.account("f0").code);
  await p.play();
  await p.page.waitForTimeout(900);
  const start = await p.place();
  await p.hold(600, "left");
  await p.until("movement", async () => (await p.place()) !== start, 5);
  await p.shot("walk");
  await p.press("x");
  await p.page.locator("[data-menu]").waitFor();
  await p.shot("menu");
  await p.press("b");
  await p.page.locator(".game:not([data-menu])").waitFor();
  await p.findBattle();
  await p.confirmUntil(() => p.vitals().locator(".pc.on").isVisible(), 30);
  await p.shot("commands");
  await p.confirmUntil(() => p.inField(), 90);
  await p.shot("return");
  expect(p.errors).toEqual([]);
});

test("save and return to the field after a reload and a crash with a menu open", async () => {
  const p = await Player.open(browser, "recover");
  const { page } = p;
  const { id, code } = server.account("t0");
  const hero = server.accounts.list(id)[0]?.id;
  if (!hero) throw new Error("Missing Hero");
  const save = () => server.accounts.hero(id, hero)?.save;
  const initial = save();
  if (!initial) throw new Error("Missing initial save");
  let opening = "";
  page.on("websocket", (socket) =>
    socket.on("framesent", ({ payload }) => {
      if (typeof payload !== "string") return;
      const m = JSON.parse(payload);
      if (m.type === "menu" && m.action.kind === "openMenu") opening = m.id;
    }),
  );
  await p.signIn(server.url, code);
  await p.play();
  await page.waitForTimeout(1400);
  const start = await p.place();
  await p.hold(500, "left");
  await p.until("automatic Quick Save", async () => !!server.saveReceipt(hero), 100);
  const spot = await p.place();
  expect(spot !== start).toBe(true);
  const saved = save();
  if (!saved) throw new Error("Missing Quick Save");
  expect(hasQuickSave(saved) && complete(saved)).toBe(true);
  expect(summarize(saved)).toEqual(summarize(initial));
  expect(Buffer.from(saved.subarray(0, SLOT)).equals(initial.subarray(0, SLOT))).toBe(true);
  expect(Buffer.from(saved).equals(initial)).toBe(false);

  // The browser drops its selection on disconnect. The server closes
  // the hidden menu on resume, including when restoring from the journal.
  const menu = page.locator("[data-menu]");
  const field = page.locator(".game:not([data-menu])");
  const openMenu = async () => {
    opening = "";
    await p.press("x");
    await menu.waitFor();
    await p.until("committed open", async () => !!opening && server.committedMenu(hero, opening), 10);
  };
  await openMenu();
  const receipt = server.saveReceipt(hero, true);
  await page.reload();
  const pick = page.locator("input[type=file]");
  await field.or(pick).waitFor({ state: "attached" });
  if (await pick.count()) await pick.setInputFiles(DQIX_ROM);
  await field.waitFor();
  await p.until("restored position", async () => (await p.inField()) && (await p.place()) === spot, 15);
  await p.shot("reload");
  await p.until("saved after closing", async () => server.saveReceipt(hero, true) > receipt, 10);
  await openMenu();
  await server.crash();
  const offline = page.getByText("Reconnecting…");
  await offline.waitFor();
  await server.start();
  await offline.waitFor({ state: "hidden" });
  await p.until(
    "control after restart",
    async () => (await p.layout()) === "field" && (await p.inField()),
    15,
  );
  await p.shot("restart");
  expect((await p.place()) === spot).toBe(true);
  await page.getByRole("button", { name: "Heroes", exact: true }).click();
  const download = page.waitForEvent("download");
  await page.getByRole("button", { name: "Download", exact: true }).click();
  const file = readFileSync(await (await download).path());
  const latest = save();
  if (!latest) throw new Error("Missing resumed save");
  expect(file.equals(latest)).toBe(true);
  expect(summarize(file)).toEqual(summarize(saved));
  // A separate account has no online snapshot. It must reach the same spot from the file alone.
  const copy = await Player.open(browser, "download");
  await copy.signIn(server.url, server.accounts.provision(file).code);
  await copy.play();
  await copy.until("saved position", async () => (await copy.place()) === spot, 10);
  expect(copy.errors).toEqual([]);
  expect(p.errors).toEqual([]);
});

test("a new client build reloads an open tab once and resumes the same Hero", async () => {
  const p = await Player.open(browser, "new-build");
  const { page } = p;
  await p.signIn(server.url, server.account("f0").code);
  await p.play();
  const spot = await p.place();
  const hero = page.url();
  // Private WebKit pages can lose their local ROM on reload. The account and
  // selected Hero must survive a new file pick without another sign-in.
  async function restoreRom() {
    if (E2E_BROWSER !== "webkit") return;
    const file = page.locator("input[type=file]");
    await file.or(page.locator(".game")).first().waitFor({ state: "attached" });
    if (await file.count()) await file.setInputFiles(DQIX_ROM);
  }
  const site = join(server.dir, "next");
  cpSync(join(import.meta.dirname, "../client/dist"), site, { recursive: true });
  const index = join(site, "index.html");
  const html = readFileSync(index, "utf8");
  const old = clientEntry(html);
  if (!old) throw Error("Missing built entry");
  const next = "/assets/index-next.js";
  cpSync(join(site, old), join(site, next));
  writeFileSync(index, html.replace(old, next));
  let loads = 0;
  page.on("load", () => loads++);
  await server.crash();
  await page.getByText("Reconnecting…").waitFor();
  await server.start(site);
  expect((await fetch(server.url)).headers.get("cache-control")).toBe("no-cache");
  await page.locator(`script[src="${next}"]`).waitFor({ state: "attached" });
  await restoreRom();
  await p.until("field after update", () => p.inField(), 20);
  expect(page.url()).toBe(hero);
  expect((await p.place()) === spot).toBe(true);
  await p.until(
    "menu after update",
    async () => (await p.layout()) === "menu",
    15,
    () => p.press("x"),
  );
  expect(loads).toBe(1);
  // A stale cache serves the old entry again on a manual refresh.
  await page.route(hero, (route) => route.fulfill({ contentType: "text/html", body: html }));
  await page.reload();
  await restoreRom();
  await page.getByText("The game has changed. Refresh the page to continue.").waitFor();
  expect(loads).toBe(2);
  expect(p.errors).toEqual([]);
});

// This runs in the game worker. Inject the bad packet before its next outgoing message.
function breakPicture() {
  const original = WebSocket.prototype.send;
  WebSocket.prototype.send = function () {
    WebSocket.prototype.send = original;
    this.dispatchEvent(new MessageEvent("message", { data: new ArrayBuffer(0) }));
  };
}

async function inWorker(page: Player["page"], setup: () => void) {
  // The WebKit worker can send its first message before Playwright reports it.
  if (E2E_BROWSER === "webkit") {
    await page.route("**/assets/worker-*.js", async (route) => {
      const response = await route.fetch();
      await route.fulfill({ response, body: `(${setup})();\n${await response.text()}` });
    });
  } else page.on("worker", (worker) => worker.evaluate(setup));
}

test("two broken first pictures stop automatic retries", async () => {
  const p = await Player.open(browser, "unreadable");
  await p.signIn(server.url, server.account("f0").code);
  const sockets = gameSockets(p);
  await inWorker(p.page, breakPicture);
  await p.page.getByRole("button", { name: "Play", exact: true }).click();
  await p.page.getByText("Couldn’t read the game picture. Refresh the page to retry.").waitFor();
  expect(sockets).toHaveLength(2);
  expect(p.errors).toEqual([]);
});

function gameSockets(player: Player) {
  const connections: string[] = [];
  player.page.on("websocket", (socket) => {
    const url = new URL(socket.url());
    if (url.pathname === "/game") connections.push(socket.url());
  });
  return connections;
}

for (const [label, journey] of [
  ["see another Hero and exchange chat messages", chat],
  ["join a Visit, fight together and leave", visit],
] as const)
  test(label, async () => {
    const a = await Player.open(browser, `${journey.name}-host`);
    const b = await Player.open(browser, `${journey.name}-guest`);
    const sockets = journey === chat ? [a, b].map(gameSockets) : [];
    await journey(server, a, b);
    for (const connections of sockets) expect(connections).toHaveLength(1);
    expect([...a.errors, ...b.errors]).toEqual([]);
  });

test("opening a Visit request on a phone leaves the keyboard closed", async () => {
  const host = await Player.open(browser, "host");
  const phone = await Player.open(browser, "phone", {
    hasTouch: true,
    isMobile: true,
    viewport: { width: 390, height: 844 },
  });
  const { guestCard } = await meet(server, host, phone);
  // meet uses keyboard controls. Switch back to touch before the invitation arrives.
  await phone.page.touchscreen.tap(195, 260);
  await guestCard.click();
  await host.page.getByRole("button", { name: "Invite" }).click();
  const { page } = phone;
  await page.getByText(/invites you to visit/).waitFor();
  await page.getByRole("button", { name: "Chat", exact: true }).tap();
  await page.getByRole("button", { name: "Accept" }).waitFor();
  const input = page.getByRole("textbox", { name: "Map chat" });
  expect(await input.evaluate((el) => el === document.activeElement)).toBe(false);
  await input.tap();
  expect(await input.evaluate((el) => el === document.activeElement)).toBe(true);
});

test("a broken display packet reconnects only the affected player with a full picture", async () => {
  const p = await Player.open(browser, "reconnect");
  const other = await Player.open(browser, "reconnect-peer", {
    hasTouch: true,
    isMobile: true,
    viewport: { width: 844, height: 390 },
  });
  const connections = gameSockets(p);
  const peerConnections = gameSockets(other);
  const { guestCard, hostCard } = await meet(server, p, other);
  const together = async () => (await guestCard.isVisible()) && (await hostCard.isVisible());
  await Promise.all(
    [p, other].map((player) =>
      player.page.waitForFunction(() =>
        Object.keys(localStorage).some(
          (key) => key.startsWith("portrait:") && localStorage.getItem(key)?.startsWith("data:image/jpeg"),
        ),
      ),
    ),
  );
  await p.hold(360, "r");
  const worker = p.page.workers().find((w) => w.url().includes("/assets/worker-"));
  if (!worker) throw new Error("Missing game worker");
  await worker.evaluate(breakPicture);
  await p.until(
    "fresh picture",
    async () => connections.length > 1 && (await p.inField()) && (await together()),
    20,
  );
  await p.until(
    "menu after reconnect",
    async () => (await p.layout()) === "menu",
    10,
    () => p.press("x"),
  );
  await p.press("b");
  await p.until("both nameplates after return", together, 15);
  expect(connections).toHaveLength(2);
  expect(peerConnections).toHaveLength(1);
  expect([...p.errors, ...other.errors]).toEqual([]);
});

test("use phone controls and rotate with a menu open", async () => {
  const p = await Player.open(browser, "mobile", {
    hasTouch: true,
    isMobile: true,
    deviceScaleFactor: 3,
    viewport: { width: 844, height: 390 },
  });
  const { page } = p;
  await page.addInitScript(() => {
    window.AudioWorkletNode = class extends AudioWorkletNode {
      constructor(context: BaseAudioContext, name: string, options?: AudioWorkletNodeOptions) {
        super(context, name, options);
        const monitor = context.createAnalyser();
        this.connect(monitor);
        Object.assign(context, { monitor });
      }
    };
    window.AudioContext = class extends AudioContext {
      constructor(options?: AudioContextOptions) {
        super(options);
        Object.assign(window, { gameAudio: this });
      }
    };
  });
  const { id, code } = server.account("f0");
  const hero = server.accounts.list(id)[0]?.id;
  if (!hero) throw new Error("Missing Hero");
  await p.signIn(server.url, code);
  let right = false;
  let released = false;
  page.on("websocket", (socket) =>
    socket.on("framesent", ({ payload }) => {
      if (typeof payload !== "string") return;
      const m = JSON.parse(payload);
      if (m.type !== "input") return;
      if (m.buttons & 16) right = true;
      if (right) released = m.buttons === 0;
    }),
  );
  await page.getByRole("button", { name: "Play", exact: true }).tap();
  const tap = (key: string) => page.locator(`[data-button=${key}]`).tap({ timeout: 5000 });
  await p.until(
    "field",
    () => p.inField(),
    20,
    () => tap("a"),
    400,
  );
  await page.waitForTimeout(1200);
  const start = await p.place();
  // A fresh primary touch recovers a button even if the previous lift
  // and capture loss both went missing without a page blur.
  await page.evaluate(() => {
    for (const event of ["pointerup", "lostpointercapture"])
      window.addEventListener(event, (e) => e.stopPropagation(), { capture: true, once: true });
  });
  const held = page.locator("[data-button=b].border-gold");
  await tap("b");
  expect(await held.count()).toBe(1);
  // The next gesture may start on the stick before another finger taps B.
  await page.touchscreen.tap(105, 300);
  expect(await held.count()).toBe(0);
  await tap("b");
  expect(await held.count()).toBe(0);
  // The stick handles pointer capture. Playwright's touchscreen only supports taps.
  await page.mouse.move(105, 300);
  await page.mouse.down();
  await page.mouse.move(55, 300, { steps: 5 });
  await page.waitForTimeout(700);
  // A phone can leave without pointerup or pointercancel. The old finger
  // must not move the stick again after the page becomes visible.
  // Headless browsers do not suspend sound on a simulated app switch.
  const playing = () => {
    const audio = (window as Window & { gameAudio?: AudioContext & { monitor?: AnalyserNode } }).gameAudio;
    if (audio?.state !== "running" || !audio.monitor) return false;
    const samples = new Float32Array(audio.monitor.fftSize);
    audio.monitor.getFloatTimeDomainData(samples);
    return samples.some((sample) => Math.abs(sample) > 0.001);
  };
  await page.waitForFunction(playing);
  await page.evaluate(async () => {
    const audio = (window as Window & { gameAudio?: AudioContext }).gameAudio;
    for (const hidden of [true, false]) {
      if (hidden) await audio?.suspend();
      Object.defineProperty(document, "hidden", { configurable: true, value: hidden });
      document.dispatchEvent(new Event("visibilitychange", { bubbles: true }));
    }
    Reflect.deleteProperty(document, "hidden");
  });
  await page.waitForFunction(playing, undefined, { timeout: 3000 });
  await page.mouse.move(150, 300);
  await page.locator(".stick-rest").waitFor({ timeout: 2000 });
  await page.mouse.up();
  await p.until("movement from the stick", async () => (await p.place()) !== start, 5);
  expect(right).toBe(false);
  // Opening the menu pauses braking. The room resumes that motion on reconnect.
  // Wait for each gesture's own automatic Quick Save so the first release
  // can't satisfy the wait for the flick.
  let receipt = 0;
  const savedPosition = async () => {
    if (!server.next) return;
    await p.until("fresh Quick Save", async () => server.saveReceipt(hero) > receipt, 10);
    receipt = server.saveReceipt(hero);
    const save = server.accounts.hero(id, hero)?.save;
    const quick = save && importCard(save).quick;
    if (!quick?.position) throw new Error("Missing Quick Save position");
    return { map: quick.map, ...quick.position };
  };
  await savedPosition();
  // A short flick can move and release between two animation frames.
  await page.mouse.move(105, 300);
  await page.mouse.down();
  await page.evaluate(() => {
    window.addEventListener(
      "pointermove",
      (e) => {
        e.target?.dispatchEvent(new PointerEvent("pointerup", { bubbles: true, pointerId: e.pointerId }));
      },
      { once: true },
    );
  });
  await page.mouse.move(145, 300);
  await page.mouse.up();
  await p.until("short stick flick", async () => right && released, 2);
  const position = await savedPosition();
  await p.shot("field");
  const boxes = () =>
    page
      .locator(".game > canvas:first-child, .stick-rest, [data-button]")
      .evaluateAll((elements) => elements.map((el) => el.getBoundingClientRect().toJSON()));
  const density = () =>
    page
      .locator(".game > canvas:first-child")
      .evaluate((el) => (el as HTMLCanvasElement).width / el.clientWidth);
  await p.until("bare field at density two", async () => (await density()) === 2, 5);
  const fieldBoxes = await boxes();
  expect(fieldBoxes).toHaveLength(8);
  await tap("x");
  await page.locator("[data-menu]").waitFor();
  await page.waitForTimeout(350); // Let the menu finish opening before inspecting its layout.
  const checkMenu = async () => {
    expect(await density()).toBe(3);
    expect(await p.vitals().isVisible()).toBe(true);
    expect(await p.vitals().getByRole("button").count()).toBe(0);
    expect(await page.getByRole("button", { name: "Chat", exact: true }).isVisible()).toBe(false);
    expect(await page.getByRole("button", { name: "Controls", exact: true }).isVisible()).toBe(false);
    expect(
      await page
        .locator(".game > canvas:first-child")
        .evaluate((el) => el.clientHeight === el.parentElement?.clientHeight),
    ).toBe(true);
  };
  await checkMenu();
  expect(await boxes()).toEqual(fieldBoxes);
  await p.shot("menu");
  await page.setViewportSize({ width: 390, height: 844 });
  await page.waitForFunction(() => document.querySelector(".game")?.clientWidth === 844);
  await checkMenu();
  await p.shot("portrait");
  for (const key of ["a", "b", "x", "y", "l", "r"]) {
    const button = page.locator(`[data-button=${key}]`);
    await button.tap({ trial: true });
    expect(
      await button.evaluate((el) => {
        const r = el.getBoundingClientRect();
        return r.left >= 0 && r.top >= 0 && r.right <= innerWidth && r.bottom <= innerHeight;
      }),
    ).toBe(true);
  }

  // Offline mode can leave a worker socket alive. Close it on the next heartbeat
  // with the server's retryable code and fail the first reconnect probe.
  const spot = await p.place();
  const offline = page.getByText("Reconnecting…");
  const worker = page.workers().find((w) => w.url().includes("/assets/worker-"));
  if (!worker) throw new Error("Missing game worker");
  const probe = `${server.url}/api/heroes`;
  await page.route(probe, (route) => route.abort("internetdisconnected"), { times: 1 });
  const failed = page.waitForEvent("requestfailed", (request) => request.url() === probe);
  // Only a new worklet can satisfy the check after reconnect.
  await page.evaluate(() => Reflect.deleteProperty(window, "gameAudio"));
  await worker.evaluate(() => {
    WebSocket.prototype.send = function () {
      this.close(4000);
    };
  });
  await failed;
  const restored = performance.now();
  expect(await offline.isVisible()).toBe(true);
  await page.waitForFunction(playing, undefined, { timeout: 5000 });
  // Reconnection restores the field. The rotated controls must still open and close X.
  await page.waitForFunction(() => document.querySelector(".game:not([data-menu]) .minimap"));
  const fieldMs = performance.now() - restored;
  await tap("x");
  await page.waitForFunction(() => document.querySelector(".game[data-menu] .minimap"));
  const menuMs = performance.now() - restored;
  await tap("b");
  await page.waitForFunction(() => document.querySelector(".game:not([data-menu])"));
  await p.until("field after rotation", () => p.inField(), 10);
  expect((await p.place()) === spot).toBe(true);
  // One step can fit inside a minimap pixel.
  if (position) expect(await savedPosition()).toEqual(position);
  console.log(
    JSON.stringify({ mobileReconnect: { menuMs: Math.round(menuMs), fieldMs: Math.round(fieldMs) } }),
  );
  expect(p.errors).toEqual([]);
});

const quests = process.env.DQIX_QUESTS;
test.skipIf(!quests)(
  "a touch finishes the last line and the next touch closes it without a flash",
  async () => {
    const save = readFileSync(join(quests ?? "", "travel", "start.sav"));
    const account = server.accounts.provision(save);
    const hero = server.accounts.list(account.id)[0]?.id;
    if (!hero) throw Error("Missing Hero");
    const program = loadProgram(DQIX_ROM, "");
    const c = field(program, save);
    const talk = new Conversation(hero);
    const { a, up } = BUTTONS;
    // Follow the NPC's question to the page immediately before the final three lines.
    let i = 0;
    for (; i < 1500; i++) {
      const d = talk.show(c, i);
      if (d?.waiting && d.ahead[0]?.end === "close") break;
      c.frame({ buttons: i < 48 ? 0 : i < 66 ? up : i < 69 || (d?.waiting && i % 18 < 4) ? a : 0 });
    }
    const held = talk.show(c, i);
    if (!held?.waiting || held.ahead[0]?.end !== "close") throw Error("Expected held page before last line");
    if (server.next) stageDialogue(server.db, hero, "travel", held);
    else (await Game.open(server.db, program, hero, save)).checkpoint(c.state());
    const p = await Player.open(browser, "last-line", {
      hasTouch: true,
      isMobile: true,
      viewport: { width: 844, height: 390 },
    });
    const { page } = p;
    const advances: string[] = [];
    page.on("websocket", (socket) =>
      socket.on("framesent", ({ payload }) => {
        if (typeof payload !== "string") return;
        const m = JSON.parse(payload);
        if (m.type === "advance") advances.push(m.revision);
      }),
    );
    await p.signIn(server.url, account.code);
    await page.getByRole("button", { name: "Play", exact: true }).tap();
    const confirm = page.locator("[data-button=a]");
    await confirm.waitFor();
    // Watch the third line of the actual canvas. Server dialogue state alone
    // misses a local clear followed by the game's last draw of the old text.
    const monitor = await watchLine(p);
    await page.waitForTimeout(500);
    await confirm.tap();
    await page.waitForTimeout(300);
    await confirm.tap();
    await page.waitForTimeout(300);
    expect(advances).toHaveLength(1);
    expect(await monitor.jsonValue()).toEqual([false, true]);
    await p.shot("complete");
    await confirm.tap();
    await p.until("field after last line", () => p.inField(), 10);
    expect(new Set(advances).size).toBe(2);
    expect(advances).toHaveLength(2);
    // The field HUD can return before the canvas monitor samples the close.
    await page.waitForFunction((changes) => !changes.at(-1), monitor);
    expect(await monitor.jsonValue()).toEqual([false, true, false]);
    expect(p.errors).toEqual([]);
  },
);

function watchLine({ page }: Player, y = 334, x = 182, wordWidth?: number) {
  return page.evaluateHandle(
    ({ x, y, wordWidth }) => {
      const width = wordWidth ?? 250,
        height = wordWidth ? 20 : 28;
      const canvas = document.querySelector<HTMLCanvasElement>(".game canvas");
      const strip = document.createElement("canvas");
      strip.width = width;
      strip.height = height;
      const ctx = strip.getContext("2d", { willReadFrequently: true });
      if (!canvas || !ctx) throw Error("Missing game canvas");
      const changes: boolean[] = [];
      const frame = () => {
        ctx.drawImage(canvas, 0, 0, canvas.width, canvas.height, -x, -y, innerWidth, 390);
        const data = ctx.getImageData(0, 0, width, height).data;
        let letters = 0;
        const columns = new Set<number>();
        for (let i = 0; i < data.length; i += 4) {
          if ((data[i] ?? 0) > 185 && (data[i + 1] ?? 0) > 185 && (data[i + 2] ?? 0) > 185) {
            letters++;
            if (wordWidth) columns.add((i / 4) % width);
          }
        }
        const visible = letters > 150 && (!wordWidth || columns.size >= width * 0.6);
        if (changes.at(-1) !== visible) changes.push(visible);
        requestAnimationFrame(frame);
      };
      frame();
      return changes;
    },
    { x, y, wordWidth },
  );
}

async function resume(
  name: string,
  program: ReturnType<typeof loadProgram>,
  save: Buffer,
  state: Uint8Array,
  stage: (hero: string) => void,
  width = 844,
) {
  const account = server.accounts.provision(save);
  const hero = server.accounts.list(account.id)[0]?.id;
  if (!hero) throw Error("Missing Hero");
  if (server.next) stage(hero);
  else (await Game.open(server.db, program, hero, save)).checkpoint(state);
  const p = await Player.open(browser, name, {
    hasTouch: true,
    isMobile: true,
    viewport: { width, height: 390 },
  });
  await p.signIn(server.url, account.code);
  return p;
}

const story = process.env.DQIX_STORY_SAVES;
test.skipIf(!story)(
  "healer greeting with healing, status and sound cues finishes locally and closes once",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    const save = readFileSync(join(story ?? "", "0018548.sav"));
    const c = field(program, save);
    hold(c, 60);
    const word = (at: number) => c.view.getUint32(at, true);
    const hero = word(0x020f33d8 + 8) + 68;
    const healer = word(word(0x021075f4 + 12 + 15 * 4) + 20) + 4;
    for (const axis of [0, 4, 8])
      c.view.setUint32(hero + axis, word(healer + axis) + (axis === 8 ? 6000 : 0), true);
    hold(c, 8, BUTTONS.up);
    hold(c, 4);
    hold(c, 4, BUTTONS.a);
    // The healer has run the healing cue. Put status and sound cues in the
    // already processed prefix so the game need not play a synthetic sound.
    hold(c, 45);
    const window = word(0x0210781c);
    expect(word(window + 0x78)).toBeGreaterThanOrEqual(3);
    const text = word(window + 0x4c);
    c.view.setUint16(text + 2, 0xff1c, true);
    c.view.setUint16(text + 4, 0xff4b, true);
    const p = await resume("healer", program, save, c.state(), (hero) => {
      const greeting = new Conversation(hero).show(c, 0);
      if (!greeting || greeting.position < 3) throw Error("Missing processed healer cues");
      stageDialogue(server.db, hero, "healer", greeting);
    });
    const { page } = p;
    // Keep the first few pictures until the player advances. Only the local
    // reveal can finish the greeting, even when later pictures are delayed.
    function delayPictures() {
      const send = WebSocket.prototype.send;
      WebSocket.prototype.send = function (data) {
        WebSocket.prototype.send = send;
        const receive = this.onmessage;
        let pictures = 0;
        const pending: MessageEvent[] = [];
        this.onmessage = (event) => {
          if (typeof event.data === "string" || ++pictures <= 3) receive?.call(this, event);
          else pending.push(event);
        };
        this.send = (data) => {
          if (typeof data === "string" && JSON.parse(data).type === "advance") {
            this.onmessage = receive;
            for (const event of pending.splice(0)) receive?.call(this, event);
          }
          send.call(this, data);
        };
        send.call(this, data);
      };
    }
    await inWorker(page, delayPictures);
    await page.getByRole("button", { name: "Play", exact: true }).tap();
    const confirm = page.locator("[data-button=a]");
    await confirm.waitFor();
    const end = await watchLine(p, 255, 355);
    await page.waitForFunction((changes) => changes.at(-1), end, { timeout: 4000 });
    await p.shot("message");
    await confirm.tap();
    await page.waitForFunction((changes) => !changes.at(-1), end, { timeout: 4000 });
    expect(await end.jsonValue()).toEqual([false, true, false]);
    expect(p.errors).toEqual([]);
  },
);

test.skipIf(!quests || !process.env.DQIX_BASE_SAVE)(
  "battle blows change visible HP one hit at a time after the spell costs MP",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    const { c, save } = encounter(program, undefined, 84);
    const prompt = battlePrompt(c);
    const spell = prompt?.members[0]?.spells[0];
    if (!prompt || !spell) throw Error("Missing spell");
    const commands = prompt.order.map((member) =>
      member === 0
        ? { member, kind: "spell" as const, id: spell.id, target: 3 }
        : { member, kind: "defend" as const },
    );
    const turn = submitTurn(c, prompt, { commands });
    if (!("input" in turn)) throw Error(turn.reason);
    const [caster, target] = readVitals(c)?.members ?? [];
    if (!caster || !target) throw Error("Missing party");
    if (!server.next) c.frame(turn.input);
    const p = await resume(
      "blows",
      program,
      save,
      c.state(),
      (hero) => stageTurn(server.db, hero, c, commands),
      1044,
    );
    const { page } = p;
    await page.getByRole("button", { name: "Play", exact: true }).tap();
    await p.vitals().waitFor();
    // biome-ignore lint/performance/useDomNodeTextContent: read only rendered values.
    const bars = async () => (await p.vitals().innerText()).match(/(?:HP|MP) \d+/g)?.slice(0, 3);
    // Only damage messages reach this last word. A flash during healing
    // can light as many pixels, but doesn't span the width of the word.
    const hits = await watchLine(p, 323, 585, 52);
    const message = await watchLine(p, 315, 282);
    const healed = await watchLine(p, 323, 510, 75);
    await page.waitForFunction((changes) => changes.at(-1), message);
    expect(await bars()).toEqual([`HP ${caster.hp}`, `MP ${caster.mp}`, `HP ${target.hp}`]);
    await page.waitForFunction((changes) => changes.at(-1), healed);
    // Healing and its MP cost can land in adjacent pictures. Both must be
    // visible before the first attack and the next blow must wait its turn.
    await page.waitForFunction((changes) => !changes.at(-1), healed);
    const after = (hits: number) => [
      `HP ${caster.hp - hits}`,
      `MP ${caster.mp - 2}`,
      `HP ${target.hp + 104}`,
    ];
    expect(await bars()).toEqual(after(0));
    for (const n of [2, 3, 4]) {
      await page.waitForFunction(([changes, n]) => changes.length >= n, [hits, n] as const);
      expect(await p.vitals().isVisible()).toBeTrue();
      expect(await bars()).toEqual(after(Math.floor(n / 2)));
    }
    expect(p.errors).toEqual([]);
  },
);
