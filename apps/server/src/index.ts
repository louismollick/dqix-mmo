import { verifyToken } from "@clerk/backend";
import { MapId } from "@dqix-mmo/protocol";
import { VisitCode } from "@dqix-mmo/protocol/visit";
import type { Env } from "./env";
import { serveToolchain, TOOLCHAIN_ROUTE } from "./toolchain";

export { MapRoom } from "./map-room";
export { VisitRoom } from "./visit-room";

const MAP_WS = /^\/api\/maps\/(\d+)\/ws$/;
const VISIT_WS = /^\/api\/visits\/([^/]+)\/ws$/;

/**
 * Routes:
 *   GET /api/maps/:map/ws?channel=N&token=JWT   WebSocket into that Map Channel's room
 *   GET /api/visits/:code/ws?token=JWT           WebSocket into that Visit's room
 *   GET /toolchain/:version/:path                the toolchain bundle, from R2 (toolchain.ts)
 * Everything else is the website (static assets, see wrangler.jsonc).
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
      if (!(await authenticate(url.searchParams.get("token"), env)))
        return new Response("sign in first", { status: 401 });
      return env.VISIT_ROOM.get(env.VISIT_ROOM.idFromName(code.data)).fetch(req);
    }
    const m = url.pathname.match(MAP_WS);
    if (!m) return new Response("not found", { status: 404 });

    const map = MapId.safeParse(Number(m[1]));
    const channel = Number(url.searchParams.get("channel") ?? "1");
    if (!map.success || !Number.isInteger(channel) || channel < 1 || channel > 99) {
      return new Response("bad map or channel", { status: 400 });
    }
    const userId = await authenticate(url.searchParams.get("token"), env);
    if (!userId) return new Response("sign in first", { status: 401 });

    const room = env.MAP_ROOM.get(env.MAP_ROOM.idFromName(`${map.data}:${channel}`));
    const fwd = new Request(req);
    fwd.headers.set("X-User-Id", userId);
    fwd.headers.set("X-Channel", String(channel));
    return room.fetch(fwd);
  },
} satisfies ExportedHandler<Env>;

/**
 * The account behind a connection: the Clerk user id from a session token.
 * Without CLERK_SECRET_KEY (local dev, or a self-hosted server that wants no
 * accounts), every connection gets a fresh anonymous id.
 */
async function authenticate(token: string | null, env: Env): Promise<string | null> {
  if (!env.CLERK_SECRET_KEY) return `anon-${crypto.randomUUID()}`;
  if (!token) return null;
  try {
    const payload = await verifyToken(token, { secretKey: env.CLERK_SECRET_KEY });
    return payload.sub;
  } catch {
    return null;
  }
}
