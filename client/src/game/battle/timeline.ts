import type { Impact } from "@dqix/sound/score";
import type { BattleFact } from "@dqix/wire/battle-events";
import { FRAME_MS } from "@dqix/wire/messages";
import { BattlePlayer } from "./player.ts";
import type { BattleScene } from "./scene.ts";

// Presentation time belongs to this attachment. A prompt and its events
// join the queue on the same display update, including on reconnect.
export class BattleTimeline {
  #player = new BattlePlayer();
  #queue: BattleFact[] = [];
  #origin = 0;
  #history = -1;
  constructor(
    private scene: () => BattleScene,
    private impact?: (effect: Impact) => void,
  ) {}
  get state() {
    return this.#player.state;
  }
  get active() {
    return !!this.#player.state || !!this.#queue.length;
  }
  receive(facts: BattleFact[] | null, now: number) {
    if (!facts || facts[0]?.kind === "begin") {
      this.#player = new BattlePlayer();
      this.#queue = [];
      this.#origin = now;
      // A fresh recap includes the committed round in its initial snapshot.
      // Keep the poses and results without sounding old blows again.
      this.#history = facts?.at(-1)?.seq ?? -1;
    }
    if (facts) this.#queue.push(...facts);
  }
  advance(now: number) {
    const tick = Math.max(0, Math.floor((now - this.#origin) / FRAME_MS));
    for (let fact = this.#queue[0]; fact && fact.tick <= tick; fact = this.#queue[0]) {
      const state = this.#player.state;
      if (state && fact.kind === "hit" && fact.seq > this.#history && this.impact) {
        const sound = this.scene().impact(state, fact);
        if (sound) this.impact(sound);
      }
      this.#player.accept(fact);
      this.#queue.shift();
    }
    return tick;
  }
}
