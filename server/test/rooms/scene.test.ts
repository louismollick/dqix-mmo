import { expect, test } from "bun:test";
import { radius } from "@dqix/rom/contact";
import { ArtReader } from "@dqix/wire/art";
import { MODEL_CONFIG } from "@dqix/wire/commands";
import { validDialogue } from "@dqix/wire/facts";
import { applyStage, type SceneStage, stageChange } from "@dqix/wire/stage";
import { Decoder } from "@dqix/wire/stream";
import { chapters } from "@dqix/world/chapters";
import { leaveEvent } from "@dqix/world/event";
import { restoreDoors } from "@dqix/world/field/doors";
import { reloadPeople } from "@dqix/world/field/scene";
import { area, arrive } from "@dqix/world/field/trip";
import { Hero } from "@dqix/world/hero";
import { startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { alone } from "@dqix/world/room";
import { materials, turn } from "../../../client/src/game/field-map.ts";
import { FieldView } from "../../../client/src/game/field-view.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { SpeechArt } from "../../../client/src/render/speech.ts";
import { openDatabase } from "../../src/accounts.ts";
import { Browser } from "../../src/next/browser.ts";
import { FieldProjection, party } from "../../src/next/field.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";

import { Talk } from "../../src/next/talk.ts";

const { DQIX_ROM: path, DQIX_STORY_TRIAL: story } = process.env;
if (!path || !story) test.skip("opening camera and actor playback", () => {});
else {
  const world = loadWorld(path, story);
  function open() {
    const initial = startGame(
      world.opening(1),
      { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id: new Uint8Array(6), field: { hi: 0, lo: 2 }, random: { seed: 3 }, loading: [], seconds: 0 },
    );
    const room = alone("a", initial.hero.seal(), initial.trip),
      seat = required(room.seats[0]);
    return { room, seat, initial };
  }

  test("removing a stage attachment changes only the projected outfit", () => {
    const { initial } = open();
    const { hero, trip } = initial;
    const saved = hero.seal().slice();
    const weapon = () => {
      const body = required(party(hero, trip)[0]).body;
      if (body.kind !== "hero") throw Error("Missing Hero");
      return body.look.worn.weapon;
    };
    const equipped = required(weapon());
    trip.detachedWeapons = 1;
    expect(weapon()).toBeUndefined();
    trip.detachedWeapons = 0;
    expect(weapon()).toBe(equipped);
    expect(hero.seal()).toEqual(saved);
  });

  test("narration plays without input and presents the same caption to a guest joining mid-fade", () => {
    const { room, seat } = open();
    const projection = new FieldProjection(world.places);
    const talk = new Talk(world, 1);
    const { rom } = world.places;
    const art = new SpeechArt(rom, {
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin")),
    });
    let count = 0;
    for (let i = 0; i < 3000; i++) {
      world.room.field.advance(room, 33 * i);
      const stage = seat.showing?.stage;
      if (seat.showing?.page) break;
      if (!stage?.caption) continue;
      const { start } = stage.caption;
      const age = stage.tick - start;
      if (age !== 0 && age !== 12) continue;
      const h = Hero.read(seat.slot),
        area = projection.layout(seat.map);
      const line = required(talk.show(h, seat, area, 1, i));
      expect(validDialogue(line)).toBeTrue();
      expect(line.page.end).toBe("timer");
      expect(talk.answer(line.page.revision, "advance")).toBeUndefined();
      if (!age) {
        expect(art.caption(line, stage)).toBeUndefined();
        count++;
        continue;
      }
      const guest = new Talk(world, 1);
      const joined = required(guest.show(h, seat, area, 2, i, true));
      expect(joined.page.text).toBe(line.page.text);
      expect(joined.limit).toBe(line.limit);
      expect(guest.answer(joined.page.revision, "advance")).toBeUndefined();
      const current = required(art.caption(joined, stage));
      // Main-screen blend registers twelve updates after each caption opens.
      const [own, other] = required(
        (
          [
            [9, 11],
            [9, 11],
            [7, 12],
            [8, 11],
            [9, 11],
          ] as const
        )[count - 1],
      );
      expect(current.letters.length).toBeGreaterThan(0);
      for (const letter of current.letters) expect(letter.blend).toEqual({ own, other, backdrop: null });
    }
    expect(count).toBe(5);
  });

  function turnScene(id = 1170, map = 4101, story?: Hero["story"]) {
    const { initial, room, seat } = open();
    const { hero } = initial;
    hero.map = map;
    if (story) hero.story = story;
    const place = area(world.places, hero.map);
    const trip = arrive(hero, world.places, place, initial.trip);
    seat.trip = trip;
    seat.map = hero.map;
    seat.slot = hero.seal();
    trip.scene = { type: "event", id };
    const desks = required(world.room.field.desks);
    const { controls } = desks.script(place, seat, { size: 1, visiting: false });
    const chapter = chapters(world.places.rom, 1, controls, world.places.cycle, world.places.introductions);
    const step = () => {
      seat.showing = chapter.play(id, seat.showing, hero, world.battle.hero, "solo", trip, false);
      return required(seat.showing.stage);
    };
    return { room: { ...room, cursor: 0, revision: "r" }, seat, trip, step, hero };
  }

  test("the resident clears the doorway and stops walking when the scene ends", () => {
    const { hero, seat, trip, step } = turnScene(4010, 1300, {
      chapter: 4,
      step: 1,
      subStep: 3,
      progress: 28,
    });
    const resident = required(trip.people.find((p) => p.npc === 26)).actor;
    const start = resident.point;
    let last: number[] | undefined;
    for (let i = 0; i < 500; i++) {
      step();
      const showing = required(seat.showing);
      if (showing.page) showing.dismiss = true;
      const { state } = showing;
      if (state.entries.length) last = state.actors[1]?.position.slice();
      if (!state.frames.length) break;
    }
    leaveEvent(hero, required(seat.showing).state, trip.people);
    expect(resident.point.z).toBeLessThan(start.z - 2 * radius);
    expect([resident.point.x, resident.point.y, resident.point.z]).toEqual(required(last));
  });

  test("the town lends residents to one scene, unloads for the next and returns on exit", () => {
    const projection = new FieldProjection(world.places);
    const desks = required(world.room.field.desks);
    const group = { size: 1, visiting: false };
    const { hero, trip, seat } = turnScene(9120, 1904, { chapter: 9, step: 1, subStep: 2, progress: 55 });
    const room = projection.layout(seat.map);
    const residents = () =>
      projection
        .project(hero, trip, 0, seat.showing ? "stage" : false)
        .actors.filter((a) => a.id.startsWith("npc/"))
        .map((a) => a.id);
    const town = residents();
    for (const id of [9120, 9130]) {
      trip.scene = { type: "event", id };
      const seen = new Set<number>();
      for (let tick = 0; tick < 1000 && trip.scene.type === "event"; tick++) {
        desks.progress(seat, hero, trip, room, tick, group);
        const showing = seat.showing;
        if (!showing?.page || showing.state.message === null) continue;
        const message = showing.state.message;
        seen.add(message);
        const cast = Object.values(showing.stage?.actors ?? {});
        const question = id === 9130 && message === 105;
        if (id === 9120) {
          expect(residents()).toEqual(town);
          const borrowed = cast.filter((a) => a.resident !== undefined);
          expect(borrowed.length).toBeGreaterThan(0);
          expect(borrowed.length).toBeLessThan(town.length);
        } else {
          expect(residents()).toEqual([]);
          expect(cast.some((a) => a.sprite && !a.hidden)).toBeTrue();
          if (question) {
            seat.showing = JSON.parse(JSON.stringify(showing));
            expect(residents()).toEqual([]);
          }
        }
        const choice = question ? "yes" : "continue";
        expect(desks.respond(seat, room, { kind: "reply", choice }, tick, group)).toBeTrue();
      }
      expect(seen.has(100)).toBeTrue();
      if (id === 9130) expect(seen.has(105) && seen.has(117)).toBeTrue();
      expect(seat.trip?.scene.type).toBe("field");
      expect(seat.showing).toBeUndefined();
      expect(residents().length).toBeGreaterThan(0);
    }
  });

  test("the vault scene borrows the chest in place and the field keeps its open pose", () => {
    const { seat, trip, step } = turnScene(53140, 121);
    const hero = Hero.read(seat.slot);
    const projection = new FieldProjection(world.places);
    const pose = () => required(projection.project(hero, trip, 0, true).actors.find((a) => a.id === "npc/0"));
    const closed = pose();
    expect(closed.activity.motion).toBe(0);
    const resident = () => Object.values(step().actors ?? {}).find((a) => a.resident === 0);
    let borrowed = resident();
    for (let i = 1; i < 100 && !borrowed; i++) borrowed = resident();
    expect(required(borrowed).position).toEqual([closed.x, closed.y, closed.z]);
    expect(required(borrowed).rotation[1]).toBe(closed.yaw);

    // The interaction sets the flag before entering the scene. The new
    // placement becomes visible when the field reloads its residents.
    hero.flags.set(304);
    trip.scene = { type: "field" };
    reloadPeople(hero, world.places, projection.layout(seat.map), trip);
    const opened = pose();
    expect(opened.activity.named).toBeTrue();
    expect(opened.activity.motion).toBe(2);
  });

  test("faded doors stay hidden until the party leaves the map", () => {
    const { hero, seat, trip } = turnScene(6400, 9000, { chapter: 6, step: 4, subStep: 1, progress: 49 });
    const desks = required(world.room.field.desks);
    const projection = new FieldProjection(world.places);
    const room = projection.layout(seat.map);
    const leaves = (current = trip) =>
      projection
        .project(hero, current, 0, current.scene.type === "event" ? "stage" : false)
        .place.props.filter((p) =>
          room.layout.features.some(
            ({ data: d }) => d.type === "door" && d.group === p.group && d.entry === p.entry,
          ),
        );
    expect(leaves()).toHaveLength(2);
    for (let i = 0; i < 100 && trip.scene.type === "event"; i++) {
      desks.progress(seat, hero, trip, room, i, { size: 1, visiting: false });
      if (seat.showing?.page) {
        expect(leaves()).toHaveLength(2);
        seat.showing.dismiss = true;
      }
    }
    expect(trip.scene.type).toBe("field");
    expect(trip.doors.mask).toBe(3);
    expect(leaves()).toHaveLength(0);
    expect(trip.doors.opened).toEqual([]);
    const back = arrive(hero, world.places, room, trip);
    expect(leaves(back)).toHaveLength(2);
    restoreDoors(room.layout, back.doors, required(trip.doors.mask));
    expect(leaves(back)).toHaveLength(2);
    expect(back.doors.mask).toBe(0);
  });

  test("a map backdrop is visible only during the event and still obeys explicit hides", () => {
    const { trip, seat } = turnScene(21596, 4105);
    const projection = new FieldProjection(world.places);
    const visible = (mode: false | "stage" = "stage") =>
      projection
        .project(Hero.read(seat.slot), trip, 0, mode)
        .place.props.some((p) => p.group === 0 && p.entry === 46);
    expect(visible(false)).toBeFalse();
    expect(visible()).toBeTrue();
    trip.visibility[0] = { 46: false };
    expect(visible()).toBeFalse();
    delete trip.visibility[0];
    trip.scene = { type: "field" };
    expect(visible()).toBeFalse();
  });

  test("a cut can retain a white main screen and a black second screen", () => {
    const { trip, step } = turnScene(21596, 4105);
    const locked = (value: number) => ({ value, target: value, remaining: 0, locked: true });
    trip.lockedDisplay = { main: locked(16), second: locked(-16) };
    let restored: SceneStage | undefined;
    for (let tick = 0; tick <= 10; tick++) {
      const current = step();
      const change = stageChange(current, restored);
      restored = applyStage(restored, JSON.parse(JSON.stringify(change)));
      expect(restored).toEqual(current);
    }
    expect(trip.lockedDisplay).toBeUndefined();
    expect(Math.trunc(required(restored?.display?.main?.shown))).toBe(7);
    expect(Math.trunc(required(restored?.display?.second?.shown))).toBe(-7);
  });

  test("a queued gesture finishes on the held page, including across a cold reload", () => {
    const { seat, room, step } = turnScene(1160, 4107);
    for (let i = 0; i <= 31; i++) step();
    const showing = required(seat.showing);
    expect(showing.page).toBeDefined();
    const state = JSON.stringify(showing.state);
    const page = JSON.stringify(showing.page);
    const start = required(showing.stage);
    const gesture = required(start.actors?.[1]?.clip);
    expect(gesture.start).toBe(31);
    // The recorded clip holds its last sample through 73 and yields at 74.
    let restored = start;
    for (let tick = 32; tick <= 80; tick++) {
      if (tick === 50 || tick === 74 || tick === 75) seat.showing = JSON.parse(JSON.stringify(seat.showing));
      world.room.field.advance(room, 33 * tick);
      const next = required(seat.showing?.stage);
      expect(next.tick).toBe(tick);
      expect(JSON.stringify(seat.showing?.state)).toBe(state);
      expect(JSON.stringify(seat.showing?.page)).toBe(page);
      const change = stageChange(next, restored);
      restored = required(applyStage(restored, JSON.parse(JSON.stringify(change))));
      expect(restored).toEqual(next);
      expect(next.actors?.[1]?.clip?.start).toBe(tick < 74 ? 31 : 74);
    }
  });

  test("a fresh browser midway through an event uses the same torso clock", () => {
    const { room, seat, trip, step } = turnScene();
    const db = openDatabase(":memory:");
    const sessions = new Sessions(new Rooms(db, world.room));
    const connect = () => {
      const decoder = new Decoder(new ArtReader(world.places.rom));
      const view = new FieldView(world.places.rom);
      const packets: Uint8Array[] = [];
      const browser = new Browser(
        world,
        sessions,
        { hero: seat.hero, token: "", language: 1 },
        (data) => {
          if (typeof data !== "string") packets.push(data);
        },
        () => {
          throw Error("unexpected disconnect");
        },
      );
      return () => {
        browser.present(room, seat);
        const field = required(decoder.decode(required(packets.shift())).field);
        expect(field.stage).toEqual(seat.showing?.stage);
        const pic = view.render(field.facts, undefined, undefined, field.stage);
        const torso = Array.from(pic.models).find(([at]) => at >= pic.hero[0] && at < pic.hero[1]);
        return {
          start: field.facts.actors.find((a) => a.id === field.facts.leader)?.activity.start,
          time: required(required(torso)[1].record.joints.clips[0]).time,
        };
      };
    };
    try {
      const live = connect();
      trip.tick = 0;
      live();
      trip.tick = 200;
      for (let tick = 0; tick <= 9; tick++) {
        expect(step().tick).toBe(tick);
        const current = live();
        if (tick < 7) continue;
        const fresh = connect()();
        expect(fresh.start).not.toBe(current.start);
        expect(current.time).toBeGreaterThan(0);
        expect(fresh.time).toBe(current.time);
      }
    } finally {
      db.close();
    }
  });

  test("a scripted walk blends from the last standing pose and back, even on a fresh view", () => {
    const { trip, seat, step } = turnScene();
    const facts = new FieldProjection(world.places).project(Hero.read(seat.slot), trip, 0, false);
    const view = new FieldView(world.places.rom);
    const sample = (view: FieldView, stage: SceneStage) => {
      const pic = view.render(facts, undefined, undefined, stage);
      const torso = required(Array.from(pic.models).find(([at]) => at >= pic.hero[0] && at < pic.hero[1]))[1];
      return torso.record.joints.clips.map(({ time, weight }) => [time, weight]);
    };
    for (let tick = 0; tick <= 34; tick++) {
      const stage = step();
      const clips = sample(view, stage);
      // The outgoing action holds its last sample through the transition.
      if (tick === 12)
        expect(clips).toEqual([
          [5 * 794, 2069],
          [0, 2027],
        ]);
      if (tick === 18 || tick === 34) expect(clips).toEqual([[794, 4096]]);
      if (tick === 26)
        expect(clips).toEqual([
          [8 * 794, 3421],
          [0, 675],
        ]);
      if (tick === 12 || tick === 26)
        expect(sample(new FieldView(world.places.rom), JSON.parse(JSON.stringify(stage)))).toEqual(clips);
    }
  });

  test("a party turn rotates the outfit before its first scripted placement", () => {
    const { trip, seat, step } = turnScene();
    const facts = new FieldProjection(world.places).project(Hero.read(seat.slot), trip, 0, false);
    const view = new FieldView(world.places.rom);
    const angles = new Set<number>();
    for (let tick = 0; tick <= 43; tick++) {
      const stage = step();
      if (tick < 10) continue;
      const actor = required(stage.actors?.[0]);
      expect(actor.placed).toBeUndefined();
      const yaw = required(actor.rotation[1]);
      angles.add(yaw);
      const pic = view.render(facts, undefined, undefined, stage);
      const matrix = pic.drawing.indexOf(0xc19, pic.hero[0]);
      expect(matrix).toBeLessThan(pic.hero[1]);
      const { c, s } = turn(yaw);
      expect(Array.from(pic.drawing.slice(matrix + 1, matrix + 4), (x) => x | 0)).toEqual([c, 0, -s || 0]);
    }
    expect(angles.size).toBeGreaterThan(1);
  });

  test("a party fade reaches every worn part, wings and halo", () => {
    const { trip, seat, step } = turnScene();
    const facts = new FieldProjection(world.places).project(Hero.read(seat.slot), trip, 0, false);
    const leader = required(facts.actors.find((a) => a.id === facts.leader));
    leader.wings = { flying: true, start: 0 };
    leader.halo = true;
    const view = new FieldView(world.places.rom);
    let stage = step();
    while (stage.tick < 7) stage = step();
    stage.wings = true;
    stage.halo = true;
    const actor = required(stage.actors?.[0]);
    const outfit = () => view.render(facts, undefined, undefined, stage);
    actor.alpha = 0;
    expect(outfit().hero).toEqual([0, 0]);
    actor.alpha = 16;
    leader.opacity = 24;
    const pic = outfit();
    const alphas = new Set<number>();
    let count = 0;
    for (const [at, { record, resources }] of pic.models) {
      if (at < pic.hero[0] || at >= pic.hero[1] || record.single) continue;
      count++;
      materials(required(resources.get(record.model)), (d, m) => alphas.add(d.getUint8(m + 14) & 31));
    }
    expect(count).toBeGreaterThan(4);
    expect([...alphas]).toEqual([12]);
  });

  test("a held page advances presentation without moving the script clock", () => {
    const { room, seat } = open();
    const field = world.room.field;
    let now = 0;
    for (let i = 0; i < 3000; i++) {
      now += 33;
      field.advance(room, now);
      if (seat.showing?.page && seat.showing.page.prompt !== "time") break;
    }
    const held = required(seat.showing);
    expect(held.page).toBeDefined();
    const script = held.state.tick,
      start = required(held.stage);
    const previous = JSON.stringify(start);
    let restored = JSON.parse(previous);
    for (let i = 1; i <= 5; i++) {
      const before = required(seat.showing?.stage);
      now += 33;
      field.advance(room, now);
      const next = required(seat.showing?.stage);
      expect(next.tick).toBe(start.tick + i);
      expect(seat.showing?.state.tick).toBe(script);
      expect(stageChange(next, before)).toEqual({ tick: next.tick, cues: [] });
      restored = applyStage(restored, stageChange(next, before));
      expect(restored).toEqual(next);
    }
    expect(JSON.stringify(start)).toBe(previous);
    expect(field.act?.(room, seat, { kind: "reply", choice: "continue" }, now)).toBeTrue();
    field.advance(room, now + 33);
    expect(seat.showing?.stage?.tick).toBe(start.tick + 6);
    expect(seat.showing?.state.tick).toBe(script + 1);
  });

  test.each([
    [4200, 0],
    [1800, 3],
  ])("arrival on %i moves the camera and leader %i across a cold join", (map, leader) => {
    const { hero, trip, step, seat } = turnScene(0xffff, map);
    hero.setRoster(0, Uint8Array.of(leader));
    const { rom } = world.places;
    const facts = new FieldProjection(world.places).project(hero, trip, 0, "stage");
    const sample = (view: FieldView, stage: SceneStage) => {
      const { drawing, roots, hero } = view.render(facts, undefined, undefined, stage);
      const offset = drawing.indexOf(MODEL_CONFIG);
      expect(offset).toBeGreaterThanOrEqual(0);
      const root = required(roots.get(facts.leader));
      const matrix = drawing.indexOf(0xc19, root);
      expect(matrix).toBeGreaterThanOrEqual(root);
      expect(matrix).toBeLessThan(hero[1]);
      return {
        camera: drawing.slice(offset + 17, offset + 29),
        position: drawing.slice(matrix + 10, matrix + 13),
      };
    };
    const live = new FieldView(rom);
    let decoded: SceneStage | undefined;
    const samples = [];
    for (let tick = 0; tick <= 47; tick++) {
      const stage = step();
      const delta = stageChange(stage, decoded);
      decoded = required(applyStage(decoded, JSON.parse(JSON.stringify(delta))));
      expect(decoded).toEqual(stage);
      if (tick !== 28 && tick !== 47) continue;
      const object = required(decoded.camera?.bones).slot;
      expect(Object.values(decoded.actors ?? {}).some((a) => a.object === object && a.hidden)).toBeTrue();
      expect(decoded.models?.[object]?.path).toBeDefined();
      const current = sample(live, decoded);
      samples.push(current);
      seat.showing = JSON.parse(JSON.stringify(seat.showing));
      const cold = required(seat.showing?.stage);
      expect(sample(new FieldView(rom), cold)).toEqual(current);
      const slot = required(cold.partySlots?.[leader]);
      const role = required(cold.actors?.[slot]);
      role.hidden = true;
      expect(live.render(facts, undefined, undefined, cold).roots.has(facts.leader)).toBeFalse();
      delete role.hidden;
    }
    expect(samples[0]?.camera).not.toEqual(samples[1]?.camera);
    expect(samples[0]?.position).not.toEqual(samples[1]?.position);
  });

  test("the opening camera follows the same joints after attaching in a running clip", () => {
    const { initial, room, seat } = open();
    const rom = world.places.rom;
    const projection = new FieldProjection(world.places),
      live = new FieldView(rom);
    let previous: SceneStage | undefined,
      decoded: SceneStage | undefined,
      samples = 0;
    for (let i = 0; i < 256 && samples < 4; i++) {
      world.room.field.advance(room, i * 33);
      const stage = seat.showing?.stage;
      const delta = stageChange(stage, previous);
      decoded = applyStage(decoded, delta && JSON.parse(JSON.stringify(delta)));
      expect(decoded).toEqual(stage);
      previous = stage;
      if (!decoded?.camera?.bones) continue;
      const facts = projection.project(Hero.read(seat.slot), initial.trip, 0, false);
      // Prime the field before the first shot exposes new scenery. Its
      // movement tick stays fixed while the scripted camera moves.
      if (!samples) {
        const before = { ...decoded };
        delete before.camera;
        live.render(facts, undefined, undefined, before);
      }
      const current = live.render(facts, undefined, undefined, decoded);
      if (![0, 7, 23, 66].includes(decoded.tick - decoded.camera.bones.start)) continue;
      const cold: SceneStage = JSON.parse(JSON.stringify(decoded));
      const camera = (stage: SceneStage) => {
        const { drawing } = new FieldView(rom).render(facts, undefined, undefined, stage);
        const offset = drawing.indexOf(MODEL_CONFIG);
        expect(offset).toBeGreaterThanOrEqual(0);
        return drawing.slice(offset + 1, offset + 29);
      };
      const offset = current.drawing.indexOf(MODEL_CONFIG);
      const expected = current.drawing.slice(offset + 1, offset + 29);
      expect(camera(cold)).toEqual(expected);
      const scenery = (picture: typeof current) =>
        Array.from(picture.models.values())
          .filter((draw) => draw.record.hook === 8)
          .map((draw) => draw.record.flags);
      expect(scenery(current)).toEqual(scenery(new FieldView(rom).render(facts, undefined, undefined, cold)));
      if (!samples) {
        const leader = required(facts.actors.find((a) => a.id === facts.leader));
        expect(leader.halo).toBeTrue();
        expect(leader.wings?.flying).toBeTrue();
        const count = (change: Partial<SceneStage>) =>
          new FieldView(rom).render(facts, undefined, undefined, { ...cold, ...change }).models.size;
        expect(count({ halo: false })).toBe(current.models.size - 1);
        expect(count({ wings: true })).toBe(current.models.size + 1);
      }
      if (samples === 1) {
        // Script opacity replaces each material's own alpha, even at full strength.
        const object = required(
          Object.entries(cold.actors ?? {}).find(
            ([slot, a]) =>
              Number(slot) !== decoded?.camera?.bones?.slot && !a.hidden && cold.models?.[a.object]?.path,
          ),
        )[1];
        const alphas = (picture: typeof current) => {
          const values: number[] = [];
          for (const { record, resources } of picture.models.values()) {
            if (record.hook || record.single) continue;
            materials(required(resources.get(record.model)), (d, m) => values.push(d.getUint8(m + 14) & 31));
            break;
          }
          return [...new Set(values)];
        };
        expect(alphas(current)).toEqual([31]);
        object.alpha = 12;
        expect(alphas(live.render(facts, undefined, undefined, cold))).toEqual([12]);
      }
      const actor = required(cold.actors?.[decoded.camera.bones.slot]);
      actor.position[0] = required(actor.position[0]) + 4096;
      expect(camera(cold)).not.toEqual(expected);
      samples++;
    }
    expect(samples).toBe(4);
  });
}
