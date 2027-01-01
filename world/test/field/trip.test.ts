import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { land, stickYaw } from "@dqix/rom/walk";
import { stickButtons } from "@dqix/wire/messages";
import { regroupAfterEvent } from "../../src/chapters.ts";
import { period } from "../../src/clock.ts";
import { calendar } from "../../src/counters.ts";
import { reduce, zone } from "../../src/field/map.ts";
import { enterScene, fieldStory } from "../../src/field/scene.ts";
import { stepEffects } from "../../src/field/steps.ts";
import {
  area,
  arrive,
  blockers,
  boundary,
  ground,
  phases,
  readPlaces,
  resumeField,
  searchPlace,
  walk,
} from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { canSave, importCard } from "../../src/save.ts";
import { counterStory, member, program, ready, state } from "../kit/reference.ts";
import { deep, restore } from "../restore.ts";
import { reference } from "./terrain.ts";

const directory = process.env.DQIX_PARTY_SAVES;
test.skipIf(!directory || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL)(
  "a transfer into an event keeps party placement pending through a reopen",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program();
    const hero = importCard(readFileSync(join(directory, "p1.sav"))).hero;
    const data = readPlaces(p.rom, p.modules);
    const room = area(data, 2007);
    const story = fieldStory(data, room, counterStory(p, "M03D0"));
    const { trip } = enterScene(
      hero,
      data,
      room,
      {
        random: { seed: 1 },
        field: { hi: 2, lo: 3 },
        clock: { index: 1, seconds: 37 },
        tick: 23,
        cooldown: 1,
        repel: null,
      },
      story,
      { type: "travel", map: room.id, entry: 0, mode: 0, event: 0x2788 },
      calendar(0),
    );
    expect(restore(trip).scene).toMatchObject({ type: "event", id: 0x2788, arrival: true });
  },
);

test.skipIf(!directory || !process.env.DQIX_ROM)(
  "regrouped companions stay hidden across reloads until each starts walking",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program();
    const hero = importCard(readFileSync(join(directory, "p1.sav"))).hero;
    const data = readPlaces(p.rom, p.modules);
    const room = area(data, hero.map);
    let trip = resumeField(hero, data, room, {
      random: { seed: 1 },
      field: { hi: 2, lo: 3 },
      clock: { index: 1, seconds: 37 },
      tick: 23,
      cooldown: 1,
      repel: null,
    });
    const geom = ground(hero, data, room, trip);
    const stride = (yaw: number | null) => walk(hero, trip, room, geom, [], { yaw });
    for (let i = 0; i < 20; i++) stride(i < 11 ? 0 : null);
    const line = restore(trip.companions);
    expect(line.some((c) => c.trail.length)).toBeTrue();
    regroupAfterEvent(p.rom, 0x7077, trip);
    expect(trip.companions).toEqual(line);

    const before = hero.seal().slice();
    regroupAfterEvent(p.rom, 0x2788, trip);
    expect(trip.companions).toHaveLength(3);
    for (const c of trip.companions) {
      const { x, y, z, yaw } = trip.leader;
      expect(c).toMatchObject({ pose: { x, y, z, yaw, target: yaw, speed: 0 }, alpha: 0, trail: [] });
    }
    trip = restore(trip);
    for (let i = 0; i < 10; i++) stride(null);
    expect(trip.companions.map((c) => c.alpha)).toEqual([0, 0, 0]);
    for (let i = 0; i < 40; i++) {
      const prior = trip.companions;
      trip = restore(trip);
      stride(0);
      for (const [j, c] of prior.entries()) {
        const next = trip.companions[j];
        if (!c.alpha && c.pose.speed <= 0) expect(next?.alpha).toBe(0);
        else expect(next?.alpha).toBe(Math.min(31, c.alpha + 10));
      }
    }
    expect(trip.companions.map((c) => c.alpha)).toEqual([31, 31, 31]);
    expect(hero.seal()).toEqual(before);
  },
);

