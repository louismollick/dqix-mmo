import { encounter } from "../battle/encounter.ts";
import type { Rules } from "../battle/tables.ts";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import { battleGroup, battleRows, battleZone, contact, encounterGroups, pickGroup } from "./encounters.ts";
import type { Places, Trip } from "./trip.ts";

export function groundContact(
  hero: Hero,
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
      period(hero, data.cycle) === "night",
      trip.random,
    );
    if (!group) throw Error("Missing summon group");
    const hit = groundContact(hero, data, trip.place.id, zone, trip.pending.monster, group.id, 0);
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
  const hit = groundContact(hero, data, trip.place.id, zone, lead, origin, bias);
  trip.steps.protectedMap = null;
  trip.pending = { kind: "battle", slot };
  return { hit, seeds: seeds() };
}

export function formation(hero: Hero, data: Places, trip: Trip, rules: Rules, cycles: bigint) {
  const { hit, seeds } = beginFight(hero, data, trip, cycles);
  return encounter(rules, rules.party([hero]), hit, seeds);
}

export function leaveFight(trip: Trip, publicSeed: string, fieldSeed: number) {
  if (trip.pending?.kind !== "battle") throw Error("No field battle");
  const { slot } = trip.pending;
  const state = BigInt(`0x${publicSeed}`);
  trip.field = { hi: Number(state >> 32n), lo: Number(state & 0xffffffffn) };
  trip.random.seed = fieldSeed;
  trip.monsters = trip.monsters.filter((m) => m.slot !== slot);
  trip.cooldown = 150;
  trip.pending = null;
}
