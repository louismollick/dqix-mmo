/** Runs the real server and real browsers for the journeys. Every run has its own database, port and accounts. */
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { type Browser, type BrowserContextOptions, chromium, type Page, webkit } from "playwright-core";
import type { DsButton } from "../client/src/game/input.ts";
import { Accounts, openDatabase } from "../server/src/accounts.ts";

const ROOT = join(import.meta.dirname, "..");
export const { DQIX_ROM = "", DQIX_PARTY_SAVES = "", E2E_BROWSER = "chromium", E2E_SHOTS } = process.env;

const { E2E_SERVER = "live" } = process.env;
if (E2E_SERVER !== "live" && E2E_SERVER !== "next") throw new Error("Use live or next");
const next = E2E_SERVER === "next";
if (!["chromium", "webkit"].includes(E2E_BROWSER)) throw new Error("Use chromium or webkit");
if (E2E_SHOTS && resolve(E2E_SHOTS).startsWith(ROOT))
  throw new Error("Keep screenshots outside the checkout");

/** The key the client binds to each button these journeys press. */
const KEYS = {
  up: "ArrowUp",
  down: "ArrowDown",
  left: "ArrowLeft",
  right: "ArrowRight",
  a: "Enter",
  b: "Escape",
  x: "Tab",
  l: "KeyQ",
  r: "KeyE",
} as const satisfies Partial<Record<DsButton, string>>;
export type Key = keyof typeof KEYS;

const WANDER: Key[][] = [
  ["left"],
  ["left", "up"],
  ["right", "up"],
  ["right", "down"],
  ["right"],
  ["right", "up"],
  ["right"],
  ["up"],
  ["left", "down"],
  ["down"],
];

