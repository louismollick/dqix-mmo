/**
 * Messages between the game client and a Visit room on the server.
 *
 * A Visit runs every player's DS console on every player's PC, in lockstep
 * (engine/runtime/session.c, air.c). The room is the wire between the PCs:
 *
 *   1. Everyone joins with their Hero's save. A Visit admits only the
 *      players the Social room let in (an ask to visit or an invite, answered
 *      yes), and the one whose world it is hosts
 *      (apps/server/src/social-room.ts); without accounts, a room nobody
 *      opened takes anyone, and the Host says so itself (dev). Everyone sees
 *      who's there and each player's round trip to the room; they can chat.
 *   2. The Host presses Start: it fixes the input delay, the clock (RTC base and
 *      UTC offset) and the wide side (what every console counts as in view).
 *      The room sends everyone the same start: each console's save, in
 *      console order (the Host is console 0).
 *   3. Each PC sends its own console's buttons per frame, batched; the room
 *      passes them to the others, in order, and ends the Visit when a PC
 *      stops sending. Each PC also sends every console's memory fingerprint
 *      every so often; the room compares them and ends the Visit if two PCs
 *      disagree.
 *   4. Ending: End Visit asks everyone back to the Quester's Rest
 *      ("leaving"; `next`: to go on at once to that Visit, the one the
 *      Social room opened with one more player, the Host's restart);
 *      every PC sees each console's bot get there, then the lowest console
 *      still there ends it through its buttons (runner.ts).
 *   5. A PC that closes or stalls once every PC is past its loading screen
 *      ("ready") doesn't end the Visit: the room tells the others it is gone
 *      at its last frame, they play its console home on their own, and each
 *      sends the save it made there ("save", the same bytes on every PC); the
 *      room stores the first for that player's Hero (the Hero and lease it
 *      joined with), unless they opened it elsewhere.
 *
 * With a shadow on the server (docs/adr/0006-server-shadow.md) the room
 * starts each console from its Hero's save as the server has it, and the
 * server's own copy of the Visit runs every console from the buttons the
 * room relays (a gone console's: as the PCs still there fill them, "fill").
 * It stores each player's save once they are home ("saved" tells their
 * page), and the room compares every PC's fingerprints with its own: a PC
 * whose own console differs is caught (its Hero's lease is void, nothing
 * from the Visit is kept for it) and is gone from the Visit. Pages then store
 * no saves, and "save" isn't used.
 *
 * Like the Map room messages (index.ts) these are JSON with a `t` tag, and
 * both sides parse what they receive with these schemas.
 */
import { z } from "zod";
import { LIMITS } from "./index";

/** A spot on a map: the map id and the position in fx32 world units (save.ts Spot). */
export const Spot = z.object({
  map: z.number().int().min(0).max(0xffff),
  x: z.number().int(),
  y: z.number().int(),
  z: z.number().int(),
});

export const VISIT_LIMITS = {
  /** Consoles in a Visit: DQIX's own co-op takes up to 4. */
  players: 4,
  /** A DQIX save is 64 KB; base64 makes that 87,384 characters. */
  saveBase64: 87_384,
  /** Frames of buttons in one message. */
  inputBatch: 600,
  /** Messages per second per player, averaged (inputs go out about once a frame, a gone player's 10 times a second). */
  messagesPerSecond: 200,
} as const;

/**
 * The game's language, as the DS's settings say it (DQIX_LANGUAGE): 1
 * English, 2 French, 3 German, 4 Italian, 5 Spanish. The game's memory differs
 * by language, so every copy of a console (each PC's, the shadow's) runs it in
 * its player's. A page that sends none plays in English.
 */
export const GameLanguage = z.number().int().min(1).max(5);
export type GameLanguage = z.infer<typeof GameLanguage>;

/** The code friends share to meet in one Visit room. */
export const VisitCode = z
  .string()
  .regex(/^[A-Za-z0-9]{4,16}$/)
  .transform((s) => s.toUpperCase());
export type VisitCode = z.infer<typeof VisitCode>;

/** A player in the room's lobby (before the start). */
export const VisitPlayer = z.object({
  id: z.string().min(1).max(64),
  name: z.string().min(1).max(16),
  host: z.boolean(),
  /** Their round trip to the room in ms, once measured. */
  rtt: z.number().int().min(0).max(60_000).nullable(),
});
export type VisitPlayer = z.infer<typeof VisitPlayer>;

