import { DurableObject } from "cloudflare:workers";
import type { PlayerId } from "@dqix-mmo/protocol";
import {
  type HeroCard,
  type Party,
  parseSocialClientMessage,
  SOCIAL_LIMITS,
  type SocialServerMessage,
} from "@dqix-mmo/protocol/social";
import type { Env } from "./env";
import { CLOSE_FLOOD, CLOSE_REPLACED } from "./map-room";
import { RateLimit } from "./rate";

/** A player who is online, or a Party member briefly away (ws null). */
interface Player {
  id: PlayerId;
  ws: WebSocket | null;
  hero: HeroCard | null;
  party: PartyState | null;
  /** Invites waiting for this player's answer: inviter -> when it lapses. */
  invites: Map<PlayerId, number>;
  limit: RateLimit;
  /** Drops an away member from their Party when the grace period ends. */
  gone: ReturnType<typeof setTimeout> | null;
}

interface PartyState {
  leader: PlayerId;
  members: PlayerId[];
  /** The code of the last Visit its leader started, for members' answers. */
  visit: string | null;
}

/**
 * Everyone online, in one room for the whole game: Parties, invites, Party
 * chat and whispers, which reach a player on any Map (Map chat stays in the
 * Map rooms). Protocol: packages/protocol/src/social.ts.
 *
 * Like the Visit room it keeps state in memory and doesn't hibernate: a
 * Party lasts while its members are connected (plus a grace period for a
 * reload), and nothing is stored. One object handles a lot of chat; if it
 * ever isn't enough, Parties can move to their own objects.
 */
export class SocialRoom extends DurableObject<Env> {
  private readonly players = new Map<PlayerId, Player>();

  override async fetch(req: Request): Promise<Response> {
    const id = req.headers.get("X-Player");
    if (!id || req.headers.get("Upgrade") !== "websocket")
      return new Response("bad request", { status: 400 });
    const { 0: client, 1: ws } = new WebSocketPair();
    ws.accept();

    let me = this.players.get(id);
    if (me?.ws) {
      // A second tab replaces the first, and takes over its Party.
      const old = me.ws;
      me.ws = null;
      old.close(CLOSE_REPLACED, "connected elsewhere");
    }
    if (me?.gone) clearTimeout(me.gone);
    me ??= {
      id,
      ws: null,
      hero: null,
      party: null,
      invites: new Map(),
      limit: new RateLimit(SOCIAL_LIMITS.messagesPerSecond, SOCIAL_LIMITS.messagesPerSecond * 3, Date.now()),
      gone: null,
    };
    Object.assign(me, { ws, gone: null });
    this.players.set(id, me);
    const player = me;
    ws.addEventListener("message", (e) => this.receive(player, ws, e.data));
    ws.addEventListener("close", () => this.left(player, ws));
    ws.addEventListener("error", () => this.left(player, ws));

    send(player, { t: "welcome", you: id });
    if (player.party) this.sendParty(player.party);
    return new Response(null, { status: 101, webSocket: client });
  }

  private receive(me: Player, ws: WebSocket, raw: string | ArrayBuffer) {
    if (me.ws !== ws) return;
    if (!me.limit.take(Date.now())) return ws.close(CLOSE_FLOOD, "too many messages");
    if (raw === "ping") return ws.send("pong");
    const msg = parseSocialClientMessage(raw);
    if (!msg) return send(me, { t: "error", message: "bad message" });
    switch (msg.t) {
      case "hero":
        me.hero = msg.hero;
        if (me.party) this.sendParty(me.party);
        return;
      case "invite":
        return this.invite(me, msg.to);
      case "accept":
        return this.accept(me, msg.from);
      case "decline": {
        if (!me.invites.delete(msg.from)) return;
        const from = this.online(msg.from);
        if (from) notice(from, `${name(me)} declined.`);
        return;
      }
      case "leave":
        return this.leaveParty(me, "left the Party");
      case "kick": {
        const them = this.players.get(msg.id);
        if (!me.party || me.party.leader !== me.id || !them || them.party !== me.party || them === me) return;
        notice(them, "You were removed from the Party.");
        return this.leaveParty(them, "was removed from the Party");
      }
      case "say": {
        if (!me.party) return notice(me, "You're not in a Party.");
        const line = chat("party", me, null, msg.text);
        for (const id of me.party.members) {
          const p = this.online(id);
          if (p) send(p, line);
        }
        return;
      }
      case "whisper": {
        const to = "id" in msg.to ? this.online(msg.to.id) : this.byName(me, msg.to.name);
        if (to === undefined) return notice(me, "They're not online.");
        if (to === null) return;
        const line = chat("whisper", me, to, msg.text);
        send(to, line);
        if (to !== me) send(me, line);
        return;
      }
      case "visit":
        return void this.startVisit(me);
      case "visit-decline": {
        if (!me.party || me.party.visit !== msg.code) return;
        return void this.visitRoom(msg.code).decline(me.id);
      }
    }
  }

  /**
   * The leader's Start Visit: opens a Visit room for the members online now
   * (only they get in, the leader as its Host), then asks each to join.
   */
  private async startVisit(me: Player) {
    const party = me.party;
    if (!party || party.leader !== me.id) return notice(me, "Only the Party's leader can start a Visit.");
    const here = party.members.flatMap((id) => this.online(id) ?? []);
    if (here.length < 2) return notice(me, "Nobody in the Party to Visit with.");
    const code = visitCode();
    await this.visitRoom(code).open(
      me.id,
      here.map((p) => p.id),
    );
    party.visit = code;
    for (const p of here) send(p, { t: "visit", code, host: me.id });
  }

