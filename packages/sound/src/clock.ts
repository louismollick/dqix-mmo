import { CLOCKS_PER_UPDATE, Driver, type DriverState } from "./driver.ts";
import type { Loader } from "./load.ts";
import type { SoundMessage } from "./messages.ts";

// The sound clock runs at half the bus clock.
const CLOCKS_PER_FRAME = 280095;

export const updatesAt = (tick: number) => Math.ceil((tick * CLOCKS_PER_FRAME) / CLOCKS_PER_UPDATE);

export type SoundState = {
  driver: DriverState;
  untilUpdate: number;
  tick: number;
  starts: number[];
};

/** A saveable silent clock. Call frame before applying that tick's ordered
 * requests. No game, mixer, wall clock or listener is needed to release a wait. */
export class SoundClock {
  readonly #driver: Driver;
  #untilUpdate = 0;
  #pause: { start: number; end: number } | undefined;
  // During a silent seek only the field player holds. The other players
  // and the fractional time until the next driver update keep advancing.
  holdField(until: number, updates: number) {
    const end = updatesAt(until);
    this.#pause = { start: end - updates, end };
  }
  #tick = 0;
  #starts = Array<number>(18).fill(0);

  constructor(protected readonly loader: Loader) {
    this.#driver = new Driver(loader.assets);
  }

  get playing() {
    return this.#driver.playing;
  }

  get state(): SoundState {
    return structuredClone({
      driver: this.#driver.state,
      untilUpdate: this.#untilUpdate,
      tick: this.#tick,
      starts: this.#starts,
    });
  }

  set state({ driver, untilUpdate, tick, starts }: SoundState) {
    this.receive({ type: "state", state: structuredClone(driver) });
    this.#untilUpdate = untilUpdate;
    this.#tick = tick;
    this.#starts = [...starts];
  }

  frame() {
    let update = this.#pause ? updatesAt(this.#tick) : 0;
    this.#tick++;
    this.#untilUpdate -= CLOCKS_PER_FRAME;
    for (; this.#untilUpdate < 0; this.#untilUpdate += CLOCKS_PER_UPDATE) {
      if (this.#pause && update === this.#pause.start)
        this.#driver.receive({ type: "pause", player: 0, paused: true });
      this.#driver.update();
      this.#driver.advance(CLOCKS_PER_UPDATE);
      if (this.#pause && ++update === this.#pause.end) {
        this.#driver.receive({ type: "pause", player: 0, paused: false });
        this.#pause = undefined;
      }
    }
  }

  receive(message: SoundMessage) {
    this.loader.load(message);
    this.#driver.receive(message);
    if (message.type === "start" || message.type === "prepare" || message.type === "startPrepared")
      this.#starts[message.player] = this.#tick;
    if (message.type === "stream") this.#starts[16 + message.side] = this.#tick;
  }
}
