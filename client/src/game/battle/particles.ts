import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { direction } from "./lineup.ts";

type Point = { x: number; z: number };

// Each bubble is independent once it leaves the actor. Recreate only the
// waves which may still be alive, even after a long wait in a command menu.
export class Poison {
  readonly #extent;
  readonly #interval;
  readonly #cycle;
  readonly #life;
  readonly #speed;
  readonly #variation;
  readonly #fade;
  readonly #scale;

  constructor(rom: Rom) {
    const file = unfold(rom.file("data/bin/btarc.nsarc"))[41]?.()[0];
    if (!file) throw Error("Missing poison emitter");
    const data = view(file);
    const word = (at: number) => data.getUint32(at, true);
    const value = (at: number) => data.getFloat32(word(at) + 4, true);
    const size = word(word(0));
    const emitter = word(16);
    this.#extent = [value(size), value(size + 4), value(size + 8)] as const;
    this.#interval = 2 * (1 + (data.getUint8(word(8) + 6) >> 1));
    this.#cycle = (data.getUint8(emitter) + data.getUint8(emitter + 1)) & ~1;
    this.#life = data.getUint8(word(20));
    this.#speed = value(word(12) + 4);
    this.#variation = data.getUint8(word(12) + 23);
    this.#scale = Math.trunc(4096 * value(word(28)));
    this.#fade = word(word(word(24) + 4) + 8);
  }

  // The clock and the actor identify a wave. Its own stream keeps these
  // cosmetic choices out of the battle rolls and independent of redraws.
  seed(start: number, actor: number, born: number) {
    return start ^ Math.imul(actor, 0x9e3779b1) ^ Math.imul(born, 1664525);
  }

  sample(
    cue: { tick: number; seed: number },
    actor: number,
    tick: number,
    anchor: (born: number) => Point | undefined,
  ) {
    const elapsed = (tick - cue.tick - 1) & ~1;
    const waves = [];
    // The looping emitter loses an update on each restart. The interval
    // counter survives the restart, while the age of a bubble keeps advancing.
    const live = elapsed - 2 * Math.floor(elapsed / (this.#cycle + 2));
    for (let wave = Math.floor(live / this.#interval); wave >= 0; wave--) {
      const t = wave * this.#interval;
      const born = cue.tick + t + 2 * Math.floor(t / this.#cycle);
      const age = elapsed - (born - cue.tick);
      if (age >= this.#life) break;
      const base = anchor(born);
      if (!base) continue;
      let seed = this.seed(cue.seed, actor, born);
      const roll = () => {
        seed = (Math.imul(seed, 0x41c64e6d) + 0x3039) >>> 0;
        return (seed >>> 16) & 0x7fff;
      };
      roll(); // wave size
      const radius = Math.trunc(4096 * Math.fround(((roll() % 90) + 10) / 100));
      const height = Math.fround(((roll() % 90) + 10) / 100);
      const angle = Math.trunc(4096 * Math.fround(Math.fround(Math.PI) * Math.fround((roll() % 360) / 180)));
      const { sin, cos } = direction(angle);
      // Lifetime, size and rotation still consume their draws when fixed.
      for (let i = 0; i < 4; i++) roll();
      const speed = Math.fround(
        this.#speed * Math.fround((100 - (roll() % this.#variation)) * Math.fround(0.01)),
      );
      const [rx, ry, rz] = this.#extent;
      const alpha = Math.min(31, Math.trunc(31 - (31 * (age - this.#fade - 2)) / (this.#life - this.#fade)));
      waves.push({
        x: base.x + Math.trunc(Math.floor((radius * cos) / 4096) * rx) / 4096,
        y:
          0x1800 +
          Math.trunc(4096 * Math.fround(Math.fround(height * ry) - ry / 2)) +
          Math.trunc(4096 * Math.fround(age * speed)),
        z: base.z + Math.trunc(Math.floor((-radius * sin) / 4096) * rz) / 4096,
        scale: this.#scale / 4096,
        alpha,
      });
    }
    return waves;
  }
}
