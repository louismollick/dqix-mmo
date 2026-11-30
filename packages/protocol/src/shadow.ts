/**
 * The shadow (docs/adr/0006-server-shadow.md): while a Hero is played solo,
 * the server's own copy of the game (apps/shadow, on the operator's machine)
 * runs the same session from the same save with the player's journal
 * (engine/runtime/journal.c), and the Hero's saves are the ones that copy
 * writes. A game whose memory stops matching (a cheat) is caught: its saves
 * stop there, and the Hero goes back to its last checked save.
 *
 *   1. POST /api/heroes/:id/open answers, besides the save and the lease,
 *      the shadow's address (SHADOW_URL_HEADER) and a ticket for this lease
 *      (SHADOW_TICKET_HEADER), when the server has a shadow.
 *   2. The page opens a WebSocket to `${url}/session?ticket=...`, sends
 *      ShadowStart (text), then the journal as it plays (binary messages).
 *   3. The shadow host fetches the save from the server, runs the game, and
 *      stores each save it writes (PUT /api/shadow/save?ticket=..., with
 *      SHADOW_SECRET_HEADER). If the fingerprints ever differ it tells the
 *      server (POST /api/shadow/caught?ticket=...&frame=F) and the page.
 */
import { z } from "zod";

export const SHADOW_URL_HEADER = "X-Shadow-Url";
export const SHADOW_TICKET_HEADER = "X-Shadow-Ticket";
/** The secret the shadow host and the server share (wrangler secret SHADOW_SECRET). */
export const SHADOW_SECRET_HEADER = "X-Shadow-Secret";
/** The shadow host's calls to the server: `${SHADOW_PATH}/save` (GET, PUT) and `${SHADOW_PATH}/caught` (POST). */
export const SHADOW_PATH = "/api/shadow";
/** What the game counts as in view on a widescreen: a Visit's side (16:9), the same for both copies. */
export const SHADOW_WIDE_CULL = 43;
/** How long a ticket lets the shadow host fetch and store a session's saves (ms): longer than any session. */
export const TICKET_MS = 7 * 24 * 60 * 60 * 1000;

/** Whose session a ticket is for. */
export interface Ticket {
  /** The account (its PlayerId, the Account Durable Object's name). */
  player: string;
  hero: string;
  lease: string;
  /** Unix ms after which it's no good. */
  exp: number;
}

const b64url = (b: Uint8Array) =>
  btoa(String.fromCharCode(...b))
    .replace(/\+/g, "-")
    .replace(/\//g, "_")
    .replace(/=+$/, "");
const unb64url = (s: string) =>
  Uint8Array.from(atob(s.replace(/-/g, "+").replace(/_/g, "/")), (c) => c.charCodeAt(0));
const hmacKey = (secret: string) =>
  crypto.subtle.importKey("raw", new TextEncoder().encode(secret), { name: "HMAC", hash: "SHA-256" }, false, [
    "sign",
    "verify",
  ]);

/** A ticket for `t`, signed with the shared secret: `payload.signature`. */
export async function signTicket(secret: string, t: Ticket): Promise<string> {
  const payload = b64url(new TextEncoder().encode(JSON.stringify(t)));
  const sig = await crypto.subtle.sign("HMAC", await hmacKey(secret), new TextEncoder().encode(payload));
  return `${payload}.${b64url(new Uint8Array(sig))}`;
}

const TicketSchema = z.object({
  player: z.string().min(1),
  hero: z.string().min(1),
  lease: z.string().min(1),
  exp: z.number(),
});

/** The ticket's session, if it was signed with this secret and hasn't expired. */
export async function verifyTicket(secret: string, ticket: string, now = Date.now()): Promise<Ticket | null> {
  const [payload, sig, extra] = ticket.split(".");
  if (!payload || !sig || extra !== undefined) return null;
  try {
    const ok = await crypto.subtle.verify(
      "HMAC",
      await hmacKey(secret),
      unb64url(sig),
      new TextEncoder().encode(payload),
    );
    if (!ok) return null;
    const t = TicketSchema.safeParse(JSON.parse(new TextDecoder().decode(unb64url(payload))));
    return t.success && t.data.exp > now ? t.data : null;
  } catch {
    return null;
  }
}

/**
 * The page's first message: what the game started with that the journal
 * doesn't carry. The clock as the game's (DQIX_RTC: local time as if it were
 * UTC, in seconds; DQIX_UTC_OFFSET), DQVC's week (dqvc.ts: both copies have
 * the built-in Wi-Fi on, serving it), and whether the page started the title
 * from the church's save instead of the quick save (save.ts withoutQuickSave).
 */
export const ShadowStart = z.object({
  t: z.literal("start"),
  /** The engine the page's game runs (apps/shadow/src/engine-version.ts): another one isn't checked. */
  engine: z.string().max(64),
  rtc: z.number().int(),
  utcOffset: z.number().int(),
  dqvcWeek: z.number().int().min(0),
  church: z.boolean(),
});
export type ShadowStart = z.infer<typeof ShadowStart>;

/** The shadow host's messages to the page. */
export type ShadowMessage =
  /** Checked up to this frame (the game's own count), with this many saves not stored yet. */
  | { t: "progress"; frame: number; pending: number }
  /** The game's memory stopped matching at this frame: nothing after the last stored save counts. */
  | { t: "caught"; frame: number }
  /** The session can't be checked (no shadow free, a bad start...): its saves aren't stored. */
  | { t: "error"; message: string };
