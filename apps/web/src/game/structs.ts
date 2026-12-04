import { APPEARANCE_SIZE } from "@dqix-mmo/protocol";
import type { DqixModule } from "../engine/engine";

/**
 * Byte offsets in the engine's structs (engine/runtime/ghost.h), as the
 * engine reports them (web_export.c dqix_structs): reading a field at a
 * hand-copied offset would read garbage once a field moves in C.
 */
export interface Structs {
  /** GhostHero: the local Hero (dqix_hero). */
  hero: {
    free: number;
    pose: number;
    look: number;
    name: number;
    nameSize: number;
    vocation: number;
    level: number;
  };
  /** GhostPose, inside both. */
  pose: {
    x: number;
    y: number;
    z: number;
    facing: number;
    pkg: number;
    anim: number;
    time: number;
    step: number;
  };
  /** One Ghost table slot (dqix_ghosts): `ghostMax` of them, `size` bytes each. */
  ghost: {
    size: number;
    on: number;
    pose: number;
    plateOn: number;
    plateX: number;
    plateY: number;
    own: number;
    look: number;
  };
  ghostMax: number;
}

/** Names dqix_structs' numbers, in its order (web_export.c). */
export function structsOf(raw: readonly number[]): Structs {
  let i = 0;
  const next = () => {
    const x = raw[i++];
    if (x === undefined) throw new Error("the engine reports fewer struct offsets than this page reads");
    return x;
  };
  const hero = {
    free: next(),
    pose: next(),
    look: next(),
    name: next(),
    nameSize: next(),
    vocation: next(),
    level: next(),
  };
  const pose = {
    x: next(),
    y: next(),
    z: next(),
    facing: next(),
    pkg: next(),
    anim: next(),
    time: next(),
    step: next(),
  };
  const ghost = {
    size: next(),
    on: next(),
    pose: next(),
    plateOn: next(),
    plateX: next(),
    plateY: next(),
    own: next(),
    look: next(),
  };
  const ghostMax = next();
  const lookSize = next();
  if (lookSize !== APPEARANCE_SIZE)
    throw new Error(`the engine's look is ${lookSize} bytes, the protocol's ${APPEARANCE_SIZE}`);
  return { hero, pose, ghost, ghostMax };
}

/** How many numbers dqix_structs writes. */
export const STRUCT_NUMBERS = 25;

const cache = new WeakMap<DqixModule, Structs>();
/** The struct offsets of this engine (read once per module). */
export function structs(m: DqixModule): Structs {
  let s = cache.get(m);
  if (!s) {
    const at = m._dqix_structs() / 4;
    s = structsOf([...m.HEAPU32.subarray(at, at + STRUCT_NUMBERS)]);
    cache.set(m, s);
  }
  return s;
}
