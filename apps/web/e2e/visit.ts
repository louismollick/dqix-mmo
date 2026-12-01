/**
 * A Visit end to end, started by nobody: 2 to 4 browser profiles, the real
 * web app and the local server. Every player's PC runs every console in
 * lockstep, their buttons and fingerprints going through the Visit room,
 * and the Visit bot (engine/runtime/visit_bot.c) in each console does the
 * title, Pavo and the bridging behind the loading screen. No input scripts.
 *
 * Needs your ROM and a save for each player (the first is the Host's; any
 * save past the point where Pavo opens the Rapportal, anywhere in the
 * world). Each profile builds the game from the ROM first. With `bun run dev`:
 *
 *   bun e2e/visit.ts <rom.nds> <host.sav> <guest.sav> [<guest.sav> ...] [options]
 *
 *   --app URL        the site (default: APP, as every e2e script, else http://localhost:5173/)
 *   --fast           run uncapped after the start too, instead of at the DS's 60 fps
 *   --delay N        fix the input delay
 *   --native FILE    compare every fingerprint with a reference run's
 *                    ("hash <console> <frame> <hex>" lines, DQIX_HASHLOG)
 *   --leaver K       with --leave, Guest K (console K) leaves instead of the last
 *   --leave          then the last Guest presses Leave the Visit: it goes home
 *                    and saves while the others play on (their frames keep
 *                    coming, no loading screen); with --end the end follows.
 *                    Screenshots: e2e/visit-leave-*.png (just pressed; the
 *                    leaver's also at a phone's width), visit-leaving-<leaver>.png
 *                    (its loading screen), visit-left-*.png (the others, it home)
 *   --end            then press End Visit on the Host's page: every Guest
 *                    goes home and every player saves, by themselves
 *   --wide S         the Visit's wide side (default 43, 16:9; 0: the DS's own view)
 *   --input S        the Host's scripted presses (DQIX_INPUT, absolute frames; the
 *                    Visit starts at about 5000), e.g. to walk into a battle
 *   --shots F,F      screenshots of every page when the Host's console passes
 *                    these frames (e2e/visit-<name>-<frame>.png); runs until the last
 *   --hud            the HUD on a Visit (the one-screen rule, as e2e/layout.ts):
 *                    every console plays the Visit harness's scenario (DQIX_VISIT_TEST,
 *                    from frame HUD_AT): the Host opens the X menu, then warps to a
 *                    field and meets a monster; screenshots of every page in the
 *                    Quester's Rest, the X menu and the battle (e2e/visit-<name>-<state>.png),
 *                    each checked: the window shows the world (no DS screen in a
 *                    corner) and the HUD's party cards (and the minimap, out of battle)
 *   --botlog DIR     each page's own console logs its bot (DQIX_BOTLOG=2)
 *                    to DIR/<name>.txt
 *   --classic        every player's display set to Classic (software)
 *   --no-offscreen   no OffscreenCanvas in the pages: the own console falls
 *                    back to software (as in a browser without it)
 *   --walk           once everyone arrived, the first Guest walks with a
 *                    controller's left stick (a stand-in for the Gamepad API):
 *                    passes when that Hero moves (also with a long input
 *                    delay, e.g. --delay 8: the walk is a stylus drag the game
 *                    sees that much later)
 *
 * Passes when every page's bots are done (everyone arrived in the Host's
 * world, each console sees the whole party), every PC agrees on every
 * fingerprint, and the Visit then keeps running at the DS's pace. With
 * --end, also when every page is back on its Home World page with a new,
 * sealed save (one that isn't home keeps its save from before the Visit;
 * e2e/visit-ending-*.png: every game's screen a minute into the ending,
 * when it takes that long; e2e/visit-end-*.png: a page not home at the end).
 */
