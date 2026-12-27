/** The current party in menu order. Object IDs stay with members when they swap rows. */
export type PartyVitals = {
  members: MemberVitals[];
  battle: boolean;
  /** Row choosing a battle command, or -1. */
  active: number;
  /** Remote Heroes still choosing after our command, by object ID. */
  waiting?: { mask: number; language: number };
};

export type MemberVitals = {
  id: number;
  hero: boolean;
  name: string;
  vocation: number;
  level: number;
  hp: number;
  hpMax: number;
  mp: number;
  mpMax: number;
};
