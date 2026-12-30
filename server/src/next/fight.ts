import type { BattlePrompt } from "@dqix/wire/battle";
import type { PartyVitals } from "@dqix/wire/vitals";
import { setupOptions } from "@dqix/world/battle/battle";
import { jointMoves, options } from "@dqix/world/battle/options";
import { fightFor, fightView, participants } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Room, Seat } from "@dqix/world/room";
import { vitals } from "./field.ts";
import type { World } from "./load.ts";

// Project the viewer's command order. Remote members have public vitals
// but never disclose their hands, spells or choices.
export function orders(world: World, room: Room, viewer: Seat, language: number, revision: string) {
  const fight = required(fightFor(room, viewer.hero)),
    seats = participants(room, fight),
    { party, round } = fight.battle;
  const seat = seats.indexOf(viewer);
  const view = fightView(fight, seat);
  const colours: number[] = [];
  const members = party.members.map((actor, i) => {
    const h = Hero.read(required(seats[actor.seat]).slot);
    const index = h.order.indexOf(h.order.includes(actor.id) ? actor.id : 0);
    const v = required(vitals(h)[index]);
    colours.push(h.party(index).colour);
    const before = fight.phase === "recap" ? fight.battle.before?.[i] : undefined;
    const { hp, mp, maxHp: hpMax, maxMp: mpMax } = before ?? required(round.actors[i]);
    return {
      ...v,
      id: actor.id,
      hero: actor.seat === seat && v.hero,
      hp,
      mp,
      hpMax,
      mpMax,
    };
  });
  const panels: PartyVitals = { members, battle: true, active: -1 };
  const vote = view.phase === "joint";
  if ((!vote && view.phase !== "command") || !view.waiting) return { panels, prompt: null };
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
  const hero = Hero.read(viewer.slot);
  const prompt: BattlePrompt = {
    revision,
    language,
    partyRow: 0,
    commands: ["fight", "examine", "flee", "misc"],
    coOp:
      vote || (view.members.length === 4 && round.actors.slice(0, 4).every((a) => a.actionFlags & (1 << 27)))
        ? jointMoves(world.battle, fight.battle)
        : [],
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
        ...(!vote &&
          actor.seat === seat &&
          !actor.npc &&
          !fight.battle.suspended.includes(id) && {
            setup: setupOptions(world.battle, fight.battle, seat, hero, id),
          }),
        control: manual
          ? "manual"
          : actor.seat !== seat
            ? "remote"
            : members[i]?.hp && !(required(round.actors[i]).status & 0x80019)
              ? "ai"
              : "incapacitated",
        ...(manual
          ? options(world.battle, fight.battle, id)
          : { attack: undefined, defend: undefined, coup: undefined, spells: [], abilities: [], items: [] }),
        spell: 0,
        ability: 0,
      };
    }),
  };
  return { panels, prompt };
}