  private visitRoom(code: string) {
    return this.env.VISIT_ROOM.get(this.env.VISIT_ROOM.idFromName(code));
  }

  private invite(me: Player, to: PlayerId) {
    const them = this.online(to);
    if (!them || them === me) return notice(me, "They're not online.");
    const party = me.party;
    if (party && party.leader !== me.id) return notice(me, "Only the Party's leader can invite.");
    if (party && party.members.length >= SOCIAL_LIMITS.partySize) return notice(me, "The Party is full.");
    if (them.party) return notice(me, `${name(them)} is already in a Party.`);
    if (them.invites.size >= SOCIAL_LIMITS.pendingInvites && !them.invites.has(me.id)) {
      const oldest = them.invites.keys().next().value;
      if (oldest !== undefined) them.invites.delete(oldest);
    }
    them.invites.delete(me.id); // re-inviting renews it, as the newest
    them.invites.set(me.id, Date.now() + SOCIAL_LIMITS.inviteMs);
    send(them, { t: "invite", from: me.id, hero: me.hero });
    notice(me, `Invited ${name(them)}.`);
  }

  /** Joins the inviter's Party, making one if they have none yet. */
  private accept(me: Player, from: PlayerId) {
    const until = me.invites.get(from);
    me.invites.delete(from);
    if (until === undefined || until < Date.now()) return notice(me, "That invite has lapsed.");
    if (me.party) return notice(me, "Leave your Party first.");
    const leader = this.online(from);
    if (!leader) return notice(me, "They're not online any more.");
    if (leader.party && leader.party.leader !== leader.id) return notice(me, "That invite has lapsed.");
    if (leader.party && leader.party.members.length >= SOCIAL_LIMITS.partySize)
      return notice(me, "That Party is full.");
    const party = leader.party ?? { leader: leader.id, members: [leader.id], visit: null };
    leader.party = party;
    party.members.push(me.id);
    me.party = party;
    me.invites.clear();
    this.tell(party, `${name(me)} joined the Party.`);
    this.sendParty(party);
  }

  /** Takes a player out of their Party: the next member leads if they led, and a Party of one ends. */
  private leaveParty(me: Player, why: string) {
    const party = me.party;
    if (!party) return;
    me.party = null;
    send(me, { t: "party", party: null });
    party.members = party.members.filter((id) => id !== me.id);
    if (!me.ws) this.players.delete(me.id);
    if (party.leader === me.id && party.members[0]) party.leader = party.members[0];
    this.tell(party, `${name(me)} ${why}.`);
    if (party.members.length > 1) return this.sendParty(party);
    // Alone now: no Party.
    for (const id of party.members) {
      const p = this.players.get(id);
      if (!p) continue;
      p.party = null;
      send(p, { t: "party", party: null });
      if (!p.ws) this.players.delete(id);
    }
  }

  private left(me: Player, ws: WebSocket) {
    if (me.ws !== ws) return; // replaced by a newer tab
    me.ws = null;
    me.invites.clear();
    if (!me.party) return void this.players.delete(me.id);
    this.sendParty(me.party);
    me.gone = setTimeout(() => {
      if (!me.ws) this.leaveParty(me, "left the Party");
    }, SOCIAL_LIMITS.graceMs);
  }

  /** The one online player with this Hero name (any case); null after telling `me` why there's none to pick. */
  private byName(me: Player, wanted: string): Player | null {
    const key = wanted.toLowerCase();
    const found = [...this.players.values()].filter((p) => p.ws && p.hero?.name.toLowerCase() === key);
    if (found.length > 1) {
      notice(me, `More than one ${wanted} is online: pick yours from the list.`);
      return null;
    }
    if (!found[0]) {
      notice(me, `Nobody called ${wanted} is online.`);
      return null;
    }
    return found[0];
  }

  private online(id: PlayerId): Player | undefined {
    const p = this.players.get(id);
    return p?.ws ? p : undefined;
  }

  private sendParty(party: PartyState) {
    const view: Party = {
      leader: party.leader,
      members: party.members.map((id) => {
        const p = this.players.get(id);
        return { id, hero: p?.hero ?? null, online: !!p?.ws };
      }),
    };
    for (const id of party.members) {
      const p = this.online(id);
      if (p) send(p, { t: "party", party: view });
    }
  }

  private tell(party: PartyState, text: string) {
    for (const id of party.members) {
      const p = this.online(id);
      if (p) notice(p, text);
    }
  }
}

const name = (p: Player) => p.hero?.name ?? "Someone";

function chat(
  scope: "party" | "whisper",
  from: Player,
  to: Player | null,
  text: string,
): SocialServerMessage {
  return {
    t: "chat",
    scope,
    from: { id: from.id, name: name(from) },
    to: to && { id: to.id, name: name(to) },
    text,
    at: Date.now(),
  };
}

/** A fresh Visit room code (VisitCode). */
function visitCode(): string {
  const abc = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  return [...crypto.getRandomValues(new Uint8Array(8))].map((b) => abc[b % abc.length]).join("");
}

function notice(p: Player, text: string) {
  send(p, { t: "notice", text });
}

function send(p: Player, msg: SocialServerMessage) {
  if (p.ws?.readyState === WebSocket.OPEN) p.ws.send(JSON.stringify(msg));
}
