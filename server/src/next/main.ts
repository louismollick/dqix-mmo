import { readdirSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { STALE_CLIENT } from "@dqix/wire/messages";
import { required } from "@dqix/world/records";
import { Accounts, externalDatabase, openDatabase, SESSION_SECONDS } from "../accounts.ts";
import { readCollection, registry } from "../collection.ts";
import { clientEntry } from "../main.ts";
import { summarize } from "../save.ts";
import { Browser } from "./browser.ts";
import { create, creation } from "./create.ts";
import { loadWorld, type World } from "./load.ts";
import { Sessions } from "./session.ts";
import { Rooms } from "./store.ts";

type Connection = { hero: string; token: string; language: number; stale: boolean; player?: Browser };
const empty = (status: number) => new Response(null, { status });
const json = (data: unknown) => Response.json(data, { headers: { "Cache-Control": "no-store" } });

// A separate, loopback-only process. It never opens the configured live database.
export function play(world: World, rooms: Rooms, site: string, port = 0) {
  if (externalDatabase(rooms.db)) throw Error("Preview accounts only");
  const sessions = new Sessions(rooms);
  const accounts = new Accounts(rooms.db);
  const index = join(site, "index.html");
  const build = required(clientEntry(readFileSync(index, "utf8")));
  const files = new Map([["/", index]]);
  for (const entry of readdirSync(join(site, "assets"), { withFileTypes: true }))
    if (entry.isFile() && /\.(?:js|css|woff2?|svg)$/.test(entry.name))
      files.set(`/assets/${entry.name}`, join(site, "assets", entry.name));

  const server = Bun.serve<Connection>({
    hostname: "127.0.0.1",
    port,
    maxRequestBodySize: 512,
    async fetch(request, server) {
      const url = new URL(request.url),
        path = url.pathname,
        get = request.method === "GET";
      if (
        request.headers.get("host") !== server.url.host ||
        ((!get || path === "/game") && request.headers.get("origin") !== server.url.origin)
      )
        return empty(403);
      if (get) {
        const file = files.get(path);
        if (file)
          return new Response(Bun.file(file), {
            headers: { "X-Content-Type-Options": "nosniff", "Cache-Control": "no-cache" },
          });
        if (path === "/api/auth") return json({ provider: null });
        if (path === "/api/online") return json({ count: server.pendingWebSockets });
      }
      if (path === "/api/session" && request.method === "POST") {
        const token = accounts.signIn((await request.text()).trim());
        return token
          ? new Response(null, {
              status: 204,
              headers: {
                "Set-Cookie": `session=${token}; HttpOnly; SameSite=Strict; Path=/; Max-Age=${SESSION_SECONDS}`,
              },
            })
          : empty(401);
      }
      const token = new Bun.CookieMap(request.headers.get("cookie") ?? "").get("session") ?? "";
      const account = accounts.authenticate(token);
      if (!account) return empty(401);
      if (path === "/api/session" && request.method === "DELETE") {
        accounts.signOut(token);
        return new Response(null, {
          status: 204,
          headers: { "Set-Cookie": "session=; HttpOnly; SameSite=Strict; Path=/; Max-Age=0" },
        });
      }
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
  const world = loadWorld(required(env.DQIX_ROM), required(env.DQIX_STORY_TRIAL));
  const db = openDatabase(env.DQIX_PLAY_DB ?? ":memory:");
  const rooms = new Rooms(db, world.room);
  const test = env.DQIX_PLAY_SAVE;
  const preview = play(world, rooms, env.DQIX_SITE ?? "client/dist", Number(env.PORT ?? 0));
  console.log(preview.url.origin);
  if (test) console.log("Local preview code", new Accounts(db).provision(readFileSync(test)).code);
}
