import type { MenuRequest } from "./menu.ts";
import type { SocialAction, SocialEvent } from "./social.ts";

export type RoomRequest =
  | (MenuRequest & { action: Extract<MenuRequest["action"], { kind: "buy" }> })
  | { type: "dismissGuest"; id: string; revision: string; number: number }
  | { type: "walk"; id: string; revision: string; direction: number; steps: number };

export type Inventory = { gold: number; bag: [number, number][]; held: number[][] };
export type FieldPose = { x: number; y: number; z: number; yaw: number; moving: boolean };
export type Body = { hero: string; map: number; x: number } & Partial<FieldPose>;
export type RoomView = {
  revision: string;
  cursor: number;
  you: string;
  seats: Body[];
  inventory: Inventory;
  guests?: number[];
};

type Refusal = "choice" | "member" | "gold" | "full";
export type Receipt = {
  type: "receipt";
  id: string;
  revision: string;
  cursor: number;
  reason?: Refusal | "stale";
};
export type Update = { type: "event"; revision: string; cursor: number; hero: string } & (
  | { kind: "walking" | "private" | "refused" }
  | { kind: "dismissed"; number: number }
  | { kind: "refusedGuest" }
  | ({ kind: "moved"; x: number; map?: number } & Partial<FieldPose>)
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
  | Extract<SocialEvent, { type: "line" | "notice" | "ask" | "dismiss" | "roster" }>;

// Social messages belong to the connection. Only RoomRequests are retried.
export type RoomSocial = Exclude<SocialAction, { type: "inspect" | "continue" }>;
export type RoomInput = RoomRequest | RoomSocial;
