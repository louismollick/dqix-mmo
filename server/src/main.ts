/** The server, for trying the game out: everybody who connects gets a game of their own from a save file. */
import { readFileSync } from "node:fs";
import { ArtIndex } from "@dqix/wire/art";
import { type ClientMessage, FRAME_MS } from "@dqix/wire/messages";
import { Encoder } from "@dqix/wire/stream";
import type { ServerWebSocket } from "bun";
import { Console, type Input, loadProgram } from "./console.ts";
import { shownBy } from "./picture.ts";

const {
  DQIX_ROM = "rom/dqix.nds",
  DQIX_SAVES = "rom/saves",
  DQIX_SITE = "client/dist",
  PORT = "8080",
} = process.env;
const program = loadProgram(`${import.meta.dirname}/../../game/build`, DQIX_ROM);
const art = new ArtIndex(program.rom);

/** Pictures wait on our side while this much hasn't left yet, in bytes. */
const MOST_WAITING = 64 << 10;

class Session {
  readonly game: Console;
  readonly #encoder = new Encoder(art);
  input: Input = { buttons: 0 };
  inputNumber = 0;
  frame = 0;
  #sound: Console["sound"]["messages"] = [];

  constructor(save: string | null) {
    const bytes = save && /^[\w-]+$/.test(save) ? readFileSync(`${DQIX_SAVES}/${save}.sav`) : undefined;
    this.game = new Console(program, {
      bootTime: Math.floor(Date.now() / 1000),
      ...(bytes && { save: bytes }),
    });
  }

  listen() {
    this.#sound = [{ type: "state", state: this.game.sound.state.driver }];
  }

  tick(socket: ServerWebSocket<Session>) {
    this.game.frame(this.input);
    this.frame++;
    this.#sound.push(...this.game.sound.messages);
    if (socket.getBufferedAmount() > MOST_WAITING) return;
    socket.send(this.#encoder.encode(shownBy(this.game, this.frame), this.#sound, this.inputNumber), true);
    this.#sound = [];
  }
}

const sockets = new Set<ServerWebSocket<Session>>();

Bun.serve<Session>({
  port: Number(PORT),
  async fetch(request, server) {
    const { pathname, searchParams } = new URL(request.url);
    if (pathname === "/game") {
      const data = new Session(searchParams.get("save"));
      return server.upgrade(request, { data }) ? undefined : new Response("not a WebSocket", { status: 400 });
    }
    const path = pathname === "/" ? "/index.html" : pathname;
    const file = Bun.file(`${DQIX_SITE}${path}`);
    return !path.includes("..") && (await file.exists())
      ? new Response(file)
      : new Response("", { status: 404 });
  },
  websocket: {
    perMessageDeflate: { compress: "32KB", decompress: false },
    open: (socket) => void sockets.add(socket),
    close: (socket) => void sockets.delete(socket),
    message(socket, text) {
      const message: ClientMessage = JSON.parse(String(text));
      const session = socket.data;
      if (message.type === "listen") session.listen();
      else {
        session.input = { buttons: message.buttons, touch: message.touch };
        session.inputNumber = message.number;
      }
    },
  },
});
console.log(`http://localhost:${PORT}`);

let next = performance.now();
function tick() {
  for (const socket of sockets) socket.data.tick(socket);
  next = Math.max(next + FRAME_MS, performance.now() - 100);
  setTimeout(tick, Math.max(0, next - performance.now()));
}
tick();
