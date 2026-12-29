import type { RoomMessage, RoomRequest, RoomSocial, RoomView } from "@dqix/wire/room";

type Transport = { send: (text: string) => void; close: () => void };

// A snapshot already includes all effects through its cursor. Keep one unconfirmed
// decision across reconnects and resend its original revision and id.
export class RoomClient {
  view: RoomView | undefined;
  pending: RoomRequest | undefined;
  #socket: Transport | undefined;
  constructor(
    readonly hero: string,
    private notify: (message: RoomMessage) => void,
  ) {}

  attach(socket: Transport) {
    this.#socket = socket;
    this.view = undefined;
    const reset = () => {
      this.#socket = undefined;
      this.view = undefined;
      socket.close();
    };
    return (text: string) => {
      if (socket !== this.#socket) return;
      const message: RoomMessage = JSON.parse(text);
      const view = this.view;
      if (message.type === "snapshot") {
        if (message.you !== this.hero) return reset();
        if (view?.revision === message.revision && message.cursor <= view.cursor) return;
        this.view = message;
        this.retry();
      } else if (message.type === "event") {
        if (!view || view.revision !== message.revision) return reset();
        if (message.cursor <= view.cursor) return;
        if (message.cursor !== view.cursor + 1) return reset();
        view.cursor = message.cursor;
        if (message.kind === "purchase") view.inventory = message.inventory;
        if (message.kind === "moved") {
          const seat = view.seats.find((s) => s.hero === message.hero);
          if (!seat) return reset();
          seat.x = message.x;
        }
      } else if (message.type === "receipt") {
        if (!view || this.pending?.id !== message.id) return;
        if (message.revision === view.revision && message.cursor > view.cursor) return reset();
        this.pending = undefined;
      }
      this.notify(message);
    };
  }

  connect(socket: WebSocket) {
    const receive = this.attach(socket);
    socket.onmessage = (event) => receive(event.data);
    socket.addEventListener("close", () => {
      if (this.#socket !== socket) return;
      this.#socket = undefined;
      this.view = undefined;
    });
  }

  social(action: RoomSocial) {
    if (this.view) this.#socket?.send(JSON.stringify(action));
  }

  act(request: RoomRequest) {
    if (this.pending || request.revision !== this.view?.revision) throw Error("No current choice");
    this.pending = request;
    this.retry();
  }

  retry() {
    if (this.pending) this.#socket?.send(JSON.stringify(this.pending));
  }
}
