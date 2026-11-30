import { expect, test } from "vitest";
import { parseChat } from "./chat-input";

test("plain text is Map chat; /w is a whisper", () => {
  expect(parseChat("  hi all ", null)).toEqual({ scope: "map", text: "hi all" });
  expect(parseChat("/w Bobbo  hey there", null)).toEqual({
    scope: "whisper",
    to: { name: "Bobbo" },
    text: "hey there",
  });
  expect(parseChat("/lol", null)).toEqual({ scope: "map", text: "/lol" });
});

test("/visit and /invite ask by name", () => {
  expect(parseChat("/visit Ann", null)).toEqual({ scope: "ask", to: { name: "Ann" }, kind: "visit" });
  expect(parseChat("/Invite  Cid ", null)).toEqual({ scope: "ask", to: { name: "Cid" }, kind: "invite" });
  expect(parseChat("/invite", null)).toBeNull();
});

test("nothing to send", () => {
  for (const s of ["", "   ", "/w", "/w Bobbo", "/w Bobbo  "]) expect(parseChat(s, null)).toBeNull();
});

test("a whisper to the picked player goes by id", () => {
  const picked = { id: "abc", name: "Bobbo" };
  expect(parseChat("/w bobbo hi", picked)).toEqual({ scope: "whisper", to: { id: "abc" }, text: "hi" });
  expect(parseChat("/w Ann hi", picked)).toEqual({ scope: "whisper", to: { name: "Ann" }, text: "hi" });
});
