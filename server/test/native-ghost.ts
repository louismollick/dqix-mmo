// Preserve the original cross-console projection for the pinned story and
// native picture comparison tests. Live players receive public actors.
import { MODEL_CONFIG } from "@dqix/wire/commands";
import type { Ghost } from "@dqix/wire/ghost";
import { poseLayout } from "@dqix/wire/pose";
import type { Shown } from "@dqix/wire/stream";
import type { Binding } from "@dqix/wire/textures";
import type { Console } from "../src/console.ts";
import type { Game } from "../src/game.ts";
import { fieldHero, modelOf, nearestBy } from "../src/ghost.ts";
import { readVitals } from "../src/vitals.ts";

type VisibleGhost = Ghost & { hero: string };
export function nearest(viewer: Uint32Array, ghosts: VisibleGhost[], previous: readonly string[] = []) {
  return nearestBy(
    ghosts,
    previous,
    (model) => model.hero,
    (model) => {
      // The first body matrix holds the feet, in signed world coordinates.
      const delta = (i: number) => ((model.drawing[i] ?? 0) | 0) - ((viewer[i] ?? 0) | 0);
      return Math.hypot(delta(48), delta(49), delta(50));
    },
  );
}

type Capture = {
  bindings: readonly Binding[];
  model: VisibleGhost;
};
const previous = new WeakMap<Console, Capture>();
/** The local picture and every eligible viewer read the same post-movement drawing. */
class Field {
  readonly vitals;
  readonly hero;
  private current?: VisibleGhost | null;

  constructor(private readonly c: Console) {
    this.vitals = readVitals(c);
    this.hero = fieldHero(c, this.vitals);
  }

  ghost(hero: string) {
    if (!this.hero) return;
    if (this.current !== undefined) return this.current ?? undefined;
    const { words } = this.hero;
    const old = previous.get(this.c);
    const bindings = this.c.textures.bindings();
    if (
      old &&
      old.model.hero === hero &&
      old.bindings === bindings &&
      !Buffer.compare(
        new Uint8Array(words.buffer, words.byteOffset, words.byteLength),
        new Uint8Array(old.model.drawing.buffer, old.model.drawing.byteOffset, old.model.drawing.byteLength),
      )
    ) {
      this.current = old.model;
      return this.current;
    }
    const model =
      old?.bindings === bindings && poseLayout(words, old.model.drawing)
        ? { drawing: words.slice(), textures: old.model.textures }
        : modelOf(words, this.c);
    if (!model) {
      this.current = null;
      return;
    }
    this.current = { ...model, hero };
    previous.set(this.c, { bindings, model: this.current });
    return this.current;
  }
}

/** Discard after each tick. Even unchanged commands can refer to new texture bytes. */
export class FieldModels {
  private readonly fields = new Map<Console, Field>();

  get(c: Console) {
    let field = this.fields.get(c);
    if (!field) {
      field = new Field(c);
      this.fields.set(c, field);
    }
    return field;
  }

  visible(viewer: Console, others: Iterable<Pick<Game, "console" | "hero">>, previous?: readonly string[]) {
    const target = this.get(viewer).hero;
    const ghosts: VisibleGhost[] = [];
    if (!target) return ghosts;
    for (const { console: other, hero } of others) {
      if (viewer === other || other.view.getUint16(0x020fb3f0, true) !== target.place) continue;
      const model = this.get(other).ghost(hero);
      if (model) ghosts.push(model);
    }
    return nearest(target.words, ghosts, previous);
  }
}

// A field Hero supplies placement, lighting and models. Substitute only
// the viewer's camera before evaluating the joints and their skin matrices.
function inCamera(raw: Uint32Array, camera: Uint32Array) {
  if (camera[0] !== MODEL_CONFIG || raw[0] !== MODEL_CONFIG) throw Error("Missing field camera");
  const result = raw.slice();
  for (let at = 0; at < raw.length; ) {
    const header = raw[at] ?? 0;
    if (header === MODEL_CONFIG) {
      result.set(camera.subarray(1, 29), at + 1);
    }
    at += (header >>> 8) + 1;
  }
  return result;
}

// Only the pinned native reference projects a captured Hero. Carry its
// resources through the same codec as a native inn guest.
export function referenceGuests(view: Shown, models: readonly Ghost[]) {
  const camera = view.scene.hero && view.drawing.subarray(...view.scene.hero);
  const projected = models.map((model) =>
    camera ? { ...model, drawing: inCamera(model.drawing, camera) } : model,
  );
  return { ...view, guests: [...projected, ...(view.guests ?? [])] };
}
