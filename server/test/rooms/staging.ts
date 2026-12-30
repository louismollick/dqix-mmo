import type { Database } from "bun:sqlite";
import type { Dialogue } from "@dqix/wire/facts";
import type { FieldAction } from "@dqix/wire/room";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { type Room, step } from "@dqix/world/room";
import { BUTTONS } from "../../src/console.ts";
import { fieldDirection } from "../../src/next/browser.ts";
import { FieldProjection } from "../../src/next/field.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Rooms } from "../../src/next/store.ts";
import { Talk } from "../../src/next/talk.ts";

// Stage a fresh solo room before its first connection. Only the harness
// writes a checkpoint directly. The browser resumes through Rooms.open.
function stage(db: Database, hero: string) {
  const world = loadWorld(required(process.env.DQIX_ROM), required(process.env.DQIX_STORY_TRIAL));
  const rooms = new Rooms(db, world.room);
  const initial = required(rooms.open(hero));
  if (initial.cursor || initial.seats.length !== 1) throw Error("Expected an unused solo room");
  function save(room: Room, cursor: number) {
    const { slot, hero: id, ...place } = required(room.seats[0]);
    db.transaction(() => {
      db.query("UPDATE room_seats SET slot=?,place=? WHERE hero=?").run(slot, JSON.stringify(place), id);
      db.query("UPDATE rooms SET cursor=?,fight=? WHERE revision=?").run(
        cursor,
        room.fight ? JSON.stringify(room.fight) : null,
        initial.revision,
      );
    })();
    const restored = required(rooms.open(hero));
    if (restored.cursor !== cursor || restored.revision !== initial.revision)
      throw Error("Missing checkpoint");
  }
  return { world, initial, save };
}

export function stageDialogue(db: Database, hero: string, scene: "travel" | "healer", reference: Dialogue) {
  const { world, initial, save } = stage(db, hero);
  const { field } = world.room;
  let room: Room = initial,
    tick = 0;
  const seat = () => required(room.seats[0]);
  const area = new FieldProjection(world.places).layout(seat().map);
  const talk = new Talk(world, 1);
  function advance(ticks: number, buttons = 0) {
    if (buttons) {
      const direction = fieldDirection(buttons, undefined, world.places.steering.get(seat().map) ?? 0);
      seat().walk = { direction, left: ticks, due: 0 };
    }
    for (let i = 0; i < ticks; i++) room = step(room, [], ++tick * 34, field, true, tick).room;
  }
  function answer(action: FieldAction) {
    const result = step(room, [{ kind: "field", action, hero }], tick * 34, field, false, tick);
    if (result.events[0]?.kind !== "answered") throw Error("Refused staged dialogue");
    room = result.room;
  }
  if (scene === "healer") {
    advance(30);
    const trip = required(seat().trip ?? undefined);
    const point = required(trip.people[15]).actor.point;
    Object.assign(trip.leader, point, { z: point.z + 6000 });
    advance(4, BUTTONS.up);
    advance(2);
  } else {
    advance(24);
    advance(9, BUTTONS.up);
  }
  answer({ kind: "examine" });
  let before: { room: Room; text: string } | undefined;
  for (let i = 0; i < 200; i++) {
    advance(1);
    const d = talk.show(Hero.read(seat().slot), seat(), area, 1, tick);
    if (!d) continue;
    if (d.page.end === "close") {
      if (scene === "healer") {
        if (seat().trip?.scene.type !== "event" || !seat().showing) throw Error("Missing healer event");
        // The native probe replaces two glyphs with silent commands in the
        // consumed prefix. Compare all remaining text at the same prompt.
        const remaining = reference.page.text.slice(reference.position).replaceAll("\t", "");
        if (reference.page.end !== "close" || !remaining || !d.page.text.endsWith(remaining))
          throw Error("Different healer greeting");
        save(room, tick);
      } else {
        if (d.page.text.split("\n").length !== 3) throw Error("Expected three lines");
        const held = required(before);
        if (
          !reference.waiting ||
          reference.page.text !== held.text ||
          reference.ahead[0]?.text !== d.page.text
        )
          throw Error("Different held pages");
        save(held.room, tick - 1);
      }
      return;
    }
    if (scene === "healer") throw Error("Unexpected greeting");
    before = { room: structuredClone(room), text: d.page.text };
    const action = talk.answer(d.page.revision, d.prompt?.options[0]?.id ?? "advance");
    if (!action || action === "page") throw Error("Missing room reply");
    answer(action);
  }
  throw Error("Dialogue never reached its last page");
}
