import { Q } from "@dqix/rom/contact";
import type { FieldAction } from "@dqix/wire/room";
import type { Effect } from "@dqix/wire/stream";
import type { Rules } from "./battle/tables.ts";
import { addPlayTime, period } from "./clock.ts";
import { calendar, counters, type ScriptTables, scheduled } from "./counters.ts";
import type { Journey } from "./expedition.ts";
import { crossings } from "./field/areas.ts";
import { battleZone } from "./field/encounters.ts";
import { gestureZoom, performing } from "./field/gesture.ts";
import { lootFlag } from "./field/loot.ts";
import { bias, engage, touching } from "./field/monsters.ts";
import { fieldStep } from "./field/roam.ts";
import { changeArea, sceneStep, walkTrigger } from "./field/scene.ts";

import { touchVisitors, visitTarget } from "./field/stride.ts";
import {
  advanceTime,
  area,
  arrive,
  boundary,
  gestureReady,
  ground,
  idlePeople,
  type Places,
  resumeField,
  type Trip,
} from "./field/trip.ts";
import { combat, fightFor, watching as inAudience } from "./fights.ts";
import { Hero } from "./hero.ts";
import { music } from "./music.ts";
import { required } from "./records.ts";
import type { Room, Seat } from "./room.ts";
import { eventQuestion } from "./story.ts";

export type Seeds = { seed: number; hi: number; lo: number };
export type Field = {
  combat: ReturnType<typeof combat> | null;
  desks?: ReturnType<typeof counters>;
  open(hero: Hero, seeds: Seeds): Journey | null;
  act?(room: Room, seat: Seat, action: FieldAction, tick: number): boolean;
  visit(hero: Hero, host: Trip, home: Trip, party: number): Trip;
  advance(room: Room, tick: number, emit?: (seat: Seat, effect: Effect) => void): void;
};

// Only the confirmed event chains are skippable. A queued event can
// already name the next map while the party is still on the old one.
export function openingStage(s: Seat) {
  const scene = s.trip?.scene;
  if (s.home || scene?.type !== "event") return;
  const { chapter, step, subStep } = Hero.read(s.slot).story;
  if (chapter !== 1 || (s.showing?.page && eventQuestion(s.showing.page))) return;
  if (step === 1 && subStep === 2 && scene.id === 0x5406 && s.map === 4104) return "offering";
  if (step === 2 && subStep === 1 && (scene.id === 0x5457 || scene.id === 0x5458)) return "descent";
  if (step !== 1 || subStep !== 1) return;
  if ((scene.id === 0x53fc || scene.id === 0x5403) && s.map === 1112) return "before";
  if ([0x5410, 0x5411, 0x5412, 0x545c].includes(scene.id)) return "after";
}

export function position(s: Seat) {
  const p = s.trip?.leader;
  return p ? { x: p.x, y: p.y, z: p.z, yaw: p.yaw, moving: p.moving } : { x: s.x };
}

export function running(s: Seat) {
  return (
    s.gesture === undefined &&
    !s.menu &&
    !s.pendingMap &&
    s.trip &&
    !s.trip.pending &&
    s.trip.scene.type === "field"
  );
}

function active(s: Seat, visiting = false) {
  return s.gesture !== undefined || running(s) || scheduled(s) || (visiting && s.menu);
}

export function canGesture(s: Seat) {
  const t = s.trip;
  // Only walking fields read B. Flying, sailing and grottoes use other controls.
  return !!t && !t.grotto && !t.ship && t.place.id !== 10100 && ready(s);
}

export function ready(s: Seat) {
  return (
    !s.menu &&
    !s.examine &&
    s.gesture === undefined &&
    !s.pendingMap &&
    !!s.map &&
    (!s.trip || boundary(s.trip, s.home ? "guest" : "solo").controlled)
  );
}

function play(s: Seat, h: Hero, multi: boolean) {
  s.frames = ((s.frames ?? 0) + 1) % 30;
  if (!s.frames) addPlayTime(h, 1);
  if (multi) {
    s.visiting = ((s.visiting ?? 0) + 1) % 30;
    if (!s.visiting) addPlayTime(h, 1, true);
  }
}

