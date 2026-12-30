import type { Look } from "./appearance.ts";
import type { BattleMove, BattleRequest } from "./battle.ts";
import type { MenuRefusal, MenuRequest } from "./menu.ts";
import type { SocialAction } from "./social.ts";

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
export type Character = Appearance & {
  /** Small ROM font glyph indices, in keyboard order. */
  name: number[];
};
export type CreateHero = Character & {
  type: "createHero";
  id: string;
  revision: string;
};
export type DialogueAction = { id: string; revision: string } & (
  | { type: "advance" }
  | { type: "choose"; option: string }
);
export type PickRow = { type: "pick"; id: string; revision: string; row: number };
export type MenuAnswer = DialogueAction | PickRow;
export type ActionReply = {
  examination?: string[];
  type: "actionReply";
  id: string;
  reason?: "invalid" | "stale" | "name" | "failed" | MenuRefusal | NonNullable<BattleMove["disabled"]>;
};

export type CreationScreen = {
  type: "creation";
  /** Back returns to this party counter instead of the adventure log. */
  counter?: string;
  revision: string;
  language: number;
  outfit: Pick<Look, "arms" | "colour" | "worn">;
  defaults: { initial: Appearance; bodies: Pick<Look, "width" | "height">[] }[];
};
