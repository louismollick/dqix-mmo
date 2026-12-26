import type { Ghost } from "../packages/wire/src/ghost.ts";
import type { Socket } from "../server/src/main.ts";

// Only the disposable server copy imports this. Keep its normal timer running
// during setup and byte-count barriers, without advancing any simulation.
const initial = {
  checkpoints: 0,
  pictures: 0,
  backpressure: 0,
  projections: 0,
  missingArt: 0,
  ghosts: 0,
  minGhosts: Infinity,
  maxGhosts: 0,
  animated: 0,
};

// End-of-tick snapshots keep a blocked timer from hiding a missed second.
// Count only complete one-second windows, even when the last one is partial.
export class TickWindows {
  readonly rates: number[] = [];
  #previous: number[];
  #latest: number[];

  constructor(start: number[]) {
    this.#previous = start;
    this.#latest = start.slice();
  }

  committed(elapsedMs: number, seats: readonly { peer: { data: { game?: { frame: number } } } }[]) {
    while (elapsedMs >= (this.rates.length + 1) * 1000) {
      this.rates.push(Math.min(...this.#latest.map((value, i) => value - (this.#previous[i] ?? 0))));
      this.#previous = this.#latest.slice();
    }
    for (const [i, seat] of seats.entries()) {
      const game = seat.peer.data.game;
      if (!game) throw Error("Missing game during load");
      this.#latest[i] = game.frame;
    }
  }
}

export const probe = {
  phases: new Map<string, number>(),
  phase(hero: string) {
    const value = this.phases.get(hero);
    if (value === undefined) throw Error("Unseeded benchmark Hero");
    return value;
  },
  ...initial,
  tick(_peers: ReadonlyMap<string, Socket>, _advance: () => void) {},
  reset() {
    Object.assign(this, initial);
  },
  picture(ghosts: readonly Ghost[]) {
    this.pictures++;
    this.ghosts += ghosts.length;
    this.minGhosts = Math.min(this.minGhosts, ghosts.length);
    this.maxGhosts = Math.max(this.maxGhosts, ghosts.length);
    for (const g of ghosts) if (g.pose) this.animated++;
  },
};