/** Frame numbers: the consoles count frames from power-on. */
const Frame = z
  .number()
  .int()
  .min(0)
  .max(2 ** 40);
/**
 * One frame of a console's buttons and stylus (session_pack in engine/runtime).
 * Not 0xffffffff: that is the air's own "switched off" (AIR_INPUT_END).
 */
const Buttons = z.number().int().min(0).max(0xfffffffe);

/**
 * The words a gone player's console gets (runner.ts fillGone, visit_bot.h):
 * GONE (its bot takes it home), GONE_STAY (a gone Host's, until every Guest
 * is back), or the end's LEAVE word.
 */
export const VISIT_WORDS = {
  leaveBit: 1 << 30,
  /** A Guest leaving alone (VISIT_LEAVE_ALONE): a player's own word, never a filled one. */
  leaveAlone: (1 << 30) | 1,
  gone: 0xbfffe000,
  goneStay: 0x3fffe000,
} as const;
/** Only those: never a player's buttons, which the PCs still here have no say in. */
const GoneWord = z
  .number()
  .int()
  .refine((w) => w === VISIT_WORDS.gone || w === VISIT_WORDS.goneStay || w === VISIT_WORDS.leaveBit);
/** A 64-bit memory fingerprint, as 16 hex digits. */
const Fingerprint = z.string().regex(/^[0-9a-f]{16}$/);

export const VisitClientMessage = z.discriminatedUnion("t", [
  /** First message after connecting. `save` is the player's own save, base64. */
  z.object({
    t: z.literal("join"),
    name: z.string().trim().min(1).max(16),
    host: z.boolean(),
    save: z.string().min(1).max(VISIT_LIMITS.saveBase64).base64(),
    /** The Hero this save is, and the lease this page opened it with (heroes.ts): where its save goes if this PC is gone. */
    hero: z.object({ id: z.uuid(), lease: z.uuid() }).optional(),
    /** The engine this page runs (apps/shadow/src/engine-version.ts): the server's copy runs only its own. */
    engine: z.string().max(64).optional(),
    /** The language this player's console runs in, on every PC. */
    language: GameLanguage.default(1),
  }),
  /** Every console's bot is done on this PC: the Visit has started (a PC gone after this is played home). */
  z.object({ t: z.literal("ready") }),
  /** This player's game is home and its save stored, or (in the lobby) they back out: their page closes now, which is no loss. */
  z.object({ t: z.literal("bye") }),
  /** The save console k keeps (a gone player's, played home by the others), base64. */
  z.object({
    t: z.literal("save"),
    k: z.number().int().min(0),
    save: z.string().min(1).max(VISIT_LIMITS.saveBase64).base64(),
  }),
  /** Visit chat, to everyone in the room. */
  z.object({ t: z.literal("say"), text: z.string().trim().min(1).max(LIMITS.chatLength) }),
  /** The player's round trip to the room, measured with "ping"/"pong". */
  z.object({ t: z.literal("rtt"), ms: z.number().int().min(0).max(60_000) }),
  /** Host only: start with everyone in the lobby now. */
  z.object({
    t: z.literal("start"),
    /** Frames between a press and the frame it acts on: covers the trip to the other PCs. */
    delay: z.number().int().min(1).max(30),
    /** The consoles' clock at power-on: local time as if it were UTC, in seconds (DQIX_RTC). */
    rtc: z
      .number()
      .int()
      .min(0)
      .max(2 ** 40),
    /** The Host's time zone, seconds east of UTC (DQIX_UTC_OFFSET). */
    utcOffset: z
      .number()
      .int()
      .min(-14 * 3600)
      .max(14 * 3600),
    /**
     * Widescreen: DS pixels each side of the view every console counts as in
     * view (DQIX_WIDE_CULL), drawn or not; 43 is 16:9, 0 the DS's own view.
     * The same on every PC, or the consoles drift apart.
     */
    wideSide: z.number().int().min(0).max(128),
    /** A restart: where the Host stood when the last Visit ended; everyone meets there (else the Host's save says). */
    meet: Spot.optional(),
  }),
  /** This PC's own console's buttons for frames f, f+1, ... */
  z.object({ t: z.literal("in"), f: Frame, v: z.array(Buttons).min(1).max(VISIT_LIMITS.inputBatch) }),
  /** A gone player's console k's words for frames f, f+1, ... as this PC filled them (runner.ts fillGone). */
  z.object({
    t: z.literal("fill"),
    k: z
      .number()
      .int()
      .min(0)
      .max(VISIT_LIMITS.players - 1),
    f: Frame,
    v: z.array(GoneWord).min(1).max(VISIT_LIMITS.inputBatch),
  }),
  /** Every console's fingerprint at frame f on this PC, in console order. */
  z.object({ t: z.literal("fp"), f: Frame, h: z.array(Fingerprint).min(1).max(VISIT_LIMITS.players) }),
  /** Ending: this player wants to end the Visit (`next`: everyone goes on to that Visit, with one more player). */
  z.object({ t: z.literal("leaving"), next: VisitCode.optional() }),
]);
export type VisitClientMessage = z.infer<typeof VisitClientMessage>;

