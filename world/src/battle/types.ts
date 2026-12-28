export type BattleResult = {
  outcome: "victory" | "defeat" | "escaped";
  script: number | null;
  lead: number;
  turns: number;
};
export type Encounter = {
  lead: number;
  groups: { monster: number; count: number }[];
  script: number | null;
  surprise: 0 | 1 | 2;
  // The field has already chosen the groups. Public RNG starts just before enemy HP.
  seeds: { public: string; battle: string; field: number };
};
export type Choice = { member: number } & (
  | { kind: "attack"; target: number }
  | { kind: "defend" }
  | { kind: "spell" | "ability"; id: number; target: number }
  | { kind: "item"; slot: number; target: number }
);