// Reserve contacts at the old positions before any seat moves. The first
// free seat on a map owns its spawn slots until it leaves or starts combat.
function contacts(room: Room, data: Places, players: Seat[]) {
  for (const s of players) {
    const t = s.trip;
    if (
      !t ||
      (!ready(s) && s.gesture === undefined && t.pending?.kind !== "gesture") ||
      t.cooldown ||
      t.leader.fall ||
      t.ladder.active
    )
      continue;
    const roster = players.find((p) => p.map === s.map)?.trip?.monsters ?? [];
    for (const m of roster) {
      if (!m.state || m.alpha !== 31 || !touching(m, required(data.species.get(m.monster)), t.leader))
        continue;
      if (
        room.fights.some(
          (f) =>
            f.map === s.map && f.monster?.slot === m.slot && f.monster.generation === (m.generation ?? 0),
        )
      )
        continue;
      if (
        players.some(
          (p) => p.map === s.map && p.trip?.pending?.kind === "contact" && p.trip.pending.slot === m.slot,
        )
      )
        continue;
      engage(m);
      delete s.gesture;
      if (t.pending?.kind === "gesture") gestureZoom(t, false);
      t.gesture = 0;
      if (t.monsters !== roster) t.monsters = structuredClone(roster);
      t.pending = {
        kind: "contact",
        slot: m.slot,
        bias: bias(m, t.leader),
        zone: battleZone(t.leader.surface?.[0] ?? 0),
      };
      s.contact = true;
      break;
    }
  }
}

