import { readdirSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { STALE_CLIENT } from "@dqix/wire/messages";
import { required } from "@dqix/world/records";
import { Accounts, externalDatabase, openDatabase } from "../accounts.ts";
import type { Clerk } from "../clerk.ts";
import { readCollection, registry } from "../collection.ts";
import { clientEntry } from "../main.ts";
import { summarize } from "../save.ts";
import { authenticate, identityProvider, type SignIn } from "../signin.ts";
import { Browser } from "./browser.ts";
import { create, creation } from "./create.ts";
import { loadWorld, type World } from "./load.ts";
import { Sessions } from "./session.ts";
import { Rooms } from "./store.ts";

type Connection = { hero: string; token: string; language: number; stale: boolean; player?: Browser };
const empty = (status: number) => new Response(null, { status });
const json = (data: unknown) => Response.json(data, { headers: { "Cache-Control": "no-store" } });

export function play(
  world: World,
  rooms: Rooms,
  site: string,
  port = 0,
  login?: SignIn | Clerk,
  proxySecret?: string,
) {
  if (externalDatabase(rooms.db) !== !!login) throw Error("Wrong sign-in mode for database");
  if (proxySecret !== undefined && (!login || proxySecret.length < 32))
    throw Error("The proxy requires external sign-in and a private key");
  const players = new Set<Browser>();
  const sessions = new Sessions(rooms);
  const accounts = new Accounts(rooms.db);
  const index = join(site, "index.html");
  const build = required(clientEntry(readFileSync(index, "utf8")));
  const files = new Map([["/", index]]);
  for (const entry of readdirSync(join(site, "assets"), { withFileTypes: true }))
    if (entry.isFile() && /\.(?:js|css|woff2?|svg)$/.test(entry.name))
      files.set(`/assets/${entry.name}`, join(site, "assets", entry.name));

  const server = Bun.serve<Connection>({
    hostname: proxySecret ? "0.0.0.0" : "127.0.0.1",
    port,
    maxRequestBodySize: 512,
    async fetch(request, server) {
      const url = new URL(request.url),
        path = url.pathname,
        get = request.method === "GET";
      const origin = login?.origin ?? server.url.origin;
      if (
        proxySecret
          ? request.headers.get("x-dqix-proxy") !== proxySecret
          : request.headers.get("host") !== new URL(origin).host
      )
        return empty(403);
      if (get) {
        const file = files.get(path);
        if (file)
          return new Response(Bun.file(file), {
            headers: { "X-Content-Type-Options": "nosniff", "Cache-Control": "no-cache" },
          });
        if (path === "/healthz") {
          try {
            rooms.db.query("SELECT 1 FROM rooms LIMIT 1").get();
            return empty(204);
          } catch {
            return empty(503);
          }
        }
        if (path === "/api/online") return json({ count: server.pendingWebSockets });
      }
      const session = await authenticate(request, url, origin, accounts, login, (token) => {
        for (const player of players)
          if (player.token === token) {
            player.stop();
            player.close(4001);
          }
      });
      if (session instanceof Response) return session;
      const { token, account } = session;
      if (path === "/api/heroes" && request.method === "POST") {
        const created = accounts.create(account);
        return created ? json(created) : empty(409);
      }
      if (path === "/api/heroes" && get) {
        const response = json(accounts.list(account));
        response.headers.set("X-Client-Build", build);
        return response;
      }
      if (path === "/api/registry" && get) return json(registry(rooms.db));
      const hero =
        path === "/game"
          ? url.searchParams.get("hero")
          : /^\/api\/heroes\/([a-f0-9-]+)\/(?:save|collection)$/.exec(path)?.[1];
      if (!hero || !get) return empty(404);
      const row = accounts.hero(account, hero);
      if (!row) return empty(404);
      if (path === "/game") {
        const language = Number(url.searchParams.get("language"));
        if (!Number.isInteger(language) || language < 1 || language > 5) return empty(400);
        const stale = url.searchParams.get("build") !== build;
        if (server.upgrade(request, { data: { hero, token, language, stale } })) return;
        return empty(400);
      }
      if (!row.save) return empty(404);
      if (path.endsWith("/save")) return new Response(row.save, { headers: { "Cache-Control": "no-store" } });
      const profile = summarize(row.save),
        collection = readCollection(row.save);
      return json(profile && collection ? { hero: profile, collection } : null);
    },
    websocket: {
      maxPayloadLength: 1024,
      backpressureLimit: 512 << 10,
      closeOnBackpressureLimit: true,
      open(ws) {
        if (ws.data.stale) return ws.close(STALE_CLIENT);
        const player = new Browser(
          world,
          sessions,
          ws.data,
          (bytes) => {
            if (!ws.send(bytes)) ws.close(4003);
          },
          (code) => ws.close(code),
        );
        ws.data.player = player;
        players.add(player);
        const { token, hero, language } = ws.data;
        const owner = accounts.authenticate(token);
        const row = owner && accounts.hero(owner, hero);
        if (!row) return ws.close(4001);
        if (row.save) sessions.connect(player);
        else
          player.beginCreation(creation(world, hero, language), (action) =>
            create(world, rooms, hero, language, action),
          );
      },
      message(ws, text) {
        ws.data.player?.receive(text);
      },
      close(ws) {
        if (ws.data.player) players.delete(ws.data.player);
        ws.data.player?.stop();
      },
    },
  });
  return {
    url: server.url,
    stop() {
      sessions.stop();
      return server.stop(true);
    },
  };
}

if (import.meta.main) {
  const env = process.env;
  const preview = process.argv.includes("--preview");
  if (env.DQIX_DB || (preview && (env.DQIX_ORIGIN || env.DQIX_PROXY_SECRET)))
    throw Error("Use a separate DQIX_PLAY_DB for the room server");
  const login = await identityProvider(env);
  if (!preview && (!login || !env.DQIX_PLAY_DB || env.DQIX_PLAY_DB === ":memory:" || env.DQIX_PLAY_SAVE))
    throw Error("Set external sign-in and a dedicated DQIX_PLAY_DB");
  const world = loadWorld(required(env.DQIX_ROM));
  const db = openDatabase(env.DQIX_PLAY_DB ?? ":memory:", preview ? "roomPreview" : "rooms");
  const rooms = new Rooms(db, world.room);
  const server = play(
    world,
    rooms,
    env.DQIX_SITE ?? "client/dist",
    Number(env.PORT ?? (preview ? 0 : 8080)),
    login,
    env.DQIX_PROXY_SECRET,
  );
  process.once("SIGTERM", async () => {
    await server.stop();
    db.close();
  });
  console.log(server.url.origin);
  if (preview && env.DQIX_PLAY_SAVE)
    console.log("Local preview code", new Accounts(db).provision(readFileSync(env.DQIX_PLAY_SAVE)).code);
}
