import type { mapList } from "./map.ts";

type Maps = ReturnType<typeof mapList>;
export function canHide(maps: Maps, id: number) {
  const group = maps.groups.get(id);
  return id !== 0x2710 && id !== 0x2774 && group !== 0x170c && group !== 0x1901 && maps.monsterZones.has(id);
}
export type Repel = { source: "item" | "skill"; since: number };
// The field clock counts one timestamp unit per 64 cycles. Keep counting
// through a message but defer the wear-off until the queue is empty.
export function expired(repel: Repel, maps: Maps, id: number, stamp: number, busy: boolean) {
  return !busy && (!canHide(maps, id) || (stamp - repel.since) * 64 >= 300 * 0x1ff6210);
}
