interface ImportMetaEnv {
  /** The toolchain bundle's version, from build/toolchain/version (vite.config.ts). Empty without one. */
  readonly VITE_TOOLCHAIN_VERSION: string;
  /** A hash of the page's code that builds the game (vite.config.ts BUILD_CODE): part of a built game's key. */
  readonly VITE_BUILD_CODE_VERSION: string;
  /** What the game's objects are made with (objects-version.ts, game/objects-recipe.ts, the build's workers), or "": their key (game/build.ts). */
  readonly VITE_OBJECTS_KEY: string;
  /** The engine's source hash (apps/shadow/src/engine-version.ts), for the server's shadow. */
  readonly VITE_ENGINE_VERSION: string;
  /** Dev: why the toolchain bundle is older than the engine's source, else "" (vite.config.ts). */
  readonly VITE_ENGINE_STALE: string;
  readonly VITE_CLERK_PUBLISHABLE_KEY?: string;
  /** The PostHog project's public key: error reports and feedback (report.ts). Without it, none. */
  readonly VITE_POSTHOG_KEY?: string;
}