test.skipIf(!directory || !process.env.DQIX_ROM)(
  "a cold field entry and a full turn with the entire party survive a restore on every stride",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program(),
      data = readPlaces(p.rom, p.modules);
    for (const poisoned of [false, true])
      for (const name of ["p1", "f0", "t0"]) {
        const save = readFileSync(join(directory, `${name}.sav`)),
          hero = importCard(save).hero,
          c = ready(p, save),
          room = area(data, hero.map);
        const trip = arrive(hero, data, room, {
          random: { seed: 0 },
          cooldown: 0,
          repel: null,
          field: { hi: 0, lo: 0 },
          clock: { index: 0, seconds: 60 },
          tick: 0,
        });
        const geom = ground(hero, data, room, trip),
          contacts = blockers(hero, trip);
        const w = (a: number) => c.view.getInt32(a, true),
          h = (a: number) => c.view.getInt16(a, true);
        const effects = 0x02108f0c;
        // Install status before warm-up. Loading the status display can suspend the field.
        if (poisoned)
          for (const [j, id] of hero.order.entries()) {
            const status = w(w(state + 8 + 4 * id) + 0x130);
            c.view.setInt32(status, w(status) | 2, true);
            hero.party(j).status.set(1);
          }
        for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
        expect(trip.enteredFrom).toBe(c.view.getUint16(member(c, 0) + 0x566, true));
        if (!c.fieldStep) c.frame({ buttons: 0 });
        for (let i = 0; i < 60; i++) walk(hero, trip, room, geom, contacts, { yaw: null });
        expect(canSave(hero, boundary(trip, "solo"), "quick")).toBeTrue();
        expect(canSave(hero, boundary(trip, "guest"), "quick")).toBeFalse();
        expect(
          canSave(hero, boundary({ ...trip, scene: { type: "event", id: 0 } }, "solo"), "quick"),
        ).toBeFalse();
        expect(
          canSave(
            hero,
            boundary({ ...trip, scene: { type: "service", name: "church", args: [] } }, "solo"),
            "church",
          ),
        ).toBeTrue();
        expect(
          canSave(hero, boundary({ ...trip, scene: { type: "battle", script: 1 } }, "solo"), "quick"),
        ).toBeFalse();
        let other = Hero.read(hero.seal()),
          saved = restore(trip);
        for (let i = 0; i < 260; i++) {
          const angle = i < 128 ? (96 + i) % 128 : undefined,
            buttons = angle === undefined ? 0 : stickButtons(angle);
          c.frame({ buttons, angle });
          c.frame({ buttons, angle });
          const input = { yaw: angle === undefined ? null : stickYaw(angle) };
          other = Hero.read(other.seal());
          saved = restore(saved);
          expect(stepEffects(other, data, saved)).toEqual(stepEffects(hero, data, trip));
          const events = walk(hero, trip, room, geom, contacts, input);
          expect(walk(other, saved, room, geom, contacts, input)).toEqual(events);
          expect(saved).toEqual(trip);
          expect(other.seal()).toEqual(hero.seal());
          for (const [j, obj] of hero.order.entries()) {
            const at = w(state + 8 + 4 * obj),
              pose = j ? trip.companions[j - 1]?.pose : trip.leader;
            if (!pose) throw Error("Missing party member");
            const poison = trip.steps.hazards[0]?.counters[obj];
            expect(
              [poison?.elapsed, poison?.run, hero.party(j).stat("hp")],
              `${name} tick ${i} poison member ${j}`,
            ).toEqual([c.memory[effects + 11 + obj], c.memory[effects + 28 + obj], h(w(at + 0x130) + 4)]);
            if (!j && room.path.nodes.length)
              expect(trip.node, `${name} tick ${i} location`).toBe(h(at + 0xb8));
            expect(
              [
                pose.x,
                pose.y,
                pose.z,
                pose.yaw,
                pose.target,
                pose.speed,
                Number(pose.moving),
                pose.fall ?? 0,
              ],
              `${name} tick ${i} member ${j}`,
            ).toEqual([
              w(at + 68),
              w(at + 72),
              w(at + 76),
              w(at + 84),
              h(at + 174),
              h(at + 178),
              c.view.getUint8(at + 190),
              h(at + 172),
            ]);
          }
          if (trip.pending) break;
        }
        if (name === "t0") {
          expect(trip.pending?.kind).toBe("travel");
          expect(canSave(hero, boundary(trip, "solo"), "quick")).toBeFalse();
          const checkpoint = JSON.stringify(trip);
          expect(walk(hero, trip, room, geom, contacts, { yaw: 0 })).toEqual([]);
          expect(JSON.stringify(trip)).toBe(checkpoint);
          const entry = (
            c.game as typeof c.game & { GetZoneEntry_0200fd0c(state: number): number }
          ).GetZoneEntry_0200fd0c(state);
          if (trip.pending?.kind !== "travel") throw Error("Missing exit");
          const a = trip.pending.arrival;
          expect([a.map, a.point.x, a.point.y, a.point.z, a.yaw]).toEqual([
            c.view.getUint16(entry, true),
            w(entry + 16),
            w(entry + 20),
            w(entry + 24),
            h(entry + 28),
          ]);
        } else expect(trip.pending).toBeNull();
      }
  },
  30000,
);