import { execSync } from "node:child_process";
import { appendFileSync, readFileSync } from "node:fs";
import { parseArgs } from "node:util";
import { crc32, quickSpot } from "@dqix-mmo/protocol/save";
import type { Page } from "playwright-core";
import { APP, DEV_PARAMS, keptSave, type Profiles, prepare, profiles } from "./player";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    app: { type: "string", default: APP },
    fast: { type: "boolean", default: false },
    walk: { type: "boolean", default: false },
    classic: { type: "boolean", default: false },
    "no-offscreen": { type: "boolean", default: false },
    delay: { type: "string" },
    native: { type: "string" },
    end: { type: "boolean", default: false },
    leave: { type: "boolean", default: false },
    leaver: { type: "string" },
    botlog: { type: "string" },
    wide: { type: "string" },
    input: { type: "string" },
    shots: { type: "string" },
    hud: { type: "boolean", default: false },
  },
});
const [rom, ...saves] = positionals;
if (!rom || saves.length < 2 || saves.length > 4)
  throw new Error("usage: bun e2e/visit.ts <rom.nds> <host.sav> <guest.sav> [<guest.sav> ...] [options]");

const CODE = `E2E${Date.now().toString(36).toUpperCase()}`;
const NAMES = ["Ann", "Bobbo", "Cid", "Dee"];
const TIMEOUT_S = 1200;
/** Frames to keep playing (paced) after the start, checking fingerprints. */
const AFTER = 600;
/** --shots: the Host's frames to take screenshots at, not taken yet. */
const shots = (opt.shots ?? "")
  .split(",")
  .filter(Boolean)
  .map(Number)
  .sort((a, b) => a - b);
/**
 * --hud: the scenario's anchor (after every bot is done, about frame 5000)
 * and its steps (visit_test.c; @0: the Host's console), and the screenshots.
 */
const HUD_AT = 7000;
const HUD_TEST = [
  "200:X:6@0",
  "700:B:6@0;760:B:6@0",
  "900:warp=20002@0",
  ...[1050, 1110, 1170, 1230].map((f) => `${f}:A:6@0`), // (the priest's line after a warp)
  "1320:battle@0",
].join(";");
const HUD_SHOTS: Record<number, { name: string; minimap: boolean }> = {
  [HUD_AT + 100]: { name: "field", minimap: true },
  [HUD_AT + 450]: { name: "xmenu", minimap: true },
  [HUD_AT + 1750]: { name: "battle", minimap: false },
};
if (opt.hud) shots.push(...Object.keys(HUD_SHOTS).map(Number));
shots.sort((a, b) => a - b);
const lastShot = shots.at(-1) ?? 0;
// Only this browser's processes, for CPU and memory: the one with our marker, and its descendants.
const MARK = `--dqix-visit-e2e=${process.pid}`;

/** Opens the app in a fresh profile with this save, then gives it the ROM. */
async function player(browser: Profiles, k: number, save: string) {
  const name = NAMES[k] ?? `P${k}`;
  const context = await browser.context(name, { width: 960, height: 720 });
  if (opt.walk) await context.addInitScript(PAD);
  // the display setting (display.ts), every run: the profile keeps it
  await context.addInitScript(
    (mode) => localStorage.setItem("dqix.display", mode),
    opt.classic ? "classic" : "enhanced",
  );
  if (opt["no-offscreen"])
    await context.addInitScript(() => {
      Reflect.deleteProperty(HTMLCanvasElement.prototype, "transferControlToOffscreen");
    });
  const page = context.pages()[0] as Page;
  page.on("pageerror", (e) => console.log(`${name} pageerror:`, e.message));
  const hero = await prepare(page, save, opt.app);
  const q = new URLSearchParams({ visit: CODE, name, hero, rtc: "1760000000", utc: "0", ...DEV_PARAMS });
  if (k === 0) {
    q.set("host", "1");
    q.set("players", String(saves.length));
  }
  if (opt.fast) q.set("fps", "0");
  if (opt.delay) q.set("delay", opt.delay);
  if (opt.wide && k === 0) q.set("wide", opt.wide);
  if (opt.input && k === 0) q.set("DQIX_INPUT", opt.input);
  if (opt.hud) {
    q.set("DQIX_VISIT_TEST", HUD_TEST);
    q.set("DQIX_VISIT_TEST_AT", String(HUD_AT));
  }
  if (opt.botlog) {
    q.set("DQIX_BOTLOG", "2");
    const file = `${opt.botlog}/${name}.txt`;
    page.on("console", (m) => {
      if (m.text().includes(": bot c")) appendFileSync(file, `${m.text()}\n`);
    });
  }
  await page.goto(`${opt.app}?${q}`);
  await page.locator('input[type="file"]').setInputFiles(rom as string);
  return { name, page };
}

