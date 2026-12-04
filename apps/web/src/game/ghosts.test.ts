import type { GhostState, RoomPlayer } from "@dqix-mmo/protocol";
import { describe, expect, test } from "vitest";
import { GhostMotion, Ghosts, pickSlots } from "./ghosts";
import { structsOf } from "./structs";

/** The engine's struct offsets as dqix_structs reports them today (engine/runtime/ghost.h). */
const S = structsOf([
  4, 8, 40, 68, 12, 80, 84, 0, 4, 8, 12, 16, 20, 24, 28, 80, 0, 4, 36, 40, 44, 48, 52, 8, 28,
]);
const GHOST_MAX = S.ghostMax;
const GHOST_TABLE_SIZE = GHOST_MAX * S.ghost.size;

const at = (x: number, z: number, more: Partial<GhostState> = {}): GhostState => ({
  x,
  y: 0,
  z,
  facing: 0,
  pkg: 0,
  anim: 0,
  step: 794,
  ...more,
});

describe("GhostMotion", () => {
  test("glides to each new state over one update interval", () => {
    const m = new GhostMotion(at(0, 0));
    m.update(at(4096, 0), 1000);
    expect(m.at(1000).x).toBe(0);
    expect(m.at(1100).x).toBe(2048);
    expect(m.at(1200).x).toBe(4096);
    expect(m.at(5000).x).toBe(4096);
  });

  test("starts the next glide from where the Ghost is drawn", () => {
    const m = new GhostMotion(at(0, 0));
    m.update(at(4096, 0), 0);
    m.update(at(4096, 4096), 100); // halfway through the first glide
    expect(m.at(100)).toMatchObject({ x: 2048, z: 0 });
    expect(m.at(300)).toMatchObject({ x: 4096, z: 4096 });
  });

  test("jumps instead of gliding across the room", () => {
    const m = new GhostMotion(at(0, 0));
    m.update(at(100 * 4096, 0), 0);
    expect(m.at(1).x).toBe(100 * 4096);
  });

  test("turns the short way round", () => {
    const m = new GhostMotion(at(0, 0, { facing: 25000 }));
    m.update(at(0, 0, { facing: 500 }), 0);
    const mid = m.at(100).facing; // 25000 -> 25736 (a full turn) -> 500
    expect(mid).toBeGreaterThanOrEqual(0);
    expect(mid < 500 || mid > 25000).toBe(true);
  });

  test("keeps running while it glides to a stop", () => {
    const m = new GhostMotion(at(0, 0, { anim: 1, step: 3180 }));
    m.update(at(4096, 0, { anim: 0, step: 794 }), 0);
    expect(m.at(100)).toMatchObject({ anim: 1, step: 3180 });
    expect(m.at(200)).toMatchObject({ anim: 0, step: 794 });
  });
});

describe("pickSlots", () => {
  test("players keep their slot; newcomers take free ones; only the first max are drawn", () => {
    expect(pickSlots([], ["a", "b"], 3)).toEqual(["a", "b", null]);
    expect(pickSlots(["a", "b", null], ["c", "b"], 3)).toEqual(["c", "b", null]);
    expect(pickSlots(["a", "b", "c"], ["c", "d", "a", "b"], 3)).toEqual(["a", "d", "c"]);
  });
});

describe("Ghosts", () => {
  const player = (
    id: string,
    state: GhostState | null,
    name = id,
    appearance = new Array(28).fill(0),
  ): RoomPlayer => ({
    id,
    look: { name, vocation: 0, level: 1, appearance },
    state,
    card: null,
  });
  const SLOT = GHOST_TABLE_SIZE / GHOST_MAX;
  /** Slot words: on, x, y, z, facing, pkg, anim, time, step, plate on, x, y (then own and the look). */
  const slot = (t: DataView, i: number) =>
    Array.from({ length: 12 }, (_, w) => t.getInt32(i * SLOT + w * 4, true));
  const lookOf = (t: DataView, i: number) =>
    Array.from({ length: 28 }, (_, b) => t.getUint8(i * SLOT + 52 + b));
  const room = (...ps: RoomPlayer[]) => new Map(ps.map((p) => [p.id, p]));

  test("fills the table with everyone else, animates them, and drops who leaves", () => {
    const table = new DataView(new ArrayBuffer(GHOST_TABLE_SIZE));
    const g = new Ghosts();
    const players = room(player("me", at(0, 0)), player("b", at(4096, 8192, { anim: 1, step: 3180 })));
    g.tick(table, S, players, "me", at(0, 0), 0);
    expect(slot(table, 0).slice(0, 9)).toEqual([1, 4096, 0, 8192, 0, 0, 1, 0, 3180]);
    expect(slot(table, 1)[0]).toBe(0);

    g.tick(table, S, players, "me", at(0, 0), 16);
    expect(slot(table, 0)[7]).toBe(3180); // the animation's time, a step a frame

    g.tick(table, S, room(player("me", at(0, 0))), "me", at(0, 0), 32);
    expect(slot(table, 0)[0]).toBe(0);
  });

  test("writes each Ghost's look, and zeros while it isn't known", () => {
    const table = new DataView(new ArrayBuffer(GHOST_TABLE_SIZE));
    const g = new Ghosts();
    const look = Array.from({ length: 28 }, (_, i) => i + 1);
    g.tick(table, S, room(player("b", at(0, 4096), "b", look)), null, at(0, 0), 0);
    expect(lookOf(table, 0)).toEqual(look);

    g.tick(table, S, room({ id: "b", look: null, state: at(0, 4096), card: null }), null, at(0, 0), 16);
    expect(lookOf(table, 0)).toEqual(new Array(28).fill(0));
  });

  test("draws the nearest, and names the ones the engine placed on screen", () => {
    const table = new DataView(new ArrayBuffer(GHOST_TABLE_SIZE));
    const g = new Ghosts();
    const far = Array.from({ length: GHOST_MAX + 2 }, (_, i) => player(`p${i}`, at(0, (i + 1) * 4096)));
    g.tick(table, S, room(...[...far].reverse()), null, at(0, 0), 0);
    const drawn = Array.from({ length: GHOST_MAX }, (_, i) => slot(table, i)[3] ?? 0);
    expect(Math.max(...drawn)).toBe(GHOST_MAX * 4096);

    // the engine projected slot 0's nameplate
    for (const [w, v] of [1, 100, 300].entries()) table.setInt32((9 + w) * 4, v, true);
    const labels = g.tick(table, S, room(...far), null, at(0, 0), 16);
    expect(labels).toEqual([{ id: "p0", x: 100, y: 300, name: "p0", title: "" }]);
  });
});
