import type { BattleFact, Combatant } from "@dqix/wire/battle-events";
import { get } from "@dqix/wire/model/joints";

type Fact<K extends BattleFact["kind"]> = Extract<BattleFact, { kind: K }>;
export type Fighter = Combatant & { since: number; last?: Fact<"hit" | "redirect"> };
export type BattlePlayback = {
  map: string;
  period: number;
  language: number;
  next: number;
  tick: number;
  seed: number;
  actors: Fighter[];
  reveal?: number;
  orbit?: Fact<"orbit"> & { choice: number };
  entrance?: { spawnMs: number; order: number[]; rates: Fact<"tempo">[] };
  clock?: { tick: number; elapsed: number; milliseconds: number; step: number };
  fade?: { tick: number; prior: number; start: number; from: number; to: number; duration: number };
  lineup?: Fact<"lineup">;
  action?: Fact<"act">;
  motion?: Fact<"motion">;
  line?: Fact<"message">;
  impact?: Fact<"hit" | "redirect">;
  popups: Fact<"popup">[];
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

export function animationTime(state: BattlePlayback, tick: number) {
  return time(state, tick, true);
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
    private readonly choose: (seed: number, count: number, reason: "shuffle" | "orbit") => number = (
      seed,
      count,
    ) => Math.floor((seed / 2 ** 32) * count),
  ) {}

  accept(fact: BattleFact) {
    const { tick, seq } = fact;
    if (fact.kind === "begin") {
      if (seq !== 0) throw Error("Missing start of battle");
      const order = fact.actors
        .filter((a) => a.slot >= 192)
        .sort((a, b) => a.group - b.group)
        .map((a) => a.id);
      let seed = fact.seed;
      // The entrance swaps only the first half, each with a draw over the full group.
      for (let i = 0; i < Math.floor(order.length / 2); i++) {
        seed = advance(seed);
        const j = this.choose(seed, order.length, "shuffle");
        [order[i], order[j]] = [get(order, j), get(order, i)];
      }
      this.state = {
        map: fact.map,
        period: fact.period,
        language: fact.language,
        next: 1,
        tick,
        seed,
        entrance: { spawnMs: fact.spawnMs, order, rates: [] },
        actors: fact.actors.map((actor) => ({ ...actor, since: tick })),
        popups: [],
        awards: [],
      };
      return;
    }
    const s = this.state;
    if (!s || seq !== s.next || tick < s.tick || s.end) throw Error("Out of order battle fact");
    const find = (id: number) => {
      const actor = s.actors.find((a) => a.id === id);
      if (!actor) throw Error("Unknown battle actor");
      return actor;
    };
    switch (fact.kind) {
      case "tempo":
        s.entrance?.rates.push(fact);
        s.clock = {
          tick,
          // A delayed update can hold the previous picture for an extra tick.
          elapsed: animationTime(s, tick - 1),
          milliseconds: time(s, tick - 1, false),
          step: fact.milliseconds,
        };
        break;
      case "orbit":
        s.seed = advance(s.seed);
        s.orbit = { ...fact, choice: this.choose(s.seed, 3, "orbit") };
        break;
      case "lighting":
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
        s.reveal = tick;
        break;
      case "lineup":
        for (const id of fact.enemies) find(id);
        s.lineup = fact;
        break;
      case "act":
        delete s.lineup;
        delete s.orbit;
        delete s.entrance;
        for (const id of fact.actors) find(id);
        s.action = fact;
        delete s.motion;
        delete s.impact;
        s.seed = advance(s.seed);
        break;
      case "motion":
        s.motion = fact;
        break;
      case "hit": {
        const actor = find(fact.target);
        const { hp, mp, maxHp, maxMp } = fact;
        Object.assign(actor, { hp, mp, maxHp, maxMp, last: fact });
        s.impact = fact;
        break;
      }
      case "redirect":
        s.impact = fact;
        break;
      case "popup":
        find(fact.target);
        s.popups.push(fact);
        break;
      case "message":
        s.line = fact;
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
        find(fact.id);
        s.actors = s.actors.filter((a) => a.id !== fact.id);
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

export const popupTicks = 54;
