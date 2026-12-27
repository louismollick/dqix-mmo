import type { MemberVitals } from "./vitals.ts";

// A command names a member and an action, never a cursor position. Held
// items can be identical. Their slot includes the gap before equipped gear.
export type Command = { member: number; target?: number } & (
  | { kind: "attack" | "defend" | "coup" }
  | { kind: "spell" | "ability"; id: number }
  | { kind: "item"; slot: number; id: number }
);
export type Turn = {
  revision: string;
  commands: readonly Command[];
  /** A solo party of four charged members can agree in advance. Id zero
   * keeps the individual coups. A Visit waits for actual partner votes. */
  coOp?: { id: number; target?: number };
};

export type BattleRequest = { id: string } & (
  | ({ type: "submitTurn" } & Turn)
  | { type: "flee"; revision: string }
  | { type: "battleMenu"; revision: string; page: "misc" | "examine" }
);
export type BattleMove = {
  id: number;
  scope: "group" | "enemy" | "ally" | "ownParty" | "otherAlly" | "allEnemies" | "self" | "allAllies" | "none";
  targets?: number[];
  mp?: number;
  gold?: number;
  disabled?: "equipment" | "mp" | "gold" | "target" | "charge";
};
export type BattleMember = MemberVitals & {
  colour: number;
  control: "manual" | "remote" | "absent" | "ai" | "forced" | "incapacitated";
  status: number;
  tactic: number;
  attack: BattleMove | undefined;
  defend: BattleMove | undefined;
  coup: BattleMove | undefined;
  spells: BattleMove[];
  abilities: BattleMove[];
  items: (BattleMove & { slot: number; equipment?: string })[];
  spell: number;
  ability: number;
};
export type Enemy = {
  id: number;
  slot: number;
  group: number;
  monster: number;
  name: string;
  plural: string;
  x: number;
  y: number;
};
export type BattlePrompt = {
  revision: string;
  language: number;
  owner: number;
  round: number;
  surprise: number;
  partyRow: number;
  commands: ("fight" | "misc" | "examine" | "flee")[];
  misc: { tactics: boolean; equipment: "hero" | "party"; lineUp: number; callToArms: boolean };
  coOp: BattleMove[];
  canEscape: boolean;
  members: BattleMember[];
  enemies: Enemy[];
  order: number[];
};
export type BattleUpdate = { type: "battlePrompt"; prompt: BattlePrompt | null };
