/**
 * Messages between the game client and a Map room on the server.
 *
 * Every message is JSON with a `t` tag. The server parses everything it
 * receives with these schemas (clients are untrusted); clients parse what the
 * server sends with the same schemas, so both sides share one source of truth.
 */
import { z } from "zod";
import { WireTitle } from "./collection";

/** Limits the server enforces. */
export const LIMITS = {
  chatLength: 200,
  /** Max messages a client may send per second, averaged over a few seconds. */
  messagesPerSecond: 12,
  /** Players per Map Channel before a new Channel is opened. */
  channelSize: 50,
} as const;

/** A Map as the game numbers it. */
export const MapId = z.number().int().min(0).max(0xffff);
export type MapId = z.infer<typeof MapId>;

/**
 * Where a Hero is and what it's doing, in the game's own units (engine/runtime/ghost.h).
 * The receiver animates it itself: it advances the animation by `step` each frame.
 */
export const GhostState = z.object({
  /** Position, fx32 world units (4096 = 1). */
  x: z.number().int(),
  y: z.number().int(),
  z: z.number().int(),
  /** Rotation about the vertical axis, fx32 radians (0x6488 is a full turn). */
  facing: z.number().int(),
  /** Animation package id (0: the field's) and the animation in it (0 stand, 1 run...). */
  pkg: z.number().int().min(-1).max(0xff),
  anim: z.number().int().min(-1).max(0x7f),
  /** How far the animation moves per frame (fx32 frames). */
  step: z.number().int().min(0).max(0x10000),
});
export type GhostState = z.infer<typeof GhostState>;

/** Size of the game's appearance packet (parts, colours, build). */
export const APPEARANCE_SIZE = 28;

/**
 * What a Hero looks like and the nameplate. `appearance` is the game's own
 * 28 bytes (the look's part ids, colours and build) copied from the sender's
 * game; the receiver's game checks it and builds the Ghost's model from it
 * when it has room (engine/runtime/ghost.c), else draws its own Hero's look.
 */
export const HeroLook = z.object({
  name: z.string().min(1).max(16),
  vocation: z.number().int().min(0).max(31),
  level: z.number().int().min(1).max(99),
  appearance: z.array(z.number().int().min(0).max(0xff)).length(APPEARANCE_SIZE),
  /** The title its save earned (collection.ts), shown on the nameplate. */
  title: WireTitle,
  /** Its id on the account: with the player's id, the way to its collection page. */
  hero: z.uuid().optional(),
});
export type HeroLook = z.infer<typeof HeroLook>;

/**
 * A Hero's guest card for Canvassing: the game's own 232-byte tag-mode record
 * (name, look, records, message, maybe a treasure map), base64: exactly 232
 * bytes. Sent while in the Quester's Rest; the receiving engine checks the
 * fields it can before the game files it (engine/runtime/canvass.c, card_ok).
 */
export const GuestCard = z.string().regex(/^[A-Za-z0-9+/]{310}==$/);
export type GuestCard = z.infer<typeof GuestCard>;

/**
 * A player's public id, the same in every room: the server derives it from
 * their account (apps/server/src/index.ts), so it is stable across Maps and
 * reloads and never shows the account itself.
 */
export const PlayerId = z.string().min(1).max(64);
export type PlayerId = z.infer<typeof PlayerId>;

export const ClientMessage = z.discriminatedUnion("t", [
  z.object({ t: z.literal("state"), s: GhostState }),
  z.object({ t: z.literal("look"), l: HeroLook }),
  z.object({ t: z.literal("card"), card: GuestCard }),
  z.object({ t: z.literal("chat"), text: z.string().trim().min(1).max(LIMITS.chatLength) }),
]);
export type ClientMessage = z.infer<typeof ClientMessage>;

/** A player in a Map room. Their nameplate is their Hero's name, from `look`. */
export const RoomPlayer = z.object({
  id: PlayerId,
  look: HeroLook.nullable(),
  state: GhostState.nullable(),
  card: GuestCard.nullable(),
});
export type RoomPlayer = z.infer<typeof RoomPlayer>;

export const ServerMessage = z.discriminatedUnion("t", [
  /** First message after connecting: who you are and who's already here. */
  z.object({
    t: z.literal("welcome"),
    you: PlayerId,
    channel: z.number().int(),
    players: z.array(RoomPlayer),
  }),
  z.object({ t: z.literal("join"), player: RoomPlayer }),
  z.object({ t: z.literal("leave"), id: PlayerId }),
  z.object({ t: z.literal("state"), id: PlayerId, s: GhostState }),
  z.object({ t: z.literal("look"), id: PlayerId, l: HeroLook }),
  z.object({ t: z.literal("card"), id: PlayerId, card: GuestCard }),
  z.object({ t: z.literal("chat"), id: PlayerId, name: z.string(), text: z.string(), at: z.number() }),
  z.object({ t: z.literal("error"), message: z.string() }),
]);
export type ServerMessage = z.infer<typeof ServerMessage>;

/** Parses one raw WebSocket message; returns null for anything malformed. */
export function parseClientMessage(raw: unknown): ClientMessage | null {
  if (typeof raw !== "string" || raw.length > 4096) return null;
  try {
    const r = ClientMessage.safeParse(JSON.parse(raw));
    return r.success ? r.data : null;
  } catch {
    return null;
  }
}

export function parseServerMessage(raw: unknown): ServerMessage | null {
  if (typeof raw !== "string") return null;
  try {
    const r = ServerMessage.safeParse(JSON.parse(raw));
    return r.success ? r.data : null;
  } catch {
    return null;
  }
}

/**
 * Without accounts (local dev), a tab's own random id, sent as `?anon=`
 * so its Map room and Social room connections are the same player.
 */
export const AnonId = z.string().regex(/^[A-Za-z0-9-]{8,64}$/);

/** The WebSocket path for a Map room. */
export const mapRoomPath = (map: MapId) => `/api/maps/${map}/ws`;
