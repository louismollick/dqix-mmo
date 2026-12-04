/**
 * Two to four players in the Quester's Rest see each other as Ghosts, end to
 * end: a browser profile each, the real web app and the local server. B walks
 * (keyboard, as a player would), and A's Ghost table follows B's Hero to where
 * it stops, with B's nameplate over it. C and D (if given) come in once A and
 * B are there, so they build the others' looks as soon as they can walk,
 * while their auto-save on arriving is due (the quick save waits for builds,
 * engine/runtime/autosave.c). Then the others step apart and every player
 * sees every other one's Ghost in that player's own look, whatever the size
 * of their party (a full party of 4 too). While A has Battle Records open,
 * B's nameplate isn't drawn over it, and it comes back after.
 *
 * Needs your ROM and saves of Heroes that look different, standing in the
 * Quester's Rest lobby (never committed; e.g. the canvass test's
 * qr-adenine.sav and qr-bobbo.sav, or scripts/make-test-save.ts --place qr
 * with a look of each its own). Each profile builds the game from the ROM
 * first (scripts/build-toolchain-bundle.sh once). With `bun run dev`:
 *
 *   bun e2e/ghosts.ts <rom.nds> <a.sav> <b.sav> [c.sav [d.sav]]
 *
 * Screenshots: e2e/ghosts-<player>.png (1920x1080) and
 * e2e/ghosts-<player>-phone.png (844x390), each player's view of the others.
 */
import type { Page } from "playwright-core";
import { openPlayer, profiles, sleep } from "./player";

const [rom, ...saves] = process.argv.slice(2);
if (!rom || saves.length < 2 || saves.length > 4)
  throw new Error("usage: bun e2e/ghosts.ts <rom.nds> <a.sav> <b.sav> [c.sav [d.sav]]");
const NAMES = ["A", "B", "C", "D"].slice(0, saves.length);

type Pose = { x: number; y: number; z: number; facing: number; anim: number };
type Probe = {
  map: number | null;
  hero: (Pose & { free: number; look: number[] }) | null;
  /** The Ghost slots that are on, read back from the engine's table. */
  ghosts: Array<Pose & { plate: [number, number, number]; own: number; look: number[] }>;
};

/** Reads the Hero and the Ghost table straight from the engine (layout: engine/runtime/ghost.h). */
const probe = (page: Page) =>
  page.evaluate((): Probe | null => {
    type Module = { HEAPU8: Uint8Array; _dqix_hero(): number; _dqix_ghosts(): number };
    const d = (
      window as unknown as { __dqix?: { module: Module; room: { current: { map: number | null } } } }
    ).__dqix;
    if (!d) return null;
    const m = d.module;
    const words = (at: number, n: number) => [...new Int32Array(m.HEAPU8.buffer, at, n)];
    const pose = (w: number[], i: number): Pose => ({
      x: w[i] ?? 0,
      y: w[i + 1] ?? 0,
      z: w[i + 2] ?? 0,
      facing: w[i + 3] ?? 0,
      anim: w[i + 5] ?? 0,
    });
    const bytes = (at: number, n: number) => [...m.HEAPU8.subarray(at, at + n)];
    const hero = m._dqix_hero();
    const h = hero ? words(hero, 10) : null;
    const t = words(m._dqix_ghosts(), 8 * 20);
    const ghosts = [];
    for (let s = 0; s < 8; s++) {
      const w = t.slice(s * 20, s * 20 + 20);
      if (w[0])
        ghosts.push({
          ...pose(w, 1),
          plate: [w[9] ?? 0, w[10] ?? 0, w[11] ?? 0] as [number, number, number],
          own: w[12] ?? 0,
          look: bytes(m._dqix_ghosts() + s * 80 + 52, 28),
        });
    }
    return {
      map: d.room.current.map,
      hero: h && { ...pose(h, 2), free: h[1] ?? 0, look: bytes(hero + 40, 28) },
      ghosts,
    };
  });

/** What the window shows (engine/runtime/layout.h; web_gl.c dqix_gl_layout), or null in Classic. */
const layoutMode = (page: Page) =>
  page.evaluate(() => {
    const m = (
      window as unknown as { __dqix?: { module: { HEAPU8: Uint8Array; _dqix_gl_layout(): number } } }
    ).__dqix?.module;
    const at = m?._dqix_gl_layout();
    const mode = m && at ? new Float32Array(m.HEAPU8.buffer, at, 20)[14] : undefined;
    return mode === undefined ? null : (["world", "pages", "single", "stacked"][mode] ?? null);
  });

