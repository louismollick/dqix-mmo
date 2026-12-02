/**
 * Messages between the game client and the Social room on the server: who is
 * online, asks to visit and invites, and whispers, whatever Map each player
 * is on.
 *
 * A player's id here is the same `PlayerId` the Map rooms use (both come from
 * their account), so a Ghost or a name in the who-list can be asked, invited
 * or whispered to directly.
 *
 * Like the Map room messages (index.ts) these are JSON with a `t` tag, and
 * both sides parse what they receive with these schemas.
 */
import { z } from "zod";
import { WireTitle } from "./collection";
import { LIMITS, PlayerId } from "./index";
import { VisitCode } from "./visit";

export const SOCIAL_LIMITS = {
  /** An ask stands this long (ms). */
  askMs: 60_000,
  /** Asks one player can have waiting at once; older ones drop. */
  pendingAsks: 8,
  /** Messages per second per player, averaged over a few seconds. */
  messagesPerSecond: 4,
} as const;

/** What others see of a Hero when they inspect it: the Hero card. */
export const HeroCard = z.object({
  name: z.string().trim().min(1).max(16),
  vocation: z.number().int().min(0).max(31),
  level: z.number().int().min(1).max(99),
  /** The title its save earned (collection.ts). Trusted, like the save it comes from. */
  title: WireTitle,
  /** Its id on the account: with the player's id, the way to its collection page. */
  hero: z.uuid().optional(),
});
export type HeroCard = z.infer<typeof HeroCard>;

const Text = z.string().trim().min(1).max(LIMITS.chatLength);

/**
 * What an ask is for: "visit", the asker visits the other's world (the other
 * hosts); "invite", the asker invites the other to theirs (the asker hosts).
 */
export const AskKind = z.enum(["visit", "invite"]);
export type AskKind = z.infer<typeof AskKind>;

/** A player picked by id (from a Ghost or a list), or by Hero name if only one online has it. */
const To = z.union([z.object({ id: PlayerId }), z.object({ name: HeroCard.shape.name })]);

export const SocialClientMessage = z.discriminatedUnion("t", [
  /** Our Hero's card: on connecting, and whenever it changes. */
  z.object({ t: z.literal("hero"), hero: HeroCard }),
  /** Ask to visit that player's world, or invite them to ours. */
  z.object({ t: z.literal("ask"), to: To, kind: AskKind }),
  /** Answer that player's ask. Yes: both go to the Host's Visit (a Visit already playing restarts with one more). */
  z.object({ t: z.literal("answer"), from: PlayerId, yes: z.boolean() }),
  /** To one player. */
  z.object({ t: z.literal("whisper"), to: To, text: Text }),
]);
export type SocialClientMessage = z.infer<typeof SocialClientMessage>;

/** Someone in a chat line: their id and Hero name. */
const Who = z.object({ id: PlayerId, name: z.string() });

export const SocialServerMessage = z.discriminatedUnion("t", [
  z.object({ t: z.literal("welcome"), you: PlayerId }),
  /** Someone asks to visit our world, or invites us to theirs; answer it. */
  z.object({ t: z.literal("ask"), from: PlayerId, hero: HeroCard.nullable(), kind: AskKind }),
  /** A whisper: sent to us, or our own, echoed back. */
  z.object({
    t: z.literal("chat"),
    from: Who,
    to: Who,
    text: z.string(),
    at: z.number(),
  }),
  /** Something to tell the player (an ask was answered, a whisper found nobody...). */
  z.object({ t: z.literal("notice"), text: z.string() }),
  /**
   * An ask was answered yes: go to Visit room `code`, in `host`'s Home World
   * (`name`: the Host's Hero). On a Visit already playing, it is the one
   * that comes after: the Host's page restarts it, and everyone goes on.
   */
  z.object({ t: z.literal("visit"), code: VisitCode, host: PlayerId, name: z.string() }),
  z.object({ t: z.literal("error"), message: z.string() }),
]);
export type SocialServerMessage = z.infer<typeof SocialServerMessage>;

/** Parses one raw WebSocket message from a player; null for anything malformed. */
export function parseSocialClientMessage(raw: unknown): SocialClientMessage | null {
  if (typeof raw !== "string" || raw.length > 1024) return null;
  try {
    const r = SocialClientMessage.safeParse(JSON.parse(raw));
    return r.success ? r.data : null;
  } catch {
    return null;
  }
}

export function parseSocialServerMessage(raw: unknown): SocialServerMessage | null {
  if (typeof raw !== "string") return null;
  try {
    const r = SocialServerMessage.safeParse(JSON.parse(raw));
    return r.success ? r.data : null;
  } catch {
    return null;
  }
}

/** The WebSocket path for the Social room. */
export const SOCIAL_PATH = "/api/social/ws";

/**
 * Who's playing, for the landing page: no sign-in, so only what a Hero's
 * Ghost already shows anyone (no ids). GET ONLINE_PATH.
 */
export interface OnlineNow {
  /** Everyone online in the game (connected to the Social room). */
  count: number;
  /** A few of them, highest level first (ONLINE_LISTED). */
  heroes: Pick<HeroCard, "name" | "vocation" | "level" | "title">[];
}
export const ONLINE_PATH = "/api/online";
/** Heroes OnlineNow lists at most. */
export const ONLINE_LISTED = 4;
