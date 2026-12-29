import type { Boss } from "./grotto.ts";
import type { ZoneMonster } from "./monster.ts";
export type BattleResult = {
  outcome: "victory" | "defeat" | "escaped";
  script: number | null;
  lead: number;
  turns: number;
};
export type Encounter = {
  lead: number;
  // Visit seat that initiated the encounter.
  owner?: number;
  overrides?: ZoneMonster[];
  fixedStats?: boolean;
  boss?: Boss;
  groups: { monster: number; count: number }[];
  script: number | null;
  // A scripted loss may send the party somewhere other than the last church.
  defeatMap?: number;
  surprise: 0 | 1 | 2;
  // The field has already chosen the groups. Public RNG starts just before enemy HP.
  seeds: { public: string; battle: string; field: number };
};
export type Choice = { member: number } & (
  | { kind: "attack"; target: number }
  | { kind: "defend" }
  | { kind: "flee" }
  | { kind: "coup"; id: number; target: number }
  | { kind: "spell" | "ability"; id: number; target: number }
  | { kind: "item"; slot: number; target: number }
);

// A missing table cell or participant is an error even when zero is legal.
export function required<T>(value: T | undefined): T {
  if (value === undefined) throw Error("Missing battle input");
  return value;
}