/** A controller the page sees through navigator.getGamepads (--walk): window.__pad's axes. */
const PAD = () => {
  const pad = {
    connected: true,
    mapping: "standard",
    buttons: [] as { pressed: boolean }[],
    axes: [0, 0, 0, 0],
  };
  Object.assign(window, { __pad: pad });
  navigator.getGamepads = () => [pad as unknown as Gamepad];
};

/** The Hero's x, z (fx32) in this page's copy of its console's RAM (engine/runtime/ghost.c's hero_object). */
const heroAt = (page: Page) =>
  page.evaluate(() => {
    const ram = (window as unknown as { __visit: { runner: { ram: Uint8Array } } }).__visit.runner.ram;
    const v = new DataView(ram.buffer);
    const u32 = (a: number) => v.getUint32(a - 0x02000000, true);
    const o = u32(0x020f33d8 + 8 + 4 * u32(0x020f33d8 + 0x3ac));
    return { x: v.getInt32(o + 0x44 - 0x02000000, true), z: v.getInt32(o + 0x4c - 0x02000000, true) };
  });

/**
 * --walk: the Guest pushes the left stick (below its D-pad threshold, so only
 * the walk in any direction) for 2 s, then back the other way: the Visit
 * bot's way home to Pavo (--end) starts from about where the Guest arrived.
 */
async function walk(page: Page | undefined) {
  if (!page) throw new Error("--walk needs a Guest");
  const stick = async (axes: number[]) => {
    await page.evaluate((axes) => {
      (window as unknown as { __pad: { axes: number[] } }).__pad.axes = axes;
    }, axes);
    await new Promise((r) => setTimeout(r, 2000));
    await page.evaluate(() => {
      (window as unknown as { __pad: { axes: number[] } }).__pad.axes = [0, 0, 0, 0];
    });
    await new Promise((r) => setTimeout(r, 1000)); // the RAM copy is every 30 frames
  };
  const start = await heroAt(page);
  await stick([0.35, 0.2, 0, 0]);
  const there = await heroAt(page);
  await stick([-0.35, -0.2, 0, 0]);
  const back = await heroAt(page);
  const dist = (a: { x: number; z: number }, b: { x: number; z: number }) =>
    Math.hypot(a.x - b.x, a.z - b.z) / 4096;
  const units = dist(start, there);
  console.log(
    `${units > 2 ? "OK" : "FAIL"}: the Guest walked ${units.toFixed(2)} units with the stick in 2 s, ` +
      `and back to ${dist(start, back).toFixed(2)} from where it started`,
  );
  if (units <= 2) process.exitCode = 1;
}

type Probe = {
  status: string;
  reason: string | null;
  loading: string | null;
  frame: number;
  ready: boolean;
  phases: number[];
  fingerprints: string[];
  enhanced: boolean;
};
/** What a page's Visit is doing (window.__visit, set in dev). */
const probe = (page: Page) =>
  page.evaluate((): Probe | null => {
    const v = (
      window as unknown as {
        __visit?: {
          runner: {
            stats: {
              frame: number;
              fingerprints: string[];
              bots: { phase: number }[];
              readyAt: number | null;
              enhanced: boolean;
            };
          };
          room: { current: { status: string; reason: string | null } };
        };
      }
    ).__visit;
    if (!v) return null;
    const s = v.runner.stats;
    return {
      status: v.room.current.status,
      reason: v.room.current.reason,
      loading: document.querySelector(".loading")?.textContent ?? null,
      frame: s.frame,
      ready: s.readyAt !== null,
      phases: s.bots.map((b) => b.phase),
      fingerprints: s.fingerprints,
      enhanced: s.enhanced,
    };
  });

