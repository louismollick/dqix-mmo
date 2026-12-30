import { STEP } from "@dqix/rom/walk";
import type { FieldPose, RoomMessage, RoomSocial } from "@dqix/wire/room";
import type { AskKind, Player, Target } from "@dqix/wire/social";
import { inInn } from "@dqix/world/inn";
import { VisitRefusal } from "@dqix/world/room";
import { personalDetails } from "../disclosure.ts";
import { Friends } from "../friends.ts";
import type { Peer, Sessions } from "./session.ts";

export type Connection = {
  peer: Peer;
  revision: string;
  map: number;
  visit: Player[];
  player: Player;
  level: number;
  online: boolean;
  body: (FieldPose & { hero: string; map: number }) | null;
  ghosts: string[];
  nearby: Connection[];
  turn: string | null;
  wait?: string | null;
  fighting: boolean;
  allowance: number;
  received: number;
  credit: number;
  last: number;
  roster?: string;
};
type Invitation = { from: Connection; to: Connection; kind: AskKind; expires: number; cancel: () => void };

function send(c: Connection, message: RoomMessage) {
  c.peer.send(JSON.stringify(message));
}
function notice(c: Connection, text: string, inspection?: string) {
  send(c, { type: "notice", text, ...(inspection && { inspection }) });
}

export class Social {
  #cancelInn: (() => void) | undefined;
  #asks = new Map<string, Invitation>();
  #friends: Friends;
  // A restored room keeps its receipt revision but has a new chat audience.
  #epoch = crypto.randomUUID().slice(0, 16);
  constructor(
    private sessions: Sessions,
    private peers: Map<string, Connection>,
    private time: { now(): number; at(due: number, wake: () => void): () => void },
  ) {
    this.#friends = new Friends(sessions.rooms.db);
  }

