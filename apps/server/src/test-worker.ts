import { mkdirSync } from "node:fs";
import type { AddressInfo } from "node:net";
import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { SAVE_SIZE, seal } from "@dqix-mmo/protocol/save";
import {
  type ShadowVisitIn,
  type ShadowVisitOut,
  type ShadowVisitStart,
  verifyTicket,
} from "@dqix-mmo/protocol/shadow";
import { afterAll, beforeAll } from "vitest";
import { unstable_startWorker } from "wrangler";
import { WebSocketServer, type WebSocket as Ws } from "ws";

/** The shadow host's secret and the admin's, as the test Worker has them. */
export const SECRET = "test-secret";
export const ADMIN = "test-admin";

/** An account's request: `path` (may carry its own query) as that account. */
export type Api = (path: string, init?: RequestInit) => Promise<Response>;

/** A Visit room's socket into the stand-in shadow host, and what the room sent it (the start first). */
export interface ShadowVisit {
  ws: Ws;
  got: (ShadowVisitStart | ShadowVisitIn)[];
  /** The X-Shadow-Secret the room connected with. */
  secret: string | undefined;
  /** Sends the room what the server's copy would (fingerprints, "saved", ...). */
  send(m: ShadowVisitOut): void;
}

/**
 * For each server test file, at its top: the real Worker and Durable Objects
 * locally (no Clerk key: anonymous accounts by `anon`, nothing kept between
 * runs), with the shadow configured (docs/adr/0006-server-shadow.md) and a
 * stand-in shadow host taking the Visit rooms' sockets (/visit). The tests
 * play the shadow host themselves for saves (storeSave).
 */
