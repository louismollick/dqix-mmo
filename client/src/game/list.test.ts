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
  second: false,
  pick: true,
};

test("a burst moves relative to the predicted row and confirms once", () => {
  const c = new ListCursor();
  c.show(list, 0, 1);
  for (let i = 1; i <= 5; i += 2) {
    expect(c.input(128, i)).toBe("move");
    c.input(0, i + 1);
  }
  c.show({ ...list, cursor: 1 }, 2, 2);
  expect(c.cursor).toEqual({ second: false, x: 4, y: 10, toX: 4, to: 24 });
  const pick = c.input(1, 7);
  if (typeof pick !== "object") throw Error("missing pick");
  expect(pick.row).toBe(1);
  c.input(0, 8);
  expect(c.input(1, 9)).toBe("block");
  c.reply({ type: "actionReply", id: pick.id, reason: "stale" });
  expect(c.cursor).toBeUndefined();
  c.input(0, 10);
  expect(c.input(2, 11)).toBeUndefined();
});

test("confirming before releasing the direction picks the displayed row", () => {
  const c = new ListCursor();
  c.show(list, 0, 1);
  c.input(128, 1);
  const pick = c.input(129, 2);
  if (typeof pick !== "object") throw Error("missing pick");
  expect(pick.row).toBe(1);
  expect(c.input(1, 3)).toBe("block");
  c.reply({ type: "actionReply", id: pick.id });
  c.show({ ...list, revision: "abc-2" }, 3, 5);
  expect(c.input(65, 4)).toBe("block");
});

test("paging, a new window, and unrecognized screens leave the native cursor alone", () => {
  const c = new ListCursor();
  c.show(list, 0, 1);
  expect(c.input(32, 1)).toBeUndefined();
  c.input(0, 2);
  c.input(64, 3);
  expect(c.cursor?.to).toBe(24);
  c.show({ ...list, revision: "abc-2", pick: false }, 2, 2);
  expect(c.cursor).toBeUndefined();
  expect(c.input(1, 4)).toBeUndefined();
  c.show(undefined, 4, 3);
  expect(c.input(128, 5)).toBeUndefined();
});

test("the pen previews a known hit box while the original still decides when a tap confirms", () => {
  const c = new ListCursor();
  c.show(
    {
      ...list,
      second: true,
      touch: [
        [20, 13, 35, 12],
        [20, 27, 42, 12],
      ],
    },
    0,
    1,
  );
  expect(c.input(0, 1, { x: 20, y: 39 })).toBeUndefined();
  expect(c.input(0, 2, { x: 20, y: 27 })).toBe("move");
  expect(c.cursor).toEqual({ second: true, x: 4, y: 10, toX: 4, to: 24 });
  expect(c.input(0, 3, { x: 20, y: 27 })).toBeUndefined();
});
