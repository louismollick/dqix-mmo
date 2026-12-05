import { expect, test } from "vitest";
import { ShadowStart, signTicket, ticketForSlot, verifyTicket } from "./shadow";

const t = {
  player: "a1b2c3d4e5f60718",
  hero: "0f0e0d0c-0b0a-0908-0706-050403020100",
  lease: "l",
  exp: 2_000_000_000_000,
};

test("a ticket is good only with its secret, unchanged and before it expires", async () => {
  const ticket = await signTicket("secret", t);
  expect(await verifyTicket("secret", ticket, 1_000)).toEqual(t);
  expect(await verifyTicket("other", ticket, 1_000)).toBeNull();
  expect(await verifyTicket("secret", ticket, t.exp + 1)).toBeNull();
  const [payload, sig] = ticket.split(".");
  const forged = btoa(JSON.stringify({ ...t, hero: "someone else's" })).replace(/=+$/, "");
  expect(await verifyTicket("secret", `${forged}.${sig}`, 1_000)).toBeNull();
  expect(await verifyTicket("secret", `${payload}.${sig}.x`, 1_000)).toBeNull();
  expect(await verifyTicket("secret", "garbage", 1_000)).toBeNull();
});

test("the page's start message", () => {
  expect(
    ShadowStart.safeParse({
      t: "start",
      engine: "938c4ffd3345f52b",
      rtc: 1_760_000_000,
      utcOffset: -18000,
      dqvcWeek: 853,
    }).success,
  ).toBe(true);
  expect(
    ShadowStart.safeParse({ t: "start", engine: "x", rtc: 1.5, utcOffset: 0, dqvcWeek: 0 }).success,
  ).toBe(false);
  // the game's language: English unless the page says (an older page says nothing), and only the five
  const base = { t: "start", engine: "x", rtc: 1_760_000_000, utcOffset: 0, dqvcWeek: 0 };
  expect(ShadowStart.parse(base).language).toBe(1);
  expect(ShadowStart.parse({ ...base, language: 4 }).language).toBe(4);
  expect(ShadowStart.safeParse({ ...base, language: 0 }).success).toBe(false);
  expect(ShadowStart.safeParse({ ...base, language: 6 }).success).toBe(false);
  expect(ShadowStart.safeParse({ t: "start", rtc: 1_760_000_000, utcOffset: 0, dqvcWeek: 0 }).success).toBe(
    false,
  );
});

test("a shadow in a slot takes only tickets for its slot; one without a slot takes any", () => {
  const t = { player: "p", hero: "h", lease: "l", exp: 1 };
  expect(ticketForSlot({ ...t, slot: "s2" }, "s2")).toBe(true);
  expect(ticketForSlot({ ...t, slot: "s1" }, "s2")).toBe(false);
  expect(ticketForSlot(t, "s2")).toBe(false); // (from before slots: it would run in two at once)
  expect(ticketForSlot({ ...t, slot: "s1" }, "")).toBe(true);
  expect(ticketForSlot(t, "")).toBe(true);
  expect(ticketForSlot(null, "")).toBe(false);
});
