import type { FieldActor } from "@dqix/wire/facts";
import { tactics } from "@dqix/wire/menu";
import type {
  ExitVisit,
  FieldView,
  Inventory,
  RoomInput,
  RoomMessage,
  RoomRequest,
  RoomView,
  Update,
} from "@dqix/wire/room";
import { openingStage, position, ready, running } from "@dqix/world/fields";
import { canSkip, fightFor, fightView, offerFight, waiting, watching } from "@dqix/world/fights";
import { Hero, readName } from "@dqix/world/hero";
import { guestNumber, guests, inInn } from "@dqix/world/inn";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { Accounts } from "../accounts.ts";
import { readCollection } from "../collection.ts";
import { Friends } from "../friends.ts";
import { parseMessage } from "../input.ts";
import { fieldAction } from "./field-input.ts";
import { personalPrompt } from "./prompt.ts";
import { type Connection, Social } from "./social.ts";
import { type Decision, deadline, type Rooms, type SavedRoom } from "./store.ts";

export type Peer = {
  language?: number;
  hero: string;
  token: string;
  // Server-side adapter only. Build this viewer's facts from committed
  // state and never forward a SavedRoom or another seat's private data.
  present?: (room: SavedRoom, viewer: Seat) => void;
  figure?: (map: string) => FieldActor | undefined;
  send: (text: string) => void;
  close: (code: number) => void;
};

// Formation order can put a companion in front of the account's Hero.
function profile(seat: Seat) {
  const h = Hero.read(seat.slot),
    index = h.order.indexOf(0);
  if (index < 0) return;
  const hero = h.party(index);
  const name = readName(hero.nameGlyphs.subarray(0, 10));
  if (name) return { name, level: hero.levels[hero.vocation] ?? 0, vocation: hero.vocation };
}

// Both the room protocol and the browser show the roster of the first
// free seat on this map. Other seats keep their own clocks and scenery.
export function fieldRoster(room: SavedRoom, viewer: Seat) {
  return room.seats.find((s) => s.map === viewer.map && !fightFor(room, s.hero))?.trip?.monsters ?? [];
}

export function speaker(room: SavedRoom, viewer: Seat) {
  if (fightFor(room, viewer.hero)) return;
  const host = room.seats[0];
  return host?.showing?.shared && watching(room, viewer.hero) ? host : viewer;
}

function fieldView(room: SavedRoom, viewer: Seat): FieldView | undefined {
  const trip = viewer.trip;
  if (!trip || fightFor(room, viewer.hero)) return;
  const roster = fieldRoster(room, viewer);
  return {
    time: trip.place.time,
    monsters: roster.map(({ slot, monster, point, facing, alpha }) => ({
      slot,
      monster,
      x: point.x,
      y: point.y,
      z: point.z,
      yaw: facing,
      alpha,
    })),
  };
}

export function snapshot(
  room: SavedRoom,
  seat: Seat,
  grotto?: RoomView["grotto"],
): RoomView & { type: "snapshot" } {
  const fight = fightFor(room, seat.hero);
  const showing = speaker(room, seat);
  const prompt = showing && personalPrompt(showing, showing !== seat);
  const field = fieldView(room, seat),
    skip = !fight && room.seats.length === 1 ? openingStage(seat) : undefined;
  return {
    ...(skip && { skip }),
    type: "snapshot",
    revision: room.revision,
    cursor: room.cursor,
    you: seat.hero,
    ...(seat.trip && {
      choice: seat.choice ?? 0,
      controlled: !fight && !watching(room, seat.hero) && !!running(seat),
    }),
    inventory: inventory(seat),
    ...(field && { field }),
    ...(grotto && { grotto }),
    ...(seat.pendingMap && { pendingMap: true }),
    ...(prompt && { prompt }),
    ...(seat.menu && { menu: true }),
    ...(fight && { fight: fightView(fight, fight.heroes.indexOf(seat.hero)) }),
    ...(inInn(seat.map) &&
      room.seats.length === 1 && {
        guests: [...guests(Hero.read(seat.slot))].map(guestNumber).filter(Boolean),
      }),
    seats: room.seats.map((s) => ({ hero: s.hero, map: s.map, ...position(s) })),
  };
}

