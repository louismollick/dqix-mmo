import { FRAME_MS } from "@dqix/wire/messages";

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

/**
 * When to show each picture. They leave the server evenly and arrive
 * unevenly: they wait just long enough that nearly all of the last ones
 * would have been in time. When the connection gets better or worse, the
 * game runs a little faster or slower until the wait is right again.
 */
export class Clock {
  /** When frame 0 is due. */
  #start = Number.NaN;
  /** For the last pictures: when they arrived, less when they left (as if frame 0 left at 0). */
  readonly #trips: number[] = [];
  /** How long the last picture had to wait. */
  wait = 0;

  arrived(frame: number, now: number) {
    this.#trips.push(now - frame * FRAME_MS);
    if (this.#trips.length > REMEMBERED) this.#trips.shift();
    const sorted = this.#trips.toSorted((a, b) => a - b);
    const right = sorted[Math.floor(sorted.length * IN_TIME)] ?? 0;
    if (Number.isNaN(this.#start) || Math.abs(right - this.#start) > 250) this.#start = right;
    this.#start += Math.max(-STEP, Math.min(STEP, right - this.#start));
    // A stalled connection can deliver half a second of pictures together.
    // Never hold the newest one for more than two ticks to smooth that burst.
    this.#start = Math.min(this.#start, now - frame * FRAME_MS + 2 * FRAME_MS);
    this.wait = this.due(frame) - now;
  }

  due(frame: number): number {
    return this.#start + frame * FRAME_MS;
  }
}

/** Two seconds of pictures. */
const REMEMBERED = 120;
/** The part of them that has to be in time. */
const IN_TIME = 0.95;
/** The most the wait changes with each picture, in milliseconds. */
const STEP = 2;