// A place shares only immutable layout and terrain. Patrols, containers, doors,
// story and the encounter generator are part of the saved trip.
export function fields(data: Places, rules: Rules, tables: ScriptTables): Field {
  const maps = new Map<number, ReturnType<typeof area>>();
  const meshes = new Map<string, ReturnType<typeof ground>>();
  function layout(id: number) {
    let a = maps.get(id);
    if (!a) {
      a = area(data, id);
      maps.set(id, a);
    }
    return a;
  }
  function geometry(h: Hero, trip: Trip) {
    const key = JSON.stringify([trip.place.id, period(h, data.cycle), trip.doors.opened, trip.visibility]);
    let g = meshes.get(key);
    if (!g) {
      g = ground(h, data, layout(trip.place.id), trip);
      if (meshes.size >= 64) meshes.delete(required(meshes.keys().next().value));
      meshes.set(key, g);
    }
    return g;
  }
  const owned = new Set<number>();
  const desks = counters(data, rules, tables);
  const battles = combat(data, rules, desks);
  const { caves } = battles;
  return {
    combat: battles,
    desks,
    act(room, seat, action, tick) {
      try {
        const pending = seat.trip?.pending;
        if (pending?.kind === "gesture") {
          const clip = pending.performance?.clips[0];
          if (action.kind !== "examine" || !clip?.loop) return false;
          clip.loop = false;
          clip.ticks = 0;
          return true;
        }
        if (action.kind === "gesture") {
          const t = seat.trip;
          if (action.slot === null) {
            if (!canGesture(seat)) return false;
            seat.walk = null;
          } else if (
            seat.gesture !== null ||
            !t ||
            !gestureReady(t) ||
            !Number.isInteger(action.slot) ||
            action.slot < 0 ||
            action.slot > 3
          )
            return false;
          seat.gesture = action.slot;
          return true;
        }
        if (seat.gesture !== undefined) return false;
        if (action.kind === "skip") {
          if (room.seats.length !== 1 || openingStage(seat) !== action.stage) return false;
          const copy = structuredClone(seat);
          for (let i = 0; i < 12000; i++) {
            const t = required(copy.trip ?? undefined);
            if (t.scene.type === "event") {
              if (openingStage(copy) !== action.stage) return false;
              const showing = copy.showing;
              if (showing?.page && eventQuestion(showing.page)) return false;
              if (
                showing &&
                showing.page?.prompt !== "time" &&
                showing.state.message !== null &&
                !showing.state.closing
              )
                showing.dismiss = true;
            } else if (t.scene.type !== "battle" && t.scene.type !== "travel") return false;
            this.advance({ seats: [copy], fights: [] }, tick);
            copy.music = music(data, copy, false, false, tick, true);
            if (copy.contact || running(copy)) {
              if (action.stage === "before") {
                if (!copy.contact) return false;
              } else {
                const landing = { after: 4105, offering: 4104, descent: 1100 };
                if (!running(copy) || copy.map !== landing[action.stage]) return false;
              }
              delete seat.showing;
              Object.assign(seat, copy);
              return true;
            }
          }
          return false;
        }
        if (
          room.seats[0]?.trip?.grotto ||
          action.kind === "enterMap" ||
          action.kind === "followMap" ||
          action.kind === "replaceMap"
        )
          return caves.act(room, seat, action);
        return desks.respond(seat, layout(seat.map), action, tick, {
          size: Hero.read(required(room.seats[0]).slot).order.length + room.seats.length - 1,
          visiting: room.seats.length > 1,
        });
      } catch {
        return false;
      }
    },
    open(h, { seed, hi, lo }) {
      const state = {
        tick: 0,
        random: { seed },
        field: { hi, lo },
        clock: { index: 0, seconds: 60 },
        repel: null,
        cooldown: 0,
      };
      const active = caves.open(h, state);
      if (active) return active;
      const room = layout(h.map);
      const story = desks.script(room, { trip: null, home: null }, { visiting: false, size: h.order.length });
      const now = calendar(state.tick);
      // 0219e384 runs 30 on the departing zone (none on a fresh card).
      // The destination installs its triggers before selecting residents.
      const trip = resumeField(h, data, room, state, (t) => {
        sceneStep(h, data, room, t, story, { type: "loadZone" }, now);
      });
      if (trip.scene.type !== "field") return trip;
      sceneStep(h, data, room, trip, story, { type: "fieldTrigger", kind: 3 }, now);
      // Initial area polling (02198e30) starts at zero. Leaving it
      // dispatches 5 only when the landing is outside that area.
      trip.currentArea = 0;
      if (trip.scene.type !== "field") return trip;
      for (const event of crossings(trip, room.layout)) {
        walkTrigger(h, data, room, trip, story, now, event);
        if (trip.scene.type !== "field") break;
      }
      return trip;
    },
    visit(h, host, home, party) {
      const { x, y, z, yaw } = host.leader;
      const point = { x: x + (party === 1 ? Q : party === 2 ? -Q : 0), y, z: z + (party === 3 ? Q : 0) };
      const time = h.dayTimer;
      h.dayTimer = host.place.time;
      const guest = arrive(
        h,
        data,
        layout(host.place.id),
        {
          tick: host.tick,
          random: { ...home.random },
          field: { ...home.field },
          clock: { ...home.clock },
          repel: null,
          cooldown: host.cooldown,
        },
        { point, yaw, entry: host.place.entry },
      );
      // A late join sees the current room's broken objects. Their
      // physical state expires when the last player leaves the map.
      guest.broken = [...host.broken];
      h.dayTimer = time;
      return guest;
    },
    advance(room, tick, emit) {
      const { seats } = room;
      const host = required(seats[0]);
      const trip = required(host.trip ?? undefined);
      const free = seats.filter((s) => !fightFor(room, s.hero));
      if (!free.length) return;
      const multi = seats.length > 1;
      const players = free.map((s) => ({ s, h: Hero.read(s.slot), t: required(s.trip ?? undefined) }));
      const h = players[0]?.s === host ? players[0].h : Hero.read(host.slot);

      if (trip.grotto) {
        advanceTime(
          required(players[0]).h,
          data,
          trip,
          2,
          trip.tick % 3 === 2 ? 34 : 33,
          true,
          seats.length - 1,
        );
        for (const { s, h } of players) play(s, h, multi);
        caves.advance(players, trip.grotto);
        for (const { s, h } of players) {
          s.x = required(s.trip ?? undefined).leader.x;
          s.slot = h.seal();
        }
        return;
      }
      const group = { size: h.order.length + seats.length - 1, visiting: multi };
      const travelling = (t: Trip) => t.pending?.kind === "travel" || t.scene.type === "travel";
      if (multi && free.includes(host) && trip.scene.type === "event")
        host.audience ??= free.filter((s) => s.home && s.map === host.map && ready(s)).map((s) => s.hero);
      if (trip.scene.type === "field" && !trip.pending && !fightFor(room, host.hero)) delete host.audience;
      const watching = (s: Seat) => inAudience(room, s.hero);
      if (multi)
        contacts(
          room,
          data,
          free.filter((s) => !watching(s)),
        );
      const peers = players.map(({ t }) => ({ ...visitTarget(t.leader), yaw: t.leader.yaw, node: t.node }));
      for (const [i, { s, h, t }] of players.entries()) {
        const ms = (s.frames ?? 0) % 3 === 2 ? 34 : 33;
        const frame = { ticks: 2, ms, trueMs: ms, stamp: t.tick * 17500 };
        play(s, h, multi);
        const homeTime = h.dayTimer;
        if (s.home) h.dayTimer = t.place.time;
        advanceTime(h, data, t, frame.ticks, ms, true, s.home ? null : seats.length - 1);
        if (s.home) h.dayTimer = homeTime;
        if (s.contact || t.scene.type === "battle") continue;
        if (watching(s)) {
          s.walk = null;
          continue;
        }
        // A manual prompt holds the task, not the clock or its residents.
        if (!active(s, multi)) {
          if (s.showing?.stage && t.scene.type === "event") s.showing = desks.hold(t.scene.id, s.showing);
          if (!s.showing?.state.reloadPeople) idlePeople(t, ms, frame.ticks, owned);
          continue;
        }
        const examine = s.examine;
        delete s.examine;
        const a = layout(s.map);
        if (s.home) h.dayTimer = t.place.time;
        if (
          desks.progress(s, h, t, a, tick, group, (effect) => {
            emit?.(s, effect);
            if (s === host && t.scene.type === "event")
              for (const viewer of free) if (watching(viewer)) emit?.(viewer, effect);
          })
        ) {
          if (s.home) h.dayTimer = homeTime;
          continue;
        }
        const story = desks.script(a, s, group);
        const yaw = s.walk?.direction ?? null;
        const climb = yaw === null ? "hold" : yaw < 6434 || yaw > 19302 ? "down" : "up";
        const taskBefore = t.pending;
        // A trick owns the pad, but residents, collisions and encounters
        // still run on the ordinary field clock. Contact can interrupt it.
        if (taskBefore?.kind === "gesture") t.pending = null;
        const effects = fieldStep(
          h,
          data,
          a,
          t,
          geometry(h, t),
          {
            yaw,
            climb,
            ...(examine && { examine }),
            ...(s.gesture !== undefined && {
              gesture: t.gesture ? "hold" : "press",
              trick: s.gesture ?? undefined,
            }),
          },
          frame,
          owned,
          {
            story,
            now: calendar(tick),
            ...(multi && {
              ...(s.menu && { idle: true }),
              visitors: peers.filter((_, j) => i !== j && players[j]?.s.map === s.map),
              spawn: free.find((p) => p.map === s.map) === s,
              generation: tick,
            }),
          },
        );
        if (
          multi &&
          (taskBefore?.kind === "breaking" || taskBefore?.kind === "opening") &&
          effects.some(
            (e) => e.kind === "opened" || (taskBefore.kind === "breaking" && e.kind === "searched"),
          )
        ) {
          const c = required(t.loot[taskBefore.index]);
          if (c.kind === "blue" && s.home && host.map === s.map && !trip.lids.includes(c.id))
            trip.lids.push(c.id);
          if (c.kind === "pot" || c.kind === "barrel" || c.kind === "chest") {
            for (const other of seats) {
              if (other === s || !other.trip) continue;
              if (c.kind !== "chest" && other.map === s.map && !other.trip.broken.includes(c.id))
                other.trip.broken.push(c.id);
              // A battle checks its input card at settlement. Defer the flag
              // until then, even if the other seat breaks the same pot now.
              const actor = players.find((p) => p.s === other);
              if (actor) actor.h.flags.set(lootFlag(c));
              else {
                other.spent ??= [];
                other.spent.push(lootFlag(c));
              }
            }
          }
        }
        if (
          (t.pending?.kind === "summon" && !t.pending.delay) ||
          t.pending?.kind === "contact" ||
          t.pending?.kind === "seaContact"
        )
          s.contact = true;
        // Consume one direction, even for an empty slot. An encounter or
        // area trigger can take control before the pad gets read.
        if (
          s.gesture !== undefined &&
          (s.gesture !== null || t.pending || t.scene.type !== "field" || !t.gesture)
        ) {
          delete s.gesture;
          t.gesture = 0;
        }
        if (taskBefore?.kind === "gesture") {
          if (!t.pending && t.scene.type === "field") t.pending = taskBefore;
          else gestureZoom(t, false);
        }
        const task = t.pending?.kind;
        if (
          (task === "gesture" && !performing(h, data.rom, t)) ||
          task === "talk" ||
          task === "door" ||
          task === "board" ||
          task === "gather" ||
          task === "container" ||
          task === "cupboard" ||
          task === "book"
        ) {
          const result = sceneStep(h, data, a, t, story, { type: "interact" }, calendar(tick));
          // Travel replaces the trip, including its open hinges, in this very update.
          if (task === "door")
            for (const e of result.events)
              if (e.kind === "openDoor") {
                const door = data.doorSound(e.sound);
                if (door > 0) emit?.(s, { door, travel: travelling(t) });
              }
        }
        if (s.home) h.dayTimer = homeTime;
        if (multi)
          s.touching = touchVisitors(
            t.leader,
            peers.map((p, j) => (i === j || players[j]?.s.map !== s.map ? null : p)),
            s.touching ?? 0,
          );
      }

      if (multi && free.includes(host) && trip.scene.type === "event")
        host.audience ??= free.filter((s) => s.home && s.map === host.map && ready(s)).map((s) => s.hero);
      // Take one snapshot after this tick's breaks, before anyone changes
      // maps. Two players can exchange maps without unloading either one.
      let broken: Map<number, number[]> | undefined;
      for (const { s, h, t } of players) {
        if (t.scene.type === "battle") s.contact = true;
        if (!travelling(t) || s.contact || watching(s)) continue;
        if (multi) broken ??= new Map(seats.map((p) => [p.map, p.trip?.broken ?? []]));
        const landing = t.pending?.kind === "travel" ? t.pending.arrival : undefined;
        const scene = t.scene.type === "travel" ? t.scene : undefined;
        const next = layout(required(scene?.map ?? landing?.map));
        const homeTime = h.dayTimer;
        if (s.home) h.dayTimer = t.place.time;
        if (!h.quick) {
          h.quick = true;
          h.map = t.place.id;
        }
        const followers = s === host ? players.filter((p) => watching(p.s)) : [];
        changeArea(h, data, next, t, desks.script(next, s, group, t), calendar(tick));
        // A broken object doesn't imply this visitor's personal spent flag.
        const objects = broken?.get(next.id);
        if (objects) t.broken = [...objects];
        if (s.home) h.dayTimer = homeTime;
        s.map = next.id;
        s.walk = null;
        delete s.touching;
        for (const p of followers) {
          const time = p.h.dayTimer;
          p.h.dayTimer = t.place.time;
          p.h.map = next.id;
          p.s.trip = arrive(p.h, data, next, p.t, {
            point: t.leader,
            yaw: t.leader.yaw,
            entry: t.place.entry,
          });
          p.s.trip.broken = [...t.broken];
          p.h.dayTimer = time;
          p.s.map = next.id;
          p.s.walk = null;
          delete p.s.touching;
        }
      }
      for (const { s, h } of players) {
        s.x = required(s.trip ?? undefined).leader.x;
        s.slot = h.seal();
        if (s.contact) s.walk = null;
      }
    },
  };
}
