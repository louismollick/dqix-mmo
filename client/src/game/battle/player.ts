import { attackView } from "@dqix/rom/battle-motion";
import { cellPosition } from "@dqix/rom/battle-placement";
import { angle } from "@dqix/rom/contact";
import type { BattleCell, BattleFact, Combatant } from "@dqix/wire/battle-events";
import { get } from "@dqix/wire/model/joints";
import type { Shot } from "./tracking.ts";

type Fact<K extends BattleFact["kind"]> = Extract<BattleFact, { kind: K }>;
type Line = Fact<"message"> & { waiting?: number; continued?: true };
export type Fighter = Combatant & {
  since: number;
  last?: Fact<"hit" | "redirect">;
  heading?: number;
  confusedSince?: number;
  stance?: {
    tick: number;
    damage?: boolean;
    interrupted?: number;
    guard?: boolean;
    strike?: { origin: BattleCell; cell: number; monster: number; entry: number };
  };
};
export function applyHit(actor: Fighter, hit: Fact<"hit" | "redirect">) {
  if (actor.alive !== undefined && hit.alive !== undefined) actor.alive = hit.alive;
  else if (actor.alive === undefined && hit.alive === undefined) {
    actor.hp = hit.hp;
    actor.mp = hit.mp;
    actor.maxHp = hit.maxHp;
    actor.maxMp = hit.maxMp;
  } else throw Error("Inconsistent battle vitals");
  actor.last = hit;
}

export type BattlePlayback = {
  place: number;
  map: string;
  period: number;
  language: number;
  next: number;
  tick: number;
  seed: number;
  viewSeed: number;
  streak: number;
  actors: Fighter[];
  ground: Fact<"begin">["ground"];
  reveal?: { tick: number; start: number };
  orbit?: Fact<"orbit"> & { choice: number; delays: number[] };
  poison?: { tick: number; seed: number; opening?: NonNullable<BattlePlayback["orbit"]> };
  rows?: Fact<"rows"> & { previous: number };
  idle?: {
    initial: boolean;
    uninterrupted?: true;
    formation?: Fact<"lineup">;
    firstMs: number;
    order: number[];
    rates: { tick: number; milliseconds: number }[];
  };
  wings?: number;
  clock?: { tick: number; elapsed: number; milliseconds: number; step: number };
  fade?: { tick: number; prior: number; start: number; from: number; to: number; duration: number };
  lineup?: Fact<"lineup">;
  staging?: Fact<"lineup">;
  orders?: Fact<"orders"> & { previous: Fact<"orders">["choices"] };
  previous?: Pick<BattlePlayback, "action" | "staging" | "motion" | "impact" | "fade">;
  action?: Fact<"act">;
  motion?: Fact<"motion"> & { shot?: Shot; afterStrike?: boolean; cast?: number };
  line?: Line;
  heldLine?: { tick: number; line: Line };
  pendingChain?: number;
  chain?: { level: number; previous: number; tick: number; hide?: number };
  impact?: Fact<"hit" | "redirect">;
  heldHit?: { tick: number; impact: Fact<"hit" | "redirect">; confusedSince?: number };
  popups: (Fact<"popup"> & { offset?: { x: number; y: number } })[];
  release?: { tick: number; resume?: number };
  results?: Fact<"results"> & { facing: number; closed?: number };
  skills?: {
    start: number;
    selectionTicks: number;
    ready?: number;
    opened?: number;
    confirm?: number;
    returned?: number;
    pauses?: number;
    menu?: Fact<"skillMenu">;
    previous?: Fact<"skillMenu">;
    end?: number;
  };
  accolades?: Fact<"accolades"> & { pages: { start: number; skip?: number }[]; end?: number };
  awards: Fact<"award">[];
  end?: Fact<"end">;
};

// A game update reaches the display on the following tick and is held
// for two ticks. Keep the fractional animation frame between speed changes.
function time({ clock }: BattlePlayback, tick: number, animation: boolean) {
  if (!clock) return 0;
  const updates = Math.max(0, Math.ceil((tick - clock.tick) / 2));
  if (animation) return clock.elapsed + updates * Math.trunc((clock.step * 4096) / 17);
  return clock.milliseconds + updates * clock.step;
}

