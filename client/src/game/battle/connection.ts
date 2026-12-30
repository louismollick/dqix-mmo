import type { BattlePrompt } from "@dqix/wire/battle";
import type { BattleFact } from "@dqix/wire/battle-events";
import type { FieldFrame } from "@dqix/wire/stream";
import type { PartyVitals } from "@dqix/wire/vitals";
import type { BattleMenu } from "../battle-menu.ts";
import type { BattleTimeline } from "./timeline.ts";

export class BattleConnection {
  #prompt: BattlePrompt | null = null;
  constructor(private readonly player: BattleTimeline) {}
  field(frame: FieldFrame) {
    this.player.field(frame);
  }
  get active() {
    return this.player.active;
  }
  receive(facts: BattleFact[] | null, now: number, prompt: BattlePrompt | null, menu: BattleMenu) {
    this.player.receive(facts, now);
    // A turn may be offered with its opening message. Do not accept
    // menu input until the last preceding picture has been presented.
    const lineup = this.player.state?.lineup;
    const sameTurn =
      menu.ownsInput &&
      lineup &&
      facts?.every((f) => f.kind === "summon" || (f.kind === "lineup" && f.turn === lineup.turn));
    this.#prompt = this.player.pending && !sameTurn ? prompt : null;
    menu.refresh(this.#prompt ? null : prompt);
  }

  advance(now: number, menu: BattleMenu) {
    const tick = this.player.advance(now);
    if (this.#prompt && !this.player.pending) {
      menu.refresh(this.#prompt);
      this.#prompt = null;
    }
    return { tick, state: this.player.state };
  }
  vitals(party: PartyVitals) {
    const state = this.player.state;
    if (!state) return party;
    const members = party.members.map((m) => {
      const a = state.actors.find((a) => a.slot === m.id);
      return a && a.alive === undefined ? { ...m, hp: a.hp, mp: a.mp, hpMax: a.maxHp, mpMax: a.maxMp } : m;
    });
    return { ...party, members };
  }
}
