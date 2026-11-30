interface ImportMetaEnv {
  /** The toolchain bundle's version, from build/toolchain/version (vite.config.ts). Empty without one. */
  readonly VITE_TOOLCHAIN_VERSION: string;
  /** The engine's source hash (apps/shadow/src/engine-version.ts), for the server's shadow. */
  readonly VITE_ENGINE_VERSION: string;
  readonly VITE_CLERK_PUBLISHABLE_KEY?: string;
}
