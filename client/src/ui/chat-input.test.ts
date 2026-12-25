import { expect, test } from "bun:test";
import { CHAT_LIMIT, chatLength, parseChat } from "./chat-input.ts";

test("plain text goes to Map or Visit and commands work on either tab", () => {
  expect(parseChat(" hi all ", null, false, "map-1")).toEqual({
    type: "chat",
    room: "map-1",
    text: "hi all",
  });
  expect(parseChat("/lol", null, false, "map-1")).toEqual({ type: "chat", room: "map-1", text: "/lol" });
  expect(parseChat("/w Bobbo  hey there", null)).toEqual({
    type: "chat",
    to: { name: "Bobbo" },
    text: "hey there",
  });
  expect(parseChat("/visit Ann", null, true)).toEqual({ type: "ask", kind: "visit", to: { name: "Ann" } });
  expect(parseChat("/Invite  Cid ", null)).toEqual({ type: "ask", kind: "invite", to: { name: "Cid" } });
});

test("incomplete commands and whispers without a recipient never send publicly", () => {
  for (const line of ["", "  ", "/w", "/whisper Bobbo ", "/invite", "/visit "]) {
    expect(parseChat(line, null)).toBeNull();
  }
  expect(parseChat("private", null)).toBeNull();
  expect(parseChat("private", null, true)).toBeNull();
  expect(parseChat("/lol", null, true)).toBeNull();
});

test("a picked Hero gets whispers by id until the recipient changes", () => {
  const picked = { name: "Bob Bo", id: "abc" };
  const expected = { type: "chat", to: { id: "abc" }, text: "hi" } as const;
  expect(parseChat("/w Bob Bo ", picked)).toBeNull();
  expect(parseChat("/w bob bo hi", picked)).toEqual(expected);
  expect(parseChat("hi", picked, true)).toEqual(expected);
  expect(parseChat("/whisper Ann hi", picked, true)).toEqual({
    type: "chat",
    to: { name: "Ann" },
    text: "hi",
  });
});

test("the 160-character limit applies to the message, including supplementary characters", () => {
  const action = parseChat(`/w Ann ${"😀".repeat(160)}`, null);
  if (action?.type !== "chat") throw new Error("expected a whisper");
  expect(chatLength(action.text)).toBe(CHAT_LIMIT);
  expect(chatLength(`${action.text}a`)).toBeGreaterThan(CHAT_LIMIT);
});

test("a friend code command never posts the code to a room", () => {
  expect(parseChat("/friend abcde-12345", null, false, "map-1")).toEqual({
    type: "request",
    code: "abcde-12345",
  });
  for (const command of ["/friend", "/friend abcde-12345 extra"])
    expect(parseChat(command, null, false, "map-1")).toBeNull();
});