/** The server as its own process, so a journey can kill it the way a crash would. */
export class Preview {
  readonly next = next;
  readonly dir = mkdtempSync(join(tmpdir(), "dqix-e2e-"));
  readonly #path = join(this.dir, "play.sqlite");
  readonly db = openDatabase(this.#path, next ? "roomPreview" : "live");
  readonly accounts = new Accounts(this.db);
  #port = 0;
  #process: ReturnType<typeof Bun.spawn> | undefined;

  get pid() {
    if (!this.#process) throw new Error("Preview has not started");
    return this.#process.pid;
  }

  get url() {
    return `http://127.0.0.1:${this.#port}`;
  }

  storyResumed() {
    const query = next ? "SELECT 1 FROM rooms WHERE cursor>60" : "SELECT 1 FROM games WHERE frame>60";
    return !!this.db.query(query).get();
  }

  // The live journal marks receipts portable. Room saves commit their
  // receipt and the Hero's card together. Require a fresh save on resume.
  saveReceipt(hero: string, resumed = false) {
    const query = next
      ? "SELECT max(rowid) AS id FROM room_receipts WHERE hero=? AND id LIKE 'save-%' AND json_extract(reply,'$.reason') IS NULL"
      : resumed
        ? "SELECT max(rowid) AS id FROM receipts WHERE hero=? AND portable=1"
        : "SELECT max(rowid) AS id FROM portable WHERE hero=?";
    return this.db.query<{ id: number | null }, [string]>(query).get(hero)?.id ?? 0;
  }

  committedMenu(hero: string, request: string) {
    const query = next
      ? "SELECT 1 FROM room_receipts WHERE hero=? AND id=? AND json_extract(reply,'$.reason') IS NULL"
      : "SELECT 1 FROM receipts WHERE hero=? AND id=? AND portable=0 AND reason IS NULL";
    return !!this.db.query(query).get(hero, request);
  }

  async start(site = join(ROOT, "client/dist")) {
    // Keep the port across restarts, since the open pages reconnect to it.
    if (!this.#port) {
      const free = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => new Response() });
      this.#port = free.port ?? 0;
      await free.stop(true);
    }
    this.#process = Bun.spawn(
      [
        "bun",
        join(ROOT, next ? "server/src/next/main.ts" : "server/src/main.ts"),
        ...(next ? ["--preview"] : []),
      ],
      {
        cwd: this.dir,
        env: {
          PATH: process.env.PATH,
          DQIX_ROM: resolve(DQIX_ROM),
          DQIX_BUILD: resolve(process.env.DQIX_BUILD ?? join(ROOT, "game/build")),
          PORT: String(this.#port),
          ...(next ? { DQIX_PLAY_DB: this.#path } : { DQIX_DB: this.#path }),
          DQIX_SITE: site,
        },
        stdout: "ignore",
        stderr: "inherit",
      },
    );
    for (let i = 0; i < 200; i++) {
      if (
        await fetch(`${this.url}/api/online`).then(
          (r) => r.ok,
          () => false,
        )
      )
        return;
      await Bun.sleep(50);
    }
    throw new Error("The server did not start");
  }

  /** No warning and no chance to write anything more. */
  async crash() {
    this.#process?.kill("SIGKILL");
    await this.#process?.exited;
  }

  async stop() {
    await this.crash();
    this.db.close();
    rmSync(this.dir, { recursive: true });
  }

  /** A new account, with a Hero from the party fixtures if named. */
  account(save?: string) {
    return this.accounts.provision(save ? readFileSync(join(DQIX_PARTY_SAVES, `${save}.sav`)) : undefined);
  }
}

export const launch = () =>
  E2E_BROWSER === "webkit"
    ? webkit.launch()
    : chromium.launch({
        args: [
          "--mute-audio",
          "--enable-gpu",
          ...(process.platform === "darwin" ? ["--use-angle=metal"] : []),
        ],
      });

/** One player: their own browser profile, signed in with their own code. */
export class Player {
  readonly errors: string[] = [];
  constructor(
    readonly page: Page,
    readonly name: string,
    private readonly hasTouch = false,
  ) {
    page.on("pageerror", (e) => this.errors.push(e.message));
    page.on("response", (r) => {
      if (r.status() >= 500) this.errors.push(`${r.status()} ${new URL(r.url()).pathname}`);
    });
  }

  static async open(browser: Browser, name: string, options: BrowserContextOptions = {}) {
    const context = await browser.newContext({ viewport: { width: 1280, height: 720 }, ...options });
    // WebKit has no Chromium mute switch. Keep the worklet running with zero output gain.
    if (E2E_BROWSER === "webkit")
      await context.addInitScript(() => {
        const connect = AudioWorkletNode.prototype.connect;
        AudioWorkletNode.prototype.connect = function (this: AudioWorkletNode, output: AudioNode) {
          if (output !== this.context.destination) return Reflect.apply(connect, this, [output]);
          const gain = this.context.createGain();
          gain.gain.value = 0;
          gain.connect(output);
          return Reflect.apply(connect, this, [gain]);
        } as typeof connect;
      });
    context.setDefaultTimeout(30_000);
    return new Player(await context.newPage(), name, options.hasTouch);
  }

  /** The homepage as a stranger sees it, to the list of Heroes. */
  async signIn(url: string, code: string) {
    const { page } = this;
    await page.goto(url);
    await page.locator("input[type=file]").setInputFiles(DQIX_ROM);
    await page.getByLabel("Preview code").fill(code);
    const submit = page.getByRole("button", { name: "Sign in" });
    if (E2E_BROWSER === "webkit" && this.hasTouch) await submit.tap();
    else await submit.click();
    await page.getByText("Adventure log").waitFor();
  }

  /** Continue the Hero's saved log until the game hands over control. */
  async play() {
    await this.page.getByRole("button", { name: "Play", exact: true }).click();
    await this.confirmUntil(() => this.inField(), 60);
  }

  async hold(ms: number, ...keys: Key[]) {
    for (const key of keys) await this.page.keyboard.down(KEYS[key]);
    await this.page.waitForTimeout(ms);
    for (const key of keys) await this.page.keyboard.up(KEYS[key]);
  }
  /** Long enough for menus that only look every other frame, then a pause for them to react. */
  async press(key: Key, pause = 350) {
    await this.hold(80, key);
    await this.page.waitForTimeout(pause);
  }

  async until(
    what: string,
    done: () => Promise<boolean>,
    seconds: number,
    act?: () => Promise<unknown>,
    pause = act ? 0 : 100,
  ) {
    // A Playwright call can itself stall. Bound both halves of the loop,
    // and report which one was outstanding if the deadline expires.
    let phase = "checking the page";
    let timer: ReturnType<typeof setTimeout> | undefined;
    const deadline = new Promise<never>((_, reject) => {
      timer = setTimeout(() => reject(new Error(`Timed out after ${seconds}s`)), seconds * 1000);
    });
    try {
      while (!(await Promise.race([done(), deadline]))) {
        if (act) {
          phase = "sending input";
          await Promise.race([act(), deadline]);
        }
        if (pause) {
          phase = "waiting for the next check";
          await Promise.race([this.page.waitForTimeout(pause), deadline]);
        }
        phase = "checking the page";
      }
    } catch (cause) {
      const dir = E2E_SHOTS ?? mkdtempSync(join(tmpdir(), "dqix-stuck-"));
      const path = join(dir, `${this.name}-stuck.png`);
      const shot = await this.page.screenshot({ path, timeout: 3000 }).then(
        () => path,
        () => "screenshot unavailable",
      );
      throw new Error(`${this.name} failed to reach ${what} within ${seconds}s while ${phase} (${shot})`, {
        cause,
      });
    } finally {
      clearTimeout(timer);
    }
  }
  confirmUntil(done: () => Promise<boolean>, seconds: number) {
    return this.until("result from confirming", done, seconds, () => this.press("a"));
  }

  /** Wander until a monster gets in the way. */
  async findBattle(partner?: Player) {
    let turns = 0;
    await this.until(
      "battle",
      async () => (await this.inBattle()) && (!partner || (await partner.inBattle())),
      120,
      () => {
        // Keep both Heroes together. Joining can briefly hide just the guest's map.
        const keys = WANDER[turns++ % WANDER.length] ?? [];
        return Promise.all([this.hold(1300, ...keys), partner?.hold(1300, ...keys)]);
      },
    );
  }

  /** What the page says is on screen. The game itself is only a canvas. */
  layout() {
    return this.page.locator(".game").evaluate((el) => (el.hasAttribute("data-menu") ? "menu" : "field"));
  }
  map() {
    return this.page.getByLabel("Minimap");
  }
  vitals() {
    return this.page.locator(".hud-tl");
  }
  /** Talking hides the party. Fighting hides the map. */
  async inField() {
    return (await this.map().isVisible()) && (await this.vitals().isVisible());
  }
  async inBattle() {
    return !(await this.map().isVisible()) && (await this.vitals().isVisible());
  }
  /** Outdoor minimap centred on the Hero. Some interiors show a static town map. */
  place() {
    return this.map().evaluate((c) => (c instanceof HTMLCanvasElement ? c.toDataURL() : ""));
  }

  async shot(name: string) {
    if (!E2E_SHOTS) return;
    // The first WebKit capture can omit the worker canvas. Flush the compositor first.
    if (E2E_BROWSER === "webkit") await this.page.screenshot();
    await this.page.screenshot({ path: join(E2E_SHOTS, `${this.name}-${name}.png`) });
  }
}
