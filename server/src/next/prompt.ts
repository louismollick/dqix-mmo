import type { RoomView } from "@dqix/wire/room";
import { Hero } from "@dqix/world/hero";
import type { Seat } from "@dqix/world/room";

export function personalPrompt(s: Seat, watching = false): RoomView["prompt"] {
  const scene = s.trip?.scene;
  if (scene?.type === "field" && !watching) {
    const task = s.trip?.pending;
    if (task?.kind === "flight")
      return { kind: task.kind, choice: task.choice, ...(task.blocked && { blocked: task.blocked }) };
    if (
      task?.kind === "board" ||
      task?.kind === "shore" ||
      task?.kind === "cabin" ||
      task?.kind === "guestHelm" ||
      task?.kind === "zoom"
    )
      return { kind: task.kind };
  }
  if (scene?.type === "service")
    return {
      kind: scene.type,
      name: scene.name,
      args: scene.args,
      busy: !!s.serviceWait && (!("mix" in s.serviceWait) || s.serviceWait.mix.phase !== "confirm"),
      ...(s.serviceWait && "mix" in s.serviceWait && { mix: s.serviceWait.mix.phase }),
      ...(scene.name === "bank" && { balance: Hero.read(s.slot).bank }),
    };
  if (scene?.type === "dialogue") {
    const {
      npc,
      key,
      cursor: { start, end, prompt },
    } = scene;
    return { kind: scene.type, npc, key, start, end, prompt };
  }
  if (scene?.type === "event") {
    const state = s.showing?.state,
      page = s.showing?.page;
    return {
      kind: scene.type,
      id: scene.id,
      ...(watching && { watching: true as const }),
      ...(state &&
        state.message !== null &&
        !state.closing &&
        !s.showing?.dismiss && {
          message: state.message,
          ...(page?.index && { page: page.index }),
          ...(page && page.prompt !== "close" && { prompt: page.prompt }),
        }),
    };
  }
  if (scene?.type === "item") return { kind: scene.type };
}
