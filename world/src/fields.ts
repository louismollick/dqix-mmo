import { Q } from "@dqix/rom/contact";
import type { FieldAction } from "@dqix/wire/room";
import type { Effect } from "@dqix/wire/stream";
import type { Rules } from "./battle/tables.ts";
import { addPlayTime, period } from "./clock.ts";
import { calendar, counters, type ScriptTables, scheduled } from "./counters.ts";
import type { Journey } from "./expedition.ts";
import { battleZone } from "./field/encounters.ts";
import { bias, engage, touching } from "./field/monsters.ts";
import { fieldStep } from "./field/roam.ts";
import { changeArea, sceneStep } from "./field/scene.ts";

import { touchVisitors, visitTarget } from "./field/stride.ts";
import {
  advanceTime,
  area,
  arrive,
  boundary,
  ground,
  type Places,
  resumeField,
  type Trip,
} from "./field/trip.ts";
import { combat } from "./fights.ts";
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
  return !s.menu && !s.pendingMap && s.trip && !s.trip.pending && s.trip.scene.type === "field";
}

export function active(s: Seat) {
  return running(s) || scheduled(s);
}

export function ready(s: Seat) {
  return (
    !s.menu &&
    !s.examine &&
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

// Test the same old positions as fieldStep. The host owns the monster
// and its group, but the initiating player's surface and facing matter.
function contact(data: Places, trip: Trip, seats: Seat[]) {
  if (trip.cooldown || !seats.every(ready)) return;
  for (const s of seats) {
    const p = s.trip?.leader;
    if (!p) continue;
    for (const m of trip.monsters) {
      if (!m.state || m.alpha !== 31 || !touching(m, required(data.species.get(m.monster)), p)) continue;
      engage(m);
      trip.pending = {
        kind: "contact",
        slot: m.slot,
        bias: bias(m, p),
        zone: battleZone(p.surface?.[0] ?? 0),
      };
      return s.hero;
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
            this.advance({ seats: [copy] }, tick);
            copy.music = music(data, copy, false, false, tick, true);
            if (copy.contactBy || running(copy)) {
              if (action.stage === "before") {
                if (!copy.contactBy) return false;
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
      return resumeField(h, data, room, state);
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
      h.dayTimer = time;
      return guest;
    },
    advance({ seats }, tick, emit) {
      const host = required(seats[0]);
      const trip = required(host.trip ?? undefined);
      if (host.contactBy) return;
      const multi = seats.length > 1;
      const players = seats.map((s) => ({ s, h: Hero.read(s.slot), t: required(s.trip ?? undefined) }));
      const { h } = required(players[0]);
      const ms = trip.tick % 3 === 2 ? 34 : 33;
      const frame = { ticks: 2, ms, trueMs: ms, stamp: trip.tick * 17500 };
      advanceTime(h, data, trip, frame.ticks, ms, true, seats.length - 1);
      if (trip.grotto) {
        for (const { s, h } of players) play(s, h, multi);
        caves.advance(players, trip.grotto);
        for (const { s, h } of players) {
          s.x = required(s.trip ?? undefined).leader.x;
          s.slot = h.seal();
        }
        return;
      }
      const group = { size: h.order.length + players.length - 1, visiting: multi };
      const travelling = (t: Trip) => t.pending?.kind === "travel" || t.scene.type === "travel";
      // A guest waiting at an exit cannot advance it until the host is free.
      // Keep that transfer queued while the guest watches the chapter and fights.
      const canWatch = ({ s, t }: (typeof players)[number]) =>
        ready(s) || (!!s.home && !s.menu && travelling(t));
      // A host chapter waits for personal conversations and menus to close.
      // Guests watch the same cutscene. Only the host advances its script.
      const shared = multi && trip.scene.type === "event" && players.slice(1).every(canWatch);
      const initiator = multi ? contact(data, trip, seats) : undefined;
      if (initiator) host.contactBy = initiator;
      const peers = players.map(({ t }) => visitTarget(t.leader));
      for (const [i, { s, h, t }] of players.entries()) {
        play(s, h, multi);
        const examine = s.examine;
        delete s.examine;
        if (host.contactBy || !active(s) || t.scene.type === "battle") continue;
        if (i && shared) {
          s.walk = null;
          continue;
        }
        if (!i && multi && t.scene.type === "event" && !shared) continue;
        const a = layout(s.map);
        const homeTime = h.dayTimer;
        if (i) h.dayTimer = t.place.time = trip.place.time;
        if (
          desks.progress(s, h, t, a, tick, group, (effect) => {
            if (shared && !i) for (const seat of seats) emit?.(seat, effect);
            else emit?.(s, effect);
          })
        ) {
          if (i) h.dayTimer = homeTime;
          continue;
        }
        const story = desks.script(a, s, group);
        const yaw = s.walk?.direction ?? null;
        const climb = yaw === null ? "hold" : yaw < 6434 || yaw > 19302 ? "down" : "up";
        fieldStep(h, data, a, t, geometry(h, t), { yaw, climb, ...(examine && { examine }) }, frame, owned, {
          story,
          now: calendar(tick),
          ...(multi && { visitors: peers.slice(1) }),
        });
        if (t.pending?.kind === "summon" && !t.pending.delay) {
          if (i) {
            host.challenge = { monster: t.pending.monster };
            t.pending = null;
          }
          host.contactBy = s.hero;
        }
        if (t.pending?.kind === "contact" || t.pending?.kind === "seaContact") {
          // The guest rolls their own sea encounter. The shared field owns
          // the pending group until battle settlement, just like land contact.
          if (i) {
            trip.pending = t.pending;
            t.pending = null;
          }
          host.contactBy = s.hero;
        }
        const task = t.pending?.kind;
        if (
          task === "talk" ||
          task === "door" ||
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
        if (i) {
          h.dayTimer = homeTime;
          t.cooldown = trip.cooldown;
        }
        if (multi)
          s.touching = touchVisitors(
            t.leader,
            peers.map((p, j) => (i === j ? null : p)),
            s.touching ?? 0,
          );
      }

      const challenge = players.find((p) => p.t.scene.type === "battle");
      if (challenge && players.every((p) => canWatch(p) || p.t.scene.type === "battle"))
        host.contactBy = challenge.s.hero;
      // Resolve simultaneous exits in seat order once the whole party is ready.
      const travel = players.find((p) => travelling(p.t))?.t;
      if (!host.contactBy && travel && players.every(({ s, t }) => ready(s) || travelling(t))) {
        const landing = travel.pending?.kind === "travel" ? travel.pending.arrival : undefined;
        const scene = travel.scene.type === "travel" ? travel.scene : undefined;
        const next = layout(required(scene?.map ?? landing?.map));
        for (const { s, h, t } of players) {
          const homeTime = h.dayTimer;
          if (s.home) {
            h.dayTimer = trip.place.time;
            const start = landing
              ? { ...landing, point: landing.companions[s.home.party - 1] ?? landing.point }
              : { point: trip.leader, yaw: trip.leader.yaw, entry: trip.place.entry };
            h.map = next.id;
            s.trip = arrive(h, data, next, t, start);
            h.dayTimer = homeTime;
          } else {
            if (!h.quick) {
              h.quick = true;
              h.map = t.place.id;
            }
            if (scene) t.scene = scene;
            t.pending = landing ? { kind: "travel", arrival: landing } : null;
            changeArea(h, data, next, t, desks.script(next, s, group, t), calendar(tick));
          }
          s.map = next.id;
          s.walk = null;
          delete s.touching;
        }
      }
      for (const { s, h } of players) {
        s.x = required(s.trip ?? undefined).leader.x;
        s.slot = h.seal();
        if (host.contactBy) s.walk = null;
      }
    },
  };
}
