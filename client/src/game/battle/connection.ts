import type { Rom } from "@dqix/rom/rom";
import type { Impact } from "@dqix/sound/score";
import type { BattleFact } from "@dqix/wire/battle-events";
import type { PartyVitals } from "@dqix/wire/vitals";
import { BattleView } from "../../render/battle.ts";
import type { GameFont } from "../../render/fonts.ts";
import type { BattleWindows } from "../battle-menu.ts";
import { BattleTimeline } from "./timeline.ts";

export class BattleConnection {
  #player: BattleTimeline;
  #view?: BattleView;
  constructor(
    private rom: Rom,
    private fonts: readonly GameFont[],
    private mostScale: number,
    private gl: WebGL2RenderingContext,
    impact?: (effect: Impact) => void,
  ) {
    this.#player = new BattleTimeline(() => this.view().scene, impact);
  }
  private view() {
    this.#view ??= new BattleView(this.rom, this.fonts, this.mostScale, this.gl);
    return this.#view;
  }
  get active() {
    return this.#player.active;
  }
  receive(facts: BattleFact[] | null, now: number) {
    this.#player.receive(facts, now);
  }

  pen(point: { x: number; y: number }) {
    if (this.#player.state) return this.#view?.pen(point);
  }
  draw(now: number, menu?: BattleWindows) {
    const tick = this.#player.advance(now);
    const state = this.#player.state;
    if (!state) return;
    this.view().draw(this.gl, state, tick, undefined, menu, now);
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
