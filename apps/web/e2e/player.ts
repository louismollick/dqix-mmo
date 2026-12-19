/** Shared by the e2e scripts: a player in their own browser profile, in the real app. */
import { mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { sealed } from "@dqix-mmo/protocol/save";
import { type BrowserContext, chromium, type Page } from "playwright-core";
import { CHROME } from "./chrome";
import { lock } from "./lock";

/** The app under test: e2e/run.ts starts a stack of its own and sets it; never `bun run dev`'s by default. */
export const APP = (() => {
  const app = process.env.APP;
  if (!app)
    throw new Error(
      "run e2e scripts through `bun e2e/run.ts <script> ...` (or set APP to a stack of your own)",
    );
  return app;
})();
/**
 * Dev switches every e2e page gets: PREBUILT=1 loads the engine
 * scripts/build-engine-web.sh built (no in-tab build, game/build.ts),
 * BOOTSKIP=1 runs power-on to the title's menu unseen and unpaced.
 */
export const DEV_PARAMS: Record<string, string> = {
  ...(process.env.PREBUILT && { prebuilt: "1" }),
  ...(process.env.BOOTSKIP && { DQIX_BOOTSKIP: "1" }),
};
/** The clock every e2e game boots with (dev: net/shadow.ts bootClock), so its random encounters replay alike. */
export const PINNED_CLOCK = { DQIX_RTC: "1760000000", DQIX_UTC_OFFSET: "0" };
/** Scripted presses from the title screen into the field (engine/tests/canvass/run.sh's BOOT). */
export const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";
/**
 * Browser profiles, kept between runs in ~/.cache/dqix-mmo-e2e/<name>, outside
 * the repo since each holds the ROM and the game built from it
 * (E2E_PROFILES=dir puts them elsewhere, FRESH=1 starts them empty): the game
 * the tab built stays in a profile's storage, so only its first run builds.
 * E2E_CORES=n caps each tab's build at n compilers.
 */
export const PROFILES = process.env.E2E_PROFILES ?? join(homedir(), ".cache", "dqix-mmo-e2e");

/** The profiles this run took (name: dir), passed on to its child processes (bench's, layout's) in the environment. */
const taken = new Map(
  Object.entries(JSON.parse(process.env.E2E_PROFILES_TAKEN ?? "{}") as Record<string, string>),
);
/**
 * The profile `name` for this run: PROFILES/<name>, or <name>-2, -3... while
 * another run (another process) has it open. Held until this run ends; the
 * same one each time it's asked for, in its child processes too. (The -2s
 * stay in PROFILES, a game build each: delete them when no run is going.)
 */
export function profileDir(name: string): string {
  const had = taken.get(name);
  if (had) return had;
  mkdirSync(PROFILES, { recursive: true });
  for (let i = 1; ; i++) {
    const dir = join(PROFILES, i === 1 ? name : `${name}-${i}`);
    if (!lock(`${dir}.lock`)) continue;
    taken.set(name, dir);
    process.env.E2E_PROFILES_TAKEN = JSON.stringify(Object.fromEntries(taken));
    // (its game may need building in the tab: a timed first load isn't the usual one)
    if (i > 1) console.log(`profile ${dir}: another run has ${name}`);
    return dir;
  }
}

/**
 * Stops the run at the first WebGL error a page of this browser logs (Chrome's
 * "GL_INVALID_OPERATION: glDrawArrays: ..."): WebGL skipped that call, so
 * something wasn't drawn, and Chrome stops logging them after 256. The call is
 * the engine's (engine/runtime/gl_render.c). A lost context logs none. Chrome
 * doesn't pass on a Worker's WebGL errors (a Visit draws in one): not checked there.
 */
export function failOnWebGLErrors(c: BrowserContext, name: string) {
  c.on("console", (m) => {
    if (!/GL_INVALID_|GL_OUT_OF_MEMORY|WebGL: INVALID_/.test(m.text())) return;
    console.log(`FAIL ${name}: a WebGL error: ${m.text()}`);
    process.exit(1);
  });
}

/**
 * Stops the run when a page of this browser hears the server's copy of its
 * game caught it or stopped (net/shadow.ts: "shadow caught", "shadow stopped",
 * which a game the shadow couldn't follow gets too), or a Visit's did
 * (visit-room.ts: "stopped matching", "Out of sync", "The server's copy of
 * the Visit stopped"): an honest run's game must match it all the way. Seen through
 * the page's report() (report.ts). A script that cheats on purpose says so:
 * profiles(args, { cheats: true }).
 */
export async function failOnCatches(c: BrowserContext, name: string, cheats = false) {
  await c.exposeFunction("__dqixReport", (kind: string, message: string) => {
    const caught =
      kind === "shadow caught" ||
      kind === "shadow stopped" ||
      (kind === "visit" && /stopped matching|Out of sync|server's copy of the Visit stopped/.test(message));
    if (!caught) return;
    if (cheats) return console.log(`${name}: ${kind} (expected: the script cheats): ${message}`);
    console.log(`FAIL ${name}: ${kind}, in a script that doesn't cheat: ${message}`);
    process.exit(1);
  });
}

/**
 * Whether e2e browsers open a window: never, unless E2E_HEADED=1 (only when
 * the owner asks: a window takes their focus). Headless Chrome still draws
 * on the real GPU.
 */
export const HEADED = process.env.E2E_HEADED === "1";
/**
 * E2E_CLASSIC=1: every page in Classic (display.ts), whatever its profile kept: CI's runner has no
 * GPU, and software rendering can't keep Enhanced at the DS's pace. Scripts that check Enhanced's
 * layouts check less with it (heroes.ts).
 */
export const CLASSIC = process.env.E2E_CLASSIC === "1";

/**
 * The players' browsers: one persistent profile each, all closed together.
 * @param cheats the script cheats on purpose: the server's copy catching it doesn't fail the run (failOnCatches)
 */
export function profiles(args: string[] = [], { cheats = false } = {}) {
  const open: BrowserContext[] = [];
  return {
    /** @param more more of the browser's options (a phone: hasTouch, isMobile); never `headless` (HEADED). */
    async context(
      name: string,
      viewport = { width: 1024, height: 768 },
      more: Omit<NonNullable<Parameters<typeof chromium.launchPersistentContext>[1]>, "headless"> = {},
    ): Promise<BrowserContext> {
      const dir = profileDir(name);
      if (process.env.FRESH) rmSync(dir, { recursive: true, force: true });
      const c = await chromium.launchPersistentContext(dir, {
        channel: CHROME,
        args,
        viewport,
        ...more,
        headless: !HEADED,
      });
      failOnWebGLErrors(c, name);
      await failOnCatches(c, name, cheats);
      // E2E_CORES=n: the tab sees n cores, so its in-tab build runs n compilers (a shared machine)
      const cores = Number(process.env.E2E_CORES);
      if (cores)
        await c.addInitScript(
          (n) => Object.defineProperty(navigator, "hardwareConcurrency", { get: () => n }),
          cores,
        );
      if (CLASSIC) await c.addInitScript(() => localStorage.setItem("dqix.display", "classic"));
      open.push(c);
      return c;
    },
    close: () => Promise.all(open.map((c) => c.close())),
  };
}
export type Profiles = ReturnType<typeof profiles>;

/** The shadow host's secret (the server's SHADOW_SECRET), for scripts that store saves as the shadow would. */
export const SHADOW_SECRET = process.env.SHADOW_SECRET ?? "dev";

/** A page a script drives: Chrome's through Playwright (tabOf), or an iPhone's Safari (e2e/iphone.ts). */
export interface Tab {
  goto(url: string): Promise<void>;
  /** fn(arg) in the page: arg and what it gives go as JSON, so fn uses nothing from outside it. */
  evaluate<A, R>(fn: (arg: A) => R | Promise<R>, arg: A): Promise<R>;
  /** Until fn(arg) is true in the page, checked there every 100 ms (an error after `timeout` ms). */
  until<A>(fn: (arg: A) => boolean, arg: A, timeout: number): Promise<void>;
}

/** A Playwright page as a Tab. */
export function tabOf(page: Page): Tab {
  return {
    goto: async (url) => void (await page.goto(url)),
    evaluate: <A, R>(fn: (arg: A) => R | Promise<R>, arg: A) => page.evaluate<R, A>(fn as never, arg),
    until: async (fn, arg, timeout) =>
      void (await page.waitForFunction(fn as never, arg, { polling: 100, timeout })),
  };
}

/**
 * Before the app opens: a new Hero on the server for this tab's anonymous
 * player (or a fresh one given by anonId), and no stored ROM, so the app waits for the one the script gives
 * it (the game it built from it on an earlier run stays). With a save, the
 * Hero (always a new game) then gets it as a played game's is stored: by the
 * shadow host (SHADOW_SECRET). On a blank
 * page of the app's origin (the dev server's, vite.config.ts), so the app
 * doesn't start first; the tab keeps its anonymous id (sessionStorage), so
 * the app is the same player. Returns the Hero's id, for the app's ?hero=.
 */
export async function prepare(
  page: Page | Tab,
  save: string | Uint8Array | null,
  app = APP,
  anonId?: string,
): Promise<string> {
  const tab = "until" in page ? page : tabOf(page);
  await tab.goto(new URL("@dev-engine/blank", app).href);
  return tab.evaluate(
    async ({ bytes, secret, anonId }) => {
      const root = await navigator.storage.getDirectory();
      await root.removeEntry("rom.nds").catch(() => {});
      // net/url.ts's anonId
      const anon = anonId ?? sessionStorage.getItem("dqix-anon") ?? crypto.randomUUID();
      sessionStorage.setItem("dqix-anon", anon);
      const r = await fetch(`/api/heroes?anon=${anon}`, { method: "POST" });
      if (!r.ok) throw new Error(`creating the Hero: ${r.status} ${await r.text()}`);
      const { id } = (await r.json()) as { id: string };
      if (!bytes) return id;
      const opened = await fetch(`/api/heroes/${id}/open?anon=${anon}`, { method: "POST" });
      const ticket = opened.headers.get("X-Shadow-Ticket") ?? "";
      const put = await fetch(`/api/shadow/save?ticket=${encodeURIComponent(ticket)}`, {
        method: "PUT",
        body: new Uint8Array(bytes),
        headers: { "X-Shadow-Secret": secret },
      });
      if (!put.ok) throw new Error(`storing the save: ${put.status} ${await put.text()}`);
      return id;
    },
    {
      bytes: save === null ? null : [...(typeof save === "string" ? readFileSync(save) : save)],
      secret: SHADOW_SECRET,
      anonId,
    },
  );
}

/**
 * Opens the app in this player's profile with this save (a file, or its
 * bytes), then gives it the ROM: the game builds (or comes from OPFS) and
 * boots into the field by itself. `setup` gets the player's browser before
 * the app opens (e.g. a stand-in controller in the page, a route); `params`
 * replace or add URL params.
 */
export async function openPlayer(
  browser: Profiles,
  name: string,
  rom: string,
  /** null: a new Hero, no save (the title goes on into character creation) */
  save: string | Uint8Array | null,
  setup?: (c: BrowserContext) => Promise<unknown>,
  /** More URL params for the page (dev only: the engine's environment, e.g. another DQIX_INPUT). */
  params: Record<string, string> = {},
): Promise<Page> {
  const context = await browser.context(name);
  await setup?.(context);
  const page = context.pages()[0] as Page;
  page.on("pageerror", (e) => console.log(`${name} pageerror:`, e.message));
  const hero = await prepare(page, save);
  const q = new URLSearchParams({ hero, DQIX_INPUT: BOOT, ...PINNED_CLOCK, ...DEV_PARAMS, ...params });
  await page.goto(`${APP}?${q}`);
  await page.locator('input[type="file"]').setInputFiles(rom);
  return page;
}

/**
 * After a load that may ask for the ROM again (a reload, a Restart): gives it if asked, else goes on as
 * soon as the engine runs. (A bare setInputFiles waits out its whole timeout when the ROM is kept.)
 */
export async function romIfAsked(page: Page, rom: string) {
  const ask = page.locator('input[type="file"]');
  await Promise.race([
    page.waitForFunction(() => !!window.__dqix, null, { timeout: 300_000 }),
    ask.waitFor({ state: "attached", timeout: 300_000 }),
  ]);
  if (await ask.count()) await ask.setInputFiles(rom);
}

export const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

/** The save this player's Hero has on the server now (the Hero in the page's ?hero=). */
export async function keptSave(page: Page): Promise<Uint8Array> {
  return new Uint8Array(
    await page.evaluate(async () => {
      const hero = new URLSearchParams(location.search).get("hero");
      const r = await fetch(`/api/heroes/${hero}/save?anon=${sessionStorage.getItem("dqix-anon")}`);
      return [...new Uint8Array(await r.arrayBuffer())];
    }),
  );
}

/** Play time in seconds of the save's normal slot (u16 hours, u8 minutes, u8 seconds at +16024), or null if it isn't sealed. */
export function playTime(save: Uint8Array): number | null {
  if (save.length < 0x8000 || !sealed(save, 0)) return null;
  const v = new DataView(save.buffer, save.byteOffset, save.byteLength);
  return v.getUint16(16024, true) * 3600 + v.getUint8(16026) * 60 + v.getUint8(16027);
}

/** Both DS screens as the game drew them this frame (dqix_screen, 256x384), to a PNG. */
export async function dsScreens(page: Page, path: string) {
  const url = await page.evaluate(() => {
    const m = window.__dqix?.module;
    if (!m) throw new Error("no window.__dqix");
    const px = m.HEAPU32.subarray(m._dqix_screen() >> 2, (m._dqix_screen() >> 2) + 256 * 384);
    const img = new ImageData(256, 384);
    const out = new Uint32Array(img.data.buffer);
    for (let i = 0; i < px.length; i++) {
      const p = px[i] ?? 0;
      out[i] = 0xff000000 | ((p & 0xff) << 16) | (p & 0xff00) | ((p >> 16) & 0xff);
    }
    const c = document.createElement("canvas");
    c.width = 256;
    c.height = 384;
    c.getContext("2d")?.putImageData(img, 0, 0);
    return c.toDataURL("image/png");
  });
  writeFileSync(path, Buffer.from(url.split(",")[1] ?? "", "base64"));
}
