/**
 * The host of Clerk's Frontend API, from a publishable key, or null when it
 * isn't one. Keys are `pk_live_` or `pk_test_` and then base64 (padding
 * optional) of `<host>$`. vite.config.ts preconnects to it, so the page opens
 * the connection Clerk's scripts and calls need before its own script runs.
 */
export function clerkHost(key: string | undefined): string | null {
  const encoded = key?.match(/^pk_(?:live|test)_([A-Za-z0-9+/=]+)$/)?.[1];
  if (!encoded) return null;
  let decoded: string;
  try {
    decoded = atob(encoded);
  } catch {
    return null;
  }
  // (a hostname only: it goes into the page's HTML)
  return decoded.match(/^([a-z0-9-]+(?:\.[a-z0-9-]+)+)\$$/i)?.[1] ?? null;
}