/** CPU seconds and resident memory of this browser's processes. */
function usage() {
  const all = execSync("ps -A -o pid=,ppid=,time=,rss=,command=")
    .toString()
    .split("\n")
    .flatMap((l) => {
      const m = l.trim().match(/^(\d+)\s+(\d+)\s+(\S+)\s+(\d+)\s+(.*)$/);
      if (!m) return [];
      const [mm = "0", ss = "0"] = (m[3] ?? "").split(":");
      return [
        {
          pid: +(m[1] ?? 0),
          ppid: +(m[2] ?? 0),
          cpu: +mm * 60 + +ss,
          rss: +(m[4] ?? 0) * 1024,
          root: !!m[5]?.includes(MARK),
        },
      ];
    });
  const mine = new Set(all.filter((p) => p.root).map((p) => p.pid));
  for (let grew = true; grew; ) {
    grew = false;
    for (const p of all)
      if (!mine.has(p.pid) && mine.has(p.ppid)) {
        mine.add(p.pid);
        grew = true;
      }
  }
  const ps = all.filter((p) => mine.has(p.pid));
  return { cpu: ps.reduce((a, p) => a + p.cpu, 0), rss: ps.reduce((a, p) => a + p.rss, 0) };
}

/**
 * --hud: what the page shows, as e2e/layout.ts checks it: the own console's
 * window shows the world (layout mode 0, LAYOUT_WORLD) with no second DS
 * screen anywhere (one screen rect at most), and the HUD's party cards (and
 * the minimap when it should be there) are up, and every other player is
 * found for the minimap's dots.
 */
async function hudCheck(page: Page, name: string, want: { name: string; minimap: boolean }, others: number) {
  const got = await page.evaluate(() => {
    const v = (window as unknown as { __visit?: { runner: { stats: { layout: number[] | null } } } }).__visit;
    const shown = (sel: string) => [...document.querySelectorAll(sel)].some((e) => !e.closest(".off"));
    return {
      layout: v?.runner.stats.layout ?? null,
      cards: document.querySelectorAll(".hud-tl .pc").length,
      cardsShown: shown(".hud-tl"),
      minimap: shown(".minimap"),
      heroes: (window as unknown as { __visitHud?: { others: number; hero: boolean } }).__visitHud ?? null,
    };
  });
  const what = `${name} ${want.name}`;
  const l = got.layout;
  if (!l) throw new Error(`${what}: no layout (not Enhanced?)`);
  const screens = [l[2] ?? 0, l[8] ?? 0].filter((w) => w > 0).length;
  if (l[14] !== 0) throw new Error(`${what}: the window shows layout mode ${l[14]}, not the world`);
  if (screens > 1) throw new Error(`${what}: both DS screens shown (${l.slice(0, 12).join(",")})`);
  if (!got.cards || !got.cardsShown) throw new Error(`${what}: no party cards`);
  if (want.minimap && !got.minimap) throw new Error(`${what}: no minimap`);
  if (got.heroes?.others !== others)
    throw new Error(
      `${what}: ${got.heroes?.others ?? 0} other players for the minimap's dots, not ${others}`,
    );
  console.log(
    `ok   ${what}: the world alone, ${got.cards} party card(s)${got.minimap ? ", the minimap" : ""}` +
      ` (the Hero ${got.heroes?.hero ? "found" : "not found"}, ${got.heroes?.others ?? 0} other player(s) for the minimap's dots)`,
  );
}

/** Every page's fingerprints agree, as far as they all got. */
function agree(probes: Probe[]) {
  const shared = Math.min(...probes.map((p) => p.fingerprints.length));
  const first = probes[0]?.fingerprints ?? [];
  for (const p of probes.slice(1)) {
    const differ = p.fingerprints.slice(0, shared).filter((x, i) => x !== first[i]);
    if (differ.length) throw new Error(`fingerprints differ: ${differ.slice(0, 3).join(", ")}`);
  }
  return shared;
}

