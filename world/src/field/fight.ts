import { encounter, finishFormation } from "../battle/encounter.ts";
import type { Rules } from "../battle/tables.ts";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import { battleGroup, contact, encounterGroups, scripted } from "./encounters.ts";
import type { Places, Trip } from "./trip.ts";

// The returned formation belongs to battle. Keep the occupied slot until
// settlement, so restoring in either phase cannot reroll the same contact.
export function formation(hero: Hero, data: Places, trip: Trip, rules: Rules, cycles: bigint) {
  if (trip.pending?.kind !== "contact") throw Error("No contact");
  const { slot, bias, zone } = trip.pending;
  const monster = trip.monsters.find((m) => m.slot === slot);
  if (!monster) throw Error("Missing monster");
  const { group: origin, monster: lead } = monster;
  const groups = encounterGroups(data.encounters, trip.place.id, hero.story);
  const mask = data.list.masks.get(zone) ?? 0;
  const group = battleGroup(groups, period(hero, data.cycle) === "night", mask)?.id ?? origin;
  const random = { ...trip.spawning.random };
  const script = scripted(data.encounters, origin, lead, random);
  const party = rules.party([hero]);
  const seeds = {
    public: ((BigInt(trip.field.hi) << 32n) | BigInt(trip.field.lo)).toString(16),
    field: random.seed,
    cycles,
  };
  const fixed = script === null ? undefined : data.encounters.scripts.get(script);
  const battle = fixed
    ? finishFormation(
        rules,
        party,
        { lead: 0, bias },
        fixed.groups.map((g) => ({ ...g })),
        seeds,
      )
    : encounter(rules, party, contact(data.encounters, groups, lead, group, origin, bias), seeds);
  trip.steps.protectedMap = null;
  trip.pending = { kind: "battle", slot };
  return battle;
}

export function leaveFight(trip: Trip, publicSeed: string, fieldSeed: number) {
  if (trip.pending?.kind !== "battle") throw Error("No field battle");
  const { slot } = trip.pending;
  const state = BigInt(`0x${publicSeed}`);
  trip.field = { hi: Number(state >> 32n), lo: Number(state & 0xffffffffn) };
  trip.spawning.random.seed = fieldSeed;
  trip.monsters = trip.monsters.filter((m) => m.slot !== slot);
  trip.cooldown = 150;
  trip.pending = null;
}
