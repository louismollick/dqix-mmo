import { APPEARANCE_SIZE, type GhostState, type PlayerId, type RoomPlayer } from "@dqix-mmo/protocol";
import { titleName } from "@dqix-mmo/protocol/collection";
import type { DqixModule } from "../engine/engine";
import { STATE_INTERVAL_MS } from "../net/map-room";
import { type Structs, structs } from "./structs";

/** A full turn of `facing` (fx32 radians). */
const TURN = 0x6488;
/** Further than this between two states (fx32 units) is a jump, not a walk. */
const SNAP = 8 * 4096;

/** A GhostPose (engine/runtime/ghost.h): a state plus the animation's time. */
export type Pose = GhostState & { time: number };
const POSE_FIELDS = ["x", "y", "z", "facing", "pkg", "anim", "time", "step"] as const;

/** Reads a GhostPose at a wasm address. */
export function readPose(m: DqixModule, at: number): Pose {
  const v = new DataView(m.HEAPU8.buffer);
  const P = structs(m).pose;
  const w = (f: keyof Structs["pose"]) => v.getInt32(at + P[f], true);
  return {
    x: w("x"),
    y: w("y"),
    z: w("z"),
    facing: w("facing"),
    pkg: w("pkg"),
    anim: w("anim"),
    time: w("time"),
    step: w("step"),
  };
}

/** The engine's Ghost table. Make one per frame: wasm memory can move when it grows. */
export function ghostTable(m: DqixModule): DataView {
  const s = structs(m);
  return new DataView(m.HEAPU8.buffer, m._dqix_ghosts(), s.ghostMax * s.ghost.size);
}

/** A Ghost table slot as the engine last wrote it (tests: window.__dqix.ghosts()). */
export interface GhostSlot {
  slot: number;
  pose: Pose;
  /** Its nameplate: on, x, y (pixels of both screens one above the other). */
  plate: [number, number, number];
  /** Drawn in its own look (else as the Hero). */
  own: number;
  look: number[];
}

/** The Ghost table's slots that are on. */
export function readGhosts(m: DqixModule): GhostSlot[] {
  const s = structs(m);
  const G = s.ghost;
  const t = ghostTable(m);
  const at = m._dqix_ghosts();
  const out: GhostSlot[] = [];
  for (let slot = 0; slot < s.ghostMax; slot++) {
    const base = slot * G.size;
    if (!t.getInt32(base + G.on, true)) continue;
    out.push({
      slot,
      pose: readPose(m, at + base + G.pose),
      plate: [
        t.getInt32(base + G.plateOn, true),
        t.getInt32(base + G.plateX, true),
        t.getInt32(base + G.plateY, true),
      ],
      own: t.getInt32(base + G.own, true),
      look: [...m.HEAPU8.subarray(at + base + G.look, at + base + G.look + APPEARANCE_SIZE)],
    });
  }
  return out;
}

function writePose(v: DataView, at: number, P: Structs["pose"], p: Pose) {
  for (const f of POSE_FIELDS) v.setInt32(at + P[f], p[f], true);
}

/**
 * Where a Ghost is drawn between the room's updates (at most 5 Hz): each new
 * state is reached by gliding from where the Ghost is drawn now, over one
 * update interval. Smooth, at the cost of that much delay.
 */
export class GhostMotion {
  private from: GhostState;
  private to: GhostState;
  private since = 0;

  constructor(s: GhostState) {
    this.from = s;
    this.to = s;
  }

  update(s: GhostState, now: number) {
    if (s === this.to) return;
    this.from = this.at(now);
    this.to = s;
    this.since = now;
  }

  at(now: number): GhostState {
    const { from, to } = this;
    const k = Math.min(1, (now - this.since) / STATE_INTERVAL_MS);
    const far = Math.hypot(to.x - from.x, to.y - from.y, to.z - from.z) > SNAP;
    if (k >= 1 || far) return to;
    const lerp = (a: number, b: number) => Math.round(a + (b - a) * k);
    const turn = ((((to.facing - from.facing) % TURN) + TURN * 1.5) % TURN) - TURN / 2;
    const moved = to.x !== from.x || to.z !== from.z;
    // While it moves, keep the moving animation of either end (anim 0 stands), so it never slides standing.
    const a = moved && to.anim === 0 ? from : to;
    return {
      x: lerp(from.x, to.x),
      y: lerp(from.y, to.y),
      z: lerp(from.z, to.z),
      facing: (Math.round(from.facing + turn * k) + TURN) % TURN,
      pkg: a.pkg,
      anim: a.anim,
      step: a.step,
    };
  }
}

