import type { SoundMessage } from "@dqix/sound/messages";
import type { BattleMove, BattleRequest } from "./battle.ts";
import type { MenuLook, MenuRefusal, MenuRequest, MenuState } from "./menu.ts";
import type { SocialAction } from "./social.ts";
import type { Binding } from "./textures.ts";

/** The tab must load the server's current entry script before reconnecting. */
export const STALE_CLIENT = 4004;

/** While a control is held, the page renews it with a heartbeat between input changes. */
export const HOLD_MS = 200;

export type Opening = "before" | "after" | "offering" | "descent";

/** The server answers with binary pictures and, after "online", social events as JSON. */
export type ClientMessage =
  | SocialAction
  | CreateHero
  | MenuAnswer
  | MenuLook
  | MenuRequest
  | BattleRequest
  | { type: "menus" }
  | { type: "skip"; stage: Opening }
  /** Numbered from 1. The stick adds a finer walking angle to its cursor buttons, in 128ths of a turn from down towards right. */
  | { type: "input"; number: number; buttons: number; angle?: number; touch?: { x: number; y: number } }
  /** The client can be heard again: it needs to know everything that sounds now. */
  | { type: "listen" }
  | { type: "heartbeat"; held?: true };

/** The same stick works as the eight-way cursor outside the field. */
export function stickButtons(angle: number) {
  return [128, 144, 16, 80, 64, 96, 32, 160][Math.round(angle / 16) % 8] ?? 0;
}

/** How long a frame of the game takes, in milliseconds: the DS's 560,190 cycles at 33.513982 MHz. */
export const FRAME_MS = 560190 / 33513.982;

export const choices = { gender: 2, body: 5, hair: 10, hairColour: 10, face: 10, skin: 8, eyes: 8 } as const;
export type Appearance = Record<keyof typeof choices, number>;
export type CreateHero = Appearance & {
  type: "createHero";
  id: string;
  revision: string;
  /** Small ROM font glyph indices, in keyboard order. */
  name: number[];
};
export type DialogueAction = { id: string; revision: string } & (
  | { type: "advance" }
  | { type: "choose"; option: string }
);
export type PickRow = { type: "pick"; id: string; revision: string; row: number };
export type MenuAnswer = DialogueAction | PickRow;
export type ActionReply = {
  type: "actionReply";
  id: string;
  reason?: "invalid" | "stale" | "name" | "failed" | MenuRefusal | NonNullable<BattleMove["disabled"]>;
  state?: MenuState | null;
};

export type CreationKey = {
  x: number;
  y: number;
  width: number;
  layout: number;
  action: number;
  glyph: number;
  upper: number;
};

export type CreationScreen = {
  type: "creation";
  revision: string;
  keys: CreationKey[];
  /** Logical D-pad columns. Gaps point to the left (-1) or right (-2). */
  keyboards: { layout: number; rows: number[][] }[];
  namesMember: number;
  limit: number;
  cursor: SoundMessage[];
  confirm: SoundMessage[];
  music: SoundMessage[];
  pages: {
    initial: Appearance;
    steps: {
      grid: { x: number; y: number; width: number; height: number; cols: number; dx: number; dy: number };
      pictures: string[];
    }[];
    hair: { image: Binding; palette: Binding }[][];
  }[];
};
