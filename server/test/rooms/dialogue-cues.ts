import { expect } from "bun:test";
import { ArtReader } from "@dqix/wire/art";
import type { Dialogue } from "@dqix/wire/facts";
import { FRAME_MS } from "@dqix/wire/messages";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { Hero, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { DialoguePlayer } from "../../../client/src/game/dialogue.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { FieldProjection } from "../../src/next/field.ts";
import type { World } from "../../src/next/load.ts";
import { chapterLine, format } from "../../src/next/talk.ts";

// Exercise the room formatter, actual field packet, and local reveal. The
// native test consumes three commands before it takes its checkpoint.
export function checkGreeting(world: World, seat: Seat, greeting: Dialogue, native: Dialogue) {
  const h = Hero.read(seat.slot),
    rom = world.places.rom;
  const trip = required(seat.trip ?? undefined);
  const projection = new FieldProjection(world.places);
  const facts = projection.project(h, trip, 0, false);
  const story = required(world.room.field.desks).script(projection.layout(seat.map), seat, {
    size: h.order.length,
    visiting: false,
  });
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const font = {
    glyphs: readGlyphs(table, rom.file("data/pack_lv5/fd_me.bin")),
    family: "font",
    weight: 500,
  };
  function page(raw: string) {
    const pages = format(story, h, world.font, raw);
    expect(pages.length).toBe(1);
    const { limit, text, sounds } = required(pages[0]);
    return { ...greeting, limit, page: { ...greeting.page, text, ...(sounds && { sounds }) } };
  }
  function reveal(d: Dialogue, position = 0) {
    const data = new Encoder(world.art).encode(
      {
        memory: new Uint8Array(),
        drawing: new Uint32Array(),
        drawingNumber: 0,
        movie: null,
        frame: d.frame,
        scene: { screen: "dialogue", dialogue: { ...d, position }, map: facts.place.map, place: seat.map },
        field: { facts, step: false, language: 1, fade: 0, hud: true, map: true, locked: true, accepted: 0 },
      },
      [],
      0,
    );
    const shown = required(new Decoder(new ArtReader(rom)).decode(data).scene.dialogue);
    const heard: { position: number; id: number }[] = [];
    let at = position;
    const player = new DialoguePlayer(
      table,
      font,
      [],
      () => {},
      () => {},
      () => {},
      undefined,
      (id) => heard.push({ position: at - 1, id }),
    );
    player.show(shown, shown.frame, 0);
    for (; at <= d.limit + 1; at++) {
      const now = (at - position + 0.1) * FRAME_MS;
      player.tick(now);
      player.tick(now);
    }
    return heard;
  }
  if (trip.scene.type !== "event") throw Error("Missing chapter");
  const message = required(seat.showing?.state.message ?? undefined);
  const raw = chapterLine(rom, 1, trip.scene.id, message, 0, h, story);
  expect(greeting.page.text.startsWith("\t")).toBeTrue();
  // As in the original, replace only the two glyphs after the healing cue.
  const injected = page(raw.replace(/^(<ALL_RECOVER=[^>]+>)../, "$1<ST=0,1><SE_014>"));
  expect(injected.page.text === native.page.text).toBeTrue();
  expect(reveal(injected)).toEqual([
    { position: 1, id: 101 },
    { position: 2, id: 14 },
  ]);
  expect(reveal(injected, native.position)).toEqual([]);

  // Unmodified chapter text. This line has one name and a trailing sound.
  // Count the original letters independently of wrapping and the formatter.
  const original = chapterLine(rom, 1, 1390, 100, 0, h, story);
  const name = readName(h.party(h.order.indexOf(0)).nameGlyphs) ?? "";
  const prefix = original.replace("<Cap>", "").replace("<HERO>", name);
  expect(prefix.endsWith("<SE_014>")).toBeTrue();
  const letters = prefix.slice(0, -"<SE_014>".length);
  const real = page(original);
  expect(real.page.text.toLowerCase() === `${letters.toLowerCase()}\t`).toBeTrue();
  expect(reveal(real)).toEqual([{ position: letters.length, id: 14 }]);
}
