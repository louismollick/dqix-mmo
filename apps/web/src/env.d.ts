interface ImportMetaEnv {
  /** The toolchain bundle's version, from build/toolchain/version (vite.config.ts). Empty without one. */
  readonly VITE_TOOLCHAIN_VERSION: string;
  /** The engine's source hash (apps/shadow/src/engine-version.ts), for the server's shadow. */
  readonly VITE_ENGINE_VERSION: string;
  /** Dev: why the toolchain bundle is older than the engine's source, else "" (vite.config.ts). */
  readonly VITE_ENGINE_STALE: string;
  readonly VITE_CLERK_PUBLISHABLE_KEY?: string;
  /** The PostHog project's public key: error reports and feedback (report.ts). Without it, none. */
  readonly VITE_POSTHOG_KEY?: string;
}