const browser = profiles([MARK]);
try {
  const t0 = Date.now();
  const players: Awaited<ReturnType<typeof player>>[] = [];
  for (const [k, save] of saves.entries()) players.push(await player(browser, k, save));
  let startedAt = 0;
  let cpu0 = 0;
  let peak = 0;
  const readyAt = new Map<string, { s: number; frame: number }>();
  let doneFrame: number | null = null;
  for (;;) {
    await new Promise((r) => setTimeout(r, shots.length ? 500 : 2000)); // (closer to the screenshots' frames)
    const probes = await Promise.all(players.map((p) => probe(p.page)));
    if (!startedAt) {
      if (probes.every((p) => p?.status === "playing")) {
        startedAt = Date.now();
        cpu0 = usage().cpu;
        console.log(`all built and started after ${((startedAt - t0) / 1000).toFixed(0)} s`);
      } else if ((Date.now() - t0) / 1000 > 600) throw new Error("never started");
      continue;
    }
    const u = usage();
    peak = Math.max(peak, u.rss);
    const s = (Date.now() - startedAt) / 1000;
    for (const [k, p] of probes.entries()) {
      if (!p) continue;
      if (p.status === "ended") throw new Error(`the Visit ended: ${p.reason}`);
      const name = players[k]?.name ?? "";
      if (p.ready && !readyAt.has(name)) readyAt.set(name, { s, frame: p.frame });
    }
    const line = probes.map((p, k) => `${players[k]?.name} f${p?.frame} [${p?.phases.join("")}]`).join("  ");
    console.log(
      `${s.toFixed(0)}s  ${line}  "${probes[0]?.loading ?? ""}"  cpu ${(u.cpu - cpu0).toFixed(0)}s  ${(u.rss / 2 ** 30).toFixed(2)} GB`,
    );
    const all = probes.filter((p): p is Probe => p !== null);
    if (all.length === players.length && all.every((p) => p.ready)) {
      if (doneFrame === null && opt.walk) await walk(players[1]?.page);
      doneFrame ??= Math.max(...all.map((p) => p.frame));
      while (shots.length && (all[0]?.frame ?? 0) >= (shots[0] ?? 0)) {
        const f = shots.shift() ?? 0;
        const state = HUD_SHOTS[f];
        for (const { name, page } of players) {
          await page.screenshot({ path: `e2e/visit-${name}-${state?.name ?? f}.png` });
          if (state && name === players[0]?.name) await hudCheck(page, name, state, players.length - 1);
        }
      }
      const min = Math.min(...all.map((p) => p.frame));
      if (min > doneFrame + AFTER && min > lastShot) {
        const shared = agree(all);
        // each player's own console draws as asked: Enhanced, or software (--classic, --no-offscreen)
        const want = !opt.classic && !opt["no-offscreen"];
        const drawn = all
          .map((p, k) => `${players[k]?.name} ${p.enhanced ? "Enhanced" : "software"}`)
          .join(", ");
        if (all.some((p) => p.enhanced !== want))
          throw new Error(`own consoles drawn: ${drawn}; expected ${want ? "Enhanced" : "software"}`);
        console.log(`own consoles drawn: ${drawn}`);
        const wall = (Date.now() - startedAt) / 1000;
        const cpu = usage().cpu - cpu0;
        for (const { name, page } of players) await page.screenshot({ path: `e2e/visit-${name}.png` });
        const ready = [...readyAt].map(([n, r]) => `${n} ${r.s.toFixed(0)} s (frame ${r.frame})`).join(", ");
        console.log(
          `OK: ${players.length} players, everyone arrived; ${shared} fingerprints agree on every PC.\n` +
            `  ready (loading screen gone): ${ready}\n` +
            `  ${wall.toFixed(0)} s from the start, ${cpu.toFixed(0)} s CPU (${(cpu / wall).toFixed(1)} cores), ` +
            `peak ${(peak / 2 ** 30).toFixed(2)} GB for all profiles`,
        );
        if (opt.native) compareNative(opt.native, all[0]?.fingerprints ?? []);
        if (opt.leave) await leaveOne(players);
        if (opt.end) await end(players);
        break;
      }
    }
    if (s > TIMEOUT_S) throw new Error("timed out");
  }
} finally {
  await browser.close();
}

/**
 * The last Guest (or --leaver) presses Leave the Visit: passes once its page is back home
 * while every other page kept playing (no loading screen, frames coming) for
 * 10 s more. Its save is checked with everyone's at the end (--end).
 */
