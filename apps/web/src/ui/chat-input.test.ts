import { expect, test } from "vitest";
import { parseChat } from "./chat-input";

test("plain text is Map chat; /p is Party chat; /w is a whisper", () => {
  expect(parseChat("  hi all ", null)).toEqual({ scope: "map", text: "hi all" });
  expect(parseChat("/p on my way", null)).toEqual({ scope: "party", text: "on my way" });
  expect(parseChat("/party ok", null)).toEqual({ scope: "party", text: "ok" });
  expect(parseChat("/w Bobbo  hey there", null)).toEqual({
    scope: "whisper",
    to: { name: "Bobbo" },
    text: "hey there",
  });
  expect(parseChat("/lol", null)).toEqual({ scope: "map", text: "/lol" });
});

test("nothing to send", () => {
  for (const s of ["", "   ", "/p", "/p  ", "/w", "/w Bobbo", "/w Bobbo  "])
    expect(parseChat(s, null)).toBeNull();
});

test("a whisper to the picked player goes by id", () => {
  const picked = { id: "abc", name: "Bobbo" };
  expect(parseChat("/w bobbo hi", picked)).toEqual({ scope: "whisper", to: { id: "abc" }, text: "hi" });
  expect(parseChat("/w Ann hi", picked)).toEqual({ scope: "whisper", to: { name: "Ann" }, text: "hi" });
});
