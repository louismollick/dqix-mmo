import { APPEARANCE_SIZE, type GhostState, type HeroLook, type MapId } from "@dqix-mmo/protocol";
import type { DqixModule } from "../engine/engine";
import { readPose } from "./ghosts";
import { type Ram, ram } from "./ram";

/** The Map the Hero is on (u16, the game's map number; 0 before a game is loaded). */
const PLACE = 0x020fb3f0;

/** The Map the local Hero is on, or null on the title screen. */
export function readMap(m: DqixModule): MapId | null {
  return mapIn(ram(m));
}

/** The same from any main RAM (a Visit's own console's copy). */
export function mapIn(read: Pick<Ram, "u16">): MapId | null {
  const map = read.u16(PLACE);
  return map === 0 ? null : map;
}

/**
 * Where the Hero and the other players' Heroes are on the Map (fx32 world
 * units), from main RAM alone, as engine/runtime/ghost.c finds the Hero:
 * the game's objects at GAMESTATE + 8 (0xE9 of them), the Hero's index at
 * GAMESTATE + 0x3AC; a character's object has its character record at +0x150
 * (its name at +0x3C) and its place at +0x44 (x) and +0x4C (z). In a Visit
 * the other players are such characters (each player brings the Hero alone,
 * protocol visit-save.ts); outside one the party's followers would be too.
 */
export function heroesIn(read: Ram): {
  hero: { x: number; z: number } | null;
  others: { x: number; z: number }[];
} {
  const GAMESTATE = 0x020f33d8;
  const isRam = (a: number) => a >= 0x02000000 && a < 0x023ff000; // (room after it for what is read there)
  const heroIndex = read.u32(GAMESTATE + 0x3ac);
  let hero: { x: number; z: number } | null = null;
  const others: { x: number; z: number }[] = [];
  for (let i = 0; i < 0xe9; i++) {
    const o = read.u32(GAMESTATE + 8 + 4 * i);
    if (!isRam(o) || !isRam(read.u32(o + 8))) continue;
    const d = read.u32(o + 0x150);
    if (!isRam(d)) continue;
    const c = read.u8(d + 0x3c); // a name: its first letter printable
    if (c < 0x20 || c > 0x7e) continue;
    const at = { x: read.u32(o + 0x44) | 0, z: read.u32(o + 0x4c) | 0 };
    if (i === heroIndex) hero = at;
    else others.push(at);
  }
  return { hero, others };
}

/**
 * The Hero's map and place (fx32 world units) from main RAM, or null without
 * a Hero or while it isn't free to walk (a battle, a line, a menu, a door:
 * the walk flag at 0x02109DA4 is 1 only when free, and no message window).
 */
export function heroSpotIn(read: Ram): { map: number; x: number; y: number; z: number } | null {
  const GAMESTATE = 0x020f33d8;
  const win = read.u32(0x0210781c);
  const talking = win >= 0x02000000 && win < 0x023ff000 && read.u32(win + 0x9a0) !== 0;
  if (read.u8(0x02109da4) !== 1 || talking) return null;
  const o = read.u32(GAMESTATE + 8 + 4 * read.u32(GAMESTATE + 0x3ac));
  const map = read.u16(PLACE);
  if (o < 0x02000000 || o >= 0x023ff000 || !map) return null;
  return { map, x: read.u32(o + 0x44) | 0, y: read.u32(o + 0x48) | 0, z: read.u32(o + 0x4c) | 0 };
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
