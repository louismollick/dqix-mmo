import { battlePaths } from "@dqix/rom/battle-walk";
import { type Rom, view } from "@dqix/rom/rom";
import { battleData } from "./lineup.ts";

export type { WalkingFrame } from "@dqix/rom/battle-walk";
export function battleWalk(rom: Rom) {
  return battlePaths(view(battleData(rom, 0x021ef080, 25)));
}
