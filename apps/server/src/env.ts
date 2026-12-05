import type { Account } from "./account";
import type { MapRoom } from "./map-room";
import type { Registry } from "./registry";
import type { SocialRoom } from "./social-room";
import type { VisitRoom } from "./visit-room";

/**
 * The Visit rooms' Worker's (wrangler.visits.jsonc): only the Accounts, in the
 * main Worker. The shadow's address and secret come from the main Worker's
 * requests (visit-room.ts visitRequest).
 */
export interface VisitsEnv {
  ACCOUNT: DurableObjectNamespace<Account>;
}

/** Bindings from wrangler.jsonc and secrets. */
export interface Env {
  MAP_ROOM: DurableObjectNamespace<MapRoom>;
  /** In their own Worker, dqix-mmo-visits (wrangler.visits.jsonc). */
  VISIT_ROOM: DurableObjectNamespace<VisitRoom>;
  SOCIAL_ROOM: DurableObjectNamespace<SocialRoom>;
  ACCOUNT: DurableObjectNamespace<Account>;
  REGISTRY: DurableObjectNamespace<Registry>;
  /** The toolchain bundle, under <version>/ (toolchain.ts). */
  TOOLCHAIN: R2Bucket;
  /** Clerk secret key. Unset = no sign-in required (local dev). */
  CLERK_SECRET_KEY?: string;
  /**
   * The shadow host's address for pages (wss://..., apps/shadow), and the
   * secret it and the server share (docs/adr/0006-server-shadow.md). Every
   * game has its copy there, which stores its saves (docs/adr/0007).
   */
  SHADOW_URL: string;
  SHADOW_SECRET: string;
  /**
   * The shadow slot this version of the Worker uses (`s1`..`s4`, set at deploy:
   * deploy.yml): its engine is this site's. Pages and Visit rooms reach it at
   * SHADOW_URL/<slot> (protocol shadowUrl), and its tickets name it. Unset: SHADOW_URL.
   */
  SHADOW_SLOT?: string;
  /** The admin's secret for /api/admin (index.ts admin()). Unset = no admin routes. */
  ADMIN_SECRET?: string;
}
