/**
 * Two players in the Quester's Rest see each other as Ghosts, end to end: two
 * browser profiles, the real web app and the local server. B walks (keyboard,
 * as a player would), and A's Ghost table follows B's Hero to where it stops,
 * with B's nameplate over it, drawn in B's own look (and B sees A in A's).
 *
 * With a third save, C comes in once A and B are there, so C builds two
 * looks as soon as it can walk, while its auto-save on arriving is due: both
 * must be built (the quick save waits for builds, engine/runtime/autosave.c),
 * and A and B each build C's.
 *
 * Needs your ROM and two (or three) saves of Heroes that look different,
 * standing in the Quester's Rest lobby (never committed; e.g. the canvass
 * test's qr-adenine.sav and qr-bobbo.sav). Each plays with a party of 1 (the
 * script edits a copy), so the field has room for Ghosts' own looks. Each
 * profile builds the game from the ROM first (scripts/build-toolchain-bundle.sh
 * once). With `bun run dev`:
 *
 *   bun e2e/ghosts.ts <rom.nds> <a.sav> <b.sav> [c.sav]
 *
 * Screenshots: e2e/ghosts-a.png and e2e/ghosts-b.png (each sees the other),
 * e2e/ghosts-c.png (C sees both).
 */
import { readFileSync } from "node:fs";
import type { Page } from "playwright-core";
import { openPlayer, profiles, sleep } from "./player";

const [rom, saveA, saveB, saveC] = process.argv.slice(2);
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/ghosts.ts <rom.nds> <a.sav> <b.sav> [c.sav]");

/** A copy of a save with a party of 1 (both slots; layout and checksums as FabLrc/dq9-rust's docs/re/save.md). */
function partyOf1(file: string): Uint8Array {
  const d = new Uint8Array(readFileSync(file));
  const v = new DataView(d.buffer);
  const crc = (a: number, b: number) => {
    let c = ~0;
    for (let i = a; i < b; i++) {
      c ^= d[i] ?? 0;
      for (let k = 0; k < 8; k++) c = c & 1 ? (c >>> 1) ^ 0xedb88320 : c >>> 1;
    }
    return ~c >>> 0;
  };
  for (const o of [0, 0x8000]) {
    d[o + 7577] = 1;
    for (const [at, a, b] of [
      [16, 20, 36],
      [36, 40, 132],
      [132, 136, 28644],
    ] as const)
      v.setUint32(o + at, crc(o + a, o + b), true);
  }
  return d;
}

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

/** The Ghost a player draws of the Hero with this look (each player's Hero looks different). */
const ghostOf = (p: Probe | null, look: number[] | undefined) =>
  look ? p?.ghosts.find((g) => g.look.join() === look.join()) : undefined;

/** Every player in the field, free to walk, with everyone else's Ghost on; twice in a row (the lobby's opening chatter can still take the Hero for a moment). */
async function allIn(players: Page[], start: number) {
  let ready = 0;
  for (;;) {
    const ps = await Promise.all(players.map(probe));
    const s = (p: Probe | null) =>
      p ? `map ${p.map} free ${p.hero?.free ?? "-"} at ${fmt(p.hero)} ghosts ${p.ghosts.length}` : "loading";
    console.log(
      `${((Date.now() - start) / 1000).toFixed(0)}s  ${ps.map((p, i) => `${"ABC"[i]} ${s(p)}`).join("  ")}`,
    );
    const all = ps.every((p) => p?.hero?.free && p.ghosts.length === players.length - 1);
    ready = all ? ready + 1 : 0;
    if (ready === 2) return;
    if (Date.now() - start > 360_000) throw new Error("timed out");
    await sleep(3000);
  }
}

const UNIT = 4096;
const dist = (a: Pose, b: Pose) => Math.hypot(a.x - b.x, a.z - b.z) / UNIT;
const fmt = (p: Pose | null | undefined) =>
  p ? `(${(p.x / UNIT).toFixed(2)}, ${(p.z / UNIT).toFixed(2)}) anim ${p.anim}` : "-";
function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) process.exitCode = 1;
}

const browser = profiles();
try {
  const a = await openPlayer(browser, "A", rom, partyOf1(saveA));
  const b = await openPlayer(browser, "B", rom, partyOf1(saveB));

  // Both in the field, each with the other's Ghost on; then C, if there is one.
  const start = Date.now();
  await allIn([a, b], start);
  const c = saveC ? await openPlayer(browser, "C", rom, partyOf1(saveC)) : null;
  if (c) {
    await allIn([a, b, c], start);
    // The looks C builds on arriving, and A's and B's of C. C is free to walk
    // for a moment before the lobby's opening takes the Hero (BOOT's presses
    // end it), and a busy PC runs far slower than 60 fps, so this can take
    // minutes. A look whose build failed is never tried again, so waiting
    // doesn't hide one.
    const own = (p: Probe | null, of: Probe | null) => ghostOf(p, of?.hero?.look)?.own === 1;
    let ps: (Probe | null)[] = [];
    for (const t = Date.now(); Date.now() - t < 180_000; await sleep(1000)) {
      ps = await Promise.all([a, b, c].map(probe));
      const [pa, pb, pc] = ps;
      if (own(pc, pa) && own(pc, pb) && own(pa, pc) && own(pb, pc)) break;
    }
    const [pa, pb, pc] = ps;
    console.log(
      `own looks: C draws ${pc?.ghosts.map((g) => g.own)}, A ${pa?.ghosts.map((g) => g.own)}, B ${pb?.ghosts.map((g) => g.own)}`,
    );
    check(own(pc, pa) && own(pc, pb), "C, just arrived, draws A's and B's Ghosts in their own looks");
    check(own(pa, pc) && own(pb, pc), "A and B draw C's Ghost in C's own look");
    await c.screenshot({ path: "e2e/ghosts-c.png" });
  }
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
  const same = (x: number[] | undefined, y: number[] | undefined) => !!x && !!y && x.join() === y.join();
  check(!same(pa?.hero?.look, pb?.hero?.look), "A's and B's Heroes look different");
  check(same(bGhost?.look, bHero?.look), "A's Ghost of B carries B's look");
  check(bGhost?.own === 1, "A draws B's Ghost in B's own look");
  check(aGhost?.own === 1, "B draws A's Ghost in A's own look");
  await a.screenshot({ path: "e2e/ghosts-a.png" });
  await b.screenshot({ path: "e2e/ghosts-b.png" });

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
