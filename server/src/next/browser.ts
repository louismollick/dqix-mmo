import { buttonYaw, stickYaw } from "@dqix/rom/walk";
import type { ActionReply, ClientMessage } from "@dqix/wire/messages";
import type { RoomMessage, RoomRequest } from "@dqix/wire/room";
import { Encoder, type Shown } from "@dqix/wire/stream";
import { running } from "@dqix/world/fields";
import { Hero } from "@dqix/world/hero";
import type { Seat } from "@dqix/world/room";
import { parseMessage } from "../input.ts";
import { FieldProjection, vitals } from "./field.ts";
import type { World } from "./load.ts";
import { Offers } from "./menu.ts";
import type { Peer, Sessions } from "./session.ts";
import type { SavedRoom } from "./store.ts";

const blank = { memory: new Uint8Array(), drawing: new Uint32Array(), drawingNumber: 0, movie: null };
type Press = Extract<ClientMessage, { type: "input" }>;

export class Browser implements Peer {
  readonly hero: string;
  readonly token: string;
  readonly language: number;
  #encoder: Encoder;
  #field: FieldProjection;
  #frame = 0;
  #shown?: Shown;
  #room?: SavedRoom;
  #seat?: Seat;
  #held?: Press;
  #walking = false;
  #offers: Offers;
  #menus = false;
  #pending: string | undefined;
  constructor(
    world: World,
    private sessions: Sessions,
    connection: { hero: string; token: string; language: number },
    private write: (message: string | Uint8Array) => void,
    readonly close: (code: number) => void,
  ) {
    this.hero = connection.hero;
    this.token = connection.token;
    this.language = connection.language;
    this.#field = new FieldProjection(world.places);
    this.#encoder = new Encoder(world.art);
    this.#offers = new Offers(world, this.language);
  }
  stop() {
    this.sessions.disconnect(this);
  }
  // Only public social events and replies pass through. The room's internal
  // snapshots, events and ghost records never go to this socket.
  send(text: string) {
    const event: RoomMessage = JSON.parse(text);
    switch (event.type) {
      case "line":
      case "roster":
      case "notice":
      case "dismiss":
      case "ask":
        this.write(text);
        break;
      case "receipt":
        if (event.id === this.#pending && this.#seat) {
          this.#pending = undefined;
          this.offer(this.#seat, {
            type: "actionReply",
            id: event.id,
            ...(event.reason && { reason: event.reason }),
          });
          return;
        }
        if (event.id.startsWith("key-")) return;
        this.reply(event.id, event.reason);
        break;
    }
  }
  private reply(id: string, reason?: ActionReply["reason"]) {
    this.write(JSON.stringify({ type: "actionReply", id, ...(reason && { reason }) } satisfies ActionReply));
  }
  private offer(seat: Seat, reply?: ActionReply) {
    if (!this.#menus || this.#pending) return;
    const offer = this.#offers.update(
      seat,
      Hero.read(seat.slot),
      !!running(seat) && !this.#room?.fight,
      reply,
    );
    if (offer) this.write(JSON.stringify(offer));
  }
  present(room: SavedRoom, seat: Seat) {
    this.#room = room;
    this.#seat = seat;
    if (!seat.trip) return this.close(4003);
    const h = Hero.read(seat.slot),
      accepted = this.#held?.number ?? 0;
    const free = !!running(seat) && !room.fight;
    this.offer(seat);
    const facts = this.#field.project(h, seat.trip, accepted, free);
    this.#shown = {
      ...blank,
      frame: this.#frame,
      scene: {
        screen: "field",
        map: facts.place.map,
        place: seat.map,
        english: this.language === 1,
        vitals: { members: vitals(h), battle: !!room.fight, active: -1 },
      },
      field: {
        facts,
        step: false,
        language: this.language,
        fade: 0,
        hud: true,
        map: !room.fight,
        accepted,
        locked: !free,
      },
    };
    this.draw();
  }
  private draw() {
    if (!this.#shown) return;
    this.#shown.frame = ++this.#frame;
    this.write(this.#encoder.encode(this.#shown, [], this.#held?.number ?? 0));
  }
  private request(request: RoomRequest) {
    this.sessions.receive(this, JSON.stringify(request));
  }
  private input(press: Press, renew = false) {
    const seat = this.#seat,
      room = this.#room;
    if (!seat || !room) return;
    const before = this.#held;
    if (!renew && before && press.number <= before.number) return;
    this.#held = press;
    const edge = press.buttons & ~(before?.buttons ?? 0);
    const base = { id: `key-${crypto.randomUUID()}`, revision: room.revision };
    if (room.fight || !running(seat)) return;
    if (edge & 1) return this.request({ ...base, type: "field", action: { kind: "examine" } });
    if (press.buttons & 240 && !(press.buttons & 2)) {
      const yaw = press.angle === undefined ? buttonYaw(press.buttons) : stickYaw(press.angle);
      const direction = (yaw + (this.#shown?.field?.facts.steering ?? 0) + 25736) % 25736;
      this.#walking = true;
      return this.request({ ...base, type: "walk", direction, steps: 10 });
    }
    if (this.#walking) {
      this.#walking = false;
      this.request({ ...base, type: "field", action: { kind: "stop" } });
    }
  }
  receive(text: string | Buffer) {
    const m = parseMessage(text);
    if (!m) return this.close(1008);
    switch (m.type) {
      case "input":
        return this.input(m);
      case "heartbeat":
        if (m.held && this.#held) return this.input(this.#held, true);
        if (this.sessions.owner(this)) this.draw();
        return;
      case "menus":
        this.#menus = true;
        if (this.#seat) this.offer(this.#seat);
        return;
      case "menu": {
        if (!this.#room || !this.sessions.owner(this)) return;
        const old = this.sessions.rooms.receipt(this.hero, m.id);
        if (old) return this.reply(m.id, old.reason);
        if (m.revision !== this.#offers.revision) return this.reply(m.id, "stale");
        this.#pending = m.id;
        return this.request({ ...m, revision: this.#room.revision });
      }
      case "listen":
      case "skip":
      case "inspect":
        return;
      case "createHero":
      case "invalidAction":
      case "pick":
      case "advance":
      case "choose":
      case "submitTurn":
      case "flee":
      case "battleMenu":
        return this.reply(m.id, "invalid");
      default:
        this.sessions.receive(this, text);
    }
  }
}
