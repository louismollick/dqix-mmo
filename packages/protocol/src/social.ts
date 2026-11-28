/**
 * Messages between the game client and the Social room on the server: who is
 * online, Parties, Party chat and whispers, whatever Map each player is on.
 *
 * A player's id here is the same `PlayerId` the Map rooms use (both come from
 * their account), so a Ghost or a name in the who-list can be invited or
 * whispered to directly.
 *
 * Like the Map room messages (index.ts) these are JSON with a `t` tag, and
 * both sides parse what they receive with these schemas.
 */
import { z } from "zod";
import { LIMITS, PlayerId } from "./index";
import { VisitCode } from "./visit";

export const SOCIAL_LIMITS = {
  /** Players in a Party: DQIX's own co-op takes up to 4. */
  partySize: 4,
  /** An invite stands this long (ms). */
  inviteMs: 60_000,
  /** Invites one player can have waiting at once; older ones drop. */
  pendingInvites: 8,
  /** A disconnected member keeps their place in the Party this long (ms), for a reload. */
  graceMs: 60_000,
  /** Messages per second per player, averaged over a few seconds. */
  messagesPerSecond: 4,
} as const;

/** What others see of a Hero when they inspect it: the Hero card. */
export const HeroCard = z.object({
  name: z.string().trim().min(1).max(16),
  vocation: z.number().int().min(0).max(31),
  level: z.number().int().min(1).max(99),
});
export type HeroCard = z.infer<typeof HeroCard>;

const Text = z.string().trim().min(1).max(LIMITS.chatLength);

export const SocialClientMessage = z.discriminatedUnion("t", [
  /** Our Hero's card: on connecting, and whenever it changes. */
  z.object({ t: z.literal("hero"), hero: HeroCard }),
  /** Invite a player to our Party (one is made when they accept). Leader only, once in a Party. */
  z.object({ t: z.literal("invite"), to: PlayerId }),
  /** Answer an invite from that player. */
  z.object({ t: z.literal("accept"), from: PlayerId }),
  z.object({ t: z.literal("decline"), from: PlayerId }),
  z.object({ t: z.literal("leave") }),
  /** Leader only. */
  z.object({ t: z.literal("kick"), id: PlayerId }),
  /** Party chat. */
  z.object({ t: z.literal("say"), text: Text }),
  /** To one player: by id (picked from a Ghost or a list), or by Hero name if only one online has it. */
  z.object({
    t: z.literal("whisper"),
    to: z.union([z.object({ id: PlayerId }), z.object({ name: HeroCard.shape.name })]),
    text: Text,
  }),
  /** Leader only: start a Visit to the leader's Home World with the Party. */
  z.object({ t: z.literal("visit") }),
  /** A member won't join the Visit `code` (the Host then doesn't wait for them). */
  z.object({ t: z.literal("visit-decline"), code: VisitCode }),
]);
export type SocialClientMessage = z.infer<typeof SocialClientMessage>;

/** A Party member. `online` is false while they are briefly away (a reload). */
export const PartyMember = z.object({ id: PlayerId, hero: HeroCard.nullable(), online: z.boolean() });
export type PartyMember = z.infer<typeof PartyMember>;

export const Party = z.object({
  leader: PlayerId,
  /** In joining order, the leader included. */
  members: z.array(PartyMember).min(1).max(SOCIAL_LIMITS.partySize),
});
export type Party = z.infer<typeof Party>;

/** Someone in a chat line: their id and Hero name. */
const Who = z.object({ id: PlayerId, name: z.string() });

export const SocialServerMessage = z.discriminatedUnion("t", [
  z.object({ t: z.literal("welcome"), you: PlayerId }),
  /** Our Party, on every change; null when we are in none. */
  z.object({ t: z.literal("party"), party: Party.nullable() }),
  /** Someone invites us to their Party; answer with accept or decline. */
  z.object({ t: z.literal("invite"), from: PlayerId, hero: HeroCard.nullable() }),
  /** Party chat, or a whisper (`to` set: sent to us, or our own, echoed back). */
  z.object({
    t: z.literal("chat"),
    scope: z.enum(["party", "whisper"]),
    from: Who,
    to: Who.nullable(),
    text: z.string(),
    at: z.number(),
  }),
  /** Something to tell the player (a member joined, a whisper found nobody...). */
  z.object({ t: z.literal("notice"), text: z.string() }),
  /**
   * The leader started a Visit: meet in Visit room `code`, `host`'s Home
   * World. Each member (but the leader, who asked) is asked first: joining
   * loses what they did since their last save.
   */
  z.object({ t: z.literal("visit"), code: z.string(), host: PlayerId }),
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
