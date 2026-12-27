import { createRemoteJWKSet, type JWTVerifyGetKey, jwtVerify } from "jose";

/** Load Clerk only on the sign-in and sign-out pages. The game uses its own
 * HttpOnly session and never needs the provider's SDK or a token refresh. */
export class Clerk {
  readonly provider = "Clerk";
  readonly #issuer: string;
  readonly #keys: JWTVerifyGetKey;

  constructor(
    readonly origin: string,
    private readonly publishableKey: string,
    keys?: JWTVerifyGetKey,
  ) {
    const host = new URL(origin).hostname;
    this.#issuer = `https://clerk.${host}`;
    const expected = Buffer.from(`clerk.${host}$`).toString("base64url");
    if (publishableKey !== `pk_live_${expected}`) throw new Error("Clerk key must match DQIX_ORIGIN");
    this.#keys = keys ?? createRemoteJWKSet(new URL("/.well-known/jwks.json", this.#issuer));
  }

  async subject(bearer: string) {
    if (!bearer.startsWith("Bearer ")) return;
    try {
      const { payload } = await jwtVerify(bearer.slice(7), this.#keys, {
        issuer: this.#issuer,
        algorithms: ["RS256"],
        requiredClaims: ["exp", "nbf", "sub", "sid"],
      });
      if (payload.azp === this.origin && payload.sts !== "pending" && payload.sub && payload.sid)
        return { issuer: this.#issuer, subject: payload.sub };
    } catch {
      // Do not log provider tokens or authentication errors.
    }
  }

  page() {
    return new Response(
      `<!doctype html><meta charset="utf-8"><meta name="viewport" content="width=device-width">
<title>DQIX MMO</title><style>body{background:black;color:white;font:18px system-ui;text-align:center;padding:10vh}a{color:inherit}</style>
<p>Connecting to Clerk…</p><a href="/">Return to the game</a>
<script crossorigin="anonymous" data-clerk-publishable-key="${this.publishableKey}"
 src="${this.#issuer}/npm/@clerk/clerk-js@5/dist/clerk.headless.browser.js"></script>
<script type="module">
try {
  await Clerk.load();
  if (location.pathname === "/api/sign-out") {
    await Clerk.signOut({ redirectUrl: location.origin });
  } else if (!Clerk.session) {
    location.replace("https://accounts." + location.hostname + "/sign-in?redirect_url=" + encodeURIComponent(location.origin + "/api/sign-in"));
  } else {
    const token = await Clerk.session.getToken({ skipCache: true });
    const result = await fetch("/api/callback", {method:"POST", headers:{Authorization:"Bearer " + token}});
    if (!result.ok) throw new Error();
    location.replace("/");
  }
} catch {
  document.querySelector("p").textContent = "Couldn’t connect to Clerk. Please try again.";
}
</script>`,
      {
        headers: {
          "Content-Type": "text/html; charset=utf-8",
          "Cache-Control": "no-store",
          "Referrer-Policy": "strict-origin",
          "X-Frame-Options": "DENY",
        },
      },
    );
  }
}
