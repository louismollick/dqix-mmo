import { Accounts, externalDatabase, SESSION_SECONDS } from "../accounts.ts";
import { type Peer, Sessions } from "./session.ts";
import type { Rooms } from "./store.ts";

// Loopback entry for the new protocol. The public server still owns the live site.
export function start(rooms: Rooms, port = 0, messagesPerSecond?: number) {
  const accounts = new Accounts(rooms.db);
  const sessions = new Sessions(rooms, undefined, messagesPerSecond);
  const server = Bun.serve<{ hero: string; token: string; peer?: Peer }>({
    hostname: "127.0.0.1",
    port,
    maxRequestBodySize: 512,
    async fetch(request, server) {
      const url = new URL(request.url);
      if (
        request.headers.get("origin") !== server.url.origin ||
        request.headers.get("host") !== server.url.host
      )
        return new Response(null, { status: 403 });
      if (request.method === "POST" && url.pathname === "/api/session" && !externalDatabase(rooms.db)) {
        const token = accounts.signIn((await request.text()).trim());
        return token
          ? new Response(null, {
              status: 204,
              headers: {
                "Set-Cookie": `session=${token}; HttpOnly; SameSite=Strict; Path=/; Max-Age=${SESSION_SECONDS}`,
              },
            })
          : new Response(null, { status: 401 });
      }
      const token = new Bun.CookieMap(request.headers.get("cookie") ?? "").get("session") ?? "";
      const hero = url.searchParams.get("hero");
      if (hero && url.pathname === "/game" && server.upgrade(request, { data: { hero, token } })) return;
      return new Response(null, { status: 404 });
    },
    websocket: {
      maxPayloadLength: 1024,
      backpressureLimit: 512 << 10,
      closeOnBackpressureLimit: true,
      open(ws) {
        const peer: Peer = {
          hero: ws.data.hero,
          token: ws.data.token,
          send(text) {
            if (!ws.send(text)) ws.close(4003);
          },
          close(code) {
            ws.close(code);
          },
        };
        ws.data.peer = peer;
        try {
          sessions.connect(peer);
        } catch {
          ws.close(4003);
        }
      },
      message(ws, text) {
        if (ws.data.peer) sessions.receive(ws.data.peer, text);
      },
      close(ws) {
        if (ws.data.peer) sessions.disconnect(ws.data.peer);
      },
    },
  });
  return {
    sessions,
    url: server.url,
    stop() {
      sessions.stop();
      return server.stop(true);
    },
  };
}
