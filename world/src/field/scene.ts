import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import { type Action, act, type Calendar, type StoryData } from "../story.ts";
import { type Places, phases, type Trip } from "./trip.ts";

export type SceneAction = Exclude<Action, { type: "talk" | "arrive" }> | { type: "interact" };

// The saved prompt owns the target and the counter's dialogue key. No target id
// or position comes from the button that confirms it.
export function sceneStep(
  hero: Hero,
  data: Places,
  trip: Trip,
  story: StoryData,
  input: SceneAction,
  now: Calendar,
) {
  const { scene, pending, leader } = trip;
  const field = {
    ...story.field,
    timeOfDay: phases[period(hero, data.cycle)],
    zoneEntry: trip.place.entry,
    zoneType: data.list.types.get(trip.place.id) ?? 0,
    party: "solo" as const,
    partySize: hero.order.length,
  };
  let action: Action;
  if (input.type === "interact") {
    if (scene.type !== "field" || pending?.kind !== "talk") throw Error("No held conversation");
    const local = trip.people.find((p) => p.npc === pending.npc);
    if (!local) throw Error("Missing speaker");
    const { x, y, z } = local.actor.point;
    field.npcPosition = [x, y, z];
    field.message = pending.key;
    action = { type: "talk", npc: pending.npc };
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
  } else {
    if (pending) throw Error("Resolve the field prompt first");
    action = input;
  }
  const result = act(hero, { ...story, field }, scene, action, now);
  if (action.type === "talk") {
    if (hero.position) leader.yaw = leader.target = hero.position.facing;
    trip.pending = null;
  }
  trip.scene = result.scene;
  return result;
}