test.skipIf(!directory || !process.env.DQIX_ROM)(
  "a held search replays once and cannot pay twice after a restore",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program(),
      data = readPlaces(p.rom, p.modules);
    const save = readFileSync(join(directory, "p1.sav")),
      hero = importCard(save).hero;
    hero.flags.bytes.fill(0);
    hero.importantBag.ids[0] = 0x561c;
    hero.importantBag.counts[0] = 1;
    const seen = new Set<string>();
    for (const [map, id] of data.list.authored) {
      if (!data.treasure.maps.get(map)?.some((c) => !seen.has(c.kind))) continue;
      const room = area(data, id);
      if (!room.meshes.length) continue;
      const trip = arrive(hero, data, room, {
        random: { seed: 0 },
        field: { hi: 0, lo: 1 },
        clock: { index: 0, seconds: 60 },
        tick: 0,
        repel: null,
        cooldown: 0,
      });
      const geom = ground(hero, data, room, trip);
      for (const c of trip.loot) {
        if (seen.has(c.kind)) continue;
        const cupboard = room.layout.features.find(
          (f) => f.data.type === "cupboard" && f.data.id === c.orientation,
        );
        if (c.kind === "cupboard" && !cupboard) continue;
        const point =
          c.kind === "cupboard" && cupboard ? cupboard.center : { ...c.point, z: c.point.z - 4200 };
        const copy = restore(trip);
        Object.assign(copy.leader, point, { yaw: 0 });
        walk(hero, copy, room, geom, blockers(hero, copy), { yaw: null, examine: true });
        const action = copy.pending;
        if (
          c.kind === "cupboard"
            ? action?.kind !== "cupboard" || action.id !== c.orientation
            : action?.kind !== "container" || action.index !== trip.loot.indexOf(c)
        )
          continue;
        const restored = restore(copy),
          other = Hero.read(hero.seal());
        const events = searchPlace(hero, data, copy);
        expect(events[0]?.kind, map).toBe("opened");
        expect(searchPlace(other, data, restored)).toEqual(events);
        expect(restored).toEqual(copy);
        expect(other.seal()).toEqual(hero.seal());
        expect(() => searchPlace(hero, data, copy)).toThrow();
        copy.pending = action;
        const before = hero.seal();
        expect(searchPlace(hero, data, copy)[0]?.kind).toBe("searched");
        expect(hero.seal()).toEqual(before);
        seen.add(c.kind);
      }
      if (seen.size === 5) break;
    }
    expect(seen.size).toBe(5);
  },
  120000,
);

