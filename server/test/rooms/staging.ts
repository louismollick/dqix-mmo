import type { Database } from "bun:sqlite";
import type { Command } from "@dqix/wire/battle";
import type { Dialogue } from "@dqix/wire/facts";
import type { FieldAction } from "@dqix/wire/room";
import { start } from "@dqix/world/battle/battle";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { type Room, step } from "@dqix/world/room";
import { battlePrompt } from "../../src/battle.ts";
import { BUTTONS, type Console } from "../../src/console.ts";
import { fieldDirection } from "../../src/next/browser.ts";
import { FieldProjection } from "../../src/next/field.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Rooms } from "../../src/next/store.ts";
import { Talk } from "../../src/next/talk.ts";
import { checkGreeting } from "./dialogue-cues.ts";

// Stage a fresh solo room before its first connection. Only the harness
// writes a checkpoint directly. The browser resumes through Rooms.open.
function stage(db: Database, hero: string) {
  const world = loadWorld(required(process.env.DQIX_ROM), process.env.DQIX_STORY_TRIAL);
  const rooms = new Rooms(db, world.room);
  const initial = required(rooms.open(hero));
  if (initial.cursor || initial.seats.length !== 1) throw Error("Expected an unused solo room");
  function save(room: Room, cursor: number) {
    const { slot, hero: id, ...place } = required(room.seats[0]);
    db.transaction(() => {
      db.query("UPDATE room_seats SET slot=?,place=? WHERE hero=?").run(slot, JSON.stringify(place), id);
      db.query("UPDATE rooms SET cursor=?,fight=? WHERE revision=?").run(
        cursor,
        JSON.stringify(room.fights),
        initial.revision,
      );
    })();
    const restored = required(rooms.open(hero));
    if (restored.cursor !== cursor || restored.revision !== initial.revision)
      throw Error("Missing checkpoint");
  }
  return { world, initial, save, rooms };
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
        checkGreeting(world, seat(), d, reference);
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
    if (!action || action === "page" || action.kind === "creator") throw Error("Missing room reply");
    answer(action);
  }
  throw Error("Dialogue never reached its last page");
}

// Start at the same idle command prompt. The walk to contact and the
// formation camera have already consumed their rolls in the reference.
// Only inputs to the turn cross over, never its results or messages.
export function stageBattle(db: Database, hero: string, c: Console) {
  const { world, initial, save, rooms } = stage(db, hero);
  const seat = required(initial.seats[0]);
  const trip = required(seat.trip ?? undefined);
  const word = (at: number) => c.view.getUint32(at, true);
  const object = (id: number) => word(0x020f33e0 + 4 * id);
  const scene = word(word(word(0x020f33d8) + 0x3718) + 0x6ac);
  // The field's surface encodes the three parts of the battle background.
  const zone = c.view.getUint16(word(scene + 0x2a0) + 2, true) - 30000;
  trip.leader.surface = [
    Math.floor(zone / 100) | ((Math.floor(zone / 10) % 10) << 5) | ((zone % 10) << 10),
    0,
  ];
  const seed = (at: number) => c.view.getBigUint64(at, true).toString(16);
  const seeds = { public: seed(0x02108ddc), battle: seed(word(scene + 0x29c)), field: word(0x020eef30) };
  const groups = new Map<number, { monster: number; count: number }>();
  for (const enemy of required(battlePrompt(c)).enemies) {
    const monster = c.view.getUint16(word(object(enemy.id) + 0x144) + 8, true) & 0x7fff;
    const group = groups.get(enemy.group);
    if (group) group.count++;
    else groups.set(enemy.group, { monster, count: 1 });
  }
  const foes = [...groups.values()];
  const battle = start(world.battle, [Hero.read(seat.slot)], {
    lead: required(foes[0]).monster,
    groups: foes,
    script: null,
    surprise: 0,
    seeds,
  });
  battle.round.publicSeed = seeds.public;
  battle.round.battleSeed = seeds.battle;
  for (const [i, actor] of battle.round.actors.entries()) {
    const id = battle.party.members[i]?.id ?? 192 + i - battle.party.members.length;
    const stats = word(object(id) + 0x138);
    actor.hp = c.view.getUint16(stats, true);
    actor.mp = c.view.getUint16(stats + 2, true);
    actor.maxHp = c.view.getUint16(stats + 4, true);
    actor.maxMp = c.view.getUint16(stats + 6, true);
    actor.status = word(stats + 20);
    actor.timedEffects = word(stats + 24);
    actor.statusTypes = c.view.getUint16(stats + 34, true);
    actor.tension = c.view.getUint8(stats + 36);
    actor.rageTarget = c.view.getInt16(stats + 46, true);
    actor.buffStages = word(stats + 88);
    actor.actionFlags = word(stats + 56);
  }
  trip.pending = { kind: "battle", slot: null };
  initial.fights = [{ heroes: [hero], map: seat.map, battle, phase: "command", prompt: 1, answers: [] }];
  save(initial, 1);
  return { world, rooms, revision: initial.revision };
}

export function stageTurn(db: Database, hero: string, c: Console, commands: readonly Command[]) {
  const { world, rooms, revision } = stageBattle(db, hero, c);
  const request = { type: "submitTurn" as const, id: crypto.randomUUID(), revision, prompt: 1, commands };
  const committed = rooms.commit(revision, [{ hero, request }], Date.now());
  if (committed?.room.fights[0]?.phase !== "recap") throw Error("Staged turn did not commit");
  return { world, rooms };
}
