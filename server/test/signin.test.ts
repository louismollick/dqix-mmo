import { expect, test } from "bun:test";
import { exportJWK, generateKeyPair, SignJWT } from "jose";
import * as oidc from "openid-client";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { identityProvider, SignIn } from "../src/signin.ts";

test("incomplete external sign-in settings cannot silently enable preview codes", async () => {
  expect(await identityProvider({})).toBeUndefined();
  await expect(identityProvider({ DQIX_ORIGIN: "https://play.invalid" })).rejects.toThrow("OIDC");
  await expect(identityProvider({ OIDC_CLIENT_ID: "test" })).rejects.toThrow("OIDC");
});

test("sign-in binds a one-use code to this browser and a verified issuer and subject", async () => {
  const account = new Accounts(openDatabase(":memory:"));
  try {
    const origin = "https://play.invalid";
    const issuer = "https://identity.invalid";
    const client = "local-test";
    const config = new oidc.Configuration(
      {
        issuer,
        authorization_endpoint: `${issuer}/authorize`,
        token_endpoint: `${issuer}/token`,
        jwks_uri: `${issuer}/keys`,
      },
      client,
      "local-secret",
    );
    const keys = await generateKeyPair("RS256");
    const other = await generateKeyPair("RS256");
    let nonce = "";
    let challenge = "";
    let valid = true;
    let verified = 0;
    config[oidc.customFetch] = async (url, request) => {
      if (url === `${issuer}/keys`) return Response.json({ keys: [await exportJWK(keys.publicKey)] });
      if (url !== `${issuer}/token`) throw new Error("Unexpected request");
      const form = new URLSearchParams(String(request.body));
      if (
        form.get("redirect_uri") !== `${origin}/api/callback` ||
        form.get("code") !== "local" ||
        (await oidc.calculatePKCECodeChallenge(form.get("code_verifier") ?? "")) !== challenge
      )
        return new Response(null, { status: 400 });
      verified++;
      const token = await new SignJWT({ nonce })
        .setProtectedHeader({ alg: "RS256" })
        .setIssuer(issuer)
        .setSubject("player")
        .setAudience(client)
        .setIssuedAt()
        .setExpirationTime("2m")
        .sign(valid ? keys.privateKey : other.privateKey);
      return Response.json({ id_token: token, token_type: "Bearer", access_token: "unused" });
    };
    const login = new SignIn(origin, config);
    const begin = async () => {
      const result = await login.respond(new URL("/api/sign-in", origin), new Bun.CookieMap(), account);
      const location = new URL(result.headers.get("location") ?? "");
      expect(location.searchParams.get("scope")).toBe("openid");
      expect(location.searchParams.get("code_challenge_method")).toBe("S256");
      nonce = location.searchParams.get("nonce") ?? "";
      challenge = location.searchParams.get("code_challenge") ?? "";
      const callback = new URL("/api/callback", origin);
      callback.searchParams.set("state", location.searchParams.get("state") ?? "");
      callback.searchParams.set("code", "local");
      const cookies = new Bun.CookieMap(result.headers.get("set-cookie")?.split(";")[0] ?? "");
      return { cookies, callback };
    };
    const attempt = await begin();
    const finish = () => login.respond(attempt.callback, attempt.cookies, account);
    expect((await login.respond(attempt.callback, new Bun.CookieMap(), account)).status).toBe(400);
    const result = await finish();
    expect(result.status).toBe(303);
    expect(verified).toBe(1);
    expect(result.headers.get("location")).toBe("/");
    const cookie = result.headers.getSetCookie().find((s) => s.startsWith("__Host-session="));
    expect(cookie).toContain("HttpOnly; SameSite=Strict; Secure");
    const id = account.authenticate(cookie?.split(";")[0]?.split("=")[1] ?? "");
    expect(id).toBeTruthy();
    expect(account.authenticate(account.identify(issuer, "player"))).toBe(id);
    expect(account.authenticate(account.identify(`${issuer}/other`, "player"))).not.toBe(id);
    expect((await finish()).status).toBe(400);
    for (const kind of ["state", "nonce", "signature"]) {
      const { callback, cookies } = await begin();
      if (kind === "state") callback.searchParams.set("state", "wrong");
      if (kind === "nonce") nonce = "wrong";
      valid = kind !== "signature";
      const fail = await login.respond(callback, cookies, account);
      expect(fail.status).toBe(400);
      expect(fail.headers.get("Set-Cookie")).not.toContain("__Host-session");
    }
    expect(verified).toBe(3);
  } finally {
    account.db.close();
  }
});

test("external sign-in cannot reuse a preview session database in either direction", async () => {
  const { mkdtempSync, rmSync } = await import("node:fs");
  const { tmpdir } = await import("node:os");
  const { join } = await import("node:path");
  const root = mkdtempSync(join(tmpdir(), "identity-"));
  try {
    const preview = join(root, "preview.sqlite");
    const external = join(root, "external.sqlite");
    const local = new Accounts(openDatabase(preview));
    const user = local.provision();
    const token = local.signIn(user.code) ?? "";
    local.db.close();
    expect(() => openDatabase(preview, "external")).toThrow("Wrong sign-in mode");
    const same = new Accounts(openDatabase(preview));
    expect(same.authenticate(token)).toBe(user.id);
    same.db.close();
    const live = new Accounts(openDatabase(external, "external"));
    const session = live.identify("https://identity.invalid", "person");
    expect(live.authenticate(token)).toBeUndefined();
    live.db.close();
    expect(() => openDatabase(external)).toThrow("Wrong sign-in mode");
    const again = new Accounts(openDatabase(external, "external"));
    expect(again.authenticate(session)).toBeTruthy();
    again.db.close();
  } finally {
    rmSync(root, { recursive: true });
  }
});

test("Clerk only accepts active sessions signed for this site and issuer", async () => {
  const { Clerk } = await import("../src/clerk.ts");
  const origin = "https://play.invalid";
  const issuer = "https://clerk.play.invalid";
  const key = `pk_live_${Buffer.from("clerk.play.invalid$").toString("base64url")}`;
  expect((await identityProvider({ DQIX_ORIGIN: origin, CLERK_PUBLISHABLE_KEY: key }))?.provider).toBe(
    "Clerk",
  );
  await expect(identityProvider({ DQIX_ORIGIN: origin, CLERK_PUBLISHABLE_KEY: "bad" })).rejects.toThrow(
    "Clerk",
  );
  await expect(
    identityProvider({ DQIX_ORIGIN: origin, CLERK_PUBLISHABLE_KEY: key, OIDC_ISSUER: issuer }),
  ).rejects.toThrow("one sign-in provider");
  const keys = await generateKeyPair("RS256");
  const other = await generateKeyPair("RS256");
  const login = new Clerk(origin, key, async () => keys.publicKey);
  const now = Math.floor(Date.now() / 1000);
  async function check(overrides = {}, signingKey = keys.privateKey) {
    const jwt = await new SignJWT({
      iss: issuer,
      sub: "player",
      sid: "session",
      azp: origin,
      nbf: now - 5,
      exp: now + 60,
      ...overrides,
    })
      .setProtectedHeader({ alg: "RS256" })
      .sign(signingKey);
    return login.subject(`Bearer ${jwt}`);
  }
  expect(await check()).toEqual({ issuer, subject: "player" });
  expect(await check({}, other.privateKey)).toBeUndefined();
  for (const fields of [
    { iss: origin },
    { azp: issuer },
    { exp: now - 1 },
    { nbf: now + 60 },
    { sts: "pending" },
    { sid: "" },
  ])
    expect(await check(fields)).toBeUndefined();
});
