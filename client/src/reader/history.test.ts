import { expect, test } from "bun:test";
import { groups, remember } from "./history";

test("group wrapped lines without dropping choices or keeping partial messages", () => {
  const blocks = groups(
    ["ご説明が", "必要ですか？", "はい", "いいえ"].map((text, i) => ({
      text,
      group: Math.max(i - 1, 0),
      x: 0,
      y: i / 5,
      width: 1,
      height: 0.1,
    })),
  );
  expect(blocks).toEqual(["ご説明が必要ですか？", "はい", "いいえ"]);
  const past = [["ご説明が"], ["こちらです。"]] as const;
  expect(remember(past, blocks)).toEqual([blocks, past[1]]);
  expect(remember([blocks], blocks)).toEqual([blocks]);
});
