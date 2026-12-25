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

export type SocialAction =
  | SettingsAction
  | { type: "online" }
  | { type: "chat"; text: string; to: Target }
  | { type: "chat"; text: string; room: string }
  | { type: "ask"; kind: AskKind; to: Target }
  | { type: "answer"; id: string; accept: boolean }
  | { type: "continue"; turn: string }
  | { type: "leave" };
export type SocialEvent =
  | {
      type: "roster";
      room: string;
      you: string;
      nearby: Player[];
      host: string | null;
      continueTurn: string | null;
      audience: Audience;
      code: string;
      friends: Friend[];
      protections: Protection[];
      visit: (Player & { connected: boolean })[];
    }
  | { type: "line"; scope: "map" | "visit" | "whisper"; from: Player; to?: Player; text: string }
  | { type: "notice"; text: string }
  | { type: "ask"; kind: AskKind; from: Player; id: string }
  | { type: "dismiss"; id: string };