async function leaveOne(players: { name: string; page: Page }[]) {
  const at = opt.leaver ? Number(opt.leaver) : players.length - 1;
  if (!(at >= 1 && at < players.length))
    throw new Error(`--leaver ${opt.leaver}: a Guest, 1 to ${players.length - 1}`);
  const leaver = players[at];
  const others = players.filter((_, k) => k !== at);
  if (!leaver || !others.length) return;
  const t = Date.now();
  await leaver.page.getByRole("button", { name: "Leave the Visit" }).click();
  // e2e/visit-leave-<name>.png: the leaver's note (and at a phone's width), the others playing
  await new Promise((r) => setTimeout(r, 1000));
  for (const { name, page } of players) await page.screenshot({ path: `e2e/visit-leave-${name}.png` });
  const size = leaver.page.viewportSize();
  await leaver.page.setViewportSize({ width: 390, height: 844 });
  await new Promise((r) => setTimeout(r, 500));
  await leaver.page.screenshot({ path: `e2e/visit-leave-${leaver.name}-phone.png` });
  if (size) await leaver.page.setViewportSize(size);
  let homeAt: number | null = null;
  let shot = false;
  let last = await Promise.all(others.map(({ page }) => ending(page)));
  for (;;) {
    await new Promise((r) => setTimeout(r, 2000));
    const s = (Date.now() - t) / 1000;
    const me = await ending(leaver.page);
    const now = await Promise.all(others.map(({ page }) => ending(page)));
    console.log(
      `leave ${s.toFixed(0)}s  ${leaver.name} ${me.home ? "home" : `f${me.frame} [${me.phases}] "${me.screen ?? ""}"`}  ` +
        now.map((x, k) => `${others[k]?.name} f${x.frame} [${x.phases}]`).join("  "),
    );
    for (const [k, x] of now.entries()) {
      if (x.ended || x.home || x.screen)
        throw new Error(`${others[k]?.name} stopped playing: ${x.screen ?? "ended"}`);
      if (x.frame <= (last[k]?.frame ?? 0))
        throw new Error(`${others[k]?.name}'s game stopped at frame ${x.frame}`);
    }
    last = now;
    if (me.screen && !shot) {
      shot = true; // e2e/visit-leaving-<name>.png: the leaver's loading screen
      await leaver.page.screenshot({ path: `e2e/visit-leaving-${leaver.name}.png` });
    }
    if (me.ended && !me.home) throw new Error(`${leaver.name} left, but wasn't saved`);
    if (me.home && homeAt === null) {
      homeAt = Date.now();
      for (const { name, page } of others) await page.screenshot({ path: `e2e/visit-left-${name}.png` }); // playing on
    }
    if (homeAt && Date.now() - homeAt > 10_000) break;
    if (s > 180) throw new Error(`${leaver.name} never got home`);
  }
  // its Hero's save is the one it made at home; the others still agree on every console, the gone one's too
  const before = new Uint8Array(readFileSync(saves[at] as string));
  const kept = await keptSave(leaver.page);
  if (kept.length === before.length && kept.every((x, i) => x === before[i]))
    throw new Error(`${leaver.name} is home, but its save is the old one`);
  const probes = (await Promise.all(others.map((p) => probe(p.page)))).filter((p): p is Probe => p !== null);
  const shared = agree(probes);
  console.log(
    `OK: ${leaver.name} left, home and saved after ${((homeAt ?? t) - t) / 1000} s; ` +
      `the others played on (${shared} fingerprints agree)`,
  );
}

