import type { MapRoom } from "./map-room";
import type { VisitRoom } from "./visit-room";

/** Bindings from wrangler.jsonc and secrets. */
export interface Env {
  MAP_ROOM: DurableObjectNamespace<MapRoom>;
  VISIT_ROOM: DurableObjectNamespace<VisitRoom>;
  /** The toolchain bundle, under <version>/ (toolchain.ts). */
  TOOLCHAIN: R2Bucket;
  /** Clerk secret key. Unset = no sign-in required (local dev). */
  CLERK_SECRET_KEY?: string;
}
