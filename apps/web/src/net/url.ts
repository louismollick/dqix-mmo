/** This tab's anonymous id (AnonId), for servers without accounts: one per tab, kept across reloads. */
function anonId(): string {
  try {
    const id = sessionStorage.getItem("dqix-anon") ?? crypto.randomUUID();
    sessionStorage.setItem("dqix-anon", id);
    return id;
  } catch {
    return anonFallback; // storage blocked: one id until the tab closes
  }
}
const anonFallback = crypto.randomUUID();

/**
 * The WebSocket URL for a room on our server. With a session token it signs
 * in; without one it says which anonymous player this tab is, so all of the
 * tab's rooms (its Map's, the Social room) agree on who it is.
 */
export function roomUrl(path: string, token: string | null, params: Record<string, string> = {}): URL {
  const url = new URL(path, location.href);
  url.protocol = url.protocol === "https:" ? "wss:" : "ws:";
  for (const [k, v] of Object.entries(params)) url.searchParams.set(k, v);
  if (token) url.searchParams.set("token", token);
  else url.searchParams.set("anon", anonId());
  return url;
}

/** An HTTP URL for our server's API (the Heroes API), signed in the same way as roomUrl. */
export function apiUrl(path: string, token: string | null): URL {
  const url = new URL(path, location.href);
  if (token) url.searchParams.set("token", token);
  else url.searchParams.set("anon", anonId());
  return url;
}
