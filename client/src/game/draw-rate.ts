/** Limit presentations, never simulation. Each draw still processes every
 * due update in order, including audio, HUD changes and input receipts. */
export class DrawRate {
  saver = false;
  #next = 0;

  due(now: number) {
    if (!this.saver) {
      this.#next = 0;
      return true;
    }
    if (now + 1 < this.#next) return false;
    const period = 1000 / 30;
    // Keep the cadence on high-refresh screens. Discard missed intervals
    // after a stall so there is no burst of extra draws.
    this.#next = (now - this.#next >= period ? now : this.#next) + period;
    return true;
  }
}
