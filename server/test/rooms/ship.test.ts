import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { Field } from "@dqix/wire/facts";
import { validField } from "@dqix/wire/field";
import { Decoder } from "@dqix/wire/stream";
import { calendar } from "@dqix/world/counters";
import { focus } from "@dqix/world/field/prompts";
import { sceneStep } from "@dqix/world/field/scene";
import { sail } from "@dqix/world/field/ship";
import { ground } from "@dqix/world/field/trip";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { FieldView } from "../../../client/src/game/field-view.ts";
import { BUTTONS, loadProgram } from "../../src/console.ts";
import { readField } from "../../src/field-view.ts";
import { Browser, fieldDirection } from "../../src/next/browser.ts";
import { FieldProjection } from "../../src/next/field.ts";
import { loadWorld } from "../../src/next/load.ts";
import { boarding, startTravel } from "../travel.ts";
import { harness } from "./harness.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_STORY_SAVES = "" } = process.env;

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_STORY_SAVES)(
  "a moored ship becomes the moving camera target and B opens the cabin only at sea",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const program = loadProgram(DQIX_ROM);
    const save = join(DQIX_STORY_SAVES, `${boarding.save}.sav`);
    const { c, advance } = startTravel(program, save, boarding.seed);
    const projection = new FieldProjection(world.places);
    const open = (card: Uint8Array) => {
      const { hero } = importCard(card);
      const trip = world.room.field.open(hero, { seed: 1, hi: 2, lo: 3 });
      if (!trip) throw Error("Missing field");
      return { hero, trip };
    };
    const start = readFileSync(save);
    const dock = open(start);
    const moored = projection.project(dock.hero, dock.trip, 0, true);
    const berth = required(readField(c, 0, 0)?.ship);
    expect(moored.ship).toEqual({ ...berth, sway: 0 });
    expect(moored.contacts?.paused).toBeFalse();
    const room = projection.layout(dock.hero.map);
    Object.assign(dock.trip.leader, { x: berth.x, y: berth.y, z: berth.z });
    dock.trip.prompt = focus(dock.hero, dock.trip, room.layout, undefined, []) ?? null;
    expect(dock.trip.prompt?.kind).toBe("board");
    const prompt = required(projection.project(dock.hero, dock.trip, 0, true).prompt);
    dock.hero.atSea = true;
    expect(projection.project(dock.hero, dock.trip, 0, true).ship).toBeUndefined();

    dock.hero.atSea = false;
    dock.trip.pending = dock.trip.prompt;
    const story = required(world.room.field.desks).script(
      room,
      { trip: dock.trip, home: null },
      {
        size: dock.hero.order.length,
        visiting: false,
      },
    );
    sceneStep(dock.hero, world.places, room, dock.trip, story, { type: "interact" }, calendar(0));
    expect(dock.hero.ship.atSea).toBeTrue();
    expect(projection.project(dock.hero, dock.trip, 0, false).ship).toEqual(moored.ship);

    for (let i = -24; i < boarding.route.length + 180; i++) {
      const buttons = boarding.route[i] ?? 0;
      if (buttons & BUTTONS.a && !((boarding.route[i - 1] ?? 0) & BUTTONS.a)) {
        const original = required(readField(c, i, 0)?.prompt);
        expect(prompt).toMatchObject({ kind: original.kind, icon: original.icon, target: original.target });
      }
      advance(buttons);
    }
    const card = required(program.writeQuickSave(c.memory) ?? undefined);
    const { hero, trip } = open(card.slice());
    // A normal examine discovers the mooring on the field tick. A restored
    // board task already owns its target when the same request arrives.
    for (const pending of [false, true]) {
      using session = harness(world.room, start);
      const sailor = session.player("a");
      sailor.edit((t) => Object.assign(t.leader, { x: berth.x, y: berth.y, z: berth.z }));
      session.advance();
      expect(sailor.trip().prompt?.kind).toBe("board");
      expect(sailor.trip().pending).toBeNull();
      if (pending) {
        sailor.edit((t) => {
          t.pending = t.prompt;
        });
        session.sessions.disconnect(sailor.peer);
        session.sessions.connect(sailor.peer);
        expect(sailor.trip().pending?.kind).toBe("board");
      }
      sailor.send({
        type: "field",
        revision: sailor.open().revision,
        id: "board",
        action: { kind: "examine" },
      });
      session.advance();
      const arrival = sailor.trip();
      expect(arrival.place.id).toBe(trip.place.id);
      expect(arrival.ship?.previous).toEqual(hero.ship.point);
      expect(arrival.pending).toBeNull();
      expect(sailor.seat().examine).toBeUndefined();
      session.advance();
      expect(sailor.seat().map).toBe(trip.place.id);
      expect(sailor.trip().tick).toBe(arrival.tick + 1);
      expect(sailor.trip().pending).toBeNull();
    }

    const terrain = ground(hero, world.places, projection.layout(trip.place.id), trip);
    const view = new FieldView(world.places.rom);
    // The portable save starts its own display clock. Compare sway increments
    // and trail launch times, independent of the continuous bow wave's age.
    const pose = (field: Field, origin: number) => {
      const { wake, sway, ...hull } = required(field.ship);
      expect(required(wake[0]).at).toBeUndefined();
      return {
        ...hull,
        sway: (sway - origin) & 0xffff,
        trail: wake.slice(1),
      };
    };
    const steering = projection.project(hero, trip, 0, true).steering;
    let origin = 0;
    for (let tick = 0; tick <= 50; tick++) {
      if (tick) {
        advance(BUTTONS.up);
        advance(BUTTONS.up);
        sail(hero, trip, terrain, { yaw: fieldDirection(BUTTONS.up, undefined, steering) }, 2);
      }
      const original = required(readField(c, tick, 0));
      if (!tick) origin = required(original.ship).sway;
      const sea = projection.project(hero, trip, 0, true);
      expect(validField(sea)).toBeTrue();
      expect(sea.contacts?.paused).toBeTrue();
      expect(pose(sea, 0)).toEqual(pose(original, origin));
      expect(projection.project(hero, trip, 0, true).ship).toEqual(sea.ship);
      if (tick % 10 === 0) {
        const picture = view.render(sea);
        expect(picture.ship).toBeDefined();
        expect(picture.hero[1]).toBeGreaterThan(picture.hero[0]);
        expect(picture.drawing.slice(0, 29)).toEqual(view.render(original).drawing.slice(0, 29));
      }
    }

    using t = harness(world.room, card);
    const player = t.player("a");
    t.sessions.disconnect(player.peer);
    const decoder = new Decoder(new ArtReader(world.places.rom));
    let frame: ReturnType<Decoder["decode"]> | undefined;
    const peer = new Browser(
      world,
      t.sessions,
      { hero: player.id, token: player.peer.token, language: 1 },
      (data) => {
        if (typeof data !== "string") frame = decoder.decode(data);
      },
      () => {
        throw Error("unexpected close");
      },
    );
    let number = 0;
    const pad = (buttons: number) =>
      peer.receive(JSON.stringify({ type: "input", number: ++number, buttons }));
    try {
      t.sessions.connect(peer);
      expect(frame?.field?.facts.ship?.aboard).toBeTrue();
      pad(BUTTONS.a);
      t.advance();
      expect(player.trip().pending).toBeNull();
      pad(0);
      pad(BUTTONS.b);
      t.advance();
      expect(player.trip().pending?.kind).toBe("cabin");
      expect(frame?.scene.dialogue?.prompt).toBeDefined();
      expect(frame?.field?.facts.ship?.aboard).toBeTrue();
    } finally {
      peer.stop();
    }
  },
  30000,
);
