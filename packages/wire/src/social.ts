/** Public Hero information is always chosen by the game server. */
export type Player = { id: string; name: string };
export type AskKind = "invite" | "visit";
export type Target = { id: string } | { name: string };
export type SocialAction =
  | { type: "online" }
  | { type: "chat"; text: string; to: Target }
  | { type: "chat"; text: string; room: string }
  | { type: "ask"; kind: AskKind; to: Target }
  | { type: "answer"; id: string; accept: boolean }
  | { type: "leave" };
export type SocialEvent =
  | {
      type: "roster";
      room: string;
      you: string;
      nearby: Player[];
      visit: (Player & { connected: boolean })[];
    }
  | { type: "line"; scope: "map" | "visit" | "whisper"; from: Player; to?: Player; text: string }
  | { type: "notice"; text: string }
  | { type: "ask"; kind: AskKind; from: Player; id: string }
  | { type: "dismiss"; id: string };