export const VisitServerMessage = z.discriminatedUnion("t", [
  /**
   * Who's in the room; sent on every change until the start. `invited`: how
   * many players were let in (the Host included); null for a dev Visit.
   */
  z.object({
    t: z.literal("lobby"),
    you: z.string(),
    players: z.array(VisitPlayer),
    invited: z.number().int().min(0).max(VISIT_LIMITS.players).nullable(),
  }),
  /** The Visit starts. Console k runs `players[k].save` in `players[k].language`; this PC's own console is `you`. */
  z.object({
    t: z.literal("start"),
    you: z
      .number()
      .int()
      .min(0)
      .max(VISIT_LIMITS.players - 1),
    delay: z.number().int(),
    rtc: z.number().int(),
    utcOffset: z.number().int(),
    wideSide: z.number().int(),
    /** DQVC's week by the server's calendar (dqvc.ts), the same on every console. */
    dqvcWeek: z.number().int(),
    players: z
      .array(z.object({ name: z.string(), save: z.string(), language: GameLanguage.default(1) }))
      .min(1)
      .max(VISIT_LIMITS.players),
    meet: Spot.optional(),
  }),
  /** Console k's buttons for frames f, f+1, ... (from that console's PC). */
  z.object({ t: z.literal("in"), k: z.number().int().min(0), f: Frame, v: z.array(Buttons) }),
  /** Console k's player's "leaving" (another PC's). */
  z.object({ t: z.literal("leaving"), k: z.number().int().min(0), next: VisitCode.optional() }),
  /**
   * Console k's PC is gone: its buttons stop after frame f; the others play it
   * home (runner.ts). `left`: its player went home and saved first, so the
   * Visit goes on without them.
   */
  z.object({
    t: z.literal("gone"),
    k: z.number().int().min(0),
    f: z.number().int().min(-1),
    left: z.literal(true).optional(),
  }),
  /** Someone's Visit chat line. */
  z.object({ t: z.literal("chat"), name: z.string(), text: z.string(), at: z.number() }),
  /** With a shadow: the server's copy stored this player's save (they are home), or why it couldn't. */
  z.object({ t: z.literal("saved"), error: z.string().optional() }),
  /** The Visit is over for everyone (someone left, or the PCs drifted apart). */
  z.object({ t: z.literal("end"), reason: z.string() }),
  z.object({ t: z.literal("error"), message: z.string() }),
]);
export type VisitServerMessage = z.infer<typeof VisitServerMessage>;

/** Parses one raw WebSocket message from a player; null for anything malformed. */
export function parseVisitClientMessage(raw: unknown): VisitClientMessage | null {
  if (typeof raw !== "string" || raw.length > VISIT_LIMITS.saveBase64 + 200) return null;
  try {
    const r = VisitClientMessage.safeParse(JSON.parse(raw));
    return r.success ? r.data : null;
  } catch {
    return null;
  }
}

export function parseVisitServerMessage(raw: unknown): VisitServerMessage | null {
  if (typeof raw !== "string") return null;
  try {
    const r = VisitServerMessage.safeParse(JSON.parse(raw));
    return r.success ? r.data : null;
  } catch {
    return null;
  }
}

/** The WebSocket path for a Visit room. */
export const visitRoomPath = (code: VisitCode) => `/api/visits/${code}/ws`;
