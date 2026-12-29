import { expect, test } from "bun:test";
import { Member } from "@dqix/world/hero";
import { SkillSelection } from "../../src/next/skills.ts";

function selection() {
  const m = new Member(new Uint8Array(572));
  m.vocation = 1;
  m.remainingSkillPoints = 2;
  m.skillPoints[1] = 99;
  m.skillPoints[2] = 100;
  const skills = new SkillSelection(
    { trees: [new Uint8Array(), Uint8Array.of(1, 2, 3, 4, 5)], skillIcons: Uint8Array.of(2, 1) },
    m,
    3,
    1,
  );
  return { m, skills };
}

test("postfight selection respects both caps, backs out and confirms only the final choices", () => {
  const { m, skills } = selection();
  const before = skills.menu();
  expect(before.panel.icon).toBe(1);
  for (const key of [1, 16, 128, 16, 128, 1]) expect(skills.press(key)).toBeUndefined();
  expect(before.allocation?.remaining).toBe(2);
  expect(skills.allocation.remaining).toBe(0);
  expect(skills.allocation.skills.map((s) => s.added)).toEqual([1, 0, 1, 0, 0]);
  skills.press(1);
  expect(skills.allocation.selected).toBe(5);
  skills.press(1);
  expect(skills.menu().confirm?.spend).toBeTrue();
  skills.press(2);
  expect(skills.menu().confirm).toBeUndefined();
  skills.press(1);
  expect(skills.press(1)).toEqual({
    kind: "allocate",
    member: 3,
    choices: [
      { tree: 1, points: 1 },
      { tree: 3, points: 1 },
    ],
  });
  expect(m.remainingSkillPoints).toBe(2);
  expect(m.skillPoints[1]).toBe(99);
});

test("pass discards additions and declining a question resumes selection", () => {
  const { skills } = selection();
  for (const key of [1, 2, 1, 128, 2]) skills.press(key);
  expect(skills.menu().confirm?.spend).toBeFalse();
  skills.press(128);
  skills.press(1);
  expect(skills.menu().confirm).toBeUndefined();
  expect(skills.allocation.remaining).toBe(1);
  skills.press(2);
  expect(skills.press(1)).toEqual({ kind: "pass", member: 3 });
  const empty = selection().skills;
  empty.press(64);
  empty.press(1);
  expect(empty.press(1)).toEqual({ kind: "pass", member: 3 });
});
