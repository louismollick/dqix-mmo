import { verifyToken } from "@clerk/backend";
import { AnonId, MapId } from "@dqix-mmo/protocol";
import { DQVC_WEEK_HEADER, dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { HEROES_PATH, LEASE_HEADER, PORTRAIT_MAX } from "@dqix-mmo/protocol/heroes";
import { REGISTRY_PATH } from "@dqix-mmo/protocol/registry";
import { SAVE_SIZE } from "@dqix-mmo/protocol/save";
import {
  SHADOW_PATH,
  SHADOW_SECRET_HEADER,
  SHADOW_TICKET_HEADER,
  SHADOW_URL_HEADER,
  signTicket,
  TICKET_MS,
  verifyTicket,
} from "@dqix-mmo/protocol/shadow";
import { ONLINE_PATH, type OnlineNow, SOCIAL_PATH } from "@dqix-mmo/protocol/social";
import { VisitCode } from "@dqix-mmo/protocol/visit";
import { COLLECTION_ROUTE, serveCollection } from "./collection";
import { type Env, shadowOn } from "./env";
import { serveRegistry } from "./registry";
import { serveToolchain, TOOLCHAIN_ROUTE } from "./toolchain";

export { Account } from "./account";
export { MapRoom } from "./map-room";
export { Registry } from "./registry";
export { SocialRoom } from "./social-room";
export { VisitRoom } from "./visit-room";

const MAP_WS = /^\/api\/maps\/(\d+)\/ws$/;
const VISIT_WS = /^\/api\/visits\/([^/]+)\/ws$/;

/**
 * Routes:
 *   GET /api/maps/:map/ws?channel=N&token=JWT   WebSocket into that Map Channel's room
 *   GET /api/social/ws?token=JWT                WebSocket into the Social room (Parties, whispers)
 *   GET /api/visits/:code/ws?token=JWT          WebSocket into that Visit's room
 *   /api/heroes...?token=JWT                    the account's Heroes and saves (heroes())
 *   GET /api/collections/:player/:hero?token=JWT a Hero's collection (collection.ts)
 *   GET /api/registry?token=JWT                 the treasure-map registry (registry.ts)
 *   GET /api/online                             who's playing, for the landing page (no sign-in)
 *   /api/shadow/...?ticket=T                    the shadow host's: a session's saves (shadow())
 *   /api/admin/...                              the admin's: putting a save back (admin())
 *   GET /toolchain/:version/:path               the toolchain bundle, from R2 (toolchain.ts)
 *   /api/ph/...                                 PostHog's ingestion (toPostHog)
 * Everything else is the website (static assets, see wrangler.jsonc).
 * Without accounts, every socket also takes `anon=ID` (AnonId).
 */
export default {
  async fetch(req: Request, env: Env): Promise<Response> {
    const url = new URL(req.url);
    if (url.pathname.startsWith(`${POSTHOG_PATH}/`)) return toPostHog(req, url);
    const tc = url.pathname.match(TOOLCHAIN_ROUTE);
    if (tc?.[1] && req.method === "GET") return serveToolchain(tc[1], env.TOOLCHAIN);
    if (url.pathname === HEROES_PATH || url.pathname.startsWith(`${HEROES_PATH}/`))
      return heroes(req, url, env);
    const c = url.pathname.match(COLLECTION_ROUTE);
    if (c && req.method === "GET") {
      const player = await playerId(url, env);
      return player ? serveCollection(c, player, env) : new Response("sign in first", { status: 401 });
    }
    if (url.pathname === REGISTRY_PATH && req.method === "GET")
      return (await playerId(url, env))
        ? serveRegistry(url, env)
        : new Response("sign in first", { status: 401 });
    if (url.pathname.startsWith(`${SHADOW_PATH}/`)) return shadow(req, url, env);
    if (url.pathname.startsWith("/api/admin/")) return admin(req, url, env);
    const v = url.pathname.match(VISIT_WS);
    if (v) {
      const code = VisitCode.safeParse(v[1]);
      if (!code.success) return new Response("bad Visit code", { status: 400 });
      const player = await playerId(url, env);
      if (!player) return new Response("sign in first", { status: 401 });
      return env.VISIT_ROOM.get(env.VISIT_ROOM.idFromName(code.data)).fetch(withPlayer(req, player));
    }
    if (url.pathname === ONLINE_PATH && req.method === "GET")
      return Response.json(await online(env), {
        headers: { "Cache-Control": `public, max-age=${ONLINE_FRESH_S}` },
      });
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

/** How stale GET /api/online may be (s): a landing page's worth. */
const ONLINE_FRESH_S = 15;
/** Its last answer, kept by this isolate (the edge doesn't cache a Worker's own responses). */
let lastOnline: { at: number; value: OnlineNow } | null = null;

/**
 * Who's playing, for the landing page: the Social room's answer, asked at
 * most once per ONLINE_FRESH_S per isolate, since that room is the one
 * every whisper and ask goes through and this needs no sign-in.
 */
async function online(env: Env): Promise<OnlineNow> {
  const now = Date.now();
  if (lastOnline && now - lastOnline.at < ONLINE_FRESH_S * 1000) return lastOnline.value;
  const value = await env.SOCIAL_ROOM.get(env.SOCIAL_ROOM.idFromName("world")).online();
  lastOnline = { at: now, value };
  return value;
}

const POSTHOG_PATH = "/api/ph";

/**
 * The page's error reports and feedback (apps/web/src/report.ts), on to
 * PostHog: through our own domain, as ad blockers drop requests to PostHog's.
 * Without the page's cookies (its Clerk session stays here). POSTs only, and
 * always to PostHog's host: nothing a link opens is served from ours.
 */
async function toPostHog(req: Request, url: URL): Promise<Response> {
  if (req.method !== "POST") return new Response("POST only", { status: 405 });
  // (joined, not resolved against it: "//elsewhere" stays a path on PostHog's host)
  const to = `https://us.i.posthog.com${url.pathname.slice(POSTHOG_PATH.length)}${url.search}`;
  const headers = new Headers(req.headers);
  headers.delete("Cookie");
  headers.delete("Referer");
  const ip = req.headers.get("CF-Connecting-IP");
  if (ip) headers.set("X-Forwarded-For", ip); // (PostHog's country, from the player's address, not ours)
  return fetch(to, { method: "POST", headers, body: req.body });
}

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
  return account ? playerIdOf(account) : null;
}

/** An account's PlayerId (a Clerk user id, or `anon-ID` without accounts). */
async function playerIdOf(account: string): Promise<string> {
  const hash = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(account));
  return [...new Uint8Array(hash, 0, 8)].map((b) => b.toString(16).padStart(2, "0")).join("");
}

const HERO = /^\/api\/heroes\/([0-9a-f-]{36})(\/open|\/save|\/portrait)?$/;

/** A body bigger than a save, by its Content-Length (refused before reading it). */
const tooBig = (req: Request) => Number(req.headers.get("Content-Length") ?? 0) > SAVE_SIZE;

/** The account's Heroes and their saves (packages/protocol/src/heroes.ts). */
async function heroes(req: Request, url: URL, env: Env): Promise<Response> {
  const player = await playerId(url, env);
  if (!player) return new Response("sign in first", { status: 401 });
  const account = env.ACCOUNT.get(env.ACCOUNT.idFromName(player));
  if (url.pathname === HEROES_PATH) {
    if (req.method === "GET") return Response.json(await account.list());
    if (req.method === "POST") {
      const row = await account.create();
      return row === "full" ? new Response("no free Hero slot", { status: 409 }) : Response.json(row);
    }
  }
  const m = url.pathname.match(HERO);
  const id = m?.[1];
  if (!id) return new Response("not found", { status: 404 });
  const what = m[2] ?? "";
  if (req.method === "DELETE" && !what) {
    await account.remove(id);
    return new Response(null, { status: 204 });
  }
  if (req.method === "POST" && what === "/open") {
    const open = await account.open(id);
    if (!open) return new Response("no such Hero", { status: 404 });
    if (open === "saving") return new Response("Your Visit is still saving", { status: 423 });
    const headers: Record<string, string> = {
      [LEASE_HEADER]: open.lease,
      [DQVC_WEEK_HEADER]: String(dqvcWeek()),
    };
    if (shadowOn(env)) {
      headers[SHADOW_URL_HEADER] = env.SHADOW_URL;
      const exp = Date.now() + TICKET_MS;
      headers[SHADOW_TICKET_HEADER] = await signTicket(env.SHADOW_SECRET, {
        player,
        hero: id,
        lease: open.lease,
        exp,
      });
    }
    return open.save ? new Response(open.save, { headers }) : new Response(null, { status: 204, headers });
  }
  if (req.method === "GET" && what === "/save") {
    const save = await account.read(id);
    if (save === undefined) return new Response("no such Hero", { status: 404 });
    return save ? new Response(save) : new Response(null, { status: 204 });
  }
  if (req.method === "PUT" && what === "/portrait") {
    if (Number(req.headers.get("Content-Length") ?? 0) > PORTRAIT_MAX)
      return new Response("too big", { status: 400 });
    const jpeg = new Uint8Array(await req.arrayBuffer());
    // a whole JPEG: its start and end markers
    const n = jpeg.length;
    if (
      n > PORTRAIT_MAX ||
      jpeg[0] !== 0xff ||
      jpeg[1] !== 0xd8 ||
      jpeg[n - 2] !== 0xff ||
      jpeg[n - 1] !== 0xd9
    )
      return new Response("not a portrait", { status: 400 });
    const r = await account.setPortrait(id, req.headers.get(LEASE_HEADER) ?? "", jpeg);
    return new Response(null, { status: r === "ok" ? 204 : 409 });
  }
  if (req.method === "PUT" && what === "/save") {
    if (tooBig(req)) return new Response("not a DQIX save", { status: 400 });
    const lease = req.headers.get(LEASE_HEADER) ?? "";
    const r = await account.write(id, lease, new Uint8Array(await req.arrayBuffer()));
    if (r === "shadowed")
      return new Response("this Hero's saves come from the server's copy of the game", { status: 403 });
    const status = { ok: 204, taken: 409, missing: 404, "bad save": 400 }[r];
    return new Response(r === "ok" ? null : r, { status });
  }
  return new Response("not found", { status: 404 });
}

/**
 * The shadow host's calls (packages/protocol/src/shadow.ts), with the shared
 * secret and the session's ticket:
 *   GET  /api/shadow/save?ticket=T          the save the session started from (204: a new game)
 *   PUT  /api/shadow/save?ticket=T          a save the shadow's copy wrote
 *   POST /api/shadow/caught?ticket=T&frame=F  the game stopped matching: its lease is void
 * 409 when the Hero was opened elsewhere since (the session is over).
 */
async function shadow(req: Request, url: URL, env: Env): Promise<Response> {
  if (!env.SHADOW_SECRET || !sameSecret(req.headers.get(SHADOW_SECRET_HEADER), env.SHADOW_SECRET))
    return new Response("not the shadow", { status: 403 });
  const t = await verifyTicket(env.SHADOW_SECRET, url.searchParams.get("ticket") ?? "");
  if (!t) return new Response("bad ticket", { status: 403 });
  const account = env.ACCOUNT.get(env.ACCOUNT.idFromName(t.player));
  const what = url.pathname.slice(SHADOW_PATH.length);
  if (what === "/save" && req.method === "GET") {
    const save = await account.shadowRead(t.hero, t.lease);
    if (save === "missing") return new Response("no such Hero", { status: 404 });
    if (save === "taken") return new Response("taken", { status: 409 });
    return save ? new Response(save) : new Response(null, { status: 204 });
  }
  if (what === "/save" && req.method === "PUT") {
    if (tooBig(req)) return new Response("not a DQIX save", { status: 400 });
    const body = new Uint8Array(await req.arrayBuffer());
    const r = await account.shadowWrite(t.hero, t.lease, body, !!t.visit);
    const status = { ok: 204, taken: 409, missing: 404, "bad save": 400 }[r];
    return new Response(r === "ok" ? null : r, { status });
  }
  if (what === "/caught" && req.method === "POST") {
    const r = await account.caught(t.hero, t.lease, Number(url.searchParams.get("frame") ?? 0));
    return new Response(null, { status: r === "ok" ? 204 : 409 });
  }
  return new Response("not found", { status: 404 });
}

/** The secret a request gave is this one (compared in constant time). */
function sameSecret(given: string | null, secret: string): boolean {
  const a = new TextEncoder().encode(given ?? "");
  const b = new TextEncoder().encode(secret);
  return a.byteLength === b.byteLength && crypto.subtle.timingSafeEqual(a, b);
}

const ADMIN_PLAYER = /^\/api\/admin\/players\/([^/]+)(?:\/heroes\/([0-9a-f-]{36})\/restore)?$/;

/**
 * The admin's calls, with ADMIN_SECRET in X-Admin-Secret (README "Putting a
 * save back"). :player is a PlayerId (16 hex digits), or the account it
 * comes from (a Clerk user id, `anon-ID` locally).
 *   GET  /api/admin/players/:player                      their Heroes, with each backup's time (Account.audit())
 *   POST /api/admin/players/:player/heroes/:hero/restore  the Hero's backup and save trade places (Account.restore())
 */
async function admin(req: Request, url: URL, env: Env): Promise<Response> {
  if (!env.ADMIN_SECRET || !sameSecret(req.headers.get("X-Admin-Secret"), env.ADMIN_SECRET))
    return new Response("not the admin", { status: 403 });
  const m = url.pathname.match(ADMIN_PLAYER);
  const given = m?.[1];
  if (!given) return new Response("not found", { status: 404 });
  const player = /^[0-9a-f]{16}$/.test(given) ? given : await playerIdOf(given);
  const account = env.ACCOUNT.get(env.ACCOUNT.idFromName(player));
  const hero = m[2];
  if (!hero && req.method === "GET") return Response.json({ player, heroes: await account.audit() });
  if (hero && req.method === "POST") {
    const r = await account.restore(hero);
    const status = { ok: 204, missing: 404, "no backup": 409 }[r];
    return new Response(r === "ok" ? null : r, { status });
  }
  return new Response("not found", { status: 404 });
}
