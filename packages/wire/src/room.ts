import type { BattleRequest, GroupTactic } from "./battle.ts";
import type { MenuAction, MenuRefusal, MenuRequest, PageAction } from "./menu.ts";
import type { Character, Opening } from "./messages.ts";
import type { ExitVisit, SocialAction, SocialEvent } from "./social.ts";

export type RewardAction =
  | Extract<PartyChoice, { kind: "allocate" }>
  | { kind: "pass"; member: number }
  | { kind: "defer" };
export type FightRequest = { prompt: number } & (
  | Extract<BattleRequest, { type: "flee" | "submitTurn" }>
  | {
      type: "configure";
      revision: string;
      id: string;
      action: Extract<MenuAction, { kind: "setLineup" | "setTactics" }>;
    }
  | ({ type: "groupTactic"; revision: string; id: string } & GroupTactic)
  | { type: "examine"; revision: string; id: string }
  | { type: "changeWeapon"; revision: string; id: string; member: number; item: number }
  | { type: "reward"; revision: string; id: string; action: RewardAction }
  | { type: "recap"; revision: string; id: string; offer?: boolean }
);
export type FightView = {
  prompt: number;
  phase: "command" | "joint" | "recap" | "rewards";
  skillMember?: number;
  options?: number[];
  round: number;
  waiting: boolean;
  members: number[];
  enemies: number[];
  split: boolean;
  canOffer?: boolean;
  outcome?: "victory" | "escaped" | "defeat";
  actions: { action: number; actors: number[]; targets: { id: number; amounts: number[] }[] }[];
};
export type PartyChoice =
  | { kind: "order"; ids: number[] }
  | { kind: "standBy"; member: number }
  | { kind: "call"; standby: number }
  | { kind: "dismiss"; standby: number }
  | Extract<PageAction, { kind: "allocate" }>
  | { kind: "zoom"; id: number | null };
export type FieldAction =
  | PartyChoice
  | { kind: "recruit"; job: number; candidate: Character }
  | { kind: "skip"; stage: Opening }
  | { kind: "gesture"; slot: number | null }
  | { kind: "give"; owner: number | "bag"; slot: number }
  | { kind: "station"; stop: number }
  | { kind: "recipe"; recipe: number; count: number }
  | { kind: "manual"; ingredients: { item: number; count: number }[] }
  | { kind: "confirmMix" | "cancelMix" }
  | { kind: "change"; member: number; job: number }
  | { kind: "revocate"; member: number }
  | { kind: "reply"; choice: "continue" | "yes" | "no" | "accept" | "decline" }
  | { kind: "close" | "stop" | "save" }
  | { kind: "deposit" | "withdraw"; amount: number }
  | { kind: "stay"; until: "day" | "night" }
  | { kind: "prayer"; treatment: "resurrect" | "purify" | "uncurse"; member: number }
  | { kind: "followMap" | "replaceMap" | "chest"; index: number }
  | { kind: "enterMap" | "up" | "examine" };
export type RoomRequest =
  | ({ choice?: number } & (
      | { type: "field"; revision: string; id: string; action: FieldAction }
      | MenuRequest
      | { type: "dismissGuest"; id: string; revision: string; number: number }
    ))
  | FightRequest
  | { type: "walk"; id: string; revision: string; direction: number; steps: number };

export type Inventory = { gold: number; bag: [number, number][]; held: number[][] };
export type FieldPose = { x: number; y: number; z: number; yaw: number; moving: boolean };
export type Body = { hero: string; map: number; x: number } & Partial<FieldPose>;
export type FieldView = {
  time: number;
  monsters: { slot: number; monster: number; x: number; y: number; z: number; yaw: number; alpha: number }[];
};
export type RoomView = {
  controlled?: boolean;
  skip?: Opening;
  choice?: number;
  revision: string;
  cursor: number;
  you: string;
  seats: Body[];
  inventory: Inventory;
  guests?: number[];
  menu?: true;
  pendingMap?: boolean;
  prompt?:
    | {
        kind: "service";
        name: string;
        args: number[];
        busy: boolean;
        balance?: number;
        mix?: "confirm" | "mix" | "reveal";
      }
    | { kind: "dialogue"; npc: number; key: number; start: number; end: number; prompt: string }
    | {
        kind: "event";
        id: number;
        message?: number;
        page?: number;
        prompt?: "yesNo" | "accept" | "time" | "page";
        watching?: true;
      }
    | { kind: "board" | "shore" | "cabin" | "guestHelm" | "zoom" }
    | { kind: "flight"; choice: "land" | "carriage" | "return"; blocked?: true }
    | { kind: "item" };
  grotto?: { floor: number; boss?: number; boxes: number };
  fight?: FightView;
  field?: FieldView;
};

type Refusal = "choice" | "member" | "gold" | "full";
// These message parameters stay on the room receipt. The game browser
// receives only the resulting localised text.
export type Examination = {
  lines: { monster: number; letter: number; key: number; target?: string }[];
  solo: boolean;
  leader: string;
};
export type Receipt = {
  examination?: Examination;
  type: "receipt";
  id: string;
  revision: string;
  cursor: number;
  reason?: MenuRefusal | "stale";
};
export type Update = { type: "event"; revision: string; cursor: number; hero: string } & (
  | { kind: "walking" | "private" | "refused" | "answered" }
  | { kind: "dismissed"; number: number }
  | { kind: "refusedGuest" }
  | ({ kind: "moved"; x: number; map?: number; field?: FieldView } & Partial<FieldPose>)
  | {
      kind: "purchase";
      inventory: Inventory;
      result: (
        | { kind: "paid"; gold: number }
        | { kind: "received"; item: number; count: number; recipient: number | "bag" }
        | { kind: "refused"; reason: Refusal }
      )[];
    }
);
export type RoomMessage =
  | ({ type: "snapshot" } & RoomView)
  | { type: "ghosts"; players: Body[] }
  | Update
  | Receipt
  | Extract<SocialEvent, { type: "line" | "card" | "notice" | "ask" | "dismiss" | "roster" }>;

// Social messages belong to the connection. Only RoomRequests are retried.
export type { ExitVisit };
export type RoomSocial = Exclude<SocialAction, { type: "leave" }> | ExitVisit;
export type RoomInput = RoomRequest | RoomSocial;