// Wing motion continues independently of weapon poses, even off camera.
export function wingStep(ms: number) {
  return Math.round((409 * Math.trunc((ms * 4096) / 17)) / 4096);
}
export function wingTime({ clock, wings }: BattlePlayback, tick: number) {
  if (wings === undefined || !clock) return wings;
  const updates = Math.max(0, Math.ceil((tick - clock.tick) / 2));
  return wings + updates * wingStep(clock.step);
}

export function animationTime(state: BattlePlayback, tick: number) {
  return time(state, tick, true);
}

// The master fade advances on the second refresh of each update. It affects
// the entire composed screen, independently of the stage lighting.
export function openingFade(state: BattlePlayback, tick: number) {
  if (!state.reveal || tick <= state.reveal.tick) return -16;
  if (state.end?.outcome === "victory") {
    const updates = Math.max(0, Math.floor((tick - state.end.tick) / 2) - 1);
    return Math.max(-16, Math.ceil((-16 * updates * (state.clock?.step ?? 0)) / 250)) || 0;
  }
  const elapsed = Math.max(0, time(state, tick - 1, false) - state.reveal.start);
  return Math.min(0, Math.ceil((16 * elapsed) / 250) - 16);
}

export function brightness(state: BattlePlayback, tick: number) {
  const { fade } = state;
  if (!fade) return 4096;
  if (tick <= fade.tick) return fade.prior;
  const passed = Math.max(0, time(state, tick, false) - fade.start);
  if (passed >= fade.duration) return fade.to;
  const fraction = Math.fround(passed / fade.duration);
  return Math.trunc(Math.fround(fade.from + Math.fround(fraction * (fade.to - fade.from))));
}

// One camera choice per action, independent of the number of frames drawn.
function advance(seed: number) {
  return (Math.imul(seed, 1664525) + 1013904223) >>> 0;
}

/** Plain data, including the presentation clock, can be resumed between two
 * results on the same tick. The enclosing stream identifies the encounter. */
export class BattlePlayer {
  constructor(
    public state?: BattlePlayback,
    private readonly choose: (
      seed: number,
      count: number,
      reason: "shuffle" | "orbit" | "party" | "view" | "side" | "results",
    ) => number = (seed, count) => Math.floor((seed / 2 ** 32) * count),
    private readonly wingStart = 0,
  ) {}

  private stagger(s: BattlePlayback, actors: Combatant[], firstMs: number, tick?: number) {
    // The animation order includes defeated enemies until they leave the group.
    const order = actors
      .filter((a) => a.slot >= 192)
      .sort((a, b) => a.group - b.group)
      .map((a) => a.id);
    for (let i = 0; i < Math.floor(order.length / 2); i++) {
      s.seed = advance(s.seed);
      const j = this.choose(s.seed, order.length, "shuffle");
      [order[i], order[j]] = [get(order, j), get(order, i)];
    }
    s.idle = {
      initial: tick === undefined,
      firstMs,
      order,
      rates: tick === undefined ? [] : [{ tick, milliseconds: firstMs }],
    };
  }

