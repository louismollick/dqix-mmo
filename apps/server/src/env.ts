import type { Account } from "./account";
import type { MapRoom } from "./map-room";
import type { Registry } from "./registry";
import type { SocialRoom } from "./social-room";
import type { VisitRoom } from "./visit-room";

/** Bindings from wrangler.jsonc and secrets. */
export interface Env {
  MAP_ROOM: DurableObjectNamespace<MapRoom>;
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
   * secret it and the server share (docs/adr/0006-server-shadow.md). Both
   * unset = no shadow: pages store their own saves, as before.
   */
  SHADOW_URL?: string;
  SHADOW_SECRET?: string;
  /** The admin's secret for /api/admin (index.ts admin()). Unset = no admin routes. */
  ADMIN_SECRET?: string;
}

/** The server has a shadow (both set): pages get tickets, and solo saves come only from it. */
export const shadowOn = (env: Env): env is Env & { SHADOW_URL: string; SHADOW_SECRET: string } =>
  !!env.SHADOW_URL && !!env.SHADOW_SECRET;
