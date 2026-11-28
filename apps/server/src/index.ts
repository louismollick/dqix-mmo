import { verifyToken } from "@clerk/backend";
import { AnonId, MapId } from "@dqix-mmo/protocol";
import { SOCIAL_PATH } from "@dqix-mmo/protocol/social";
import { VisitCode } from "@dqix-mmo/protocol/visit";
import type { Env } from "./env";
import { serveToolchain, TOOLCHAIN_ROUTE } from "./toolchain";

export { MapRoom } from "./map-room";
export { SocialRoom } from "./social-room";
export { VisitRoom } from "./visit-room";

const MAP_WS = /^\/api\/maps\/(\d+)\/ws$/;
const VISIT_WS = /^\/api\/visits\/([^/]+)\/ws$/;

/**
 * Routes:
 *   GET /api/maps/:map/ws?channel=N&token=JWT   WebSocket into that Map Channel's room
 *   GET /api/social/ws?token=JWT                WebSocket into the Social room (Parties, whispers)
 *   GET /api/visits/:code/ws?token=JWT          WebSocket into that Visit's room
 *   GET /toolchain/:version/:path               the toolchain bundle, from R2 (toolchain.ts)
 * Everything else is the website (static assets, see wrangler.jsonc).
 * Without accounts, every socket also takes `anon=ID` (AnonId).
 */
export default {
  async fetch(req: Request, env: Env): Promise<Response> {
    const url = new URL(req.url);
    const tc = url.pathname.match(TOOLCHAIN_ROUTE);
    if (tc?.[1] && req.method === "GET") return serveToolchain(tc[1], env.TOOLCHAIN);
    const v = url.pathname.match(VISIT_WS);
    if (v) {
      const code = VisitCode.safeParse(v[1]);
      if (!code.success) return new Response("bad Visit code", { status: 400 });
      const player = await playerId(url, env);
      if (!player) return new Response("sign in first", { status: 401 });
      return env.VISIT_ROOM.get(env.VISIT_ROOM.idFromName(code.data)).fetch(withPlayer(req, player));
    }
    if (url.pathname === SOCIAL_PATH) {
      const player = await playerId(url, env);
      if (!player) return new Response("sign in first", { status: 401 });
      // One room for everyone online: see social-room.ts.
      return env.SOCIAL_ROOM.get(env.SOCIAL_ROOM.idFromName("world")).fetch(withPlayer(req, player));
    }
    const m = url.pathname.match(MAP_WS);
    if (!m) return new Response("not found", { status: 404 });

    const map = MapId.safeParse(Number(m[1]));
    const channel = Number(url.searchParams.get("channel") ?? "1");
    if (!map.success || !Number.isInteger(channel) || channel < 1 || channel > 99) {
      return new Response("bad map or channel", { status: 400 });
    }
    const player = await playerId(url, env);
    if (!player) return new Response("sign in first", { status: 401 });

    const room = env.MAP_ROOM.get(env.MAP_ROOM.idFromName(`${map.data}:${channel}`));
    const fwd = withPlayer(req, player);
    fwd.headers.set("X-Channel", String(channel));
    return room.fetch(fwd);
  },
} satisfies ExportedHandler<Env>;

/** The request for a room, with the player it is from (rooms trust this header; only the Worker reaches them). */
function withPlayer(req: Request, player: string): Request {
  const fwd = new Request(req);
  fwd.headers.set("X-Player", player);
  return fwd;
}

/**
 * The account behind a connection: the Clerk user id from a session token.
 * Without CLERK_SECRET_KEY (local dev, or a self-hosted server that wants no
 * accounts), the tab's own `anon` id, or a fresh one.
 */
async function authenticate(url: URL, env: Env): Promise<string | null> {
  if (!env.CLERK_SECRET_KEY) {
    const anon = AnonId.safeParse(url.searchParams.get("anon"));
    return `anon-${anon.success ? anon.data : crypto.randomUUID()}`;
  }
  const token = url.searchParams.get("token");
  if (!token) return null;
  try {
    const payload = await verifyToken(token, { secretKey: env.CLERK_SECRET_KEY });
    return payload.sub;
  } catch {
    return null;
  }
}

/** The player's public id (PlayerId): 16 hex digits of a hash of their account. */
async function playerId(url: URL, env: Env): Promise<string | null> {
  const account = await authenticate(url, env);
  if (!account) return null;
  const hash = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(account));
  return [...new Uint8Array(hash, 0, 8)].map((b) => b.toString(16).padStart(2, "0")).join("");
}