test.skipIf(!directory || !process.env.DQIX_ROM)(
  "a saved climb retains control until the landing or a single map request",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program(),
      data = readPlaces(p.rom, p.modules);
    const hero = importCard(readFileSync(join(directory, "p1.sav"))).hero;
    const seen = new Set<string>();
    for (const [map, id] of data.list.authored) {
      const layout = zone(data.rom, data.list, map);
      if (!layout.features.some((f) => f.kind === 9)) continue;
      const room = area(data, id);
      for (const f of room.layout.features) {
        if (f.data.type !== "ladder") continue;
        const top = !!(f.data.flags & 1);
        const yaw = reduce(f.facing + (top ? 12868 : 0));
        const trip = arrive(
          hero,
          data,
          room,
          {
            random: { seed: 0 },
            cooldown: 0,
            repel: null,
            field: { hi: 0, lo: 0 },
            clock: { index: 0, seconds: 60 },
            tick: 0,
          },
          { point: f.center, yaw, entry: 0 },
        );
        const geom = ground(hero, data, room, trip);
        trip.ladder.pushes = 2;
        trip.leader.moving = true;
        walk(hero, trip, room, geom, [], { yaw });
        const active = trip.ladder.active;
        if (!active) throw Error(`No ladder at ${map} end ${f.data.group}`);
        const exit = room.layout.features[top ? active.route.low : active.route.high]?.data;
        if (exit?.type !== "ladder") throw Error("Missing ladder exit");
        let copy = restore(trip),
          other = Hero.read(hero.seal());
        let previous = { ...trip.leader };
        for (let i = 0; trip.ladder.active; i++) {
          previous = { ...trip.leader };
          if (i > 4000) throw Error("Climb did not terminate");
          seen.add(trip.ladder.active.step.phase);
          expect(boundary(trip, "solo").controlled).toBeFalse();
          const input = {
            yaw: null,
            climb: i % 19 === 0 ? "hold" : top ? "down" : "up",
            examine: true,
          } as const;
          const events = walk(hero, trip, room, geom, [], input);
          if (deep || i % 11 === 0) {
            copy = restore(copy);
            other = Hero.read(other.seal());
          }
          expect(walk(other, copy, room, geom, [], input)).toEqual(events);
          expect(copy.leader).toEqual(trip.leader);
        }
        expect(copy).toEqual(trip);
        expect(other.seal()).toEqual(hero.seal());
        if (exit.destination) {
          if (trip.pending?.kind !== "travel") throw Error("Missing ladder travel");
          const { ladder, ...destination } = trip.pending.arrival;
          expect(destination).toEqual(exit.destination);
          expect(ladder).toEqual({
            group: exit.flags & 4 ? exit.option : 9999,
            ratio: exit.flags & 4 ? exit.facing : 0,
          });
          const dest = area(data, destination.map);
          const next = arrive(hero, data, dest, trip, trip.pending.arrival);
          const resumed = restore(copy);
          if (resumed.pending?.kind !== "travel") throw Error("Lost ladder travel");
          expect(arrive(Hero.read(other.seal()), data, dest, resumed, resumed.pending.arrival)).toEqual(next);
          const continuation = dest.layout.features.some(
            (f) => f.data.type === "ladder" && f.data.group === ladder?.group,
          );
          expect(next.ladder.active?.step.phase ?? null).toBe(continuation ? "climb" : null);
          const held = JSON.stringify(trip);
          expect(walk(hero, trip, room, geom, [], { yaw })).toEqual([]);
          expect(JSON.stringify(trip)).toBe(held);
        } else {
          const target = top ? active.route.down : active.route.up;
          expect(trip.pending).toBeNull();
          // The authored walk-off target is the end of the animation.
          // Collision runs on that same update, including on slopes.
          const { x, y, z } = land(
            previous,
            { ...trip.leader, x: target.x, y: target.y, z: target.z },
            geom,
            [],
            true,
          );
          expect([trip.leader.x, trip.leader.y, trip.leader.z]).toEqual([x, y, z]);
          expect(boundary(trip, "solo").controlled).toBeFalse();
        }
      }
    }
    expect([...seen].sort()).toEqual(["climb", "mount", "over", "travel", "walk"]);
  },
  60000,
);

const base = process.env.DQIX_BASE_SAVE;
test.skipIf(!base || !process.env.DQIX_ROM)(
  "fixed-height townspeople retain placed and quick-saved heights independently",
  () => {
    if (!base) throw Error("Missing field save");
    const p = program(),
      data = readPlaces(p.rom, p.modules),
      card = readFileSync(base);
    const hero = importCard(card).hero,
      room = area(data, 1204);
    hero.quick = true;
    hero.map = room.id;
    hero.setPosition({ ...room.layout.start.point, facing: room.layout.start.yaw });
    const ref = reference(ready(p, card), p.rom);
    ref.load(room.layout.map, room.id, phases[period(hero, data.cycle)]);
    const initial = () => ({
      random: { seed: 3 },
      field: { hi: 11, lo: 13 },
      tick: 0,
      clock: { index: 0, seconds: 60 },
      cooldown: 0,
      repel: null,
    });
    const trip = arrive(hero, data, room, initial());
    // One room contains both fixed-height flags and ordinary floor-bound actors.
    for (const flag of [0x800, 0x1000, 0]) {
      const local = trip.people.find(
        ({ actor, placement }) =>
          (actor.flags & 0x1800) === flag && ref.height(placement.point) !== placement.point.y,
      );
      if (!local) throw Error("Missing raised actor");
      const placed = local.placement.point;
      hero.setNearestNpc(local.npc, { ...placed, y: placed.y + 256 });
      const cold = Hero.read(hero.seal()),
        saved = cold.nearestNpcPosition;
      if (!saved) throw Error("Missing saved actor");
      const floor = ref.height(saved);
      expect(floor).not.toBe(saved.y);
      const resumed = resumeField(cold, data, room, initial());
      const y = flag ? saved.y : floor;
      expect(resumed.people.find((p) => p.npc === local.npc)?.actor.point).toEqual({ ...saved, y });
      expect(cold.nearestNpcPosition?.y).toBe((y >> 4) << 4);
      expect(local.actor.point.y).toBe(flag ? placed.y : ref.height(placed));
    }
  },
);

