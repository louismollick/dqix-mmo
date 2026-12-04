import { describe, expect, it } from "vitest";
import { clerkHost } from "./clerk-host";

describe("clerkHost", () => {
  it("decodes a live key, unpadded like Clerk issues them", () => {
    // base64 of "clerk.dqix-mmo.louismollick.com$", without its trailing "="
    expect(clerkHost("pk_live_Y2xlcmsuZHFpeC1tbW8ubG91aXNtb2xsaWNrLmNvbSQ")).toBe(
      "clerk.dqix-mmo.louismollick.com",
    );
  });

  it("decodes a test key, padded", () => {
    expect(clerkHost(`pk_test_${btoa("happy-fox-12.clerk.accounts.dev$")}`)).toBe(
      "happy-fox-12.clerk.accounts.dev",
    );
  });

  it("has no host without a publishable key", () => {
    expect(clerkHost(undefined)).toBeNull();
    expect(clerkHost("")).toBeNull();
    expect(clerkHost(`sk_live_${btoa("clerk.example.com$")}`)).toBeNull();
    expect(clerkHost("pk_live_not*base64")).toBeNull();
    expect(clerkHost("pk_live_%%%")).toBeNull();
  });

  it("has no host when the decoded key isn't `<host>$`", () => {
    expect(clerkHost(`pk_live_${btoa("clerk.example.com")}`)).toBeNull();
    expect(clerkHost(`pk_live_${btoa('x"><script>$')}`)).toBeNull();
    expect(clerkHost(`pk_live_${btoa("localhost$")}`)).toBeNull();
  });
});
