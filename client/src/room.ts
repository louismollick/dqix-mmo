import type { RoomMessage, RoomRequest, RoomSocial, RoomView } from "@dqix/wire/room";

type Direction = Extract<RoomRequest, { type: "walk" }>["direction"];
type Transport = { send: (text: string) => void; close: () => void };

function blocked(view: RoomView) {
  return view.menu || view.fight || view.prompt || view.pendingMap;
}

// A snapshot already includes all effects through its cursor. Keep one unconfirmed
// decision across reconnects and resend its original revision and id.
export class RoomClient {
  view: RoomView | undefined;
  pending: RoomRequest | undefined;
  #socket: Transport | undefined;
  #pressed = new Set<Direction>();
  #held: Direction | undefined;
  #step: string | undefined;
  constructor(
    readonly hero: string,
    private notify: (message: RoomMessage) => void,
  ) {}

  attach(socket: Transport) {
    this.drop();
    this.#socket = socket;
    const reset = () => {
      this.drop();
      socket.close();
    };
    return (text: string) => {
      if (socket !== this.#socket) return;
      const message: RoomMessage = JSON.parse(text);
      const view = this.view;
      if (message.type === "snapshot") {
        if (message.you !== this.hero) return reset();
        if (view?.revision === message.revision && message.cursor <= view.cursor) return;
        if (view?.revision !== message.revision || blocked(message) || blocked(view)) this.changePage();
        this.view = message;
        this.retry();
      } else if (message.type === "event") {
        if (!view || view.revision !== message.revision) return reset();
        if (message.cursor <= view.cursor) return;
        if (message.cursor !== view.cursor + 1) return reset();
        view.cursor = message.cursor;
        if (message.kind === "dismissed" && view.guests)
          view.guests = view.guests.filter((n) => n !== message.number);
        if (message.kind === "purchase") view.inventory = message.inventory;
        if (message.kind === "moved") {
          const seat = view.seats.find((s) => s.hero === message.hero);
          if (!seat) return reset();
          seat.x = message.x;
          if (message.field) view.field = message.field;
          if (message.map !== undefined) seat.map = message.map;
          if (message.y !== undefined)
            Object.assign(seat, { y: message.y, z: message.z, yaw: message.yaw, moving: message.moving });
          if (message.hero === this.hero) this.#step = undefined;
        }
      } else if (message.type === "receipt") {
        if (!view || this.pending?.id !== message.id) return;
        if (message.revision === view.revision && message.cursor > view.cursor) return reset();
        if (message.reason && this.pending.type === "walk") this.changePage();
        this.pending = undefined;
      }
      this.notify(message);
      this.#repeat();
    };
  }

  connect(socket: WebSocket) {
    const receive = this.attach(socket);
    socket.onmessage = (event) => receive(event.data);
    socket.addEventListener("close", () => {
      if (this.#socket !== socket) return;
      this.drop();
    });
  }

  // Auto-repeat follows committed movement, never the keyboard repeat rate.
  // Leave held keys latched across a page change until the physical key-up.
  hold(direction: Direction) {
    if (this.#pressed.has(direction)) return;
    this.#pressed.add(direction);
    if (!this.view || blocked(this.view)) return;
    this.#held = direction;
    this.#repeat();
  }

  release(direction: Direction) {
    this.#pressed.delete(direction);
    if (this.#held === direction) this.#held = undefined;
  }

  changePage() {
    this.#held = undefined;
    // A held direction expires with its page. Only deliberate choices
    // survive a reconnect and retry against the old revision.
    if (this.pending?.id === this.#step) this.pending = undefined;
    this.#step = undefined;
  }

  drop() {
    this.changePage();
    this.#socket = undefined;
    this.view = undefined;
  }

  #repeat() {
    if (!this.view || this.pending || this.#step || this.#held === undefined) return;
    this.#step = crypto.randomUUID();
    this.act({ type: "walk", revision: this.view.revision, id: this.#step, direction: this.#held, steps: 1 });
  }

  social(action: RoomSocial | { type: "leave" }) {
    if (!this.view) return;
    if (action.type === "leave" && !("id" in action))
      action = { ...action, id: crypto.randomUUID(), revision: this.view.revision };
    this.#socket?.send(JSON.stringify(action));
  }

  act(request: RoomRequest) {
    if (this.pending || request.revision !== this.view?.revision) throw Error("No current choice");
    this.pending =
      this.view.choice !== undefined &&
      (request.type === "field" || request.type === "menu" || request.type === "dismissGuest")
        ? { choice: this.view.choice, ...request }
        : request;
    this.retry();
  }

  retry() {
    if (this.pending) this.#socket?.send(JSON.stringify(this.pending));
  }
}
