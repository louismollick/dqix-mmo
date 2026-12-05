/**
 * The toolchain bundle (scripts/build-toolchain-bundle.sh): what players'
 * browsers download to build the game from their ROM. It is too big for
 * static assets (clang.wasm alone is over their per-file limit), so it lives
 * in R2 under <version>/<path> and is served at /toolchain/<version>/<path>.
 */
export const TOOLCHAIN_ROUTE = /^\/toolchain\/([0-9a-f]{16}\/[\w./-]+)$/;

const TYPES: Record<string, string> = {
  wasm: "application/wasm",
  mjs: "text/javascript",
  js: "text/javascript",
  json: "application/json",
  zip: "application/zip",
};

/** Answers GET /toolchain/<key> from the bucket. A version never changes, so responses are cached forever. */
export async function serveToolchain(key: string, bucket: R2Bucket): Promise<Response> {
  if (key.includes("..")) return new Response("not found", { status: 404 });
  const obj = await bucket.get(key);
  if (!obj) return new Response("not found", { status: 404 });
  const headers = new Headers({
    "Content-Type": TYPES[key.slice(key.lastIndexOf(".") + 1)] ?? "application/octet-stream",
    "Cache-Control": "public, max-age=31536000, immutable",
    ETag: obj.httpEtag,
  });
  // Stored brotli'd (scripts/deploy.sh): sent as it is, the browser unpacks it
  const encoding = obj.httpMetadata?.contentEncoding;
  if (encoding) headers.set("Content-Encoding", encoding);
  return new Response(obj.body, { headers, ...(encoding && { encodeBody: "manual" as const }) });
}
