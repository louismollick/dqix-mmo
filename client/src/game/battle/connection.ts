import type { Rom } from "@dqix/rom/rom";
import type { BattleFact } from "@dqix/wire/battle-events";
import { FRAME_MS } from "@dqix/wire/messages";
import type { PartyVitals } from "@dqix/wire/vitals";
import { BattleView } from "../../render/battle.ts";
import type { GameFont } from "../../render/fonts.ts";
import type { BattleWindows } from "../battle-menu.ts";
import { BattlePlayer } from "./player.ts";

// Presentation time belongs to this attachment. A prompt and its events
// join the queue on the same display update, including on reconnect.
export class BattleConnection {
  #player = new BattlePlayer();
  #queue: BattleFact[] = [];
  #view?: BattleView;
  #origin = 0;
  constructor(
    private rom: Rom,
    private fonts: readonly GameFont[],
    private mostScale: number,
    private gl: WebGL2RenderingContext,
    private impact?: (effect: number) => void,
  ) {}
  get active() {
    return !!this.#player.state || !!this.#queue.length;
  }
  pen(point: { x: number; y: number }) {
    if (this.#player.state) return this.#view?.pen(point);
  }
  receive(facts: BattleFact[] | null, now: number) {
    if (!facts || facts[0]?.kind === "begin") {
      this.#player = new BattlePlayer();
      this.#queue = [];
      this.#origin = now;
    }
    if (facts) this.#queue.push(...facts);
  }
  draw(now: number, menu?: BattleWindows) {
    const tick = Math.max(0, Math.floor((now - this.#origin) / FRAME_MS));
    for (let fact = this.#queue[0]; fact && fact.tick <= tick; fact = this.#queue[0]) {
      // Deliver ordinary hit sounds at the same tick as the visible HP
      // change. An actor cost, miss or healing result is not a blow.
      if (fact.kind === "hit" && fact.source !== fact.target && fact.amount > 0) {
        const target = this.#player.state?.actors.find((a) => a.id === fact.target);
        if (
          target &&
          (target.alive || (target.hp !== undefined && fact.hp !== undefined && fact.hp < target.hp))
        )
          this.impact?.(target.slot < 4 ? 31 : 30);
      }
      this.#player.accept(fact);
      this.#queue.shift();
    }
    const state = this.#player.state;
    if (!state) return;
    this.#view ??= new BattleView(this.rom, this.fonts, this.mostScale, this.gl);
    this.#view.draw(this.gl, state, tick, undefined, menu, now);
  }
  vitals(party: PartyVitals) {
    const state = this.#player.state;
    if (!state) return party;
    const members = party.members.map((m) => {
      const a = state.actors.find((a) => a.slot === m.id);
      return a && a.alive === undefined ? { ...m, hp: a.hp, mp: a.mp, hpMax: a.maxHp, mpMax: a.maxMp } : m;
    });
    return { ...party, members };
  }
}
