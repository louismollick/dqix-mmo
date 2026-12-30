import type { Impact } from "@dqix/sound/score";
import { type BattleFact, commandTick } from "@dqix/wire/battle-events";
import { FRAME_MS } from "@dqix/wire/messages";
import type { FieldFrame } from "@dqix/wire/stream";
import { BattlePlayer, wingStep } from "./player.ts";
import type { BattleScene } from "./scene.ts";

// Presentation time belongs to this attachment. A prompt and its events
// join the queue on the same display update, including on reconnect.
export class BattleTimeline {
  #player = new BattlePlayer();
  #queue: BattleFact[] = [];
  #sounds: { tick: number; effect: Impact }[] = [];
  #origin = 0;
  #history = -1;
  #commands = 0;
  #wings = 0;
  constructor(
    private scene: () => BattleScene,
    private impact?: (effect: Impact) => void,
  ) {}
  get state() {
    return this.#player.state;
  }
  get pending() {
    return this.#queue.length > 0 || this.#commands > 0;
  }
  get active() {
    return !!this.#player.state || !!this.#queue.length;
  }
  // Use the last field motion, including a cutscene's independent clock.
  // Never send a joint time or the rendered model back to the server.
  field({ facts, stage }: FieldFrame) {
    if (this.active) return;
    const wings = facts.actors.find((a) => a.id === facts.leader)?.wings;
    this.#wings = wings?.flying
      ? Math.round(Math.max(0, (stage?.tick ?? facts.tick) - wings.start) * wingStep(33))
      : 0;
  }
  receive(facts: BattleFact[] | null, now: number) {
    if (!facts || facts[0]?.kind === "begin") {
      this.#player = new BattlePlayer(undefined, undefined, this.#wings);
      this.#wings = 0;
      this.#queue = [];
      this.#sounds = [];
      this.#origin = now;
      this.#commands = 0;
      // A fresh recap includes the committed round in its initial snapshot.
      // Keep the poses and results without sounding old blows again.
      this.#history = facts?.at(-1)?.seq ?? -1;
    }
    if (facts?.length) {
      this.#queue.push(...facts);
      this.#commands = Math.max(this.#commands, commandTick(facts));
    }
  }
  #playThrough(tick: number) {
    for (let cue = this.#sounds[0]; cue && cue.tick <= tick; cue = this.#sounds[0]) {
      this.impact?.(cue.effect);
      this.#sounds.shift();
    }
  }
  advance(now: number) {
    const tick = Math.max(0, Math.floor((now - this.#origin) / FRAME_MS));
    if (tick >= this.#commands) this.#commands = 0;
    for (let fact = this.#queue[0]; fact && fact.tick <= tick; fact = this.#queue[0]) {
      this.#playThrough(fact.tick);
      const state = this.#player.state;
      if (state && fact.kind === "hit" && fact.seq > this.#history && this.impact) {
        const sound = this.scene().impact(state, fact);
        if (sound) this.impact(sound);
        if (state.motion?.lead) {
          const delay = this.scene().defeatDelay(state, fact);
          if (delay !== undefined) this.#sounds.push({ tick: fact.tick + delay, effect: { id: 50 } });
        }
      }
      const chain = state?.chain;
      this.#player.accept(fact);
      if (state && fact.kind === "motion" && state.previous?.motion?.shot)
        this.scene().carryShot(state, this.#queue);
      if (
        fact.kind === "popup" &&
        state?.motion?.lead &&
        fact.seq > this.#history &&
        state.chain &&
        state.chain !== chain
      ) {
        const id = [0, 26, 23, 24][state.chain.level];
        if (id) this.impact?.({ id });
      }
      if (state && fact.kind === "motion" && fact.lead && fact.seq > this.#history && this.impact)
        this.#sounds = [...this.#sounds, ...this.scene().windup(state)].sort((a, b) => a.tick - b.tick);
      this.#queue.shift();
    }
    this.#playThrough(tick);
    return tick;
  }
}
