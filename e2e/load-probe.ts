import type { Socket } from "../server/src/main.ts";

// Only the disposable server copy imports this. Keep its normal timer running
// during setup and byte-count barriers, without advancing any simulation.
export const probe = {
  tick(_peers: ReadonlyMap<string, Socket>, _advance: () => void) {},
  checkpoints: 0,
  pictures: 0,
  projections: 0,
  missingArt: 0,
  ghosts: 0,
  animated: 0,
};
