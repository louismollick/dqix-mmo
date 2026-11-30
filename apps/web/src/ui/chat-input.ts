import type { PlayerId } from "@dqix-mmo/protocol";
import type { AskKind } from "@dqix-mmo/protocol/social";

/** What a line typed into the chat box asks for. */
export type ChatSend =
  | { scope: "map"; text: string }
  | { scope: "whisper"; to: { id: PlayerId } | { name: string }; text: string }
  | { scope: "ask"; to: { name: string }; kind: AskKind };

/**
 * Reads the chat box: plain text is Map chat (on a Visit's page, Visit
 * chat), `/w Name text` a whisper, `/visit Name` asks to visit their world
 * and `/invite Name` invites them to ours (for someone whose Ghost isn't
 * here: on a Visit, say). `picked` is a player chosen from a Ghost or a
 * list (their Hero card's Whisper): a whisper to that name goes to them by
 * id, so it reaches the right one when names clash. Null for nothing to send.
 */
export function parseChat(line: string, picked: { id: PlayerId; name: string } | null): ChatSend | null {
  const s = line.trim();
  const cmd = s.match(/^\/(\w+)(?:\s+(.*))?$/s);
  if (!cmd) return s ? { scope: "map", text: s } : null;
  const [, word = "", rest = ""] = cmd;
  switch (word.toLowerCase()) {
    case "visit":
    case "invite": {
      const name = rest.trim();
      return /^\S+$/.test(name) ? { scope: "ask", to: { name }, kind: word.toLowerCase() as AskKind } : null;
    }
    case "w":
    case "whisper": {
      const w = rest.match(/^(\S+)\s+(.+)$/s);
      if (!w?.[1] || !w[2]?.trim()) return null;
      const name = w[1];
      const to = picked && picked.name.toLowerCase() === name.toLowerCase() ? { id: picked.id } : { name };
      return { scope: "whisper", to, text: w[2].trim() };
    }
    default:
      return { scope: "map", text: s }; // not a command we know: say it as is
  }
}
