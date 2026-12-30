import { encounterGroups } from "@dqix/world/field/encounters";
import { appear } from "@dqix/world/field/monsters";
import type { Places } from "@dqix/world/field/trip";
import type { Field } from "@dqix/world/fields";
import { fightView } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { type Room, type Seat, step } from "@dqix/world/room";

// Put a roaming monster in reach, then let the ordinary room transitions
// decide which updates enter battle, announce victory and release the field.
export function touch(room: Room, data: Places, field: Field) {
  const seat = required(room.seats[0]),
    trip = required(seat.trip ?? undefined);
  const group = required(
    encounterGroups(data.encounters, seat.map, Hero.read(seat.slot).story).find((g) =>
      g.monsters.some((m) => !m.extra && data.species.has(m.id)),
    ),
  );
  const row = required(group.monsters.find((m) => !m.extra && data.species.has(m.id)));
  const p = trip.leader;
  trip.random.seed = 173;
  trip.field = { hi: 73, lo: 19 };
  const monster = appear({
    point: { x: p.x + 1, y: p.y, z: p.z },
    yaw: 0,
    node: trip.node,
    group: group.id,
    monster: row.id,
    scale: row.scale,
  });
  trip.monsters = [{ ...monster, slot: 2, state: 1, wall: null }];
  return step(room, [], 1000, field).room;
}
export function roomBattle(room: Room, data: Places, field: Field) {
  const seat = required(room.seats[0]);
  let next = touch(room, data, field);
  const contact = structuredClone(required(next.seats[0]));
  let win: Seat | undefined;
  for (let i = 1; i <= 100 && next.fights[0]; i++) {
    const view = fightView(next.fights[0], 0);
    if (view.phase === "rewards") win = structuredClone(required(next.seats[0]));
    const base = { id: String(i), revision: "room", prompt: view.prompt };
    next = step(
      next,
      [
        {
          kind: "fight",
          hero: seat.hero,
          request:
            view.phase === "rewards"
              ? { ...base, type: "reward", action: { kind: "defer" } }
              : view.phase === "recap"
                ? { ...base, type: "recap" }
                : {
                    ...base,
                    type: "submitTurn",
                    commands: view.members.map((member) => ({
                      kind: "attack",
                      target: required(view.enemies[0]),
                      member,
                    })),
                  },
        },
      ],
      1000 + i,
      field,
      false,
      i,
    ).room;
  }
  if (next.fights[0] || !win) throw Error("Missing room victory");
  return { contact, win, back: required(next.seats[0]) };
}
