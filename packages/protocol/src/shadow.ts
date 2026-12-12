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
 *      (SHADOW_TICKET_HEADER).
 *   2. The page opens a WebSocket to `${url}/session?ticket=...`, sends
 *      ShadowStart (text), then the journal as it plays (binary messages).
 *      If the connection drops (a phone's tab suspended, the network gone
 *      for a moment), the server's copy waits RESUME_MS for the page: it
 *      opens the same address again, sends ShadowResume, then the journal
 *      again from the first piece the server's copy hadn't said it has.
 *   3. The shadow host fetches the save from the server, runs the game, and
 *      stores each save it writes (PUT /api/shadow/save?ticket=..., with
 *      SHADOW_SECRET_HEADER). If the fingerprints ever differ it tells the
 *      server (POST /api/shadow/caught?ticket=...&frame=F) and the page.
 *
 * A Visit (ADR 0004: every console on every PC, only buttons travel): the
 * Visit room itself opens a WebSocket to `${url}/visit` with
 * SHADOW_SECRET_HEADER and sends ShadowVisitStart (each player's save as the
 * server has it, and a ticket for each), then every console's buttons as it
 * relays them (ShadowVisitIn). The shadow host runs every console in one
 * process (engine/runtime/session.c, DQIX_SESSION=shadow:N), sends back
 * every console's fingerprints (the room compares each PC's with them) and
 * stores each player's save once their console is home at the Visit's end,
 * with that player's ticket, as a solo session's.
 */
import { z } from "zod";
import { GameLanguage, Spot, VISIT_LIMITS } from "./visit";

export const SHADOW_URL_HEADER = "X-Shadow-Url";
export const SHADOW_TICKET_HEADER = "X-Shadow-Ticket";
/** The secret the shadow host and the server share (wrangler secret SHADOW_SECRET). */
export const SHADOW_SECRET_HEADER = "X-Shadow-Secret";
/** The shadow host's calls to the server: `${SHADOW_PATH}/save` (GET, PUT) and `${SHADOW_PATH}/caught` (POST). */
export const SHADOW_PATH = "/api/shadow";
/** What the game counts as in view on a widescreen: a Visit's side (16:9), the same for both copies. */
export const SHADOW_WIDE_CULL = 43;
/**
 * How long a game may wait on its title screen before its Hero plays (s):
 * the page boots the game first and puts the Hero's save in once one is
 * picked, so the clock both copies run on (ShadowStart's) started that long
 * ago at most, and the server's copy replays all those frames before it
 * checks the Hero's. Past it the page starts the game again with the Hero.
 */
export const TITLE_WAIT_S = 15 * 60;
/**
 * How much further ahead of real time a new Hero's first session may run
 * (s): the page skips its opening's scenes unpaced (ui/GameView.tsx Skip).
 * Only a session from the empty card gets it, so it's spent at most once per
 * Hero before their first save, never on later play.
 */
export const OPENING_SKIP_S = 10 * 60;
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
  /** A Visit's (its room's, for the server's copy of the Visit): a lease a Visit started with takes only these. */
  visit?: true;
  /**
   * The shadow slot it's for (SHADOW_SLOT, shadowUrl): a shadow running in a
   * slot takes only its own, so one lease can't run in two slots at once.
   */
  slot?: string | undefined;
}

/**
 * The shadow host's address for this server's pages and Visit rooms: its slot's
 * when the server has one (the operator runs several shadow versions side by
 * side, each behind /<slot>), else SHADOW_URL itself (dev, e2e).
 */
export const shadowUrl = (url: string, slot: string | undefined): string =>
  slot ? `${url.replace(/\/$/, "")}/${slot}` : url;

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
  visit: z.literal(true).optional(),
  slot: z.string().optional(),
});

/**
 * Whether a shadow running in `slot` (its SLOT, "" for none) takes this
 * ticket: a slot takes only tickets for itself (one lease can't run in two
 * slots at once); a shadow without one, any.
 */
export const ticketForSlot = (t: Ticket | null, slot: string): t is Ticket =>
  !!t && (!slot || t.slot === slot);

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
    if (!t.success || t.data.exp <= now) return null;
    const { visit, ...rest } = t.data;
    return { ...rest, ...(visit && { visit }) };
  } catch {
    return null;
  }
}

/**
 * The page's first message: what the game started with that the journal
 * doesn't carry. The clock as the game's when it booted (DQIX_RTC: local time
 * as if it were UTC, in seconds; DQIX_UTC_OFFSET), up to TITLE_WAIT_S ago,
 * DQVC's week then (dqvc.ts: both copies have the built-in Wi-Fi on,
 * serving it), and the game's language.
 */
export const ShadowStart = z.object({
  t: z.literal("start"),
  /** The engine the page's game runs (apps/shadow/src/engine-version.ts): another one isn't checked. */
  engine: z.string().max(64),
  rtc: z.number().int(),
  utcOffset: z.number().int(),
  dqvcWeek: z.number().int().min(0),
  /** The game's language (DQIX_LANGUAGE), as the page's game booted. */
  language: GameLanguage.default(1),
});
export type ShadowStart = z.infer<typeof ShadowStart>;