/** Polls `ok` until it holds, for up to 30 s. */
async function until(ok: () => Promise<boolean>): Promise<boolean> {
  for (const t0 = Date.now(); Date.now() - t0 < 30_000; await sleep(250)) if (await ok()) return true;
  return false;
}

const UNIT = 4096;
const dist = (a: Pose, b: Pose) => Math.hypot(a.x - b.x, a.z - b.z) / UNIT;
const fmt = (p: Pose | null | undefined) =>
  p ? `(${(p.x / UNIT).toFixed(2)}, ${(p.z / UNIT).toFixed(2)}) anim ${p.anim}` : "-";
function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) process.exitCode = 1;
}

const same = (x: number[] | undefined, y: number[] | undefined) => !!x && !!y && x.join() === y.join();
/** The Ghost in p's table wearing this look (each player's Hero looks different). */
const ghostOf = (p: Probe | null, look: number[] | undefined) => p?.ghosts.find((g) => same(g.look, look));
const status = (p: Probe | null) =>
  p
    ? `map ${p.map} free ${p.hero?.free ?? "-"} at ${fmt(p.hero)} ghosts ${p.ghosts.length} own ${p.ghosts.filter((g) => g.own).length}`
    : "loading";

const browser = profiles();
try {
  const players: Page[] = [];
  const all = () => Promise.all(players.map(probe));
  /** Every player in the field, free to walk, with everyone else's Ghost on; twice in a row (the lobby's opening chatter can still take the Hero for a moment). */
  const allIn = async () => {
    let ready = 0;
    for (;;) {
      const ps = await all();
      console.log(
        `${((Date.now() - start) / 1000).toFixed(0)}s  ${ps.map((p, i) => `${NAMES[i]} ${status(p)}`).join("  ")}`,
      );
      const each = ps.every((p) => p?.hero?.free && p.ghosts.length === players.length - 1);
      ready = each ? ready + 1 : 0;
      if (ready === 2) return;
      if (Date.now() - start > 360_000) throw new Error("timed out");
      await sleep(3000);
    }
  };

  // A and B in the field, each with the other's Ghost on; then the rest.
  const start = Date.now();
  for (const [i, name] of NAMES.entries()) {
    if (i === 2) await allIn();
    players.push(await openPlayer(browser, name, rom, saves[i] as string));
  }
  await allIn();
  const [a, b] = players as [Page, Page];
  const before = await probe(b);
  const ghostBefore = ghostOf(await probe(a), before?.hero?.look);

  // B walks left, then down a little (the arrow keys, as a player would), staying in A's view.
  const track: string[] = [];
  for (const [key, steps] of [
    ["ArrowLeft", 3],
    ["ArrowDown", 1],
  ] as const) {
    await b.keyboard.down(key);
    for (let i = 0; i < steps; i++) {
      await sleep(200);
      track.push(fmt(ghostOf(await probe(a), before?.hero?.look)));
    }
    await b.keyboard.up(key);
  }
  await sleep(3000); // B stops; A's Ghost catches up (5 Hz updates, then a glide), its look is built
  const [pa, pb] = [await probe(a), await probe(b)];
  console.log(`B's Ghost on A while B walked: ${track.join(" -> ")}`);
  console.log(`B's Hero: ${fmt(before?.hero)} -> ${fmt(pb?.hero)}`);
  const bHero = pb?.hero;
  const bGhost = ghostOf(pa, bHero?.look);
  const aGhost = ghostOf(pb, pa?.hero?.look);
  console.log(`B's Ghost on A: ${fmt(ghostBefore)} -> ${fmt(bGhost)}, plate ${bGhost?.plate}`);

  check(!!before?.hero && !!bHero && dist(before.hero, bHero) > 1, "B's Hero walked more than 1 unit");
  check(!!bHero && !!bGhost && dist(bHero, bGhost) < 0.1, "A draws B's Ghost where B's Hero stopped");
  check(!!bHero && !!bGhost && bHero.facing === bGhost.facing, "facing the same way");
  check(new Set(track).size > 2, "A's Ghost of B moved through the walk");
  const [on, px, py] = bGhost?.plate ?? [0, 0, 0];
  check(!!on && px > 0 && px < 256 && py > 192 && py < 384, "B's Ghost has a nameplate on A's field screen");
  check(!!pa?.hero && !!aGhost && dist(pa.hero, aGhost) < 0.1, "B draws A's Ghost where A's Hero is");

  // A opens Battle Records (X, right, down, A): a menu screen of its own, the field no longer
  // drawn, though the game still has the Hero free to walk. B's nameplate goes with the field
  // (it once stayed over the menu, #48), and comes back with it.
  /** B's Ghost in A's table: null when it isn't there, else whether its nameplate is drawn. */
  const bPlate = async () => {
    const g = ghostOf(await probe(a), bHero?.look);
    return g ? !!g.plate[0] : null;
  };
  for (const [key, wait] of [
    ["Tab", 2000],
    ["ArrowRight", 1000],
    ["ArrowDown", 1000],
    ["Enter", 0],
  ] as const) {
    await a.keyboard.down(key);
    await sleep(100);
    await a.keyboard.up(key);
    await sleep(wait);
  }
  const records = await until(async () => (await layoutMode(a)) === "pages");
  check(records, "A opened Battle Records (two pages)");
  await sleep(1000);
  const [plate, still] = [await bPlate(), (await layoutMode(a)) === "pages"];
  check(
    records && still && plate === false,
    "B's nameplate isn't drawn over A's Battle Records (its Ghost still there)",
  );
  // back out (B) until the field shows and the Hero can walk: Battle Records, then the X menu
  const onField = async () => (await layoutMode(a)) === "world" && !!(await probe(a))?.hero?.free;
  for (let i = 0; i < 4 && !(await onField()); i++) {
    await a.keyboard.down("Escape");
    await sleep(100);
    await a.keyboard.up("Escape");
    await sleep(1500);
  }
  check(
    (await onField()) && (await until(async () => (await bPlate()) === true)),
    "B's nameplate is back once A is on the field again",
  );

  // The others step apart (C down, toward the camera, D up), so every Ghost shows; then each
  // player sees each other one in that player's own look, built in a few seconds.
  for (const [i, key] of [
    [2, "ArrowDown"],
    [3, "ArrowUp"],
  ] as const) {
    const p = players[i];
    if (!p) continue;
    await p.keyboard.down(key);
    await sleep(500);
    await p.keyboard.up(key);
  }
  // (A busy PC runs far slower than 60 fps, so this can take minutes. A look
  // whose build failed is never tried again, so waiting doesn't hide one.)
  const looksStart = Date.now();
  let ps = await all();
  for (;;) {
    const built = ps.every(
      (p) => p?.ghosts.length === players.length - 1 && p.ghosts.every((g) => g.own === 1),
    );
    if (built || Date.now() - looksStart > 180_000) break;
    await sleep(2000);
    ps = await all();
  }
  console.log(
    `looks built in ${((Date.now() - looksStart) / 1000).toFixed(0)} s: ${ps.map((p, i) => `${NAMES[i]} ${status(p)}`).join("  ")}`,
  );
  check(
    new Set(ps.map((p) => p?.hero?.look.join())).size === players.length,
    "every player's Hero looks different",
  );
  for (const [i, p] of ps.entries())
    for (const [j, q] of ps.entries()) {
      if (i === j) continue;
      const g = ghostOf(p, q?.hero?.look);
      check(!!g && g.own === 1, `${NAMES[i]} draws ${NAMES[j]}'s Ghost in ${NAMES[j]}'s own look`);
    }
  for (const [i, p] of players.entries()) {
    const name = NAMES[i]?.toLowerCase();
    await p.setViewportSize({ width: 1920, height: 1080 });
    await sleep(1500);
    await p.screenshot({ path: `e2e/ghosts-${name}.png` });
    await p.setViewportSize({ width: 844, height: 390 });
    await sleep(1500);
    await p.screenshot({ path: `e2e/ghosts-${name}-phone.png` });
    await p.setViewportSize({ width: 1024, height: 768 });
  }

  // B walks back right and on down until A is above B's view: A's nameplate
  // leaves with it rather than spilling onto B's top screen (it once covered
  // B's party bar there).
  const plates: string[] = [];
  let spilled = false;
  for (const [key, steps] of [
    ["ArrowRight", 3],
    ["ArrowDown", 10],
  ] as const) {
    await b.keyboard.down(key);
    for (let i = 0; i < steps; i++) {
      await sleep(200);
      const [on, , y] = ghostOf(await probe(b), pa?.hero?.look)?.plate ?? [0, 0, 0];
      plates.push(on ? `${y}` : "off");
      if (on && y < 192) spilled = true;
    }
    await b.keyboard.up(key);
  }
  console.log(`A's nameplate on B (y) while B walked away: ${plates.join(" -> ")}`);
  check(plates.at(-1) === "off", "A went out of B's view, and its nameplate with it");
  check(!spilled, "A's nameplate on B never landed on B's top screen");
} finally {
  await browser.close();
}
