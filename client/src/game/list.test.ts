import { expect, test } from "bun:test";
import type { NativeList } from "@dqix/wire/picture";
import { ListCursor } from "./list.ts";

const list: NativeList = {
  revision: "abc-1",
  rows: [
    [4, 10, 1, 1, -1, -1],
    [4, 24, 0, 0, -1, -1],
  ],
  cursor: 0,
  drawn: 0,
  pick: true,
};

test("a burst moves relative to the predicted row and confirms once", () => {
  const c = new ListCursor();
  c.show(list, 0, 1);
  for (let i = 1; i <= 5; i += 2) {
    expect(c.input(128, i, false)).toBe("move");
    c.input(0, i + 1, false);
  }
  c.show({ ...list, cursor: 1 }, 2, 2);
  expect(c.cursor).toEqual({ x: 4, y: 10, toX: 4, to: 24 });
  const pick = c.input(1, 7, false);
  if (typeof pick !== "object") throw Error("missing pick");
  expect(pick.row).toBe(1);
  c.input(0, 8, false);
  expect(c.input(1, 9, false)).toBe("block");
  c.reply({ type: "actionReply", id: pick.id, reason: "stale" });
  expect(c.cursor).toBeUndefined();
  c.input(0, 10, false);
  expect(c.input(2, 11, false)).toBe("back");
});

test("paging, a new window, and unrecognized screens leave the native cursor alone", () => {
  const c = new ListCursor();
  c.show(list, 0, 1);
  expect(c.input(32, 1, false)).toBeUndefined();
  c.input(0, 2, false);
  c.input(64, 3, false);
  expect(c.cursor?.to).toBe(24);
  c.show({ ...list, revision: "abc-2", pick: false }, 2, 2);
  expect(c.cursor).toBeUndefined();
  expect(c.input(1, 4, false)).toBeUndefined();
  c.show(undefined, 4, 3);
  expect(c.input(128, 5, false)).toBeUndefined();
});