/**
 * The page's first message on a new socket to a session whose socket dropped:
 * the journal it sends next starts at its piece `from` (each binary message
 * is a piece, counted from the session's first). The shadow host skips the
 * pieces it has, or closes with SHADOW_GONE if it can't go on.
 */
export const ShadowResume = z.object({ t: z.literal("resume"), from: z.number().int().min(0) });
/** The page's first message on a socket: a session's start, or its resume. */
export const ShadowHello = z.discriminatedUnion("t", [ShadowStart, ShadowResume]);
export type ShadowHello = z.infer<typeof ShadowHello>;
/** How long the server's copy waits for a page whose socket dropped to come back (ms); then it ends the session. */
export const RESUME_MS = 10 * 60 * 1000;
/** The shadow host's close code for a ShadowResume it can't take: the session ended (or never was). */
export const SHADOW_GONE = 4404;

/** The shadow host's messages to the page (net/shadow.ts parses them). */
export const ShadowMessage = z.discriminatedUnion("t", [
  /**
   * Checked up to this frame (the game's own count), with this many saves
   * not stored yet; `got`: the journal's pieces it has (the page keeps the
   * ones after them, to send again after a dropped connection).
   */
  z.object({ t: z.literal("progress"), frame: z.number(), pending: z.number(), got: z.number() }),
  /** The game's memory stopped matching at this frame: nothing after the last stored save counts. */
  z.object({ t: z.literal("caught"), frame: z.number() }),
  /** The session can't be checked (no shadow free, a bad start...): its saves aren't stored. */
  z.object({ t: z.literal("error"), message: z.string() }),
  /** The page runs another version of the game than the server's copy: a newer site is out (reload). */
  z.object({ t: z.literal("outdated") }),
]);
export type ShadowMessage = z.infer<typeof ShadowMessage>;

/** The path of a Visit's WebSocket on the shadow host (the Visit room's, with SHADOW_SECRET_HEADER). */
export const SHADOW_VISIT_PATH = "/visit";

const Frame = z
  .number()
  .int()
  .min(0)
  .max(2 ** 40);

/**
 * The Visit room's start for the server's copy of a Visit: what each PC's
 * start has (visit.ts), each console's save as the server has it (base64:
 * what every PC boots, protocol visit-save.ts), its player's ticket, and the
 * engine each PC's page runs.
 */
export const ShadowVisitStart = z.object({
  t: z.literal("start"),
  delay: z.number().int().min(1).max(30),
  rtc: z.number().int(),
  utcOffset: z.number().int(),
  wideSide: z.number().int().min(0).max(128),
  /** The week every console's DQVC stocks (DQIX_DQVC_WEEK, protocol dqvc.ts): the room's. */
  dqvcWeek: z.number().int(),
  meet: Spot.optional(),
  players: z
    .array(
      z.object({
        ticket: z.string().min(1).max(2000),
        save: z.string().min(1).max(VISIT_LIMITS.saveBase64).base64(),
        engine: z.string().max(64),
        /** The language this console runs in (its player's, as on every PC). */
        language: GameLanguage.default(1),
      }),
    )
    .min(2)
    .max(VISIT_LIMITS.players),
});
export type ShadowVisitStart = z.infer<typeof ShadowVisitStart>;

/** The Visit room to the shadow host, after the start. */
export const ShadowVisitIn = z.discriminatedUnion("t", [
  /** Console k's words for frames f, f+1, ... as its PC put them in its ring (a gone player's: as the PCs still there did). */
  z.object({
    t: z.literal("in"),
    k: z
      .number()
      .int()
      .min(0)
      .max(VISIT_LIMITS.players - 1),
    f: Frame,
    v: z.array(z.number().int().min(0).max(0xfffffffe)).min(1).max(VISIT_LIMITS.inputBatch),
  }),
  /** The Visit is over: run what came, store what gets home, then close. */
  z.object({ t: z.literal("end") }),
]);
export type ShadowVisitIn = z.infer<typeof ShadowVisitIn>;

/** The shadow host to the Visit room (visit-room.ts parses them). */
export const ShadowVisitOut = z.discriminatedUnion("t", [
  /** Every console's fingerprint at frame f, in console order, as the server's copy computed them. */
  z.object({ t: z.literal("fp"), f: z.number(), h: z.array(z.string()) }),
  /** Console k is home: its save is being stored (its page sends nothing more meanwhile). */
  z.object({ t: z.literal("home"), k: z.number() }),
  /** Console k's player's save is stored (they are home), or why it couldn't be. */
  z.object({ t: z.literal("saved"), k: z.number(), error: z.string().optional() }),
  /** The server's copy can't run this Visit (busy, another engine...), or stopped. */
  z.object({ t: z.literal("error"), message: z.string() }),
]);
export type ShadowVisitOut = z.infer<typeof ShadowVisitOut>;
