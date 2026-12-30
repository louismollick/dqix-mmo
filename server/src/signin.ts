import * as oidc from "openid-client";
import { type Accounts, SESSION_SECONDS } from "./accounts.ts";

import { Clerk } from "./clerk.ts";

const lifetime = 300;
const binding = "__Host-login";
const cookie = (value: string, seconds: number) =>
  `${binding}=${value}; Path=/; Max-Age=${seconds}; Secure; HttpOnly; SameSite=Lax`;

export function sessionCookie(token: string, seconds: number, secure: boolean) {
  return `${secure ? "__Host-" : ""}session=${token}; Max-Age=${seconds}; Path=/; HttpOnly; SameSite=Strict${secure ? "; Secure" : ""}`;
}

export async function identityProvider(env: NodeJS.ProcessEnv) {
  const { DQIX_ORIGIN: origin, OIDC_ISSUER: issuer, OIDC_CLIENT_ID: id, OIDC_CLIENT_SECRET: secret } = env;
  if (env.CLERK_PUBLISHABLE_KEY !== undefined) {
    if (!origin?.startsWith("https://") || new URL(origin).origin !== origin || issuer || id || secret)
      throw new Error("Set a canonical HTTPS DQIX_ORIGIN and choose just one sign-in provider");
    return new Clerk(origin, env.CLERK_PUBLISHABLE_KEY);
  }
  if (!origin && !issuer && !id && !secret) return;
  if (
    !origin?.startsWith("https://") ||
    new URL(origin).origin !== origin ||
    !issuer?.startsWith("https://") ||
    !id ||
    !secret
  )
    throw new Error("Set a canonical HTTPS DQIX_ORIGIN and all three OIDC settings");
  const config = await oidc.discovery(new URL(issuer), id, secret);
  return new SignIn(origin, config);
}

type Attempt = { expires: number; expectedState: string; expectedNonce: string; pkceCodeVerifier: string };

export class SignIn {
  readonly #pending = new Map<string, Attempt>();
  constructor(
    readonly origin: string,
    private readonly config: oidc.Configuration,
  ) {
    oidc.enableNonRepudiationChecks(config);
  }

  get provider() {
    return new URL(this.config.serverMetadata().issuer).host;
  }

  async respond(url: URL, cookies: Bun.CookieMap, accounts: Accounts) {
    const headers = new Headers({ "Cache-Control": "no-store", "Referrer-Policy": "no-referrer" });
    const callback = new URL("/api/callback", this.origin);
    const key = cookies.get(binding);
    const attempt = key && this.#pending.get(key);
    if (key) this.#pending.delete(key);
    if (url.pathname === "/api/sign-in") {
      const now = Date.now();
      for (const [k, item] of this.#pending) if (item.expires <= now) this.#pending.delete(k);
      if (this.#pending.size >= 1024) return new Response("Try again later", { status: 429, headers });
      const handle = oidc.randomState();
      const state = oidc.randomState();
      const nonce = oidc.randomNonce();
      const verifier = oidc.randomPKCECodeVerifier();
      const location = oidc.buildAuthorizationUrl(this.config, {
        scope: "openid",
        redirect_uri: callback.href,
        response_type: "code",
        state,
        nonce,
        code_challenge_method: "S256",
        code_challenge: await oidc.calculatePKCECodeChallenge(verifier),
      });
      this.#pending.set(handle, {
        expectedState: state,
        expectedNonce: nonce,
        pkceCodeVerifier: verifier,
        expires: now + lifetime * 1000,
      });
      headers.set("Location", location.href);
      headers.set("Set-Cookie", cookie(handle, lifetime));
      return new Response(null, { status: 303, headers });
    }
    headers.set("Set-Cookie", cookie("", 0));
    if (attempt && attempt.expires > Date.now()) {
      callback.search = url.search;
      try {
        const tokens = await oidc.authorizationCodeGrant(this.config, callback, attempt);
        const identity = tokens.claims();
        if (identity?.sub) {
          const token = accounts.identify(identity.iss, identity.sub);
          headers.append("Set-Cookie", sessionCookie(token, SESSION_SECONDS, true));
          headers.set("Location", "/");
          return new Response(null, { status: 303, headers });
        }
      } catch {
        // Provider errors can contain authorization codes. Keep them out of logs.
      }
    }
    return new Response('Sign-in failed. <a href="/">Return to the game</a>', {
      status: 400,
      headers: new Headers([...headers, ["Content-Type", "text/html; charset=utf-8"]]),
    });
  }
}

const error = (status: number, message: string) => new Response(message, { status });
const sessionResponse = (token: string, maxAge: number, secure: boolean) =>
  new Response(null, {
    status: 204,
    headers: {
      "Set-Cookie": sessionCookie(token, maxAge, secure),
    },
  });

export async function authenticate(
  request: Request,
  url: URL,
  origin: string,
  accounts: Accounts,
  login: Clerk | SignIn | undefined,
  signedOut: (token: string) => void,
) {
  const path = url.pathname;
  if (request.method === "GET") {
    if (path === "/api/auth")
      return Response.json(
        { provider: login?.provider ?? null },
        { headers: { "Cache-Control": "no-store" } },
      );
    if (login instanceof Clerk) {
      if (path === "/api/sign-in") return login.page();
      if (path === "/api/sign-out" && request.headers.get("sec-fetch-site") === "same-origin")
        return login.page();
    } else if (login && (path === "/api/sign-in" || path === "/api/callback"))
      return login.respond(url, new Bun.CookieMap(request.headers.get("cookie") ?? ""), accounts);
  }
  if ((request.method !== "GET" || path === "/game") && request.headers.get("origin") !== origin)
    return error(403, "Wrong origin");
  const secure = origin.startsWith("https:");
  if (login instanceof Clerk && path === "/api/callback" && request.method === "POST") {
    const identity = await login.subject(request.headers.get("authorization") ?? "");
    if (!identity) return error(401, "Sign-in failed");
    return sessionResponse(accounts.identify(identity.issuer, identity.subject), SESSION_SECONDS, secure);
  }
  const token =
    new Bun.CookieMap(request.headers.get("cookie") ?? "").get(secure ? "__Host-session" : "session") ?? "";
  if (path === "/api/session" && request.method === "POST") {
    if (login) return error(403, "Preview codes are disabled");
    const key = accounts.signIn((await request.text()).trim());
    return key ? sessionResponse(key, SESSION_SECONDS, secure) : error(401, "Invalid sign-in code");
  }
  const account = accounts.authenticate(token);
  if (!account) return error(401, "Sign in to play");
  if (path === "/api/session" && request.method === "DELETE") {
    accounts.signOut(token);
    signedOut(token);
    const response = sessionResponse("", 0, secure);
    if (login instanceof Clerk) response.headers.set("X-Clerk-Sign-Out", "1");
    return response;
  }
  return { token, account };
}
