import type { BattleFact, Combatant } from "@dqix/wire/battle-events";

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
  clock?: { tick: number; elapsed: number; step: number };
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
export function animationTime({ clock }: BattlePlayback, tick: number) {
  if (!clock) return 0;
  return clock.elapsed + Math.max(0, Math.ceil((tick - clock.tick) / 2)) * clock.step;
}

// One camera choice per action, independent of the number of frames drawn.
function advance(seed: number) {
  return (Math.imul(seed, 1664525) + 1013904223) >>> 0;
}

/** Plain data, including the presentation clock, can be resumed between two
 * results on the same tick. The enclosing stream identifies the encounter. */
export class BattlePlayer {
  constructor(public state?: BattlePlayback) {}

  accept(fact: BattleFact) {
    const { tick, seq } = fact;
    if (fact.kind === "begin") {
      if (seq !== 0) throw Error("Missing start of battle");
      this.state = {
        map: fact.map,
        period: fact.period,
        language: fact.language,
        next: 1,
        tick,
        seed: fact.seed,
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
        s.clock = {
          tick,
          // A delayed update can hold the previous picture for an extra tick.
          elapsed: animationTime(s, tick - 1),
          step: Math.trunc((fact.milliseconds * 4096) / 17),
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