  #room(c: Connection) {
    return c.visit.length ? this.#epoch + c.revision : `map-${c.map}`;
  }

  #visible(a: Connection, b: Connection) {
    return b.online && this.#friends.visible(a.peer.hero, b.peer.hero);
  }

  #allowed(from: Connection, to: Connection, kind: AskKind) {
    const [host, guest] = kind === "invite" ? [from, to] : [to, from];
    return this.#visible(from, to) && host.visit.every((s) => this.#friends.visible(s.id, guest.peer.hero));
  }

  #dismiss(id: string, ask: Invitation) {
    ask.cancel();
    this.#asks.delete(id);
    send(ask.to, { type: "dismiss", id });
  }

  forget(c: Connection) {
    for (const [id, ask] of this.#asks) if (ask.from === c || ask.to === c) this.#dismiss(id, ask);
  }

  scheduleInn() {
    const present = () => [...this.peers.values()].filter((c) => c.online && !c.visit.length && inInn(c.map));
    if (present().length < 2) {
      this.#cancelInn?.();
      this.#cancelInn = undefined;
      return;
    }
    if (this.#cancelInn) return;
    this.#cancelInn = this.time.at(this.time.now() + 1000, () => {
      this.#cancelInn = undefined;
      const here = present();
      let added = false;
      for (const viewer of here) {
        if (viewer.visit.length) continue;
        const owner = this.sessions.owner(viewer.peer);
        if (!owner) continue;
        for (const other of here) {
          if (viewer === other || other.visit.length || viewer.map !== other.map) continue;
          const sender = this.sessions.owner(other.peer);
          if (!sender || !this.hears(viewer, other, sender) || !this.hears(other, viewer, owner)) continue;
          try {
            const room = this.sessions.rooms.meet(viewer.peer.hero, other.peer.hero, this.time.now());
            if (!room) continue;
            added = true;
            this.sessions.changed(room);
          } catch (error) {
            console.error("Inn exchange failed", error);
            this.sessions.disconnect(viewer.peer);
            viewer.peer.close(4003);
          }
          break;
        }
      }
      if (added) this.scheduleInn();
    });
  }

  stop() {
    this.#cancelInn?.();
    this.#cancelInn = undefined;
    for (const ask of this.#asks.values()) ask.cancel();
    this.#asks.clear();
  }

  // Only public poses cross worlds. A short distance advantage keeps
  // neighbours from flickering at the edge of the nineteen visible slots.
  ghosts(viewer: Connection) {
    if (!viewer.online) return;
    const p = viewer.body;
    const candidates = [];
    if (p)
      for (const other of viewer.nearby) {
        const q = other.body;
        if (!q || q.map !== p.map || other.revision === viewer.revision || this.peers.get(q.hero) !== other)
          continue;
        const distance = Math.hypot(p.x - q.x, p.y - q.y, p.z - q.z);
        candidates.push({ body: q, score: distance - (viewer.ghosts.includes(q.hero) ? 6 * STEP : 0) });
      }
    if (!candidates.length && !viewer.ghosts.length) return;
    const players = candidates
      .sort((a, b) => a.score - b.score)
      .slice(0, 19)
      .map((c) => c.body);
    viewer.ghosts = players.map((p) => p.hero);
    send(viewer, { type: "ghosts", players });
  }

  refresh() {
    this.scheduleInn();
    for (const [id, ask] of this.#asks)
      if (ask.expires <= this.time.now() || !this.#allowed(ask.from, ask.to, ask.kind))
        this.#dismiss(id, ask);
    for (const c of this.peers.values()) {
      if (!c.online) continue;
      const owner = this.sessions.owner(c.peer);
      if (!owner) continue;
      const you = c.peer.hero;
      // Rebuild visibility on connections, moves between places and privacy changes,
      // not on every stride. Never draw a replacement socket from a stale roster.
      c.nearby = [...this.peers.values()].filter(
        (other) =>
          other !== c && c.map && c.map === other.map && other.player.name && this.#visible(c, other),
      );
      const nearby = c.nearby.map((other) => ({ ...other.player, level: other.level, title: null }));
      const visit = c.visit
        .filter((s) => this.#friends.visible(you, s.id))
        .map((s) => ({ ...s, connected: this.peers.has(s.id) }));
      const host = c.visit[0]?.id;
      const event: RoomMessage = {
        type: "roster",
        room: this.#room(c),
        you,
        nearby,
        visit,
        ...(c.visit.length && { visitRevision: c.revision }),
        host: host && this.#friends.visible(you, host) ? host : null,
        continueTurn: c.turn,
        code: c.player.name ? this.#friends.card(c.player) : "",
        ...this.#friends.list(owner, you, (id) => {
          const other = this.peers.get(id);
          return !!other?.player.name && this.#visible(c, other);
        }),
      };
      const next = JSON.stringify(event);
      if (next !== c.roster) c.peer.send(next);
      c.roster = next;
      this.ghosts(c);
    }
  }

  #find(c: Connection, to: Target) {
    const matches = [...this.peers.values()].filter(
      (o) =>
        o !== c &&
        o.player.name &&
        ("id" in to ? o.peer.hero === to.id : o.player.name.toLowerCase() === to.name.toLowerCase()) &&
        this.#visible(c, o) &&
        this.sessions.owner(o.peer),
    );
    if (matches.length === 1) return matches[0];
    notice(
      c,
      matches.length
        ? "More than one Hero has that name. Pick one from the list."
        : "That Hero is unavailable.",
    );
  }

  hears(viewer: Connection, sender: Connection, owner: string) {
    if (viewer === sender) return true;
    const account = viewer.online && this.sessions.owner(viewer.peer);
    return !!account && this.#visible(viewer, sender) && !this.#friends.muted(account, owner);
  }

  receive(c: Connection, owner: string, action: RoomSocial) {
    if (action.type === "online") {
      if (!c.online) {
        c.online = true;
        this.refresh();
      }
      return;
    }
    if (!c.online) return;
    const now = this.time.now();
    if (action.type === "continue") {
      if (!this.sessions.resume(c, action.turn)) notice(c, "This turn has changed.");
      return;
    }
    c.credit = Math.min(6, c.credit + (now - c.last) / 1000) - 1;
    c.last = now;
    if (c.credit < 0) {
      c.credit = 0;
      return notice(c, "Please wait a moment.", action.type === "inspect" ? action.id : undefined);
    }
    if (action.type === "inspect") {
      const own = c.peer.hero === action.id;
      const target = own
        ? c
        : c.nearby.find((o) => o.peer.hero === action.id && o.map === c.map && this.#visible(c, o));
      const card = target && this.sessions.card(target.peer, own);
      if (!card) return notice(c, "This Hero is unavailable.", action.id);
      return send(c, { type: "card", id: action.id, ...card });
    }
    const from = c.player;
    if (action.type === "leave") {
      if (
        !c.visit.length ||
        action.revision !== c.revision ||
        this.sessions.rooms.receipt(from.id, action.id)
      )
        return;
      const visit = c.visit,
        host = visit[0]?.id === from.id;
      if (!this.sessions.leave(from.id, action))
        return notice(
          c,
          host ? "You must finish your battle before ending the Visit." : "You’ll leave after the battle.",
        );
      if (host) notice(c, "You ended the Visit.");
      for (const player of visit) {
        const member = this.peers.get(player.id);
        if (!member?.online) continue;
        if (host && member !== c)
          notice(
            member,
            member.fighting
              ? "The host ended the Visit. You’ll go home after the battle."
              : "The host ended the Visit. You’re back in your own world.",
          );
        if (!host && member !== c && this.#visible(member, c))
          notice(member, `${from.name || "A guest"} left the Visit.`);
      }
      if (!host) notice(c, "You’re back in your own world.");
      return;
    }
    if (action.type !== "answer" && action.type !== "ask" && action.type !== "chat") {
      if (action.type === "request" && "id" in action && !this.#find(c, { id: action.id })) return;
      const msg = this.sessions.rooms.db.transaction(() =>
        this.#friends.change(owner, from.name ? from : undefined, action),
      )();
      if (msg) notice(c, msg);
      return this.refresh();
    }
    if (!from.name) return notice(c, "Choose a Hero name first.");
    if (action.type === "answer") {
      const ask = this.#asks.get(action.id);
      if (!ask || ask.to !== c || ask.expires <= now)
        return notice(c, "This invitation is no longer available.");
      this.#dismiss(action.id, ask);
      if (!this.sessions.owner(ask.from.peer) || !this.#allowed(ask.from, c, ask.kind)) return;
      if (!action.accept) return notice(ask.from, `${from.name} declined.`);
      const [host, guest] = ask.kind === "invite" ? [ask.from, c] : [c, ask.from];
      try {
        this.sessions.join(host.peer.hero, guest.peer.hero);
      } catch (e) {
        if (!(e instanceof VisitRefusal)) throw e;
        notice(host, e.message);
        notice(guest, e.message);
      }
      return;
    }
    if (action.type === "chat") {
      if (personalDetails(action.text) || this.#friends.includesCode(action.text))
        return notice(c, "Keep personal and contact details out of chat.");
      if ("room" in action) {
        if (action.room !== this.#room(c)) return notice(c, "Chat changed. Your message wasn’t sent.");
        if (!c.visit.length && !c.map) return notice(c, "Enter a map to chat.");
        const scope = c.visit.length ? "visit" : "map";
        for (const other of this.peers.values()) {
          if (scope === "visit" ? c.revision !== other.revision : c.map !== other.map) continue;
          if (this.hears(other, c, owner)) send(other, { type: "line", scope, from, text: action.text });
        }
        return;
      }
    }
    const other = this.#find(c, action.to);
    if (!other) return;
    const to = other.player;
    if (action.type === "chat") {
      if (!this.hears(other, c, owner)) return notice(c, "That Hero is unavailable.");
      for (const target of [c, other])
        send(target, { type: "line", scope: "whisper", from, to, text: action.text });
      return;
    }
    if (!this.#allowed(c, other, action.kind)) return notice(c, "That Visit is unavailable.");
    if (c.visit.some((member) => member.id === other.peer.hero))
      return notice(c, "You’re already in the same Visit.");
    if (c.fighting || other.fighting) return notice(c, "Wait until the battle is over.");
    for (const ask of this.#asks.values())
      if (ask.from === c && ask.to === other) return notice(c, "Invitation already sent.");
    const id = crypto.randomUUID(),
      expires = now + 60000;
    const cancel = this.time.at(expires, () => {
      const ask = this.#asks.get(id);
      if (ask) this.#dismiss(id, ask);
    });
    this.#asks.set(id, { from: c, to: other, kind: action.kind, expires, cancel });
    send(other, { type: "ask", from, kind: action.kind, id });
    notice(c, `Request sent to ${to.name}.`);
  }
}
