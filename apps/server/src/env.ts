import type { MapRoom } from "./map-room";

/** Bindings from wrangler.jsonc and secrets. */
export interface Env {
  MAP_ROOM: DurableObjectNamespace<MapRoom>;
  /** Clerk secret key. Unset = no sign-in required (local dev). */
  CLERK_SECRET_KEY?: string;
}