  accept(fact: BattleFact) {
    const { tick, seq } = fact;
    if (fact.kind === "begin") {
      if (seq !== 0) throw Error("Missing start of battle");
      this.state = {
        place: fact.place,
        map: fact.map,
        period: fact.period,
        language: fact.language,
        next: 1,
        tick,
        seed: fact.seed,
        viewSeed: fact.seed,
        streak: 0,
        ground: fact.ground,
        ...(fact.actors.some((a) => "look" in a.rig && a.rig.winged) && { wings: this.wingStart }),
        actors: fact.actors.map((actor) => ({ ...actor, since: tick })),
        popups: [],
        awards: [],
      };
      this.stagger(this.state, fact.actors, fact.spawnMs);
      return;
    }
    const s = this.state;
    if (!s || seq !== s.next || tick < s.tick || s.end) throw Error("Out of order battle fact");
    const find = (id: number) => {
      const actor = s.actors.find((a) => a.id === id);
      if (!actor) throw Error("Unknown battle actor");
      return actor;
    };
    if (s.chain?.hide !== undefined && tick > s.chain.hide + 10) delete s.chain;
    if (s.heldLine && tick > s.heldLine.tick + 1) delete s.heldLine;
    if (s.heldHit && tick > s.heldHit.tick) delete s.heldHit;
    if ((fact.kind === "message" || fact.kind === "clear") && s.line && s.line.tick < tick)
      s.heldLine = { tick, line: s.line };
    switch (fact.kind) {
      case "tempo":
        s.idle?.rates.push(fact);
        if (s.wings !== undefined) s.wings = wingTime(s, tick - 1) ?? 0;
        s.clock = {
          tick,
          // A delayed update can hold the previous picture for an extra tick.
          elapsed: animationTime(s, tick - 1),
          milliseconds: time(s, tick - 1, false),
          step: fact.milliseconds,
        };
        break;
      case "orbit": {
        s.seed = advance(s.seed);
        const choice = this.choose(s.seed, 3, "orbit");
        const order = s.actors
          .filter((a) => a.slot < 4)
          .map((a) => a.slot)
          .sort();
        const roll = (count: number) => {
          s.seed = advance(s.seed);
          return this.choose(s.seed, count, "party");
        };
        // The script builds cumulative delays, then shuffles the actors
        // assigned to them. The first update decrements even a zero delay.
        const waits = [0];
        for (let i = 1; i < order.length; i++) waits.push(get(waits, i - 1) + 3 + roll(8));
        if (order.length > 1) {
          const end = 2 + roll(9);
          for (let i = 1; i < end; i++) {
            const j = i % order.length;
            [order[0], order[j]] = [get(order, j), get(order, 0)];
          }
        }
        const delays = [0, 0, 0, 0];
        for (const [i, slot] of order.entries()) delays[slot] = Math.max(1, get(waits, i));
        s.orbit = { ...fact, choice, delays };
        break;
      }
      case "rows": {
        const previous =
          s.rows?.back ?? s.actors.reduce((mask, a) => (a.backRow ? mask | (1 << a.slot) : mask), 0);
        s.rows = { ...fact, previous };
        break;
      }
      case "lighting":
        // The magic fade begins on the update that starts the cast clip.
        if (s.motion?.shot && fact.level === 0x4cc) s.motion.cast = tick;
        s.fade = {
          // The old fade has already run for this update. Its last sample
          // reaches the screen one tick later, before the new timer advances.
          tick,
          prior: brightness(s, tick),
          start: time(s, tick + 1, false),
          from: brightness(s, tick + 1),
          to: fact.level,
          duration: fact.duration,
        };
        break;
      case "reveal":
        s.reveal = { tick, start: time(s, tick, false) };
        break;
      case "lineup": {
        s.streak = 0;
        // Command poses temporarily replace the fighters' field poses.
        // Their idle clocks pause only during the round-end hold.
        for (const actor of s.actors)
          if (actor.slot < 4) {
            if (!actor.stance) actor.stance = { tick };
            else if (s.release) actor.stance.tick += tick - s.release.tick;
          }
        delete s.release;
        delete s.staging;
        const enemies = fact.enemies.map(find);
        if (fact.turn && s.clock) this.stagger(s, enemies, s.clock.step, tick);
        if (s.idle) {
          if (s.idle.initial && !s.orbit) s.idle.uninterrupted = true;
          s.idle.formation = fact;
        }
        delete s.poison;
        if (s.actors.some((a) => a.slot < 4 && (a.last?.status ?? a.status ?? 0) & 2)) {
          s.poison = { tick: tick + 8, seed: s.seed, ...(s.orbit && { opening: s.orbit }) };
        }
        s.lineup = fact;
        break;
      }
      case "orders":
        s.orders = { ...fact, previous: s.orders?.choices ?? [] };
        break;
      case "act":
        if (s.motion?.shot && s.motion.cells && s.action) {
          // Retain the final heading after switching away from a lunge.
          const source = s.motion.cells.find((c) => c.id === s.action?.actors[0]);
          const target = s.motion.cells.find((c) => c.id === (s.impact?.target ?? s.action?.targets[0]));
          if (source && target) {
            const a = cellPosition(source.destination ?? source.reserved ?? source.cell),
              b = cellPosition(target.cell);
            const fighter = s.actors.find((a) => a.id === source.id);
            const enemy = s.actors.find((a) => a.id === target.id);
            if (fighter && fighter.slot < 4 && enemy && s.clock?.step) {
              // Returning control holds the attacker's pose through the
              // 200 ms transition, even while the next actor starts.
              fighter.stance = {
                tick: s.motion.tick + 2 * (Math.ceil(200 / s.clock.step) + 1),
                strike: { origin: source, cell: target.cell, monster: enemy.monster, entry: s.motion.entry },
              };
            }
            for (const actor of s.actors) {
              if (actor.id === source.id) actor.heading = angle(b.x - a.x, b.z - a.z);
              if (actor.id === target.id) actor.heading = angle(a.x - b.x, a.z - b.z);
            }
          }
        }
        delete s.release;
        delete s.orders;
        if (s.lineup) {
          // The last shot needs its predecessor through the lineup's first tick.
          delete s.previous;
          s.staging = s.lineup;
        } else {
          // The previous shot is still visible on the action boundary. Its
          // actor can also finish a blend while the next camera turns.
          s.previous = {
            ...(s.action && { action: s.action }),
            ...(s.staging && { staging: s.staging }),
            ...(s.motion?.shot && s.fade && { fade: s.fade }),
            ...(s.motion && { motion: s.motion }),
            ...(s.impact && { impact: s.impact }),
          };
          delete s.staging;
        }
        delete s.lineup;
        delete s.orbit;
        for (const id of fact.actors) find(id);
        s.action = fact;
        s.pendingChain = Math.min(3, fact.chain ?? 0);
        delete s.motion;
        delete s.impact;
        s.seed = advance(s.seed);
        break;
      case "motion": {
        if (fact.entry === 3 && s.action)
          for (const id of s.action.actors) find(id).stance = { tick, guard: true };
        const [actor] = s.action?.actors ?? [];
        const [target] = s.action?.targets ?? [];
        const aimed =
          actor !== undefined &&
          target !== undefined &&
          s.action?.targets.length === 1 &&
          ((find(actor).slot < 4 && find(target).slot >= 192) ||
            // The three ranks of the single-target projectile use the
            // tracking shot in both directions.
            (fact.entry >= 9 && fact.entry <= 11 && find(actor).slot >= 192 && find(target).slot < 4));
        if (!fact.simple && (fact.entry === 1 || aimed) && fact.cells?.length) {
          const origin = fact.cells.find((c) => c.id === actor);
          const keep = s.previous?.motion && fact.cells.some((c) => c.destination !== undefined);
          const planned =
            fact.lead && origin && actor !== undefined && target !== undefined
              ? attackView(
                  s.viewSeed,
                  s.streak,
                  !keep || !s.previous?.motion?.lead,
                  actor,
                  target,
                  origin.cell,
                )
              : undefined;
          s.streak = planned?.streak ?? 0;
          const choice = planned?.choice ?? this.choose(s.seed, 100, "view");
          s.seed = advance(s.seed);
          const side = planned ? planned.side : keep ? undefined : this.choose(s.seed, 4, "side");
          s.motion = {
            ...fact,
            shot: { choice, ...(side !== undefined && { side }), shake: advance(s.seed) },
          };
        } else s.motion = s.previous?.motion?.shot ? { ...fact, afterStrike: true } : fact;
        break;
      }
      case "mp": {
        const member = find(fact.member);
        if (member.alive !== undefined) throw Error("Enemy MP is private");
        member.mp = fact.mp;
        break;
      }
      case "hit": {
        const actor = find(fact.target);
        if (s.impact?.kind === "hit" && s.impact.tick < tick && s.impact.target === fact.target) {
          s.heldHit = {
            tick,
            impact: s.impact,
            ...(actor.confusedSince !== undefined && { confusedSince: actor.confusedSince }),
          };
        }
        if ((fact.status & 0x39) === 0x20) actor.confusedSince ??= tick;
        else delete actor.confusedSince;
        applyHit(actor, fact);
        // A successful status attack can play the damage pose without removing HP.
        if (actor.slot < 4 && fact.flags & (2 | (1 << 21)) && !actor.stance?.guard)
          actor.stance = { tick, damage: true };
        // A miss against the same target interrupts its damage clip.
        else if (
          actor.stance?.damage &&
          fact.flags & 16 &&
          s.impact?.target === actor.id &&
          s.impact.tick === actor.stance.tick
        )
          actor.stance = { tick, interrupted: actor.stance.tick };
        s.impact = fact;
        break;
      }
      case "redirect":
        s.impact = fact;
        break;
      case "roundEnd":
        s.release = { tick };
        if (s.chain) s.chain.hide ??= Math.max(tick, s.chain.tick + 60);
        break;
      case "popup": {
        find(fact.target);
        // Only the first damage result of an action advances the chain.
        if (fact.style < 2 && s.pendingChain !== undefined) {
          const level = s.pendingChain;
          delete s.pendingChain;
          if (!level) {
            if (s.chain) s.chain.hide ??= Math.max(tick, s.chain.tick + 60);
          } else if (s.chain?.level !== level || tick - s.chain.tick >= 60) {
            s.chain = { level, previous: s.chain?.level ?? 0, tick };
          }
        }
        // Hits on the same spot stack in two staggered columns. Keep the
        // chosen slot even after the first number finishes fading.
        const same = s.popups.filter(
          (p) =>
            p.target === fact.target &&
            p.index === fact.index &&
            tick - p.tick < popupTicks &&
            (p.style !== 4 || fact.style !== 4),
        );
        let x = 0,
          y = 0,
          row = 0;
        for (
          let i = 0;
          i < 16 && same.some((p) => (p.offset?.x ?? 0) === x && (p.offset?.y ?? 0) === y);
          i++
        ) {
          if (!x) {
            x = 24;
            y = 20 * row - 4;
            row = -row;
          } else {
            x = 0;
            y = 20 * row;
            if (row <= 0) row--;
          }
        }
        s.popups.push(x || y ? { ...fact, offset: { x, y } } : fact);
        break;
      }
      case "message":
        if (s.motion?.entry === 1 && fact.key === 1 && !s.impact && tick > s.motion.tick)
          s.motion.lead = tick - s.motion.tick;
        if (s.release) s.release.resume ??= tick;
        s.line = s.line && s.release ? { ...fact, continued: true } : fact;
        break;
      case "awaitAdvance":
        if (s.line) s.line = { ...s.line, waiting: tick };
        break;
      case "clear":
        delete s.line;
        break;
      case "summon":
        if (s.actors.some((a) => a.id === fact.actor.id || a.slot === fact.actor.slot))
          throw Error("Occupied battle slot");
        s.actors.push({ ...fact.actor, since: tick });
        break;
      case "withdraw":
        if (s.lineup) s.lineup = { ...s.lineup, enemies: s.lineup.enemies.filter((id) => id !== fact.id) };
        if (s.staging)
          s.staging = { ...s.staging, enemies: s.staging.enemies.filter((id) => id !== fact.id) };
        find(fact.id);
        s.actors = s.actors.filter((a) => a.id !== fact.id);
        break;
      case "results": {
        // The panel is allocated again for each level-up. Only the first
        // allocation moves the party and starts the results camera.
        if (s.results) break;
        const living = s.actors.filter((a) => a.slot < 4 && a.hp);
        s.seed = advance(s.seed);
        const facing = living.length ? living[this.choose(s.seed, living.length, "results")]?.id : undefined;
        s.results = { ...fact, facing: facing ?? -1 };
        break;
      }
      case "skillStart":
        s.skills = { start: tick, selectionTicks: fact.selectionTicks ?? 0 };
        break;
      case "skillMenu": {
        s.skills ??= { start: tick, selectionTicks: 0 };
        const session = s.skills;
        session.ready ??= tick;
        if (fact.allocation) session.opened ??= tick;
        if (!!fact.confirm !== !!session.menu?.confirm) {
          // The cursor animation pauses for two updates at each switch.
          session.pauses = (session.pauses ?? 0) + 1;
          if (fact.confirm) session.confirm = tick;
          else session.returned = tick;
        }
        if (session.menu) session.previous = session.menu;
        session.menu = fact;
        break;
      }
      case "skillEnd":
        if (s.skills) s.skills.end = tick;
        break;
      case "accolades":
        s.accolades = { ...fact, pages: [{ start: tick + 46 }] };
        break;
      case "accoladeAdvance": {
        const a = s.accolades;
        const page = a?.pages.at(-1);
        if (!a || !page || a.end !== undefined) break;
        if (fact.skip) page.skip = tick;
        else if (a.pages.length < a.ids.length) a.pages.push({ start: tick + 4 });
        else a.end = tick;
        break;
      }
      case "resultsClosed":
        if (s.results) s.results.closed = tick;
        break;
      case "award":
        s.awards.push(fact);
        break;
      case "end":
        s.end = fact;
        break;
    }
    s.popups = s.popups.filter((p) => tick - p.tick < popupTicks);
    s.tick = tick;
    s.next++;
  }
}

export const popupTicks = 65; // Last visible update has six frames left out of 37.
