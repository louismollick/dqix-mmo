interface ImportMetaEnv {
  /** The toolchain bundle's version, from build/toolchain/version (vite.config.ts). Empty without one. */
  readonly VITE_TOOLCHAIN_VERSION: string;
  readonly VITE_CLERK_PUBLISHABLE_KEY?: string;
}
