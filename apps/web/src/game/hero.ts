import type { GhostState, HeroLook, MapId } from "@dqix-mmo/protocol";
import type { DqixModule } from "../engine/engine";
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

/**
 * Reads the local Hero from game memory, or null when there is none to show
 * (title screen, battles, cutscenes, loading).
 *
 * TODO(ghost spike): the addresses of the Hero's position, facing, motion and
 * appearance. Until then only the Map is known, so others see you in the
 * room's list and chat but not in the world.
 */
export function readHero(_m: DqixModule): LocalHero | null {
  return null;
}
