import { expect, test } from "bun:test";
import {
  cellPosition,
  type PlacementAction,
  type PlacementMember,
  planBattlePlacement,
} from "./battle-placement.ts";

const pair: PlacementMember[] = [
  { id: 8, cell: 74, width: 4096 },
  { id: 24, cell: 4, width: 4096, enemy: true },
];
const strike: PlacementAction = {
  reach: "close",
  index: 0,
  orders: [{ actors: [8], target: 24 }],
};

test("a scripted approach can require a wait, and survives restoring its inputs", () => {
  const members = structuredClone(pair);
  const action = { ...strike, scripted: true };
  const saved = JSON.stringify({ members, action });
  const result = planBattlePlacement(members, action);
  const copy = JSON.parse(saved);
  expect(JSON.stringify({ members, action })).toBe(saved);
  expect(planBattlePlacement(copy.members, copy.action)).toEqual(result);
  expect(result.snap).toBe(true);
  expect(result.delay).toBe(500);
  expect(result.cells[0]?.reserved).toBeDefined();
  expect(result.cells[1]?.cell).toBe(pair[1]?.cell);
  expect(result.cells).toEqual(planBattlePlacement(members, strike).cells);
  expect(planBattlePlacement(members, strike).delay).toBe(0);
});

test("a stationary scripted action leaves the formation alone", () => {
  const result = planBattlePlacement(pair, { ...strike, reach: "stay", scripted: true });
  expect(result.cells).toEqual(pair.map(({ id, cell }) => ({ id, cell })));
  expect(result.snap).toBe(false);
  expect(result.delay).toBe(0);
});

test("a short walk keeps its destination and cannot cross a missing edge cell", () => {
  const action: PlacementAction = {
    ...strike,
    index: 1,
    orders: [{ actors: [24], target: 8 }, ...strike.orders],
  };
  const result = planBattlePlacement(
    [
      { id: 8, cell: 0, width: 4096 },
      { id: 24, cell: 27, width: 4096, enemy: true },
    ],
    action,
  );
  const actor = result.cells[0];
  expect(result.snap).toBe(false);
  expect(actor?.path?.[0]).toBe(actor?.cell);
  expect(actor?.path?.at(-1)).toBe(actor?.destination);
  expect(actor?.extension).toBe(result.cells[1]?.destination);
  expect(actor?.path?.every((c) => c % 18 !== 17 && cellPosition(c).x < 0)).toBe(true);
});

test("a large target keeps every chosen cell on the staggered grid", () => {
  const actor = { id: 1, cell: 0, width: 4096 };
  const target = { id: 2, cell: 40, width: 12288, enemy: true, extraRings: 1 };
  const action: PlacementAction = { index: 0, orders: [{ actors: [1], target: 2 }], reach: "outer" };
  for (let cell = 0; cell < 81; cell++) {
    if (cell % 18 === 17 || cell === target.cell) continue;
    const plan = planBattlePlacement([{ ...actor, cell }, target], action);
    const first = plan.cells[0];
    if (!first) throw Error("Missing attacker");
    for (const choice of [first.cell, first.reserved]) {
      expect(choice).toBeDefined();
      expect(choice).toBeGreaterThanOrEqual(0);
      expect(choice).toBeLessThan(81);
      expect((choice ?? 0) % 18).not.toBe(17);
    }
  }
});

test("a later mover cannot change the bend of an already planned approach", () => {
  const members = [58, 42, 40, 23, 7].map((cell, id) => ({ id, cell, enemy: id > 1, width: 4096 }));
  const orders = [
    { actors: [4], target: 1 },
    { actors: [0], target: 3 },
    { actors: [2], target: 1 },
    { actors: [1], target: 4 },
  ];
  const { cells } = planBattlePlacement(members, { index: 1, orders, reach: "close" });
  expect(cells[1]?.destination).toBe(25);
  expect(cells[2]?.extension).toBe(42);
});
