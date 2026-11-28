import type { GhostState, HeroLook, MapId } from "@dqix-mmo/protocol";
import type { DqixModule } from "../engine/engine";

/** What the MMO layer reads from the local game each frame. */
export interface LocalHero {
  map: MapId;
  state: GhostState;
  look: HeroLook;
}

/**
 * Reads the local Hero from game memory, or null when there is none to show
 * (title screen, battles, cutscenes, loading).
 *
 * TODO(ghost spike): the addresses of the Map number, the Hero's position,
 * facing, motion and appearance. Until then nobody is broadcast.
 */
export function readHero(_module: DqixModule): LocalHero | null {
  return null;
}
