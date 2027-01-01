import { normalize, type Point, Q } from "@dqix/rom/contact";
import type { Pose } from "@dqix/rom/walk";
import type { EventState } from "../event.ts";
import type { Collision } from "./collision.ts";
import { type Arrival, contains, rotate, type Zone } from "./map.ts";

export type Door = { group: number; entry: number };
export type Doors = {
  opened: Door[];
  mask?: number;
  pushes: number;
  locks?: Record<number, boolean>;
  faded?: Record<string, true>;
};
export function isOpen(doors: Doors, door: Door | Collision) {
  const entry = "hinge" in door ? door.hinge : door.entry;
  return doors.opened.some((d) => d.group === door.group && d.entry === entry);
}
function direction(yaw: number) {
  const { x, z } = rotate({ x: 0, y: 0, z: Q }, yaw);
  return normalize(x, 0, z);
}
const dot = (a: Point, b: Point) => Math.round((a.x * b.x + a.z * b.z) / Q);

// Both leaves share one push count. A fourth push triggers the same action as examine.
export function doorPrompt(zone: Zone, doors: Doors, leader: Pose, input: number | null, aim?: Point) {
  const targets: number[] = [];
  let slow = false,
    pushed = false,
    open = false;
  const facing = aim ?? direction(input ?? leader.yaw);
  for (let i = zone.features.length - 1; i >= 0 && targets.length < 2; i--) {
    const f = zone.features[i];
    if (
      f?.data.type !== "door" ||
      f.data.flags & 1 ||
      (doors.locks?.[i] ?? !!(f.data.flags & 4)) ||
      isOpen(doors, f.data) ||
      !contains(f, leader)
    )
      continue;
    const axis = direction(f.facing),
      alignment = dot(axis, facing);
    if (input === null || alignment <= 409) slow = true;
    if (f.data.flags & 16) {
      const offset = normalize(leader.x - f.center.x, 0, leader.z - f.center.z);
      if (dot(axis, offset) > 0 ? alignment >= 0 : alignment <= 0) continue;
    } else if (alignment > 0) continue;
    targets.push(i);
    if (doors.pushes > 2) {
      if (!pushed) open = true;
    } else if (leader.moving && Math.abs(alignment) > 2908) {
      if (!pushed) doors.pushes++;
      pushed = true;
    } else doors.pushes = 0;
  }
  return { targets, open, slow };
}

// Trigger 0x11 runs before the door moves. The script can block this attempt or
// change the arrival. Matching features on the opposite side share the same hinge.
export function openDoor(zone: Zone, doors: Doors, index: number, decision: "locked" | "open" | Arrival) {
  const door = zone.features[index]?.data;
  if (door?.type !== "door") throw RangeError("Not a door");
  if (door.flags & 1 || (doors.locks?.[index] ?? !!(door.flags & 4)) || isOpen(doors, door)) return [];
  const { group, entry, sound } = door;
  if (decision === "locked") {
    doors.pushes = 0;
    return [{ kind: "lockedDoor" as const, group, entry }];
  }
  recordDoor(zone, doors, index);
  const event = { kind: "openDoor" as const, group, entry, sound };
  if (door.destination?.map)
    return [event, { kind: "travel" as const, arrival: decision === "open" ? door.destination : decision }];
  doors.pushes = 0;
  return [event];
}

// The quick-save bit is the ordinal among door features, not the hinge
// identifier. A scripted opening can also move the opposite side.
export function recordDoor(zone: Zone, doors: Doors, index: number) {
  const d = zone.features[index]?.data;
  if (d?.type !== "door") throw Error("Missing door");
  doors.opened.push({ group: d.group, entry: d.entry });
  const ordinal = zone.features.slice(0, index).filter((f) => f.data.type === "door").length;
  if (ordinal < 16 && !(d.flags & 0x208)) doors.mask = (doors.mask ?? 0) | (1 << ordinal);
}

// 021561e0 records scripted doors only when the event ends. A faded
// travel door still accepts a push, unlike an ordinary opened hinge.
export function finishDoors(zone: Zone, doors: Doors, changes: EventState["doors"]) {
  if (!Object.keys(changes).length) return;
  let ordinal = 0;
  for (const { data: d } of zone.features) {
    if (d.type !== "door") continue;
    const bit = ordinal < 16 ? 1 << ordinal : 0;
    ordinal++;
    const key = `${d.group}/${d.entry}`;
    const change = changes[key];
    if (!change) continue;
    if (change.open) {
      if (bit) doors.mask = (doors.mask ?? 0) | bit;
      // Bits 7 and 8 select the alternate opening motions without a fade.
      if (!(change.flags & 0x180)) {
        doors.faded ??= {};
        doors.faded[key] = true;
      }
    } else {
      if (doors.faded) delete doors.faded[key];
      if (doors.mask) doors.mask &= ~bit;
    }
  }
}

export function restoreDoors(zone: Zone, doors: Doors, mask: number) {
  let bit = 1;
  for (const f of zone.features) {
    const d = f.data;
    if (d.type !== "door") continue;
    // 02018c74 cannot reopen a transfer door from a quick save.
    if (d.flags & 8) mask &= ~bit;
    if (mask & bit && !isOpen(doors, d)) doors.opened.push({ group: d.group, entry: d.entry });
    bit <<= 1;
  }
  doors.mask = mask;
}
