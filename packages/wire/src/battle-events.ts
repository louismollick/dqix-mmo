import type { Look } from "./appearance.ts";
import type { Allocation, SkillPanel } from "./facts.ts";

export type BattleRig = { look: Look; winged?: true } | { file: number; member: number; part: number };

/** Only party members show counters. Enemy animations need a life state. */
export type BattleVitals =
  | { hp: number; mp: number; maxHp: number; maxMp: number; alive?: never }
  | { alive: boolean; hp?: never; mp?: never; maxHp?: never; maxMp?: never };

/** A slot can be reused by a reinforcement. References in the event stream
 * identify the occupant, while an order still selects the offered slot. */
export type Combatant = BattleVitals & {
  id: number;
  slot: number;
  group: number;
  monster: number;
  narrow?: boolean;
  backRow?: boolean;
  doubleStrike?: boolean;
  status?: number;
  /** Mobile enemies in an ordinary encounter play an entrance before idling. */
  appear?: boolean;
  /** Some encounters keep the defeated enemy on the field during results. */
  remainsOnDefeat?: boolean;
  rig: BattleRig;
  /** Initial formation in world coordinates, fixed-point with 12 fractional bits. */
  x: number;
  z: number;
  name: string;
};

/** Logical 9 x 9 formation. A reservation can precede a move to the current cell. */
export type BattleCell = {
  id: number;
  cell: number;
  reserved?: number;
  destination?: number;
  path?: number[];
  extension?: number;
};

export type BattleHit = BattleVitals & {
  kind: "hit" | "redirect";
  source: number;
  intended: number;
  target: number;
  index: number;
  impact: number;
  flags: number;
  effect?: number;
  amount: number;
  status: number;
  state?: number;
};

export type BattleEvent =
  | {
      kind: "begin";
      place: number;
      map: string;
      period: number;
      language: number;
      seed: number;
      /** Duration of the spawn update, before the stage clock starts. */
      spawnMs: number;
      /** The encounter inherits the field's ground lighting unless shadows are disabled. */
      ground?: { color: number; alpha: number };
      actors: Combatant[];
    }
  /** Effective game time per update. Repeat the rate to rebase after a delayed frame. */
  | { kind: "tempo"; milliseconds: number }
  | { kind: "reveal" }
  | { kind: "orbit"; scale: number; initial: [number, number, number, number, number, number] }
  /** One bit per party slot. A guest may change rows during the opening. */
  | { kind: "rows"; back: number }
  | { kind: "lighting"; level: number; duration: number }
  | {
      kind: "lineup";
      turn: number;
      enemies: number[];
      /** Authored preset for this encounter and turn, before orbit and easing. */
      preset?: [number, number, number, number, number, number];
    }
  /** Confirmed enemy choices while the rest of the party is deciding. */
  | { kind: "orders"; choices: { member: number; target: number }[] }
  | { kind: "act"; action: number; item: number; actors: number[]; targets: number[]; chain?: number }
  | { kind: "roundEnd" }
  /** The party regroups before any reward is announced. */
  | { kind: "results"; cells: BattleCell[] }
  | { kind: "resultsClosed" }
  /** Elapsed time in earlier choices, including the command phase. */
  | { kind: "skillStart"; selectionTicks?: number }
  | {
      kind: "skillMenu";
      panel: SkillPanel;
      vocation: number;
      allocation?: Allocation;
      confirm?: { spend: boolean; selected: number };
    }
  | { kind: "skillEnd" }
  | { kind: "accolades"; member: number; ids: number[] }
  | { kind: "accoladeAdvance"; skip: boolean }
  | { kind: "motion"; entry: number; cells?: BattleCell[]; lead?: number; simple?: true }
  | { kind: "mp"; member: number; mp: number }
  | BattleHit
  | { kind: "popup"; target: number; value: number; style: number; index: number }
  | { kind: "message"; key: number | null; text: string; autoTicks?: number }
  /** The current message is waiting for acknowledgement. */
  | { kind: "awaitAdvance" }
  | { kind: "clear" }
  | { kind: "summon"; actor: Combatant }
  | { kind: "withdraw"; id: number }
  | {
      kind: "award";
      recipient: number;
      reward: "xp" | "gold" | "level" | "skill" | "item";
      amount: number;
      /** Level changes without equipment, in status order from strength to max MP. */
      attributes?: { before: number; after: number }[];
      item?: number;
      monster?: number;
    }
  | { kind: "end"; outcome: "victory" | "defeat" | "escaped" | "script" };

/** Within an encounter even identical results and lines have distinct sequence numbers. */
export type BattleFact = BattleEvent & { tick: number; seq: number };

// A lineup is already visible while its menu is still opening. The first
// turn also has to wait for the announcement to close.
export function commandTick(facts: BattleFact[]) {
  const last = facts.at(-1);
  if (last?.kind === "lineup") return last.tick + 5;
  if (last?.kind === "clear" && facts.some((f) => f.kind === "lineup")) return last.tick + 3;
  return 0;
}
