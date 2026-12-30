import type { Terrain } from "@dqix/rom/walk";
import { encounter } from "../battle/encounter.ts";
import type { Rules } from "../battle/tables.ts";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import { snapNpc } from "./collision.ts";
import { battleGroup, battleRows, battleZone, contact, encounterGroups, pickGroup } from "./encounters.ts";
import { companion } from "./follow.ts";
import { person } from "./idle.ts";
import type { Places, Trip } from "./trip.ts";

export function groundContact(
  hero: Pick<Hero, "story" | "dayTimer">,
  data: Places,
  map: number,
  zone: number,
  lead: number,
  origin: number,
  bias: 0 | 1 | 2,
) {
  const groups = encounterGroups(data.encounters, map, hero.story);
  const mask = data.list.masks.get(zone) ?? 0;
  const group = battleGroup(groups, period(hero, data.cycle) === "night", mask)?.id ?? origin;
  return contact(data.encounters, groups, lead, group, origin, bias);
}

// The returned formation belongs to battle. Keep the occupied slot until
// settlement, so restoring in either phase cannot reroll the same contact.
export function beginFight(hero: Hero, data: Places, trip: Trip, cycles: bigint) {
  // A visitor’s save still holds the time in their own world.
  const place = { story: hero.story, dayTimer: trip.place.time };
  const seeds = () => ({
    public: ((BigInt(trip.field.hi) << 32n) | BigInt(trip.field.lo)).toString(16),
    field: trip.random.seed,
    cycles,
  });
  if (trip.pending?.kind === "summon") {
    if (trip.pending.delay) throw Error("Chest still opening");
    const zone = battleZone(trip.leader.surface?.[0] ?? 0);
    const groups = encounterGroups(data.encounters, trip.place.id, hero.story);
    const group = pickGroup(
      groups,
      data.list.masks.get(zone) ?? 0,
      period(place, data.cycle) === "night",
      trip.random,
    );
    if (!group) throw Error("Missing summon group");
    const hit = groundContact(place, data, trip.place.id, zone, trip.pending.monster, group.id, 0);
    trip.steps.protectedMap = null;
    trip.pending = { kind: "battle", slot: null };
    return { hit, seeds: seeds() };
  }
  if (trip.pending?.kind !== "contact" && trip.pending?.kind !== "seaContact") throw Error("No contact");
  if (trip.pending.kind === "seaContact") {
    const { group } = trip.pending,
      groups = encounterGroups(data.encounters, trip.place.id, hero.story);
    const record = groups.find((g) => g.id === group);
    const limit = record ? (record.settings >>> 10) & 7 : 0;
    const hit = {
      ship: true,
      rows: battleRows(data.encounters, groups),
      group,
      origin: group,
      lead: 0,
      bias: 0 as const,
      ...(limit ? { limit } : {}),
    };
    trip.steps.protectedMap = null;
    trip.pending = { kind: "battle", slot: null };
    return { hit, seeds: seeds() };
  }
  const { slot, bias, zone } = trip.pending;
  const monster = trip.monsters.find((m) => m.slot === slot);
  if (!monster) throw Error("Missing monster");
  const { group: origin, monster: lead } = monster;
  const hit = groundContact(place, data, trip.place.id, zone, lead, origin, bias);
  trip.steps.protectedMap = null;
  trip.pending = { kind: "battle", slot };
  return { hit, seeds: seeds() };
}

export function formation(hero: Hero, data: Places, trip: Trip, rules: Rules, cycles: bigint) {
  const { hit, seeds } = beginFight(hero, data, trip, cycles);
  return encounter(rules, rules.party([hero]), hit, seeds);
}

// A guest outside combat can keep the zone running. Supply its surviving
// roster at return, since even the contacted slot may have been reused.
// The seed includes ambient draws through battle teardown. The reload
// consumes field draws for residents and ticks of contact protection.
type FieldReturn = { seed: number } & (
  | { kind: "transfer" }
  | ({ geom: Terrain; elapsedTicks: number } & (
      | { kind: "cleared" }
      | { kind: "live"; roster: Trip["monsters"] }
    ))
);

export function leaveFight(trip: Trip, publicSeed: string, field: FieldReturn) {
  if (trip.pending?.kind !== "battle") throw Error("No field battle");
  const state = BigInt(`0x${publicSeed}`);
  trip.field = { hi: Number(state >> 32n), lo: Number(state & 0xffffffffn) };
  trip.random.seed = field.seed;
  trip.pending = null;
  trip.monsters = field.kind === "live" ? field.roster : [];
  trip.spawnMs = 0;
  // A wipe sends the party home. The destination handles its own setup.
  if (field.kind === "transfer") {
    trip.cooldown = 0;
    return;
  }
  trip.cooldown = Math.max(0, 150 - field.elapsedTicks);
  const { x, y, z, yaw } = trip.leader;
  trip.leader = { x, y, z, yaw, target: yaw, moving: false, speed: 0 };
  trip.companions = trip.companions.map(() => companion(trip.leader));
  for (const local of trip.people) {
    const actor = person(local, trip.random);
    actor.point.y = snapNpc(field.geom, actor.point, actor.flags);
    local.actor = actor;
  }
}
