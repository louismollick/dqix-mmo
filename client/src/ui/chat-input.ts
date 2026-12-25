import type { Player, SocialAction } from "@dqix/wire/social";

export const CHAT_LIMIT = 160;

/** Count just the message in Unicode code points, excluding the command and recipient. */
export function chatLength(text: string) {
  return Array.from(text).length;
}

type Send = Extract<SocialAction, { type: "chat" | "ask" | "request" }>;

/** Map and Visit share a channel. A picked Hero's id disambiguates names, including names with spaces. */
export function parseChat(line: string, picked: Player | null, whisper = false, room?: string): Send | null {
  const text = line.trim();
  if (!text) return null;
  const command = text.match(/^\/(\w+)(?:\s+(.*))?$/s);
  const word = command?.[1]?.toLowerCase();
  const rest = command?.[2]?.trim() ?? "";
  if (word === "friend") return rest && rest.length <= 11 ? { type: "request", code: rest } : null;
  if (word === "visit" || word === "invite") {
    return rest ? { type: "ask", kind: word, to: { name: rest } } : null;
  }
  if (word === "w" || word === "whisper") {
    if (picked) {
      const prefix = rest.slice(0, picked.name.length);
      const body = rest.slice(prefix.length);
      if (prefix.toLowerCase() === picked.name.toLowerCase() && (!body || /^\s/.test(body))) {
        return body ? { type: "chat", to: { id: picked.id }, text: body.trim() } : null;
      }
    }
    const parts = rest.match(/^(\S+)\s+(.+)$/s);
    return parts?.[1] && parts[2] ? { type: "chat", to: { name: parts[1] }, text: parts[2] } : null;
  }
  if (whisper) return picked ? { type: "chat", to: { id: picked.id }, text } : null;
  return room ? { type: "chat", room, text } : null;
}
