import type { BattlePrompt } from "@dqix/wire/battle";
import type { PartyVitals } from "@dqix/wire/vitals";
import { fightView } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Room, Seat } from "@dqix/world/room";
import { vitals } from "./field.ts";
import type { World } from "./load.ts";

// Project the viewer's command order. Remote members have public vitals
// but never disclose their hands, spells or choices.
export function orders(world: World, room: Room, viewer: Seat, language: number, revision: string) {
  const fight = required(room.fight),
    { party, round } = fight.battle;
  const view = fightView(fight, room.seats.indexOf(viewer));
  const colours: number[] = [];
  const members = party.members.map((actor, i) => {
    const h = Hero.read(required(room.seats[actor.seat]).slot);
    const index = actor.seat === 0 ? h.order.indexOf(actor.id) : h.order.indexOf(0);
    const v = required(vitals(h)[index]);
    colours.push(h.party(index).colour);
    const { hp, mp, maxHp: hpMax, maxMp: mpMax } = required(round.actors[i]);
    return {
      ...v,
      id: actor.id,
      hero: actor.seat === room.seats.indexOf(viewer) && v.hero,
      hp,
      mp,
      hpMax,
      mpMax,
    };
  });
  const panels: PartyVitals = { members, battle: true, active: -1 };
  if (view.phase !== "command" || !view.waiting) return { panels, prompt: null };
  const enemies = view.enemies.map((id, slot) => {
    const actor = required(round.actors[party.members.length + id - 192]);
    return {
      id,
      slot,
      group: required(actor.enemy ?? undefined).group,
      name: world.enemies(language, required(actor.enemy ?? undefined).monster, actor.letter).name,
      x: Math.round((256 * (slot + 1)) / (view.enemies.length + 1)),
      y: 80,
    };
  });
  const prompt: BattlePrompt = {
    revision,
    language,
    partyRow: 0,
    commands: ["fight", "flee"],
    coOp: [],
    order: view.members,
    enemies,
    members: members.map(({ id, name, level, mp }, i) => {
      const actor = required(party.members[i]),
        manual = view.members.includes(id);
      return {
        id,
        name,
        level,
        mp,
        colour: required(colours[i]),
        control: manual
          ? "manual"
          : actor.seat !== room.seats.indexOf(viewer)
            ? "remote"
            : members[i]?.hp
              ? "ai"
              : "incapacitated",
        attack: manual ? { id: 0, scope: "enemy", targets: view.enemies } : undefined,
        defend: manual ? { id: 0, scope: "self" } : undefined,
        coup: undefined,
        spells: [],
        abilities: [],
        items: [],
        spell: 0,
        ability: 0,
      };
    }),
  };
  return { panels, prompt };
}
