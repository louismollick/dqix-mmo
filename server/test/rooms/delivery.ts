import { expect } from "bun:test";
import type { MenuRequest } from "@dqix/wire/menu";
import type { FieldAction, RoomView } from "@dqix/wire/room";
import { required } from "@dqix/world/records";

export type Controls = {
  view(): RoomView;
  field(action: FieldAction): void;
  menu(action: MenuRequest["action"]): void;
  step(direction?: number): void;
  pickup(item: number): void;
};
export const wing = 0x5603;

// Player inputs in eighth turns from south. Stop held movement at map changes.
function movement({ view, step }: Controls) {
  const map = () => required(view().seats[0]).map;
  function walk(...moves: [heading: number, strides: number][]) {
    const start = map();
    for (const [heading, strides] of moves) {
      for (let i = 0; i < strides; i++) {
        if (map() !== start) return;
        step(heading * 3217);
      }
    }
  }
  function wait(frames: number) {
    for (let i = 0; i < frames; i++) step();
  }
  return { walk, wait };
}

export function twoShops(controls: Controls, items: number[]) {
  const { view, field, menu, step } = controls;
  const { walk, wait } = movement(controls);
  function buy(...basket: number[]) {
    field({ kind: "examine" });
    step();
    expect(view().prompt).toMatchObject({ kind: "service", name: "shop", busy: false });
    for (const item of basket) menu({ kind: "buy", item, count: 1, recipient: "bag", equip: [] });
    menu({ kind: "leaveShop" });
  }
  function fly(id: number) {
    menu({ kind: "openMenu" });
    menu({ kind: "nativeItem", from: { member: "bag", item: wing } });
    expect(view().prompt?.kind).toBe("zoom");
    field({ kind: "zoom", id });
    wait(5);
  }
  walk([5, 10], [3, 10], [5, 5], [4, 5], [3, 5], [2, 15]);
  wait(3);
  walk([0, 20], [7, 20], [0, 60], [1, 10], [0, 40], [1, 40], [2, 20], [1, 15]);
  // This route leaves the castle. Finish the story scene before visiting either shop.
  expect(view().prompt?.kind).toBe("event");
  for (let i = 0; i < 1200 && !view().controlled; i++) {
    const p = view().prompt;
    if (p?.kind === "event" && p.message !== undefined && p.prompt !== "time")
      field({ kind: "reply", choice: p.prompt === "yesNo" ? "yes" : "continue" });
    else step();
  }
  expect(view().controlled).toBeTrue();
  walk([0, 40], [1, 10], [0, 30], [1, 40], [0, 10], [1, 5], [0, 6], [2, 5]);
  field({ kind: "examine" });
  wait(4);
  walk([2, 29]);
  wait(5);
  buy(required(items[0]), required(items[1]));
  walk([5, 7], [6, 44]);
  wait(4);
  fly(1);
  walk([4, 60]);
  wait(4);
  walk([4, 20], [5, 40], [6, 10], [5, 20], [4, 40], [5, 20], [3, 50], [2, 8]);
  buy(required(items[2]));
  fly(2);
  walk([4, 50]);
  wait(4);
  walk([4, 50], [5, 10], [4, 70], [5, 10], [4, 100], [3, 10], [4, 75]);
  wait(5);
  walk([5, 30], [6, 20], [5, 20], [4, 120], [3, 30], [5, 20]);
  wait(4);
  walk([0, 27], [2, 9], [4, 5]);
  wait(3);
}

// Cross the bridge, collect both deliveries on the far bank and walk back.
export function gatherPair(controls: Controls, items: number[]) {
  const { walk, wait } = movement(controls);
  const item = required(items[0]);
  walk([0, 140]);
  wait(3);
  walk(
    [1, 57],
    [2, 19],
    [1, 19],
    [2, 133],
    [1, 19],
    [2, 19],
    [3, 38],
    [2, 19],
    [3, 95],
    [4, 19],
    [5, 76],
    [6, 228],
    [4, 6],
  );
  controls.pickup(item);
  wait(4);
  for (let i = 0; i < 12; i++) controls.step(5454);
  controls.pickup(item);
  wait(4);
  walk(
    [2, 19],
    [1, 19],
    [2, 171],
    [1, 19],
    [0, 19],
    [1, 19],
    [0, 38],
    [7, 38],
    [6, 152],
    [5, 133],
    [6, 19],
    [5, 114],
  );
  wait(4);
  walk([4, 65], [3, 15], [4, 8]);
  wait(3);
}