/** Presses End Visit on the Host's page and waits for every player to be home with a new save. */
async function end(players: { name: string; page: Page }[]) {
  const host = players[0]?.page;
  if (!host) return;
  const t = Date.now();
  await host.getByRole("button", { name: "End the party's Visit" }).click();
  let shot = false;
  let state: Awaited<ReturnType<typeof ending>>[] = [];
  for (;;) {
    await new Promise((r) => setTimeout(r, 2000));
    const s = (Date.now() - t) / 1000;
    state = await Promise.all(players.map(({ page }) => ending(page)));
    console.log(
      `end ${s.toFixed(0)}s  ${state.map((x, k) => `${players[k]?.name} f${x.frame} [${x.phases}]`).join("  ")}  "${state[0]?.screen ?? ""}"`,
    );
    if (state.every((x) => x.ended)) break;
    if (s > 60 && !shot) {
      shot = true; // what everyone's screen shows a minute in (e2e/visit-ending-*.png)
      for (const { name, page } of players) {
        await page.addStyleTag({ content: ".loading { display: none !important; }" }); // the game behind the screen
        await page.screenshot({ path: `e2e/visit-ending-${name}.png` });
      }
    }
    if (s > 240) {
      for (const { name, page } of players) await page.screenshot({ path: `e2e/visit-end-${name}.png` });
      throw new Error("the Visit never ended (screenshots: e2e/visit-end-*.png)");
    }
  }
  const unsaved: string[] = [];
  for (const [k, { name, page }] of players.entries()) {
    const home = state[k]?.home ?? false;
    const kept = await keptSave(page);
    const before = new Uint8Array(readFileSync(saves[k] as string));
    const v = new DataView(kept.buffer);
    const ok = [0, 0x8000].some(
      (o) => v.getUint32(o + 132, true) === crc32(kept.subarray(o + 136, o + 28644)),
    );
    if (!ok) throw new Error(`${name}'s save is not sealed`);
    const same = kept.length === before.length && kept.every((x, i) => x === before[i]);
    if (home === same)
      throw new Error(
        `${name}: ${home ? "home, but the save is the old one" : "not home, but the save changed"}`,
      );
    if (!home) {
      unsaved.push(name);
      await page.screenshot({ path: `e2e/visit-end-${name}.png` });
    }
    const spot = quickSpot(kept);
    const party = `party ${kept[7577]} as before: ${kept[7577] === before[7577]}; ${spot ? `back on map ${spot.map} at ${spot.x},${spot.z}` : "in the Quester's Rest"}`;
    console.log(
      `  ${name}: ${home ? "home, saved" : "NOT home: keeps the save from the Visit's start"} (${party})`,
    );
  }
  const took = ((Date.now() - t) / 1000 - 2).toFixed(0);
  if (unsaved.length) throw new Error(`the Visit ended after ${took} s, but not home: ${unsaved.join(", ")}`);
  console.log(`OK: the Visit ended; everyone home and saved ${took} s after End Visit`);
}

/**
 * A page while its Visit ends: back on its Home World page (home), on the
 * "Not saved" screen (ended, not home), or still ending.
 */
async function ending(page: Page) {
  if (!new URL(page.url()).searchParams.has("visit"))
    return { frame: 0, ended: true, home: true, phases: "home", screen: null };
  const x = await page
    .evaluate(() => {
      const v = (
        window as unknown as {
          __visit?: {
            runner: { stats: { frame: number; endedAt: number | null; bots: { phase: number }[] } };
          };
        }
      ).__visit;
      return {
        frame: v?.runner.stats.frame ?? 0,
        lost: !!document.querySelector(".center .error"),
        phases: v?.runner.stats.bots.map((b) => b.phase).join("") ?? "",
        screen: document.querySelector(".loading")?.textContent ?? null,
      };
    })
    .catch(() => null); // navigating home
  return {
    frame: x?.frame ?? 0,
    ended: !!x?.lost,
    home: false,
    phases: x?.phases ?? "",
    screen: x?.screen ?? null,
  };
}

/** Checks every fingerprint this run made against a reference run's. */
function compareNative(file: string, ours: string[]) {
  const ref = new Map<string, string>();
  for (const l of readFileSync(file, "utf8").split("\n")) {
    const [, k, f, h] = l.trim().split(/\s+/);
    if (k && f && h) ref.set(`${k} ${f}`, h);
  }
  let same = 0;
  const differ: string[] = [];
  for (const x of ours) {
    const [k, f, h] = x.split(" ");
    const want = ref.get(`${k} ${f}`);
    if (want === undefined) continue;
    if (want === h) same++;
    else differ.push(x);
  }
  if (differ.length)
    throw new Error(`${differ.length} fingerprints differ from ${file}: ${differ.slice(0, 3).join(", ")}`);
  console.log(`  ${same} fingerprints equal the reference run's`);
}