export function useWorker(
  /** The Worker's SHADOW_SLOT (the operator's slots, as deployed); none by default, as in dev. */
  slot?: string,
) {
  let worker: Awaited<ReturnType<typeof unstable_startWorker>> | undefined;
  let base = "";
  let shadowUrl = "";
  const visits: ShadowVisit[] = [];
  const shadowHost = new WebSocketServer({ port: 0, path: "/visit" });
  shadowHost.on("connection", (ws, req) => {
    const v: ShadowVisit = {
      ws,
      got: [],
      secret: req.headers["x-shadow-secret"] as string | undefined,
      send: (m) => ws.send(JSON.stringify(m)),
    };
    ws.on("message", (data) => {
      const m = JSON.parse(String(data)) as ShadowVisitStart | ShadowVisitIn;
      v.got.push(m);
      if (m.t === "end") ws.close(); // as the shadow host does once its copy has stored what got home
    });
    visits.push(v);
  });

  beforeAll(async () => {
    mkdirSync("../web/dist", { recursive: true }); // wrangler.jsonc serves the site from there
    shadowUrl = `ws://localhost:${(shadowHost.address() as AddressInfo).port}`;
    worker = await unstable_startWorker({
      config: "wrangler.jsonc",
      bindings: {
        SHADOW_URL: { type: "plain_text", value: shadowUrl },
        SHADOW_SECRET: { type: "plain_text", value: SECRET },
        ...(slot && { SHADOW_SLOT: { type: "plain_text" as const, value: slot } }),
        ADMIN_SECRET: { type: "plain_text", value: ADMIN },
        // (deployed, the Visit rooms run in their own Worker, wrangler.visits.jsonc: here, the same class in this one)
        VISIT_ROOM: { type: "durable_object_namespace", class_name: "VisitRoom" },
      },
      dev: { server: { port: 0 }, inspector: false, persist: false },
    });
    base = (await worker.url).toString();
  }, 60_000);
  afterAll(async () => {
    await worker?.dispose();
    shadowHost.close();
  });

  /** One account's requests (`anon` as is: make it unique per run). */
  const api =
    (anon: string): Api =>
    (path, init) =>
      fetch(new URL(`${path}${path.includes("?") ? "&" : "?"}anon=${anon}`, base), init);

  /** The shadow host's call to `path` with a session's ticket and the secret (unless `secret` says otherwise). */
  const host = (path: string, ticket: string, init?: RequestInit, secret = SECRET, query = "") =>
    fetch(new URL(`${path}?ticket=${encodeURIComponent(ticket)}${query}`, base), {
      ...init,
      headers: { "X-Shadow-Secret": secret },
    });

  /** The shadow host storing what its copy of a session (`ticket`) saved. */
  const storeSave = (ticket: string, save: Uint8Array<ArrayBuffer>) =>
    host("api/shadow/save", ticket, { method: "PUT", body: save });

  /** A page opening a Hero: its lease, and the shadow address and ticket its session gets. */
  async function openHero(account: Api, id: string) {
    const res = await account(`api/heroes/${id}/open`, { method: "POST" });
    return {
      res,
      lease: res.headers.get("X-Lease") ?? "",
      url: res.headers.get("X-Shadow-Url"),
      ticket: res.headers.get("X-Shadow-Ticket") ?? "",
    };
  }

  /**
   * A new Hero (always a new game) opened once, whose shadow session then
   * stored these saves in order, as a game played here would. Returns its
   * row as listed after.
   */
  async function heroWithSave(account: Api, ...saves: Uint8Array<ArrayBuffer>[]): Promise<HeroRow> {
    const { id } = (await (await account("api/heroes", { method: "POST" })).json()) as HeroRow;
    const { ticket } = await openHero(account, id);
    for (const save of saves) {
      const r = await storeSave(ticket, save);
      if (r.status !== 204) throw new Error(`storing the save: ${r.status} ${await r.text()}`);
    }
    const row = ((await (await account("api/heroes")).json()) as HeroRow[]).find((h) => h.id === id);
    if (!row) throw new Error("the Hero isn't listed");
    return row;
  }

  /** A Hero with these saves, opened again by a Visit page: what its join sends (`hero`). */
  async function visitHero(account: Api, ...saves: Uint8Array<ArrayBuffer>[]) {
    const { id } = await heroWithSave(account, ...saves);
    const { lease } = await openHero(account, id);
    return { id, lease };
  }

  /** The stand-in shadow host's side of the Visit with this Hero on it, once the room has started it. */
  async function visitOf(hero: string): Promise<ShadowVisit> {
    const has = async (v: ShadowVisit) => {
      const start = v.got[0];
      if (start?.t !== "start") return false;
      const tickets = await Promise.all(start.players.map((p) => verifyTicket(SECRET, p.ticket)));
      return tickets.some((t) => t?.hero === hero);
    };
    const found = await until(
      async () => {
        for (const v of visits) if (await has(v)) return v;
        return null;
      },
      (v) => v !== null,
    );
    if (!found) throw new Error(`no Visit with Hero ${hero} on the shadow host`);
    return found;
  }

  return {
    /** The Worker's address (http). */
    get base() {
      return base;
    },
    /** The Worker's address for WebSockets. */
    get ws() {
      return base.replace(/^http/, "ws");
    },
    get shadowUrl() {
      return shadowUrl;
    },
    visits,
    api,
    host,
    storeSave,
    openHero,
    heroWithSave,
    visitHero,
    visitOf,
  };
}

/** Waits until `ok` holds (polling), or `ms` pass: then the last value. */
export async function until<T>(get: () => T | Promise<T>, ok: (x: T) => boolean, ms = 5000): Promise<T> {
  const t0 = Date.now();
  for (;;) {
    const x = await get();
    if (ok(x) || Date.now() - t0 > ms) return x;
    await new Promise((r) => setTimeout(r, 50));
  }
}

/** A save its Hero made at a church (slot 0, the adventure log, sealed), with `mark` at byte 100: one a Visit takes. */
export function churchSave(mark = 0): Uint8Array<ArrayBuffer> {
  const c = new Uint8Array(SAVE_SIZE);
  c[21] = 1;
  c[100] = mark;
  seal(c, 0);
  return c;
}