test.skipIf(!directory || !process.env.DQIX_ROM)(
  "a cold quick save snaps the party across a ledge once, before the first stride",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program(),
      data = readPlaces(p.rom, p.modules);
    const original = ready(p, readFileSync(join(directory, "p1.sav")));
    const card = p.writeQuickSave(original.memory);
    if (!card) throw Error("No checkpoint");
    const hero = importCard(card).hero;
    const pos = hero.position;
    if (!pos) throw Error("No field position");
    const room = area(data, hero.map);
    for (const offset of [2460, 5000, -4500]) {
      const raised = { ...pos, y: pos.y + offset };
      hero.setPosition(raised);
      card.set(hero.seal(), slotSize);
      const c = ready(p, card);
      const cold = importCard(card).hero;
      const trip = restore(
        resumeField(cold, data, room, {
          random: { seed: 15 },
          field: { hi: 68, lo: 73 },
          clock: { index: 1, seconds: 5 },
          tick: 7,
          cooldown: 0,
          repel: null,
        }),
      );
      for (const [i, id] of cold.order.entries()) {
        const object = c.view.getUint32(state + 8 + 4 * id, true);
        const y = c.view.getInt32(object + 72, true);
        expect(y).not.toBe(raised.y);
        expect(i ? trip.companions[i - 1]?.pose.y : trip.leader.y).toBe(y);
      }
      expect(Hero.read(cold.seal()).position?.y).toBe(trip.leader.y);
      // Ordinary motion still respects the smaller step limit.
      if (offset > 0) {
        trip.leader.y = raised.y;
        walk(cold, trip, room, ground(cold, data, room, trip), [], { yaw: null });
        expect(trip.leader.y).toBe(raised.y);
      }
    }
  },
);

test.skipIf(!directory || !process.env.DQIX_ROM)(
  "regular saves grant missing quest downloads before placing residents and grounding the party",
  () => {
    if (!directory) throw Error("Missing field saves");
    const p = program(),
      data = readPlaces(p.rom, p.modules);
    let additional = 0;
    for (const name of ["t0", "2"]) {
      const card = readFileSync(join(directory, `${name}.sav`));
      const c = ready(p, card);
      const h = importCard(card).hero;
      const room = area(data, h.map);
      const initial = () => ({
        random: { seed: 15 },
        field: { hi: 68, lo: 73 },
        clock: { index: 1, seconds: 5 },
        tick: 7,
        cooldown: 0,
        repel: null,
      });
      const before = arrive(h, data, room, initial());
      const trip = restore(resumeField(h, data, room, initial()));
      additional += trip.people.length - before.people.length;
      const original = p.writeQuickSave(c.memory);
      if (!original) throw Error("No checkpoint");
      const loaded = importCard(original).hero;
      expect(Hero.read(h.seal()).position).toBeNull();
      expect(loaded.position?.y).toBe(trip.leader.y);
      expect(h.flags.has(0x797)).toBe(loaded.flags.has(0x797));
      // Offer refresh is a separate story action. Cold placement only
      // grants the download bits, leaving existing progress intact.
      const saved = importCard(card).hero;
      for (let i = 0; i < 204; i++)
        expect(h.quest(i)).toEqual({ ...saved.quest(i), unlocked: loaded.quest(i).unlocked });
      const w = (p: number) => c.view.getUint32(p, true);
      const people = [];
      for (let i = 0; i < 32; i++) {
        const actor = w(0x21075f4 + 12 + i * 4);
        if (actor && w(actor + 12)) people.push(c.view.getUint8(w(actor + 12)));
      }
      expect(trip.people.map((p) => p.npc)).toEqual(people);
    }
    expect(additional).toBeGreaterThan(0);
  },
);