function inventory(seat: Seat): Inventory {
  const h = Hero.read(seat.slot),
    { ids, counts } = h.bag;
  const bag: Inventory["bag"] = [];
  for (const [i, id] of ids.entries()) if (id > 0) bag.push([id, counts[i] ?? 0]);
  return { gold: h.gold, bag, held: Array.from(h.order, (_, i) => Array.from(h.held(i))) };
}

function parse(text: string | Buffer): RoomInput | undefined {
  if (typeof text !== "string") return;
  if (text.length <= 2048) {
    try {
      const value: unknown = JSON.parse(text);
      if (value && typeof value === "object" && "choice" in value) {
        const { choice, ...rest } = value;
        if (typeof choice !== "number" || !Number.isSafeInteger(choice) || choice < 0) return;
        const request = parseBare(JSON.stringify(rest));
        if (request?.type === "field" || request?.type === "menu" || request?.type === "dismissGuest")
          return { ...request, choice };
        return;
      }
    } catch {
      return;
    }
  }
  return parseBare(text);
}

function parseBare(text: string): RoomInput | undefined {
  const message = parseMessage(text);
  if (message?.type === "menu" || (message?.type === "leave" && "id" in message)) return message;
  switch (message?.type) {
    case "continue":
    case "online":
    case "inspect":
    case "chat":
    case "ask":
    case "answer":
    case "protect":
    case "privacy":
    case "friend":
    case "request":
    case "rotate":
    case "report": {
      // The shared decoder normalizes social actions and omits extra fields.
      // Room messages must match the complete wire shape, including targets.
      const raw: Record<string, unknown> = JSON.parse(text);
      if (Object.keys(raw).length !== Object.keys(message).length) return;
      if ("to" in message && Object.keys(raw.to ?? {}).length !== 1) return;
      return message;
    }
  }
  if (text.length > 1024) return;
  try {
    const value: unknown = JSON.parse(text);
    if (!value || typeof value !== "object") return;
    const { type, id, revision, direction, steps, number }: Record<string, unknown> = { ...value };
    if (
      typeof id !== "string" ||
      !/^[a-zA-Z0-9_-]{1,64}$/.test(id) ||
      typeof revision !== "string" ||
      revision.length !== 36
    )
      return;
    const keys = Object.keys(value).length;
    if (
      type === "field" &&
      keys === 4 &&
      "action" in value &&
      value.action &&
      typeof value.action === "object"
    ) {
      const action = fieldAction(value.action);
      if (action) return { type, id, revision, action };
    }
    const { prompt, ...other }: Record<string, unknown> = { ...value };
    if (typeof prompt === "number" && Number.isSafeInteger(prompt) && prompt > 0) {
      if (type === "examine" && keys === 4) return { type, id, revision, prompt };
      if (type === "groupTactic" && keys === 5) {
        const tactic = tactics.find((n) => n === other.tactic);
        if (tactic !== undefined) return { type, id, revision, prompt, tactic };
      }
      if (type === "configure" && keys === 5) {
        const menu = parseMessage(JSON.stringify({ ...other, type: "menu" }));
        if (menu?.type === "menu" && (menu.action.kind === "setLineup" || menu.action.kind === "setTactics"))
          return { type, id, revision, prompt, action: menu.action };
      }
      if (type === "changeWeapon" && keys === 6) {
        const { member, item } = other;
        if (
          typeof member === "number" &&
          Number.isInteger(member) &&
          member >= 0 &&
          member < 4 &&
          typeof item === "number" &&
          Number.isInteger(item) &&
          item > 0 &&
          item < 65536
        )
          return { type, id, revision, prompt, member, item };
      }
      if (type === "reward" && keys === 5 && other.action && typeof other.action === "object") {
        const { kind, member }: Record<string, unknown> = { ...other.action };
        const size = Object.keys(other.action).length;
        if (kind === "defer" && size === 1) return { type, id, revision, prompt, action: { kind } };
        if (
          kind === "pass" &&
          size === 2 &&
          typeof member === "number" &&
          Number.isInteger(member) &&
          member >= 0 &&
          member < 4
        )
          return { type, id, revision, prompt, action: { kind, member } };
        const action = fieldAction(other.action);
        if (action?.kind === "allocate") return { type, id, revision, prompt, action };
      }
      if (type === "recap" && keys === 5 && typeof other.offer === "boolean")
        return { type, id, revision, prompt, offer: other.offer };
      if (type === "recap" && keys === 4) return { type, id, revision, prompt };
      if (type === "submitTurn" || type === "flee") {
        const turn = parseMessage(JSON.stringify(other));
        if (turn?.type === "submitTurn" || turn?.type === "flee") return { ...turn, prompt };
      }
    }
    if (
      type === "dismissGuest" &&
      keys === 4 &&
      typeof number === "number" &&
      Number.isInteger(number) &&
      number > 0 &&
      number < 2 ** 30
    )
      return { type, id, revision, number };
    if (
      type === "walk" &&
      keys === 5 &&
      typeof direction === "number" &&
      Number.isInteger(direction) &&
      direction >= 0 &&
      direction <= 25736 &&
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
  #connections = new Map<string, Connection>();
  #social: Social;
  #timers = new Map<string, () => void>();
  #fields = new Map<string, Decision[]>();
  #cancelFrame: (() => void) | undefined;
  #frame = 0;
  #accounts: Accounts;
  #friends: Friends;
  constructor(
    readonly rooms: Rooms,
    private time = clock,
    private readonly messagesPerSecond = 120,
  ) {
    this.#accounts = new Accounts(rooms.db);
    this.#friends = new Friends(rooms.db);
    this.#social = new Social(this, this.#connections, time);
    for (const { revision, due } of rooms.waiting()) this.#schedule(revision, due);
  }

  now() {
    return this.time.now();
  }

  #schedule(revision: string, due: number) {
    if (this.#fields.delete(revision) && !this.#fields.size) {
      this.#cancelFrame?.();
      this.#cancelFrame = undefined;
    }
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

  #wake(room: SavedRoom, incoming?: string) {
    const { revision, seats } = room;
    const host = seats[0];
    if (!host?.trip) return this.#schedule(revision, deadline(room));
    if (
      (!room.fights.some((f) => f.arriving) &&
        !seats.some((s) => !watching(room, s.hero) && !fightFor(room, s.hero) && s.trip)) ||
      !seats.some((s) => this.#connections.has(s.hero))
    )
      return this.#schedule(revision, Infinity);
    if (!this.#fields.has(revision)) this.#fields.set(revision, []);
    // A Visit keeps running when one pad goes away. On the first live
    // update, release held menus and gestures when their pad is lost or replaced.
    const queued = required(this.#fields.get(revision));
    if (seats.length > 1)
      for (const { hero, menu, gesture, choice } of seats)
        if (
          (menu || gesture === null) &&
          (hero === incoming || !this.#connections.has(hero)) &&
          !queued.some((d) => d.hero === hero)
        )
          queued.push({
            hero,
            request: {
              revision,
              choice: choice ?? 0,
              id: `key-${crypto.randomUUID()}`,
              ...(menu
                ? ({ type: "menu", action: { kind: "closeMenu" } } as const)
                : ({ type: "field", action: { kind: "stop" } } as const)),
            },
          });
    if (!this.#cancelFrame)
      this.#cancelFrame = this.time.at(this.time.now() + (this.#frame++ % 3 === 2 ? 34 : 33), () =>
        this.#advance(),
      );
  }

  #advance() {
    this.#cancelFrame = undefined;
    const fields = this.#fields;
    this.#fields = new Map();
    const revisions = [...fields.keys()];
    if (revisions.length === 1 && revisions[0] && !fields.get(revisions[0])?.length)
      return this.decide(revisions[0], []);
    let changes: ReturnType<Rooms["frame"]> = [];
    try {
      changes = this.rooms.frame(fields, this.time.now());
    } catch (error) {
      console.error("Field commit failed", error);
    }
    for (const [i, revision] of revisions.entries()) {
      try {
        for (const change of changes[i] ?? [undefined]) this.#deliver(revision, change);
      } catch (error) {
        console.error("Field delivery failed", error);
      }
    }
  }

  stop() {
    this.#cancelFrame?.();
    this.#cancelFrame = undefined;
    this.#fields.clear();
    for (const cancel of this.#timers.values()) cancel();
    this.#timers.clear();
    this.#social.stop();
    this.#connections.clear();
  }

  #place(c: Connection, seat: Seat) {
    const p = seat.trip?.leader;
    c.body =
      p && running(seat) && !(seat.map >= 40001 && seat.map <= 41505)
        ? { hero: seat.hero, map: seat.map, x: p.x, y: p.y, z: p.z, yaw: p.yaw, moving: p.moving }
        : null;
  }

  #snapshot(room: SavedRoom, seat: Seat) {
    const c = this.#connections.get(seat.hero);
    if (!c || !this.owner(c.peer)) return;
    if (room.revision !== c.revision) this.#schedule(c.revision, Infinity);
    c.revision = room.revision;
    c.map = seat.map;
    this.#place(c, seat);
    const fight = fightFor(room, seat.hero);
    c.fighting = !!fight;
    if (fight) c.body = null;
    c.visit =
      room.seats.length > 1 && !room.seats[0]?.home
        ? room.seats.map((s) => ({ id: s.hero, name: profile(s)?.name || "Hero" }))
        : [];
    c.peer.present?.(room, seat);
    send(c.peer, snapshot(room, seat, this.rooms.grotto(room)));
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
    if (previous) this.#social.forget(previous);
    const member = profile(seat);
    this.#connections.set(hero, {
      peer,
      revision: room.revision,
      map: seat.map,
      visit: [],
      player: { id: hero, name: member?.name ?? "" },
      level: member?.level ?? 0,
      online: false,
      turn: null,
      fighting: false,
      body: null,
      ghosts: [],
      nearby: [],
      allowance: this.messagesPerSecond,
      received: this.time.now(),
      credit: 6,
      last: this.time.now(),
    });
    previous?.peer.close(4002);
    // A replacement pad cannot inherit a held B from its predecessor.
    if (seat.gesture === null) {
      this.decide(room.revision, [
        {
          hero,
          request: {
            type: "field",
            id: `key-${crypto.randomUUID()}`,
            revision: room.revision,
            choice: seat.choice ?? 0,
            action: { kind: "stop" },
          },
        },
      ]);
      return;
    }
    this.#snapshot(room, seat);
    if (room.seats.length > 1) this.#offer(room);
    this.#wake(room, hero);
    this.#finishExits(room);
  }

  disconnect(peer: Peer) {
    const c = this.#connections.get(peer.hero);
    if (c?.peer !== peer) return;
    this.flush(c.revision);
    this.#connections.delete(peer.hero);
    if (![...this.#connections.values()].some((other) => other.revision === c.revision))
      this.#schedule(c.revision, Infinity);
    this.#social.forget(c);
    // A detached fight can outlive its Visit and still need a continue offer.
    if (c.visit.length || c.fighting) {
      const room = this.rooms.open(peer.hero);
      if (room) {
        this.#wake(room);
        this.#offer(room);
        this.#finishExits(room);
      }
    }
    if (c.online) this.#social.refresh();
  }

  // An offer is tied to the current connections and the pending seats.
  // Never reuse it after a reconnect, a new command or a restart.
  #offer(room: SavedRoom) {
    for (const seat of room.seats) {
      const c = this.#connections.get(seat.hero);
      if (!c) continue;
      const fight = offerFight(room, seat.hero);
      const pending = fight && canSkip(fight) ? waiting(fight) : [];
      const blocked = fight
        ? pending.length &&
          pending.every((i) => {
            const hero = required(fight.heroes[i]);
            return !this.#connections.has(hero) || room.seats.some((s) => s.hero === hero && s.departing);
          })
        : room.seats.some((s) => !this.#connections.has(s.hero) && !fightFor(room, s.hero) && !ready(s));
      const wait = !blocked
        ? null
        : JSON.stringify([
            room.revision,
            fight
              ? [fight.heroes, fight.prompt, pending]
              : room.seats
                  .filter((s) => !this.#connections.has(s.hero) && !fightFor(room, s.hero) && !ready(s))
                  .map((s) => [s.hero, s.choice]),
          ]);
      if (c.wait !== wait) {
        c.turn = wait ? crypto.randomUUID() : null;
        c.wait = wait;
      }
    }
    this.#social.refresh();
  }

  resume(c: Connection, turn: string) {
    if (c.turn !== turn) return false;
    const room = this.rooms.open(c.peer.hero);
    if (!room || room.revision !== c.revision) return false;
    const fight = offerFight(room, c.peer.hero);
    const absent = room.seats
      .filter((s) => !this.#connections.has(s.hero) || (fight && s.departing && s.hero !== c.peer.hero))
      .map((s) => s.hero);
    if (!fight) {
      const missing = room.seats.find((s) => absent.includes(s.hero) && !fightFor(room, s.hero) && !ready(s));
      if (!missing) return false;
      // Only a host can dismiss another seat. A guest returns home
      // without advancing the absent host's chapter or counter choice.
      return this.leave(room.seats[0]?.hero === c.peer.hero ? missing.hero : c.peer.hero);
    }
    if (!waiting(fight).every((i) => absent.includes(fight.heroes[i] ?? ""))) return false;
    this.decide(room.revision, [
      {
        hero: c.peer.hero,
        request: { type: "skip", revision: room.revision, id: turn, absent, prompt: fight.prompt },
      },
    ]);
    return true;
  }

  // Show the current Hero alongside progress from the last save. Only
  // the owner can inspect individual maps and their discoverers.
  card(peer: Peer, own: boolean) {
    const owner = this.owner(peer);
    if (!owner) return;
    const seat = this.rooms.open(peer.hero)?.seats.find((s) => s.hero === peer.hero);
    const hero = seat && profile(seat);
    if (!hero) return;
    const save = this.#accounts.hero(owner, peer.hero)?.save;
    const collection = save ? readCollection(save) : null;
    if (own || !collection) return { hero, collection };
    const maps = {
      held: collection.maps.length,
      cleared: collection.maps.filter((m) => m.state === "cleared").length,
    };
    return { hero, collection: { ...collection, maps } };
  }

  visible(peer: Peer, hero: string) {
    const viewer = this.#connections.get(peer.hero);
    const other = this.#connections.get(hero);
    return viewer?.peer === peer && !!other && other.map === viewer.map && viewer.nearby.includes(other);
  }

  // Only Social can select neighbours. Recheck that each connection still
  // occupies this place and a different room before reading its public pose.
  nearby(peer: Peer, room: SavedRoom, map: string) {
    const viewer = this.#connections.get(peer.hero);
    const actors: FieldActor[] = [];
    if (!viewer?.body || viewer.peer !== peer) return actors;
    for (const id of viewer.ghosts) {
      const other = this.#connections.get(id);
      if (
        !other?.body ||
        other.body.map !== viewer.body.map ||
        room.seats.some((s) => s.hero === id) ||
        !viewer.nearby.includes(other)
      )
        continue;
      const actor = other.peer.figure?.(map);
      if (actor) actors.push(actor);
    }
    return actors;
  }

  owner(peer: Peer) {
    if (this.#connections.get(peer.hero)?.peer !== peer) return;
    const owner = this.#accounts.authenticate(peer.token);
    if (owner && this.#friends.owner(peer.hero) === owner) return owner;
    this.disconnect(peer);
    peer.close(4001);
  }

  // Invitation eligibility belongs to the caller. Never take a seat id from an action.
  join(host: string, guest: string) {
    for (const hero of [host, guest]) {
      const current = this.#connections.get(hero);
      if (current) this.flush(current.revision);
    }
    const room = this.rooms.join(host, guest);
    const c = this.#connections.get(guest);
    if (c) this.#social.forget(c);
    this.changed(room);
    this.#social.refresh();
  }

  leave(guest: string, request?: ExitVisit) {
    const revision = this.#connections.get(guest)?.revision ?? this.rooms.open(guest)?.revision;
    if (revision) this.flush(revision);
    const groups = this.rooms.leave(guest, request);
    if (!groups.length) {
      const room = this.rooms.open(guest);
      if (room?.fights.length) this.#offer(room);
      return false;
    }
    for (const room of groups) this.changed(room);
    this.#social.refresh();
    return true;
  }

  changed(room: SavedRoom) {
    for (const seat of room.seats) this.#snapshot(room, seat);
    this.#offer(room);
    this.#wake(room);
  }

  #finishExits(room: SavedRoom) {
    for (const seat of room.seats)
      if (seat.departing && !fightFor(room, seat.hero) && this.leave(seat.hero) && !seat.home) break;
  }

  receive(peer: Peer, text: string | Buffer) {
    const { hero } = peer;
    const c = this.#connections.get(hero);
    if (c?.peer !== peer) return;
    const now = this.time.now();
    const rate = this.messagesPerSecond;
    c.allowance = Math.min(rate, c.allowance + (now - c.received) * (rate / 1000)) - 1;
    c.received = now;
    if (c.allowance < 0) {
      this.disconnect(peer);
      return peer.close(1008);
    }
    const owner = this.owner(peer);
    if (!owner) return;
    const request = parse(text);
    if (!request) return peer.close(1008);
    const walks = this.#fields.get(c.revision);
    if (walks && request.type === "walk" && !walks.some((d) => d.hero === hero)) {
      walks.push({ hero, request });
      return;
    }
    this.flush(c.revision);
    if (request.type === "leave" || !("revision" in request)) {
      try {
        this.#social.receive(c, owner, request);
      } catch (error) {
        console.error("Social request failed", error);
        this.disconnect(peer);
        peer.close(4003);
      }
      return;
    }
    this.decide(c.revision, [{ hero, request, language: peer.language }]);
  }

  // Preserve order if a second request or a disconnect beats the next tick.
  flush(revision: string) {
    const walks = this.#fields.get(revision);
    // Automatic input release belongs to the next tick, even if a duplicate
    // request or a social action flushes outstanding movement first.
    if (!walks?.length) return;
    const pending = walks.filter((d) => d.request.type === "walk");
    if (pending.length) {
      this.#fields.set(
        revision,
        walks.filter((d) => d.request.type !== "walk"),
      );
      this.decide(revision, pending);
    }
  }

  decide(revision: string, actions: readonly Decision[]) {
    let change: ReturnType<Rooms["commit"]>;
    try {
      change = this.rooms.commit(revision, actions, this.time.now());
    } catch (error) {
      console.error("Room commit failed", error);
    }
    this.#deliver(revision, change);
  }

  #deliver(revision: string, change: ReturnType<Rooms["commit"]>) {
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
    if (change.others) {
      this.#schedule(revision, Infinity);
      for (const group of [room, ...change.others]) this.changed(group);
      for (const [hero, reply] of replies) {
        const c = this.#connections.get(hero);
        if (c) send(c.peer, reply);
      }
      this.#social.refresh();
      return;
    }
    this.#wake(room);
    if (events.some((event) => event.kind === "dismissed")) this.#social.scheduleInn();
    if (
      events.length &&
      events.some(
        (e) =>
          e.kind === "answered" ||
          (e.kind === "moved" && e.changed) ||
          (room.seats[0]?.trip && (e.kind === "purchase" || e.kind === "dismissed")),
      )
    ) {
      for (const seat of room.seats) {
        this.#snapshot(room, seat);
        const c = this.#connections.get(seat.hero),
          reply = replies.get(seat.hero);
        if (c && reply) send(c.peer, reply);
      }
      this.#offer(room);
      this.#finishExits(room);
      return;
    }
    let refresh = false;

    for (const s of room.seats) {
      const c = this.#connections.get(s.hero);
      if (c?.revision !== revision || !this.owner(c.peer)) continue;
      if (c.map !== s.map) {
        c.map = s.map;
        refresh = true;
      }
      if (!c.fighting) {
        this.#place(c, s);
        if (events.length) c.peer.present?.(room, s);
      }
      const field = fieldView(room, s);
      let cursor = room.cursor - events.length;
      for (const event of events) {
        const detail =
          field && event.kind === "moved" && event.hero === s.hero
            ? { ...event, field }
            : event.kind === "refused"
              ? { kind: event.kind, hero: event.hero }
              : event.kind !== "purchase"
                ? event
                : event.hero === s.hero
                  ? { ...event, inventory: inventory(s) }
                  : { hero: event.hero, kind: "private" as const };
        send(c.peer, { type: "event", revision, cursor: ++cursor, ...detail } satisfies Update);
      }
      const reply = replies.get(s.hero);
      if (reply) send(c.peer, reply);
      if (s.trip) this.#social.ghosts(c);
    }
    if (refresh) this.#social.refresh();
    this.#finishExits(room);
  }
}
