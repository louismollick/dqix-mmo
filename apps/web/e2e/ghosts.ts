/**
 * Two players in the Quester's Rest see each other as Ghosts, end to end: two
 * browser profiles, the real web app and the local server. B walks (keyboard,
 * as a player would), and A's Ghost table follows B's Hero to where it stops,
 * with B's nameplate over it.
 *
 * Needs your ROM and two saves standing in the Quester's Rest lobby (never
 * committed). Each profile builds the game from the ROM first
 * (scripts/build-toolchain-bundle.sh once). With `bun run dev`:
 *
 *   bun e2e/ghosts.ts <rom.nds> <a.sav> <b.sav>
 *
 * Screenshots: e2e/ghosts-a.png and e2e/ghosts-b.png (each sees the other).
 */
import { chromium, type Page } from "playwright-core";
import { openPlayer, sleep } from "./player";

const [rom, saveA, saveB] = process.argv.slice(2);
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/ghosts.ts <rom.nds> <a.sav> <b.sav>");

type Pose = { x: number; y: number; z: number; facing: number; anim: number };
type Probe = {
  map: number | null;
  hero: (Pose & { free: number }) | null;
  /** The Ghost slots that are on, read back from the engine's table. */
  ghosts: Array<Pose & { plate: [number, number, number] }>;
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
    const h = m._dqix_hero() ? words(m._dqix_hero(), 10) : null;
    const t = words(m._dqix_ghosts(), 8 * 12);
    const ghosts = [];
    for (let s = 0; s < 8; s++) {
      const w = t.slice(s * 12, s * 12 + 12);
      if (w[0])
        ghosts.push({
          ...pose(w, 1),
          plate: [w[9] ?? 0, w[10] ?? 0, w[11] ?? 0] as [number, number, number],
        });
    }
    return { map: d.room.current.map, hero: h && { ...pose(h, 2), free: h[1] ?? 0 }, ghosts };
  });

const UNIT = 4096;
const dist = (a: Pose, b: Pose) => Math.hypot(a.x - b.x, a.z - b.z) / UNIT;
const fmt = (p: Pose | null | undefined) =>
  p ? `(${(p.x / UNIT).toFixed(2)}, ${(p.z / UNIT).toFixed(2)}) anim ${p.anim}` : "-";
function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) process.exitCode = 1;
}

const browser = await chromium.launch({ channel: "chrome", headless: true });
try {
  const a = await openPlayer(browser, "A", rom, saveA);
  const b = await openPlayer(browser, "B", rom, saveB);

  // Both in the field, each with the other's Ghost on.
  const start = Date.now();
  let ready = 0;
  for (;;) {
    const [pa, pb] = [await probe(a), await probe(b)];
    const s = (p: Probe | null) =>
      p ? `map ${p.map} free ${p.hero?.free ?? "-"} at ${fmt(p.hero)} ghosts ${p.ghosts.length}` : "loading";
    console.log(`${((Date.now() - start) / 1000).toFixed(0)}s  A ${s(pa)}  B ${s(pb)}`);
    // Twice in a row: the lobby's opening chatter can still take the Hero for a moment.
    const both = !!(pa?.hero?.free && pb?.hero?.free && pa.ghosts.length === 1 && pb.ghosts.length === 1);
    ready = both ? ready + 1 : 0;
    if (ready === 2) break;
    if (Date.now() - start > 360_000) throw new Error("timed out");
    await sleep(3000);
  }
  const before = await probe(b);
  const ghostBefore = (await probe(a))?.ghosts[0];

  // B walks left, then down a little (the arrow keys, as a player would), staying in A's view.
  const track: string[] = [];
  for (const [key, steps] of [
    ["ArrowLeft", 3],
    ["ArrowDown", 1],
  ] as const) {
    await b.keyboard.down(key);
    for (let i = 0; i < steps; i++) {
      await sleep(200);
      track.push(fmt((await probe(a))?.ghosts[0]));
    }
    await b.keyboard.up(key);
  }
  await sleep(1500); // B stops; A's Ghost catches up (5 Hz updates, then a glide)
  const [pa, pb] = [await probe(a), await probe(b)];
  console.log(`B's Ghost on A while B walked: ${track.join(" -> ")}`);
  console.log(`B's Hero: ${fmt(before?.hero)} -> ${fmt(pb?.hero)}`);
  console.log(`B's Ghost on A: ${fmt(ghostBefore)} -> ${fmt(pa?.ghosts[0])}, plate ${pa?.ghosts[0]?.plate}`);

  const bHero = pb?.hero;
  const bGhost = pa?.ghosts[0];
  check(!!before?.hero && !!bHero && dist(before.hero, bHero) > 1, "B's Hero walked more than 1 unit");
  check(!!bHero && !!bGhost && dist(bHero, bGhost) < 0.1, "A draws B's Ghost where B's Hero stopped");
  check(!!bHero && !!bGhost && bHero.facing === bGhost.facing, "facing the same way");
  check(new Set(track).size > 2, "A's Ghost of B moved through the walk");
  const [on, px, py] = bGhost?.plate ?? [0, 0, 0];
  check(!!on && px > 0 && px < 256 && py > 192 && py < 384, "B's Ghost has a nameplate on A's field screen");
  check(
    !!pa?.hero && !!pb?.ghosts[0] && dist(pa.hero, pb.ghosts[0]) < 0.1,
    "B draws A's Ghost where A's Hero is",
  );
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
      const [on, , y] = (await probe(b))?.ghosts[0]?.plate ?? [0, 0, 0];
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
