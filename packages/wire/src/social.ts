import type { Collection, HeroCollection, TitleId } from "./collection.ts";

/** Public Hero information is always chosen by the game server. */
export type Player = { id: string; name: string };
export type AskKind = "invite" | "visit";
export type Target = { id: string } | { name: string };
export const audiences = ["everyone", "friends", "nobody"] as const;
export type Audience = (typeof audiences)[number];
export const reasons = ["Harassment", "Spam", "Personal information", "Other"] as const;
export type Friend = Player & { state: "incoming" | "pending" | "friend"; online: boolean };
export type Protection = Player & { mode: "mute" | "block" };

export type SettingsAction =
  | { type: "privacy"; audience: Audience }
  | { type: "request"; id: string }
  | { type: "request"; code: string }
  | { type: "rotate" }
  | { type: "friend"; id: string; action: "accept" | "decline" | "cancel" | "remove" }
  | { type: "protect"; id: string; mode: Protection["mode"] | "allow" }
  | { type: "report"; id: string; reason: (typeof reasons)[number] };

export type ExitVisit = { type: "leave"; id: string; revision: string };
export type SocialAction =
  | ExitVisit
  | SettingsAction
  | { type: "online" }
  | { type: "inspect"; id: string }
  | { type: "chat"; text: string; to: Target }
  | { type: "chat"; text: string; room: string }
  | { type: "ask"; kind: AskKind; to: Target }
  | { type: "answer"; id: string; accept: boolean }
  | { type: "continue"; turn: string }
  | { type: "leave" };

/** Map names come from the recipient's ROM. No location, other holders or account IDs. */
export type TreasureAnnouncement = {
  type: "treasure";
  name: string;
  achievement: "discovery" | "clear" | "both";
  map: { kind: "regular"; seed: number; quality: number } | { kind: "legacy"; boss: number; level: number };
};

// An individual map's identifiers can be looked up in the public Registry.
export type CardCollection = Omit<Collection, "maps"> & {
  maps: Collection["maps"] | { held: number; cleared: number };
};

export type SocialEvent =
  | TreasureAnnouncement
  | { type: "card"; id: string; hero: HeroCollection["hero"]; collection: CardCollection | null }
  | {
      type: "roster";
      room: string;
      you: string;
      nearby: (Player & { level: number; title: TitleId | null })[];
      host: string | null;
      visitRevision?: string;
      continueTurn: string | null;
      audience: Audience;
      code: string;
      friends: Friend[];
      protections: Protection[];
      visit: (Player & { connected: boolean })[];
    }
  | { type: "line"; scope: "map" | "visit" | "whisper"; from: Player; to?: Player; text: string }
  | { type: "notice"; text: string; inspection?: string }
  | { type: "ask"; kind: AskKind; from: Player; id: string }
  | { type: "dismiss"; id: string };
