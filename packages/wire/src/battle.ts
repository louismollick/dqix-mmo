import type { BattleFact } from "./battle-events.ts";
import type { Member, MenuAction } from "./menu.ts";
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

export type GroupTactic = { tactic: NonNullable<Member["tactic"]> };

export type BattleRequest = { id: string } & (
  | ({ type: "submitTurn" } & Turn)
  | { type: "flee"; revision: string }
  | { type: "battleMenu"; revision: string; page: "misc" | "examine" }
  | ({ type: "battleMenu"; revision: string; page: "misc" } & GroupTactic)
);
export type BattleMove = {
  id: number;
  scope: "group" | "enemy" | "ally" | "ownParty" | "otherAlly" | "allEnemies" | "self" | "allAllies" | "none";
  targets?: number[];
  mp?: number;
  gold?: number;
  disabled?: "equipment" | "mp" | "gold" | "target" | "charge";
};
export type BattleChange = Extract<MenuAction, { kind: "setLineup" | "setTactics" | "equip" | "unequip" }>;
export type BattleSetup = Pick<Member, "row" | "tactic"> & {
  weapon: number | null;
  weapons: number[];
};
type BattleMember = Pick<MemberVitals, "id" | "name" | "level" | "mp"> & {
  colour: number;
  setup?: BattleSetup;
  control: "manual" | "remote" | "absent" | "ai" | "forced" | "incapacitated";
  attack: BattleMove | undefined;
  defend: BattleMove | undefined;
  coup: BattleMove | undefined;
  spells: BattleMove[];
  abilities: BattleMove[];
  items: (BattleMove & { slot: number })[];
  spell: number;
  ability: number;
};
type Enemy = {
  id: number;
  slot: number;
  group: number;
  name: string;
  x: number;
  y: number;
};
export type BattlePrompt = {
  revision: string;
  language: number;
  partyRow: number;
  commands: ("fight" | "misc" | "examine" | "flee")[];
  coOp: BattleMove[];
  members: BattleMember[];
  enemies: Enemy[];
  order: number[];
};
export type BattleUpdate = {
  type: "battlePrompt";
  prompt: BattlePrompt | null;
  /** Delivered with the committed picture. Null leaves the encounter. */
  facts?: BattleFact[] | null;
};
