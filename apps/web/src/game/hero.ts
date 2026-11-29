import { APPEARANCE_SIZE, type GhostState, type HeroLook, type MapId } from "@dqix-mmo/protocol";
import type { DqixModule } from "../engine/engine";
import { readPose } from "./ghosts";
import { ram } from "./ram";

/** The Map the Hero is on (u16, the game's map number; 0 before a game is loaded). */
const PLACE = 0x020fb3f0;

/** The Map the local Hero is on, or null on the title screen. */
export function readMap(m: DqixModule): MapId | null {
  const map = ram(m).u16(PLACE);
  return map === 0 ? null : map;
}

/** What other players need to draw the local Hero as a Ghost. */
export interface LocalHero {
  state: GhostState;
  look: HeroLook;
}

/** Byte offsets in the engine's GhostHero (engine/runtime/ghost.h). */
const HERO = { free: 4, pose: 8, look: 40, name: 68, nameSize: 12, vocation: 80, level: 84 } as const;

/** Where the local Hero is (fx32 world units), free to walk or not; null when there is none. */
export function readHeroAt(m: DqixModule): { x: number; z: number } | null {
  const at = m._dqix_hero();
  if (!at) return null;
  const { x, z } = readPose(m, at + HERO.pose);
  return { x, z };
}

/**
 * Reads the local Hero from the game (engine/runtime/ghost.c), or null when
 * there is none to show: title screen, loading, and whenever the Hero isn't
 * free to walk (menus, dialogue, battles, cutscenes). Others then keep seeing
 * the Ghost where it last was.
 */
export function readHero(m: DqixModule): LocalHero | null {
  const at = m._dqix_hero();
  if (!at) return null;
  const heap = m.HEAPU8;
  const i32 = (off: number) => new DataView(heap.buffer).getInt32(at + off, true);
  if (!i32(HERO.free)) return null;
  const { x, y, z, facing, pkg, anim, step } = readPose(m, at + HERO.pose);
  const nameBytes = heap.subarray(at + HERO.name, at + HERO.name + HERO.nameSize);
  const name = String.fromCharCode(...nameBytes.subarray(0, nameBytes.indexOf(0))).trim();
  return {
    state: { x, y, z, facing, pkg, anim, step },
    look: {
      name: name || "?",
      vocation: i32(HERO.vocation),
      level: Math.min(99, Math.max(1, i32(HERO.level))),
      appearance: [...heap.subarray(at + HERO.look, at + HERO.look + APPEARANCE_SIZE)],
    },
  };
}
