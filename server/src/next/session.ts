import type { Inventory, RoomMessage, RoomRequest, Update } from "@dqix/wire/room";
import { Hero } from "@dqix/world/hero";
import type { Seat } from "@dqix/world/room";
import { Accounts } from "../accounts.ts";
import { personalDetails } from "../disclosure.ts";
import { Friends } from "../friends.ts";
import { parseMessage } from "../input.ts";
import { summarize } from "../save.ts";
import { type Decision, deadline, type Rooms, type SavedRoom } from "./store.ts";

export type Peer = {
  hero: string;
  token: string;
  send: (text: string) => void;
  close: (code: number) => void;
};

function inventory(seat: Seat): Inventory {
  const h = Hero.read(seat.slot),
    { ids, counts } = h.bag;
  const bag: Inventory["bag"] = [];
  for (const [i, id] of ids.entries()) if (id > 0) bag.push([id, counts[i] ?? 0]);
  return { gold: h.gold, bag, held: Array.from(h.order, (_, i) => Array.from(h.held(i))) };
}

function parse(text: string | Buffer) {
  const message = parseMessage(text);
  if (message?.type === "menu" && message.action.kind === "buy" && !message.action.equip.length)
    return { ...message, action: message.action } satisfies RoomRequest;
  if (message?.type === "chat") return message;
  if (typeof text !== "string" || text.length > 256) return;
  try {
    const value: unknown = JSON.parse(text);
    if (!value || typeof value !== "object" || Object.keys(value).length !== 5) return;
    const { type, id, revision, direction, steps }: Record<string, unknown> = { ...value };
    if (
      type === "walk" &&
      typeof id === "string" &&
      /^[a-zA-Z0-9_-]{1,64}$/.test(id) &&
      typeof revision === "string" &&
      revision.length === 36 &&
      (direction === 1 || direction === -1) &&
      typeof steps === "number" &&
      Number.isInteger(steps) &&
      steps >= 1 &&
      steps <= 10
    )
      return { type, id, revision, direction, steps } satisfies RoomRequest;
  } catch {
    return;
  }
}

function send(peer: Peer, message: RoomMessage) {
  peer.send(JSON.stringify(message));
}

const clock = {
  now: Date.now,
  at(due: number, wake: () => void) {
    const id = setTimeout(wake, Math.max(0, due - Date.now()));
    return () => clearTimeout(id);
  },
};

export class Sessions {
  #connections = new Map<string, { peer: Peer; revision: string; name: string }>();
  #timers = new Map<string, () => void>();
  #accounts: Accounts;
  #friends: Friends;
  constructor(
    readonly rooms: Rooms,
    private time = clock,
  ) {
    this.#accounts = new Accounts(rooms.db);
    this.#friends = new Friends(rooms.db);
    for (const { revision, due } of rooms.waiting()) this.#schedule(revision, due);
  }

  #schedule(revision: string, due: number) {
    this.#timers.get(revision)?.();
    this.#timers.delete(revision);
    if (!Number.isFinite(due)) return;
    this.#timers.set(
      revision,
      this.time.at(due, () => {
        this.#timers.delete(revision);
        this.decide(revision, []);
      }),
    );
  }

  stop() {
    for (const cancel of this.#timers.values()) cancel();
    this.#timers.clear();
    this.#connections.clear();
  }

  #snapshot(room: SavedRoom, seat: Seat) {
    const c = this.#connections.get(seat.hero);
    if (!c || !this.#owner(c.peer)) return;
    if (room.revision !== c.revision) this.#schedule(c.revision, Infinity);
    c.revision = room.revision;
    send(c.peer, {
      type: "snapshot",
      revision: room.revision,
      cursor: room.cursor,
      you: seat.hero,
      inventory: inventory(seat),
      seats: room.seats.map(({ hero, map, x }) => ({ hero, map, x })),
    });
  }

  connect(peer: Peer) {
    const { hero, token } = peer;
    const owner = this.#accounts.authenticate(token);
    const save = owner && this.#accounts.hero(owner, hero)?.save;
    if (!save) return peer.close(4001);
    const room = this.rooms.open(hero),
      seat = room?.seats.find((s) => s.hero === hero);
    if (!room || !seat) return peer.close(4003);
    const previous = this.#connections.get(hero);
    this.#connections.set(hero, { peer, revision: room.revision, name: summarize(save)?.name ?? "" });
    previous?.peer.close(4002);
    this.#snapshot(room, seat);
    if (!this.#timers.has(room.revision)) this.#schedule(room.revision, deadline(room));
  }

  disconnect(peer: Peer) {
    if (this.#connections.get(peer.hero)?.peer === peer) this.#connections.delete(peer.hero);
  }

  #owner(peer: Peer) {
    const owner = this.#accounts.authenticate(peer.token);
    if (owner && this.#friends.owner(peer.hero) === owner) return owner;
    this.disconnect(peer);
    peer.close(4001);
  }

  // Invitation eligibility belongs to the caller. Never take a seat id from an action.
  join(host: string, guest: string) {
    this.#changed(this.rooms.join(host, guest));
  }

  leave(guest: string) {
    for (const room of this.rooms.leave(guest)) this.#changed(room);
  }

  #changed(room: SavedRoom) {
    for (const seat of room.seats) this.#snapshot(room, seat);
    this.#schedule(room.revision, deadline(room));
  }

  receive(peer: Peer, text: string | Buffer) {
    const { hero } = peer;
    const c = this.#connections.get(hero);
    if (c?.peer !== peer) return;
    const owner = this.#owner(peer);
    if (!owner) return;
    const request = parse(text);
    if (!request) return peer.close(1008);
    if (request.type === "chat") {
      if (
        !("room" in request) ||
        request.room !== c.revision ||
        !c.name ||
        personalDetails(request.text) ||
        this.#friends.includesCode(request.text)
      )
        return;
      for (const target of this.#connections.values()) {
        if (target.revision !== c.revision) continue;
        const viewer = this.#owner(target.peer);
        if (
          viewer &&
          (peer === target.peer ||
            (this.#friends.visible(hero, target.peer.hero) && !this.#friends.muted(viewer, owner)))
        )
          send(target.peer, {
            type: "line",
            scope: "visit",
            from: { id: hero, name: c.name },
            text: request.text,
          });
      }
      return;
    }
    this.decide(c.revision, [{ hero, request }]);
  }

  decide(revision: string, actions: readonly Decision[]) {
    let change: ReturnType<Rooms["commit"]>;
    try {
      change = this.rooms.commit(revision, actions, this.time.now());
    } catch (error) {
      console.error("Room commit failed", error);
    }
    if (!change) {
      this.#schedule(revision, Infinity);
      for (const c of this.#connections.values()) {
        if (c.revision !== revision) continue;
        this.disconnect(c.peer);
        c.peer.close(4003);
      }
      return;
    }

    const { room, events, replies } = change;
    this.#schedule(revision, deadline(room));
    for (const s of room.seats) {
      const c = this.#connections.get(s.hero);
      if (c?.revision !== revision || !this.#owner(c.peer)) continue;
      let cursor = room.cursor - events.length;
      for (const event of events) {
        const detail =
          event.kind !== "purchase"
            ? event
            : event.hero === s.hero
              ? { ...event, inventory: inventory(s) }
              : { hero: event.hero, kind: "private" as const };
        send(c.peer, { type: "event", revision, cursor: ++cursor, ...detail } satisfies Update);
      }
      const reply = replies.get(s.hero);
      if (reply) send(c.peer, reply);
    }
  }
}
