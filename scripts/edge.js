// Route the site's HTTPS and WebSocket requests to the private game container.
// The reverse proxy strips the path prefix in DQIX_UPSTREAM.
export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    if (url.protocol === "http:") {
      url.protocol = "https:";
      return Response.redirect(url, 308);
    }
    if (url.origin !== env.DQIX_ORIGIN) return new Response(null, { status: 403 });
    const target = new URL(env.DQIX_UPSTREAM);
    if (target.protocol !== "https:" || !env.DQIX_PROXY_SECRET) return new Response(null, { status: 503 });
    target.pathname += url.pathname;
    target.search = url.search;
    const upstream = new Request(target, request);
    upstream.headers.set("X-DQIX-Proxy", env.DQIX_PROXY_SECRET);
    return fetch(upstream, { redirect: "manual", cache: "no-store" });
  },
};
