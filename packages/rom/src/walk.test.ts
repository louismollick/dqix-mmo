import { expect, test } from "bun:test";
import { step, type Terrain } from "./walk.ts";

test("a wall cannot slide the Hero back inside a blocking actor", () => {
  const floor = {
    a: { x: -10000, y: 0, z: -10000 },
    c: { x: 10000, y: 0, z: -10000 },
    b: { x: 0, y: 0, z: 10000 },
    n: { x: 0, y: 4096, z: 0 },
  };
  const wall = {
    a: { x: 0, y: -4096, z: -8192 },
    c: { x: 0, y: -4096, z: 8192 },
    b: { x: 0, y: 12288, z: 0 },
    n: { x: 4096, y: 0, z: 0 },
  };
  const pose = { x: 2048, y: 409, z: 0, speed: 393, yaw: 0, target: 0, moving: true };
  const actors = [{ x: 4900, y: 409, z: 3100, radius: 4096 }];
  const room = (walls: boolean): Terrain => ({
    blocks: [{ x: 0, y: 0, z: 0, sin: 0, cos: 1, unit: 1, query: () => (walls ? [floor, wall] : [floor]) }],
    exits: [],
    prompts: [],
  });
  const ground = room(true);
  expect(step(pose, 128, ground, [])).toMatchObject({ x: pose.x, z: 786 });
  expect(step(pose, 128, room(false), actors).x).toBeLessThan(pose.x);
  expect(step(pose, 128, ground, actors)).toEqual(pose);
});

test("the corner of a chest blocks a nearly square approach", () => {
  const pose = { x: -3848, y: -1, z: 1378, speed: 393, yaw: 6434, target: 6434, moving: true };
  const room = { blocks: [], exits: [], prompts: [] };
  const chest = { x: 0, y: 0, z: 0, chest: 0, closed: false };
  expect(step(pose, 80, room, [chest])).toMatchObject({ x: pose.x, z: pose.z });
});

test("facing a closed chest slows the next step on contact", () => {
  const pose = { x: 0, y: 0, z: -3423, speed: 393, yaw: 0, target: 0, moving: true };
  const room = { blocks: [], exits: [], prompts: [] };
  const chest = { x: 0, y: 0, z: 0, chest: 0, closed: true };
  expect(step(pose, 128, room, [chest]).speed).toBe(314);
  expect(step(pose, 128, room, [{ ...chest, closed: false }]).speed).toBe(393);
});

test("an aligned Hero keeps the full-turn representation of zero", () => {
  const pose = { x: 0, y: 0, z: 0, speed: 0, yaw: 25736, target: 0, moving: false };
  expect(step(pose, 0, { blocks: [], exits: [], prompts: [] }, [])).toEqual(pose);
});

test("B lets the current stride land and consumes a movement sample on release", () => {
  const room = { blocks: [], exits: [], prompts: [] };
  const pose = { x: 0, y: 0, z: 0, speed: 393, yaw: 0, target: 0, moving: true };
  const held = step(pose, 130, room, []);
  expect(held).toMatchObject({ z: 786, paused: true, speed: 0, moving: false });
  expect(step(held, 130, room, [])).toEqual(held);
  const release = step(held, 128, room, []);
  expect(release).toMatchObject({ z: 786, paused: false, speed: 0, moving: false });
  expect(step(release, 128, room, [])).toMatchObject({ z: 786, speed: 0, moving: true });
});
