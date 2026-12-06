/**
 * Which Chrome e2e scripts and benches start. On a Mac, Chrome Beta: a headless
 * Chrome started from the owner's own Chrome app becomes "Google Chrome" to
 * macOS, so its Dock icon and New Window land in a window nobody can see.
 * Elsewhere (WSL, CI) stable Chrome.
 */
export const CHROME = process.platform === "darwin" ? "chrome-beta" : "chrome";
