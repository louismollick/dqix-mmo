import { expect, test } from "bun:test";
import type { NativeList } from "@dqix/wire/picture";
import { HeldButtons } from "./dialogue.ts";
import { ListCursor } from "./list.ts";

function driver() {
  const keys = new HeldButtons();
  const c = new ListCursor(keys);
  function input(mask: number, number: number, pen?: { x: number; y: number }) {
    const { buttons, point } = keys.change(mask, pen);
    return c.input(buttons, number, point);
  }
  return { c, input, keys };
}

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
  const { c, input } = driver();
  c.show(list, 0, 1);
  for (let i = 1; i <= 5; i += 2) {
    expect(input(128, i)).toBe("move");
    input(0, i + 1);
  }
  c.show({ ...list, cursor: 1 }, 2, 2);
  expect(c.cursor).toEqual({ second: false, x: 4, y: 10, toX: 4, to: 24 });
  const pick = input(1, 7);
  if (typeof pick !== "object") throw Error("missing pick");
  expect(pick.row).toBe(1);
  input(0, 8);
  expect(input(1, 9)).toBe("block");
  c.reply({ type: "actionReply", id: pick.id, reason: "stale" });
  expect(c.cursor).toBeUndefined();
  input(0, 10);
  expect(input(2, 11)).toBeUndefined();
});

test("a fresh Down and A together let the bank move before confirming", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  expect(input(128 | 1, 1)).toBeUndefined();
  input(0, 2);
  // The next press belongs to the amount window, even before it arrives.
  expect(input(1, 3)).toBeUndefined();
});

test("confirming before releasing the direction picks the displayed row", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  input(128, 1);
  const pick = input(129, 2);
  if (typeof pick !== "object") throw Error("missing pick");
  expect(pick.row).toBe(1);
  expect(input(1, 3)).toBe("block");
  c.reply({ type: "actionReply", id: pick.id });
  c.show({ ...list, revision: "abc-2" }, 3, 5);
  expect(input(65, 4)).toBe("block");
});

test("paging, a new window, and unrecognized screens leave the native cursor alone", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  expect(input(32, 1)).toBeUndefined();
  input(0, 2);
  input(64, 3);
  expect(c.cursor?.to).toBe(24);
  c.show({ ...list, revision: "abc-2", pick: false }, 2, 2);
  expect(c.cursor).toBeUndefined();
  expect(input(1, 4)).toBeUndefined();
  c.show(undefined, 4, 3);
  expect(input(128, 5)).toBeUndefined();
});

test("the pen previews a known hit box while the original still decides when a tap confirms", () => {
  const { c, input } = driver();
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
  expect(input(0, 1, { x: 20, y: 39 })).toBeUndefined();
  input(0, 2);
  expect(input(0, 3, { x: 20, y: 27 })).toBe("move");
  expect(c.cursor).toEqual({ second: true, x: 4, y: 10, toX: 4, to: 24 });
  expect(input(0, 4, { x: 20, y: 13 })).toBeUndefined();
  expect(c.cursor?.to).toBe(24);
  input(0, 5);
  expect(input(0, 6, { x: 20, y: 13 })).toBe("move");
  expect(c.cursor).toBeUndefined();
});

test("an unconfirmed row expires five ticks after the move itself is acknowledged", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  expect(input(128, 1)).toBe("move");
  c.show(list, 1, 2);
  c.show(list, 1, 6);
  expect(c.cursor?.to).toBe(24);
  c.show(list, 1, 7);
  expect(c.cursor).toBeUndefined();
});

test("a release consumed by dialogue leaves the next list confirm available", () => {
  const { c, keys, input } = driver();
  input(1, 1);
  keys.capture(true);
  keys.change(0);
  keys.capture(false);
  c.show(list, 1, 1);
  expect(input(1, 2)).toMatchObject({ type: "pick", row: 0 });
});

test("returning to the previous row keeps the arrow there while old sprites arrive", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  input(128, 1);
  input(0, 2);
  input(64, 3);
  c.show({ ...list, cursor: 1 }, 3, 3);
  c.show({ ...list, drawn: 1 }, 3, 4);
  expect(c.cursor?.to).toBe(10);
  expect(input(128, 4)).toBe("move");
  const pick = input(1, 5);
  expect(pick).toMatchObject({ type: "pick", row: 1 });
});

test("page, move and confirm stay ordered until the new page catches up", () => {
  for (const key of [2, 4, 16, 32, 256, 512, 1024, 2048]) {
    const { c, input } = driver();
    c.show({ ...list, paged: key >= 16 && key <= 512 }, 0, 1);
    expect(input(key, 1)).toBeUndefined();
    input(0, 2);
    c.show(list, 1, 2);
    expect(input(128, 3)).toBeUndefined();
    input(0, 4);
    const page = { ...list, revision: "abc-2" };
    c.show(page, 2, 4);
    expect(input(1, 5)).toBeUndefined();
    input(0, 6);
    c.show(page, 6, 9);
    expect(input(128, 7)).toBe("move");
    input(0, 8);
    expect(input(1, 9)).toMatchObject({ type: "pick", row: 1, revision: page.revision });
  }
});

test("an unused direction leaves a pending row visible and confirmable", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  input(128, 1);
  input(0, 2);
  input(16, 3);
  input(0, 4);
  expect(c.cursor?.to).toBe(24);
  expect(input(1, 5)).toMatchObject({ type: "pick", row: 1 });
});

test("a move while the page is redrawing stays ahead of confirm", () => {
  const { c, input } = driver();
  c.show({ ...list, paged: true }, 0, 0);
  input(16, 1);
  input(0, 2);
  c.show(undefined, 2, 3);
  input(128, 3);
  input(0, 4);
  const page = { ...list, revision: "abc-2" };
  c.show(page, 2, 5);
  expect(input(1, 5)).toBeUndefined();
  input(0, 6);
  c.show(page, 6, 12);
  expect(input(128, 7)).toBe("move");
});

test("a late refusal cannot move the cursor in a replacement list", () => {
  const { c, input } = driver();
  c.show(list, 0, 1);
  const pick = input(1, 1);
  if (typeof pick !== "object") throw Error("Missing pick");
  input(0, 2);
  const next = { ...list, revision: "abc-2" };
  c.show(next, 2, 2);
  expect(input(128, 3)).toBe("move");
  input(0, 4);
  c.reply({ type: "actionReply", id: pick.id, reason: "stale" });
  expect(c.cursor?.to).toBe(24);
  expect(input(1, 5)).toMatchObject({ type: "pick", row: 1, revision: next.revision });
});
