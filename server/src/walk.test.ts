import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { type Pose, STEP, step, terrain } from "@dqix/rom/walk";
import { ArtReader } from "@dqix/wire/art";
import { FRAME_MS } from "@dqix/wire/messages";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { HeldButtons } from "../../client/src/game/dialogue.ts";
import { FieldPlayback } from "../../client/src/game/field-playback.ts";
import { FieldWalk } from "../../client/src/game/walk.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { addWalking, walking } from "../test/native-walk.ts";
import { boarding, chase, hold, startTravel } from "../test/travel.ts";
import { BUTTONS, Console, loadProgram } from "./console.ts";
import { Controls } from "./input.ts";
import { shownBy } from "./picture.ts";
import { fieldFrame, type Player } from "./player.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "", DQIX_QUESTS = "" } = process.env;

function liveField(c: Console) {
  const { program } = c.models;
  const encoder = new Encoder(program.art),
    decoder = new Decoder(new ArtReader(program.rom));
  const playback = new FieldPlayback(program.rom),
    memory = new Memory();
  const player: Pick<Player, "field" | "visit"> = {};
  return (frame: number, input: number, accepted: number, stance = false) => {
    const shown = shownBy(c, frame, {
      dialogue: undefined,
      field: (scene) =>
        fieldFrame({ console: c, frame, skippable: undefined }, player, scene, [], accepted, stance),
    });
    const update = decoder.decode(encoder.encode(shown, [], input));
    playback.prepare(update, memory);
    return update;
  };
}

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a service panel or cursor keeps the native picture until its last visible tick",
  () => {
    const c = new Console(loadProgram(DQIX_ROM), {
      save: readFileSync(join(DQIX_PARTY_SAVES, "t0.sav")),
      bootTime: 1760000000,
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const show = () =>
      shownBy(c, 1, {
        dialogue: undefined,
        field: (scene) => fieldFrame({ console: c, frame: 1, skippable: undefined }, {}, scene, [], 0),
      });
    expect(show().field?.overlay).toBeUndefined();
    // An enabled but empty text plane is common while walking. A single
    // occupied cell or an independent cursor needs the original surface.
    c.view.setUint32(0x04000000, 0x11318, true);
    c.view.setUint16(0x0400000a, 4, true);
    c.view.setUint16(0x06000000, 1, true);
    expect(show().drawing).toHaveLength(0);
    expect(show().field?.overlay).toBe(true);
    c.view.setUint16(0x06000000, 0, true);
    c.view.setUint16(0x07000000, 32, true);
    expect(show().field?.overlay).toBe(true);
    c.view.setUint16(0x07000000, 192, true);
    expect(show().field?.overlay).toBeUndefined();
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "replay six movement updates from the picture on town and field routes",
  () => {
    const program = loadProgram(DQIX_ROM);
    const saves = ["t0", "f0"];
    if (DQIX_QUESTS) saves.push("defeat-count/start", "nonlethal/start");
    for (const save of saves) {
      const c = new Console(program, {
        save: readFileSync(join(save.includes("/") ? DQIX_QUESTS : DQIX_PARTY_SAVES, `${save}.sav`)),
        bootTime: 1760000000,
        language: 1,
      });
      for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
      for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
      if (!c.fieldStep) c.frame({ buttons: 0 });
      const start = c.state();
      const picture = () => {
        const { scene, drawing } = shownBy(c, 1);
        if (!scene.hero) return;
        return walking(c, scene.map, 0, drawing);
      };
      const initial = picture();
      if (!initial) throw Error("Missing field pose");
      const map = shownBy(c, 1).scene.map;
      const geom = terrain(program.rom, map, initial.pieces);
      if (save === "f0") {
        const view = liveField(c);
        // Losing the field camera must never switch a playable map to
        // transmitting the native display.
        const camera = 0x020f33d8 + 0x3b0;
        const saved = c.view.getUint32(camera, true);
        c.view.setUint32(camera, 0, true);
        expect(() => view(1, 0, 0)).toThrow("Missing playable field");
        c.view.setUint32(camera, saved, true);
        for (let i = 0; i < 24; i++) c.frame({ buttons: 32 });
        const startPose = picture();
        if (!startPose) throw Error("Missing stride");
        const [x, y, z, yaw, target, speed, moving] = startPose.pose;
        let pose: Pose = { x, y, z, yaw, target, speed, moving: !!moving };
        const controls = new Controls();
        for (let i = 0; i < 10; i++) {
          const buttons = i < 4 ? 34 : 32;
          pose = step(pose, buttons, geom, []);
          if (i === 0 || i === 4) controls.queue({ type: "input", number: i === 0 ? 1 : 2, buttons });
          c.frame(controls.advance());
          c.frame(controls.advance());
          const shown = shownBy(c, 2 * i + 2);
          if (i < 4) expect(shown.scene.hero).toBeUndefined();
          const update = view(shown.frame, i < 4 ? 1 : 2, shown.frame - controls.age, controls.stance);
          expect(!!update.walk?.paused).toBe(i <= 4);
          expect(update.walk?.pose.slice(0, 7)).toEqual([
            pose.x,
            pose.y,
            pose.z,
            pose.yaw,
            pose.target,
            pose.speed,
            Number(pose.moving),
          ]);
        }
      }
      let contacts = 0,
        stops = 0;
      for (const direction of [16, 32, 64, 128, 0]) {
        c.restore(start);
        const errors: number[] = [];
        for (let i = 0; i < 12; i++) {
          const a = picture();
          if (!a || shownBy(c, 1).scene.map !== map) break;
          const [x, y, z, yaw, target, speed, moving] = a.pose;
          let pose: Pose = { x, y, z, yaw, target, speed, moving: !!moving };
          const actors = a.blockers;
          if (actors.length) {
            contacts++;
            expect(walking(c, map, 0, new Uint32Array())?.blockers).toEqual([]);
          }
          for (let j = 0; j < 6; j++) {
            const buttons = direction || ((i * 6 + j) % 10 < 5 ? 16 : 32);
            pose = step(pose, buttons, geom, actors);
            c.frame({ buttons });
            expect(c.fieldStep).toBeFalse();
            c.frame({ buttons });
            expect(c.fieldStep).toBeTrue();
            if (!c.game.party_field_ready()) break;
          }
          if (pose.stopped) stops++;
          const b = picture();
          if (!b || pose.stopped || shownBy(c, 1).scene.map !== map) break;
          if (direction === 16 && x === b.pose[0] && z === b.pose[2])
            expect([pose.x, pose.z]).toEqual([x, z]);
          errors.push(Math.hypot(pose.x - b.pose[0], pose.z - b.pose[2]) / STEP);
        }
        expect(errors.length).toBeGreaterThanOrEqual(2);
        expect(Math.max(...errors)).toBeLessThan(0.5);
      }
      if (save === "t0") {
        expect(contacts).toBeGreaterThan(0);
        expect(stops).toBeGreaterThan(0);
      }
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "the local walk stays out of the committed drawing and stops on dialogue and the south gate",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = new Console(program, {
      save: readFileSync(join(DQIX_PARTY_SAVES, "t0.sav")),
      bootTime: 1760000000,
      language: 1,
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const start = c.state();
    for (const buttons of [64, 128]) {
      c.restore(start);
      const encoder = new Encoder(program.art),
        decoder = new Decoder(new ArtReader(program.rom));
      const controls = new HeldButtons();
      const walk = new FieldWalk(program.rom, controls);
      const playback = new FieldPlayback(program.rom),
        memory = new Memory();
      const p: Pick<Player, "field" | "visit"> = {};
      let moved = false,
        locked = false,
        arrived = false,
        faded = false,
        fadedMap = false;
      for (let f = 1; f <= 350; f++) {
        const talk = buttons === 64 && f > 90;
        c.frame({ buttons: f < 7 ? 0 : talk ? (f < 97 ? 65 : 0) : buttons });
        const before = shownBy(c, f).drawing.slice();
        const shown = shownBy(c, f, {
          dialogue: undefined,
          field: (scene) =>
            fieldFrame({ console: c, frame: f, skippable: undefined }, p, scene, [], f < 7 ? 0 : 7),
        });
        const update = decoder.decode(encoder.encode(shown, [], f < 7 ? 0 : 1));
        walk.received(update, f * FRAME_MS);
        playback.prepare(update, memory);
        if (update.field?.fade) {
          expect(memory.main.registers.halves[0x36]).toBe(c.view.getUint16(0x0400006c, true));
          faded = true;
        }
        walk.show(update, f * FRAME_MS);
        if (f === 1) {
          controls.submit(buttons);
          walk.input(0, f * FRAME_MS);
        }
        const preview = walk.draw(f * FRAME_MS);
        if (f === 3) {
          expect(shown.drawing.length).toBe(0);
          expect(shown.bindings).toBeUndefined();
          expect(update.field).toBeDefined();
          expect(update.field?.hud).toBe(true);
          expect(memory.mainOnTop).toBe(false);
          expect(playback.map?.image).toBeDefined();
          expect(update.models.size).toBeGreaterThan(0);
          expect(update.memory.length).toBe(0);
          expect(shownBy(c, f).drawing).toEqual(before);
          expect(new FieldWalk(program.rom, new HeldButtons()).draw(f * FRAME_MS)).toBeUndefined();
        }
        if (update.field?.hud && !update.field.map) {
          expect(playback.map).toBeUndefined();
          fadedMap = true;
        }
        if (!update.walk) {
          expect(preview).toBeUndefined();
          locked = true;
        }
        if (preview && update.scene.hero) {
          const at = update.scene.hero[0] + 50;
          if (preview.drawing[at] !== update.drawing[at]) moved = true;
        }
        if (talk ? !!shown.scene.dialogueGlyphs : shown.scene.place !== 100 && update.walk?.pose[5]) {
          if (!talk && update.scene.hero) {
            const at = update.scene.hero[0] + 50;
            const lead = ((preview?.drawing[at] ?? 0) | 0) - ((update.drawing[at] ?? 0) | 0);
            expect(lead).toBeGreaterThan(STEP);
          }
          arrived = true;
          break;
        }
      }
      if (buttons === 128) {
        expect(faded).toBe(true);
        expect(fadedMap).toBe(true);
      }
      expect({ moved, locked, arrived }).toEqual({ moved: true, locked: true, arrived: true });
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "the local walk goes on while the line of a pickup is still on screen",
  () => {
    const c = new Console(loadProgram(DQIX_ROM), {
      save: readFileSync(join(DQIX_PARTY_SAVES, "t0.sav")),
      bootTime: 1760000000,
      language: 1,
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    // The window stays open after the game has handed the controls back.
    const window = c.view.getUint32(0x0210781c, true);
    c.view.setUint32(window + 0x998, 1, true);
    c.view.setUint32(window + 0x9a0, 1, true);
    const shown = shownBy(c, 1);
    expect(c.game.party_field_ready()).toBe(1);
    expect([shown.scene.vitals, shown.scene.hero]).toEqual([null, undefined]);
    addWalking(c, shown, 0);
    expect(shown.scene.hero).toBeDefined();
    expect(shown.walk?.pose).toHaveLength(9);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "only drawn companions advance with the local Hero and reset together on reconnect",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = new Console(program, {
      save: readFileSync(join(DQIX_PARTY_SAVES, "p1.sav")),
      bootTime: 1760000000,
      language: 1,
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const still = shownBy(c, 1);
    addWalking(c, still, 0);
    expect(still.walk?.companions).toEqual([]);
    for (let i = 0; i < 80; i++) c.frame({ buttons: 32 });
    const shown = shownBy(c, 81);
    const update = liveField(c)(shown.frame, 1, 2);
    expect(update.walk?.companions).toHaveLength(3);
    const controls = new HeldButtons();
    const walk = new FieldWalk(program.rom, controls);
    controls.submit(0);
    walk.show(update, 0);
    const submit = (buttons: number, now: number) => {
      const previous = controls.sent.buttons;
      controls.submit(buttons);
      return walk.input(previous, now);
    };
    submit(32, 0);
    const preview = walk.draw(FRAME_MS);
    if (!preview || !update.scene.hero || !update.walk) throw Error("Missing prediction");
    const dx = (at: number) => ((preview.drawing[at + 48] ?? 0) | 0) - ((update.drawing[at + 48] ?? 0) | 0);
    const shift = dx(update.scene.hero[0]);
    expect(shift).toBeLessThan(0);
    for (const at of update.walk.companions) expect(Math.abs(dx(at) - shift)).toBeLessThan(3);
    expect(preview.map.x).toBeLessThan(0);
    // A replacement mesh list within this map keeps the unanswered
    // input and the displayed stride, even before the next refresh.
    walk.show({ ...update, walk: { ...update.walk, pieces: [...update.walk.pieces] } }, FRAME_MS);
    expect(walk.draw(FRAME_MS)?.drawing).toEqual(preview.drawing);
    // A has no effect on travel. B starts the stance without a cut.
    expect(submit(33, FRAME_MS)).toBeFalse();
    expect(submit(34, FRAME_MS)).toBeTrue();
    submit(32, FRAME_MS);
    expect(walk.draw(FRAME_MS)?.drawing).toEqual(preview.drawing);
    // The menu keeps the predicted pose through late field pictures and
    // empty deltas. The first resumed picture starts at those same feet.
    walk.show(update, 2 * FRAME_MS, true);
    expect(walk.holding).toBeTrue();
    expect(walk.draw(2 * FRAME_MS)).toBeUndefined();
    walk.show({ ...update, walk: undefined }, 3 * FRAME_MS);
    expect(walk.holding).toBeTrue();
    walk.show({ ...update, input: 5 }, 4 * FRAME_MS);
    expect(walk.holding).toBeFalse();
    const feet = update.scene.hero[0] + 48;
    expect(walk.draw(4 * FRAME_MS)?.drawing[feet]).toBe(preview.drawing[feet]);
    expect(walk.draw(5 * FRAME_MS)?.drawing[feet]).toBe(preview.drawing[feet]);

    // X can arrive after the very last field picture. With no more
    // walking data, the held preview must still reach the server pose.
    const frozen = { ...update, walk: undefined };
    let stopped = preview;
    for (let i = 6; i < 40; i++) {
      const correction = walk.show(frozen, i * FRAME_MS, true);
      if (!correction) break;
      stopped = correction;
    }
    expect((stopped.drawing[feet] ?? 0) | 0).toBe(update.walk.pose[0]);
    walk.reset();
    expect(walk.draw(2 * FRAME_MS)).toBeUndefined();
    // Returning to the field while still holding left sends no new press.
    walk.show({ ...update, input: 5 }, 3 * FRAME_MS);
    const resumed = walk.draw(4 * FRAME_MS);
    if (!resumed) throw Error("Missing resumed walk");
    const at = update.scene.hero[0] + 48;
    expect(((resumed.drawing[at] ?? 0) | 0) - ((update.drawing[at] ?? 0) | 0)).toBeLessThan(-2 * STEP);

    // Letting go under the menu settles the preview at the server pose
    // before close. A direction held across the menu keeps its stride.
    controls.change(32);
    controls.beginMenu();
    walk.show(update, 5 * FRAME_MS, true);
    expect(walk.show(frozen, 6 * FRAME_MS, true)).toBeUndefined();
    controls.change(0);
    let x = (resumed.drawing[at] ?? 0) | 0;
    for (let i = 7; i < 40; i++) {
      const shown = walk.show(frozen, i * FRAME_MS, true);
      if (!shown) break;
      const next = (shown.drawing[at] ?? 0) | 0;
      expect(next).toBeGreaterThanOrEqual(x);
      expect(next).toBeLessThanOrEqual(update.walk.pose[0]);
      x = next;
    }
    expect(x).toBe(update.walk.pose[0]);
    controls.capture(false);

    // Dialogue submits a release while left remains physically down.
    // The final B must not bring the stance into the returning field.
    controls.change(32);
    walk.reset();
    const release = controls.capture(true);
    if (release !== 0) throw Error("Missing dialogue release");
    submit(release, 5 * FRAME_MS);
    expect(controls.pressed).toBeFalse();
    controls.change(34);
    const direction = controls.capture(false);
    if (direction !== 32) throw Error("Dialogue did not return left alone");
    submit(direction, 6 * FRAME_MS);
    expect(controls.sent).toEqual({ type: "input", number: 7, buttons: 32 });
    walk.show({ ...update, input: 7 }, 7 * FRAME_MS);
    expect(walk.draw(8 * FRAME_MS)?.drawing).toEqual(resumed.drawing);
    // A late B stance plants the feet behind the preview. Neither the
    // stance nor the first frame after release should jump a full step.
    submit(34, 8 * FRAME_MS);
    let last = (resumed.drawing[at] ?? 0) | 0;
    for (let i = 9; i < 19; i++) {
      if (i === 17) submit(32, i * FRAME_MS);
      walk.show(
        {
          ...update,
          frame: update.frame + i,
          input: controls.sent.number,
          walk: i < 17 ? { ...update.walk, paused: true } : update.walk,
        },
        i * FRAME_MS,
      );
      const current = (walk.draw(i * FRAME_MS)?.drawing[at] ?? 0) | 0;
      expect(Math.abs(current - last)).toBeLessThan(STEP);
      if (i === 16) expect(current).toBe(update.walk.pose[0]);
      last = current;
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_QUESTS)(
  "private grotto tiles and stairs replay in sequence without making the owner public",
  () => {
    const program = loadProgram(DQIX_ROM);
    for (const save of ["grotto/1", "grotto/start"]) {
      const c = new Console(program, {
        save: readFileSync(join(DQIX_QUESTS, `${save}.sav`)),
        bootTime: 1760000000,
        language: 1,
      });
      for (let f = 0; f < 1650 && !c.game.party_ready(0); f++) c.frame({ buttons: f % 60 < 4 ? 1 : 0 });
      for (let f = 0; f < 120; f++) c.frame({ buttons: 0 });
      if (!c.fieldStep) c.frame({ buttons: 0 });
      const shown = shownBy(c, 1);
      expect(shown.scene.hero).toBeUndefined();
      addWalking(c, shown, 0);
      if (!shown.walk || !shown.scene.hero) throw Error("Missing local grotto pose");
      expect(shownBy(c, 1).scene.hero).toBeUndefined();
      const { pieces, pose, camera } = shown.walk;
      if (save === "grotto/1") {
        expect(pieces.some((p) => p[8] === 256)).toBeTrue();
        expect(pieces.some((p) => p[5] !== 0)).toBeTrue();
      }
      const ground = terrain(program.rom, shown.scene.map, pieces);
      const start = c.state();
      const [x, y, z, yaw, target, speed, moving] = pose;
      let predicted: Pose = { x, y, z, yaw, target, speed, moving: !!moving };
      for (let i = 0; i < 60; i++) {
        const buttons = i < 20 ? 16 : i < 40 ? 80 : 64;
        predicted = step(predicted, buttons, ground, [], camera);
        c.frame({ buttons });
        c.frame({ buttons });
        const next = shownBy(c, i * 2 + 3);
        addWalking(c, next, 0);
        const p = predicted;
        expect(next.walk?.pose.slice(0, 7)).toEqual([p.x, p.y, p.z, p.yaw, p.target, p.speed, +p.moving]);
      }
      if (save === "grotto/start") {
        c.restore(start);
        for (let i = 0; i < 310; i++) c.frame({ buttons: 64 });
        const contact = shownBy(c, 311);
        addWalking(c, contact, 1);
        if (!contact.walk) throw Error("Missing boss contact");
        const { blockers, pose, camera } = contact.walk;
        expect(blockers.some((p) => "boss" in p)).toBeTrue();
        expect(walking(c, contact.scene.map, 1, new Uint32Array())?.blockers).toEqual([]);
        const [x, y, z, yaw, target, speed, moving] = pose;
        let p: Pose = { x, y, z, yaw, target, speed, moving: !!moving };
        for (const buttons of [64, 64, 0, 0, 0, 0, 0, 0, 0]) {
          p = step(p, buttons, ground, blockers, camera);
          c.frame({ buttons });
          c.frame({ buttons });
          const next = shownBy(c, 313);
          addWalking(c, next, 1);
          expect(next.walk?.pose.slice(0, 3)).toEqual([p.x, p.y, p.z]);
        }
      }
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "disagreements pause travel but keep turning and recover on matching strides",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = new Console(program, {
      save: readFileSync(join(DQIX_PARTY_SAVES, "f0.sav")),
      bootTime: 1760000000,
      language: 1,
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const shown = shownBy(c, 1);
    const update = liveField(c)(shown.frame, 0, 0);
    if (!update.walk) throw Error("Missing pose");
    // Simulate an unmodelled obstacle that holds the Hero in place.
    update.walk.pose[5] = 393;
    const buttons = new HeldButtons();
    const field = new FieldWalk(program.rom, buttons);
    const preview = (frame: number) => {
      field.show({ ...update, frame }, frame * FRAME_MS);
      return field.draw(frame * FRAME_MS);
    };
    expect(preview(1)).toBeDefined();
    expect(preview(3)).toBeDefined();
    expect(preview(5)).toBeDefined();
    expect(preview(7)).toBeUndefined();
    field.reset();
    expect(preview(9)).toBeUndefined();
    const hero = update.scene.hero?.[0];
    if (hero === undefined) throw Error("Missing Hero");
    buttons.submit(16);
    field.input(0, 9 * FRAME_MS);
    const turn = field.draw(11 * FRAME_MS);
    expect(turn?.drawing[hero + 48]).toBe(update.drawing[hero + 48]);
    expect(turn?.drawing[hero + 50]).toBe(update.drawing[hero + 50]);
    expect(turn?.drawing[hero + 45]).not.toBe(update.drawing[hero + 45]);
    for (let i = 0; i <= 3; i++) {
      const frame = 11 + i * 2;
      const pose: typeof update.walk.pose = [...update.walk.pose];
      pose[0] += i * STEP;
      pose[3] = pose[4] = 6434;
      pose[6] = 1;
      pose[8] = 11;
      const drawing = update.drawing.slice();
      drawing[hero + 48] = pose[0];
      field.show({ ...update, input: 1, frame, drawing, walk: { ...update.walk, pose } }, frame * FRAME_MS);
      const d = field.draw(frame * FRAME_MS)?.drawing ?? drawing;
      expect(((d[hero + 48] ?? 0) | 0) > pose[0]).toBe(i === 3);
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a straight walk stays in sync after a pause and brakes without speeding up",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = new Console(program, {
      save: readFileSync(join(DQIX_PARTY_SAVES, "f0.sav")),
      bootTime: 1760000000,
      language: 1,
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    if (!c.fieldStep) c.frame({ buttons: 0 });
    const view = liveField(c);
    const pictures = Array.from({ length: 82 }, (_, i) => {
      const input = i < 20 ? 0 : i < 46 ? 1 : 2;
      c.frame({ buttons: input === 1 ? 32 : 0 });
      return view(i + 1, input, input === 2 ? 47 : input === 1 ? 21 : 0);
    });
    // After a long pause the server only catches up a few ticks.
    // Time spent suspended must not turn into extra strides.
    const held = new HeldButtons();
    held.submit(32);
    const field = new FieldWalk(program.rom, held);
    for (let i = 35; i <= 42; i++) {
      const update = pictures[i];
      if (!update?.walk || !update.scene.hero) throw Error("Missing stride");
      const now = i < 37 ? i * FRAME_MS : 1000 + 42 * FRAME_MS;
      field.show(update, now);
      if (i >= 37 && i < 42) continue;
      const at = update.scene.hero[0] + 48;
      const x = (field.draw(now)?.drawing[at] ?? 0) | 0;
      expect(Math.abs(x - update.walk.pose[0])).toBeLessThan(4 * STEP);
    }
    // A held direction can already be at speed when a ladder returns
    // control. Start at the drawn feet, then build the preview lead.
    const exit = pictures[42];
    if (!exit?.scene.hero) throw Error("Missing exit stride");
    const feet = exit.scene.hero[0] + 48;
    field.show({ ...exit, walk: undefined }, 2000);
    field.show(exit, 2000 + FRAME_MS);
    const first = field.draw(2000 + FRAME_MS);
    expect(first?.drawing[feet]).toBe(exit.drawing[feet]);
    const next = field.draw(2000 + 2 * FRAME_MS);
    expect((next?.drawing[feet] ?? 0) | 0).toBeLessThan((exit.drawing[feet] ?? 0) | 0);
    // The final case starts normally, then loses pictures for 20 ticks
    // with a late release in flight. Deliver the batch in order.
    for (const [pressDelay, delay, stall, resume] of [
      [9, 9, 0, true],
      [6, 6, 0],
      [9, 9, 0],
      [10, 10, 0],
      [12, 12, 0],
      [9, 11, 20],
    ] as const) {
      const press = 20 - pressDelay;
      const controls = new HeldButtons();
      const walk = new FieldWalk(program.rom, controls);
      let last = 0,
        speed = Infinity,
        due = 0;
      for (let f = 0; f < 80; f++) {
        const now = f * FRAME_MS;
        if (f === press || f === 46 - delay) {
          const previous = controls.sent.buttons;
          // A direction held through dialogue is submitted before the
          // first field picture arrives. Its receipt is still in flight.
          if (resume && f === press) {
            walk.reset();
            controls.capture(true);
            controls.change(34);
            const direction = controls.capture(false);
            if (direction !== 32) throw Error("Dialogue did not return left alone");
            controls.submit(direction);
          } else controls.submit(f === press ? 32 : 0);
          walk.input(previous, now);
        }
        if (f < 37 || f >= 37 + stall) {
          while (due <= f) {
            const picture = pictures[due],
              receipt = pictures[due + 2];
            if (!picture || !receipt) throw Error("Missing walk");
            walk.received(receipt, now);
            walk.show(picture, now);
            due++;
          }
        }
        const picture = pictures[due - 1];
        if (!picture?.scene.hero) throw Error("Missing Hero");
        const drawing = walk.draw(now)?.drawing ?? picture.drawing;
        const x = (drawing[picture.scene.hero[0] + 48] ?? 0) | 0;
        if (f === 45 - delay) expect(last - x).toBeGreaterThan(STEP / 3);
        if (f >= 46 - delay) {
          expect(last - x).toBeGreaterThanOrEqual(0);
          expect(last - x).toBeLessThanOrEqual(speed + 2);
          speed = last - x;
        }
        last = x;
      }
      expect(speed).toBe(0);
    }
  },
);

const { DQIX_STORY_SAVES = "" } = process.env;
const { left, right, up } = BUTTONS;
function* replayTravel(save: string, route: number[], seed?: number) {
  const program = loadProgram(DQIX_ROM);
  const { c } = startTravel(program, save, seed);
  const view = liveField(c);
  const runs = [0, 6, 18].map((delay) => {
    const controls = new HeldButtons();
    return { delay, controls, walk: new FieldWalk(program.rom, controls), x: 0, z: 0 };
  });
  let accepted = 0,
    input = 0;
  // Start early enough to submit the first press even at 300 ms.
  for (let i = -24; i < route.length; i++) {
    const buttons = route[i] ?? 0;
    const frame = i + 25;
    if (buttons !== (route[i - 1] ?? 0)) {
      accepted = frame;
      input++;
    }
    c.frame({ buttons });
    const update = view(frame, input, accepted);
    const feet = (update.scene.hero?.[0] ?? 0) + 48;
    for (const run of runs) {
      const { delay, controls, walk } = run;
      const now = (frame + delay) * FRAME_MS;
      const next = route[i + delay] ?? buttons;
      const previous = controls.sent.buttons;
      if (next !== previous) {
        controls.submit(next);
        walk.input(previous, now);
      }
      walk.received(update, now);
      walk.show(update, now);
      const preview = walk.draw(now);
      const drawing = preview?.drawing ?? update.drawing;
      const x = (drawing[feet] ?? 0) | 0;
      const z = (drawing[feet + 2] ?? 0) | 0;
      yield { i, delay, update, x, z, previous: { x: run.x, z: run.z } };
      run.x = x;
      run.z = z;
    }
  }
}

for (const { event, save, route, approach, seed } of [
  { event: "monster contact", save: "0666219", route: [...chase, ...hold(29, up)], approach: 594 },
  {
    event: "boarding",
    ...boarding,
    approach: 984,
  },
  {
    event: "the first climb",
    save: "0492093",
    route: [
      ...hold(91, up),
      ...hold(34, up | right),
      ...hold(110, up),
      ...hold(165, up | left),
      ...hold(73, up),
    ],
    approach: 442,
  },
]) {
  test.skipIf(!DQIX_ROM || !DQIX_STORY_SAVES)(
    `the Hero keeps moving into ${event} without snapping back`,
    () => {
      const path = join(DQIX_STORY_SAVES, `${save}.sav`);
      for (const { i, update, x, z, previous } of replayTravel(path, route, seed)) {
        // The server starts travelling on tick four, even at zero latency.
        if (i >= 4) expect(x !== previous.x || z !== previous.z).toBeTrue();
        // All three approaches run north. Count every display tick,
        // including the last picture where the game takes over.
        if (i >= approach) {
          expect(!!update.walk).toBe(i < route.length - 1);
          expect(z).toBeLessThan(previous.z);
          expect(Math.hypot(previous.x - x, previous.z - z)).toBeLessThanOrEqual(STEP);
        }
        // A chase turns from northwest to north. Correct the leftover
        // westward lead without snapping sideways into the new path.
        if (event === "monster contact" && i >= 682) expect(Math.abs(previous.x - x)).toBeLessThan(STEP / 8);
      }
    },
  );
}

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "weaving past a wandering monster keeps every stride going left",
  () => {
    const route = hold(98, left);
    for (let i = 0; i < 6; i++) route.push(...hold(8, left | up), ...hold(8, left | BUTTONS.down));
    let changes = 0,
      near = false;
    for (const { i, delay, update, x, previous } of replayTravel(
      join(DQIX_PARTY_SAVES, "f0.sav"),
      route,
      9,
    )) {
      if (!delay && !!update.walk?.paused !== near) {
        near = !near;
        changes++;
      }
      if (i >= 100 && i + delay < route.length) expect(x).toBeLessThan(previous.x);
    }
    expect(changes).toBeGreaterThanOrEqual(4);
  },
);
