import type { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Hero, Member } from "../hero.ts";
import type { Places, Trip } from "./trip.ts";

export function readWalking(rom: Rom, modules: ReturnType<typeof readProgram>) {
  const main = modules.find((m) => m.name === "main");
  const file = unfold(rom.file("data/prm/itembtlprm.nat"))[0]?.()[0];
  if (!main || !file) throw Error("Missing walking effects");
  const params = view(file),
    gear = new Map<number, number>();
  for (let i = 4; i + 44 <= file.length; i += 44)
    gear.set(params.getInt16(i + 40, true), params.getUint32(i, true));
  const stop = new Map<number, number>();
  const bytes = view(main.bytes);
  for (let i = 0x020e8cc5 - main.base, n = 0; n < 3; i += 2, n++)
    stop.set(bytes.getUint8(i), bytes.getUint8(i + 1));
  return { gear, stop };
}

export function walking() {
  return {
    hp: [40, 40, 40, 40],
    mp: [40, 40, 40, 40],
    hazards: [1, 1, 5, 5, 3].map((damage, i) => ({
      damage,
      interval: i === 0 ? 80 : 20,
      counters: Array.from({ length: 4 }, () => ({ elapsed: 254, run: 0 })),
    })),
    protectedMap: null as number | null,
    trigger: 0,
  };
}

export function walkingGear(m: Member, gear: ReadonlyMap<number, number>) {
  let hp = 0,
    mp = 0,
    safe = false;
  if (!m.npcKind)
    for (const id of m.equipment) {
      const bits = gear.get(id) ?? 0;
      hp += (bits >>> 14) & 1;
      mp += (bits >>> 15) & 1;
      if (bits & (1 << 22)) safe = true;
    }
  return { hp, mp, safe };
}

type StepEvent =
  | { kind: "recovery"; member: number; stat: "hp" | "mp"; amount: number }
  | { kind: "damage"; member: number; hazard: number; amount: number }
  | { kind: "trigger"; id: 0x19 };

// One call per field update, independent of elapsed milliseconds. Equipment
// heals before poison and floor damage. A stopped short run earns extra ticks
// towards the next hit, even when the member has stepped off that surface.
export function stepEffects(hero: Hero, data: Places, trip: Trip, paused = false): StepEvent[] {
  const { steps, leader } = trip;
  const events: StepEvent[] = [];
  const id = trip.place.id;
  const moving = leader.speed !== 0;
  if (moving && !trip.pending && steps.trigger && !--steps.trigger)
    events.push({ kind: "trigger", id: 0x19 });
  if (steps.protectedMap !== id) steps.protectedMap = null;
  const enabled = data.list.monsterZones.has(id) && !paused;
  const party = Array.from(hero.order, (member, i) => {
    const m = hero.party(i);
    const gear = walkingGear(m, data.walking.gear);
    const active = moving && !trip.ladder.active && !m.status.has(0);
    if (active && enabled && !trip.pending) {
      for (const stat of ["hp", "mp"] as const) {
        if (!gear[stat]) continue;
        const left = steps[stat][i] ?? 0;
        steps[stat][i] = left ? left - 1 : 40;
        if (left) continue;
        const value = m.stat(stat);
        const amount = Math.min(gear[stat], m.stat(stat === "hp" ? "maxHp" : "maxMp") - value);
        if (amount > 0) {
          m.setStat(stat, value + amount);
          events.push({ kind: "recovery", member, stat, amount });
        }
      }
    }
    const pose = i ? trip.companions[i - 1]?.pose : leader;
    const floor = ((pose?.surface?.[0] ?? 0) >>> 16) & 31;
    return { member, m, active, floor: gear.safe || steps.protectedMap !== null ? 0 : floor };
  });
  // Unlike recovery, damage follows the member id when the party reorders.
  for (const [hazard, source] of steps.hazards.entries()) {
    for (const { member, m, active, floor } of party) {
      const counter = source.counters[member];
      if (!counter) throw Error("Missing step counter");
      const hit = hazard === 0 ? enabled && m.status.has(1) : floor === hazard;
      if (!active || !hit) {
        counter.elapsed = (counter.elapsed + (data.walking.stop.get(counter.run) ?? 0)) & 255;
        counter.run = 0;
      } else if (counter.elapsed >= source.interval) {
        counter.elapsed = 0;
        const amount = Math.min(source.damage, m.stat("hp") - 1);
        m.setStat("hp", m.stat("hp") - amount);
        events.push({ kind: "damage", member, hazard, amount });
      } else {
        counter.elapsed++;
        counter.run = Math.min(255, counter.run + 1);
      }
    }
  }
  return events;
}
