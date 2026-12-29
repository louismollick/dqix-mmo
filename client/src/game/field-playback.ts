import type { Rom } from "@dqix/rom/rom";
import type { Field } from "@dqix/wire/facts";
import type { Update } from "@dqix/wire/stream";
import type { Memory } from "../render/memory.ts";
import { FieldView, fieldWalk } from "./field-view.ts";

type Picture = ReturnType<FieldView["render"]>;

// The committed position is available to collision prediction one display
// frame before the field draws it. Never advance the camera on that receipt.
export class FieldPlayback {
  private view?: FieldView;
  private language?: number;
  private picture: Picture | undefined;
  private displayed: Field | undefined;

  constructor(private rom: Rom) {}

  prepare(update: Update, memory: Memory) {
    const frame = update.field;
    if (!frame) {
      if (this.picture) {
        memory.clear();
        this.picture = undefined;
        this.displayed = undefined;
      }
      return;
    }
    const { facts, language, step, accepted, fade } = frame;
    if (!this.view || language !== this.language) {
      this.language = language;
      this.view = new FieldView(this.rom, language);
      this.picture = undefined;
      this.displayed = undefined;
    }
    if (!this.picture) memory.clear();
    const rosterChanged =
      step &&
      this.picture &&
      (this.picture.ghosts.some((g) => !facts.actors.some((a) => a.id === g.id)) ||
        facts.actors.some(
          (a) => a.body.kind === "ghost" && !this.picture?.ghosts.some((g) => g.id === a.id),
        ));
    if (
      !this.picture ||
      rosterChanged ||
      (!step && facts !== this.displayed) ||
      facts.place.id !== this.displayed?.place.id
    ) {
      this.picture = this.view.render(facts, memory, this.displayed);
      this.displayed = facts;
    }
    const { drawing, models, textures, hero, roots, ghosts, minimap, walk, visitors } = this.picture;
    memory.main.registers.halves[0x36] = fade ? (fade > 0 ? 0x4000 : 0x8000) | Math.abs(fade) : 0;
    update.drawing = drawing;
    update.models = models;
    update.textures = textures;
    update.ghosts = ghosts;
    const scene = { ...update.scene };
    if (hero[1] > hero[0]) scene.hero = hero;
    if (ghosts.length) scene.ghosts = ghosts.map((g) => g.id.slice("ghost/".length));
    if (scene.visitors) {
      const ids = scene.visitors;
      scene.visitors = {};
      for (const [slot, body] of visitors) {
        const id = ids[slot];
        if (id) scene.visitors[body] = id;
      }
    }
    update.scene = scene;
    if (!frame.locked && scene.hero) {
      const motion = fieldWalk(facts, roots, minimap?.scale ?? 0, walk?.prompt);
      if (motion) {
        motion.pose[7] = Number(step);
        motion.pose[8] = accepted;
        update.walk = motion;
      }
    }
  }

  get map() {
    return this.picture?.minimap;
  }
}