/**
 * Which player draws in which slot: the first `max` of `wanted` (nearest
 * first), each keeping the slot it had so nameplates don't swap around.
 */
export function pickSlots(
  prev: readonly (PlayerId | null)[],
  wanted: readonly PlayerId[],
  max: number,
): (PlayerId | null)[] {
  const keep = new Set(wanted.slice(0, max));
  const slots = Array.from({ length: max }, (_, i) => {
    const id = prev[i];
    return id && keep.has(id) ? id : null;
  });
  const placed = new Set(slots);
  for (const id of keep) {
    if (placed.has(id)) continue;
    const free = slots.indexOf(null);
    slots[free] = id;
  }
  return slots;
}

/** A nameplate: a Ghost's name (and title, "" for none) at a point of the top screen (DS pixels), and whose it is. */
export interface NameLabel {
  id: PlayerId;
  x: number;
  y: number;
  name: string;
  title: string;
}

/**
 * The other players on the Hero's Map, drawn as Ghosts: each frame it writes
 * the nearest of them into the engine's Ghost table, with their look (the
 * engine draws them in it when it has room, see engine/runtime/ghost.c), and
 * returns their nameplates. Players who leave the room leave the table at once.
 */
export class Ghosts {
  private slots: (PlayerId | null)[] = [];
  private readonly motion = new Map<PlayerId, GhostMotion>();
  private readonly time = new Map<PlayerId, { anim: number; time: number }>();

  /**
   * @param table the engine's Ghost table (ghostTable), made this frame.
   * @param s the engine's struct offsets (structs).
   */
  tick(
    table: DataView,
    s: Structs,
    players: ReadonlyMap<PlayerId, RoomPlayer>,
    you: PlayerId | null,
    hero: GhostState | null,
    now: number,
  ): NameLabel[] {
    const here: Array<{ id: PlayerId; at: GhostState }> = [];
    for (const p of players.values()) {
      if (p.id === you || !p.state) continue;
      const motion = this.motion.get(p.id) ?? new GhostMotion(p.state);
      this.motion.set(p.id, motion);
      motion.update(p.state, now);
      here.push({ id: p.id, at: motion.at(now) });
    }
    for (const id of this.motion.keys()) {
      if (players.get(id)?.state) continue;
      this.motion.delete(id);
      this.time.delete(id);
    }
    if (hero) here.sort((a, b) => dist(a.at, hero) - dist(b.at, hero));
    this.slots = pickSlots(
      this.slots,
      here.map((g) => g.id),
      s.ghostMax,
    );
    const G = s.ghost;

    const labels: NameLabel[] = [];
    for (const [slot, id] of this.slots.entries()) {
      const base = slot * G.size;
      const at = id && here.find((g) => g.id === id)?.at;
      table.setInt32(base + G.on, at ? 1 : 0, true);
      if (!id || !at) continue;
      // The animation runs here, a step a frame (the engine wraps it to its length).
      const t = this.time.get(id);
      const time = t && t.anim === at.anim ? (t.time + at.step) % 0x40000000 : 0;
      this.time.set(id, { anim: at.anim, time });
      writePose(table, base + G.pose, s.pose, { ...at, time });
      const look = players.get(id)?.look;
      // All zero while not known: the engine draws the Hero's look then.
      for (let i = 0; i < APPEARANCE_SIZE; i++) table.setUint8(base + G.look + i, look?.appearance[i] ?? 0);
      const name = look?.name;
      if (name && table.getInt32(base + G.plateOn, true))
        labels.push({
          id,
          x: table.getInt32(base + G.plateX, true),
          y: table.getInt32(base + G.plateY, true),
          name,
          title: titleName(look?.title),
        });
    }
    return labels;
  }
}

const dist = (a: GhostState, b: GhostState) => Math.hypot(a.x - b.x, a.z - b.z);
