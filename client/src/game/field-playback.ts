import type { Rom } from "@dqix/rom/rom";
import type { Dialogue, Field } from "@dqix/wire/facts";
import { brightness } from "@dqix/wire/scene-fade";
import type { SceneStage } from "@dqix/wire/stage";
import type { Update } from "@dqix/wire/stream";
import { WINDOW_TILES } from "@dqix/wire/tiles";
import type { Memory } from "../render/memory.ts";
import { pac } from "../render/panel.ts";
import { FieldView, fieldWalk } from "./field-view.ts";

type Picture = ReturnType<FieldView["render"]>;

// The committed position is available to collision prediction one display
// frame before the field draws it. Never advance the camera on that receipt.
export class FieldPlayback {
  private view?: FieldView;
  private language?: number;
  private picture: Picture | undefined;
  private next: { facts: Field; picture: Picture } | undefined;
  private stage: SceneStage | undefined;
  private displayed: Field | undefined;

  private background = false;
  private overlay = false;
  private showMap = false;

  constructor(private rom: Rom) {}

  // The field can draw its own message in 3D and still need the tiled
  // layers for a choice list. Native overlays supply their own sprites.
  get localPlanes() {
    return this.background;
  }

  messagePlanes(memory: Memory, line: Dialogue | undefined) {
    const active = line?.layer === "background" || !!line?.prompt;
    const { words, halves } = memory.main.registers;
    if (active && !this.background) {
      memory.write(0x06000020, this.rom.file(WINDOW_TILES).subarray(16 + 20 * 32, 16 + 40 * 32));
      memory.write(0x05000000, this.rom.file("data/ani/bg_def.bncl").subarray(12, 12 + 512));
      // SpeechCanvas supplies the position and phase of the choice arrow.
      // Its six 16x16 frames use the main chip's shared object tiles.
      const [, , tiles, colours] = pac(this.rom.file("data/ani/obj_def.pac"));
      if (!tiles || !colours) throw Error("Missing speech cursor");
      // Zeroed sprite slots would now paint tile zero in the upper left.
      for (let i = 0; i < 128; i++) memory.spriteLists.halves[i * 4] = 0x200;
      memory.write(0x06400000, tiles.subarray(48, 48 + 6 * 128));
      memory.write(0x05000200, colours.subarray(40, 40 + 32));
    }
    if (active || this.background) {
      words[0] = active ? 0x11d18 : 0x10108;
      halves[4] = active ? 3 : 0;
      words[3] = active ? 0x1f081e01 : 0;
      words[0x50 >> 2] = active ? 0x060a0144 : 0;
    }
    this.background = active;
  }

  prepare(update: Update, memory: Memory) {
    const frame = update.field;
    if (!frame) {
      if (this.picture) {
        this.view?.gestures(memory);
        memory.clear();
        this.picture = undefined;
        this.next = undefined;
        this.background = false;
        this.overlay = false;
        this.displayed = undefined;
        this.stage = undefined;
      }
      return;
    }
    const { facts, language, step, accepted, fade } = frame;
    this.showMap = frame.map;
    if (!this.view || language !== this.language) {
      this.language = language;
      this.view = new FieldView(this.rom, language);
      this.picture = undefined;
      this.next = undefined;
      this.displayed = undefined;
      this.stage = undefined;
    }
    if (!this.picture || this.overlay !== !!frame.overlay) {
      this.view.gestures(memory);
      this.background = false;
      this.overlay = !!frame.overlay;
      memory.clear();
      this.picture?.install(memory);
    }
    const display = memory.main.registers.words[0] ?? 0;
    // A cold join on an input tick still shows the preceding draw. Prime
    // the same two pictures we would have with an uninterrupted stream.
    const displayed = facts.place.displayed;
    if (!this.picture && step && displayed) {
      this.displayed = {
        ...facts,
        tick: facts.tick - 1,
        place: { ...facts.place, focus: displayed.focus, elapsed: displayed.elapsed },
        actors: facts.actors.map((a) => {
          const prior = displayed.party.find((p) => p.id === a.id);
          return prior ? { ...prior, body: a.body } : a;
        }),
      };
      this.picture = this.view.render(this.displayed);
      this.picture.install(memory);
    }
    // Drop a departed or hidden Hero immediately. Rebuilding the whole
    // scene on this receipt would advance the viewer's pose a frame early.
    if (step && this.picture?.ghosts.length) {
      this.picture.ghosts = this.picture.ghosts.filter((g) => facts.actors.some((a) => a.id === g.id));
    }
    const joined =
      step &&
      facts.actors.some((a) => a.body.kind === "ghost" && !this.picture?.ghosts.some((g) => g.id === a.id));
    if (
      !this.picture ||
      joined ||
      this.stage !== frame.stage ||
      (!step && facts !== this.displayed) ||
      facts.place.id !== this.displayed?.place.id
    ) {
      this.picture =
        this.next?.facts === facts && this.stage === frame.stage
          ? this.next.picture
          : this.view.render(facts, undefined, this.displayed, frame.stage);
      this.picture.install(memory);
      this.displayed = facts;
      this.stage = frame.stage;
      this.next = undefined;
    } else {
      this.view.gestures(memory, facts.tricks);
      if (step && this.next?.facts !== facts && facts !== this.displayed) {
        this.next = { facts, picture: this.view.render(facts, undefined, this.displayed, frame.stage) };
      }
    }
    const { drawing, models, textures, hero, roots, ghosts, minimap, walk, visitors } = this.picture;
    // The local picture installs a default display mode. A native panel
    // owns that register across frames, even when only a cursor changes.
    if (this.overlay) memory.main.registers.words[0] = display;
    else
      this.messagePlanes(
        memory,
        frame.stage?.caption ? undefined : (update.scene.dialogue ?? update.scene.caption),
      );
    const screen = frame.stage?.display;
    memory.main.registers.halves[0x36] = brightness(screen?.main?.shown ?? fade);
    if (!this.overlay || screen?.second)
      memory.second.registers.halves[0x36] = brightness(screen?.second?.shown ?? frame.secondFade ?? 0);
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

  get ship() {
    return this.picture?.ship;
  }

  get backdropSide() {
    return this.picture?.backdropSide;
  }

  get map() {
    // The upper display scrolls on input receipt, ahead of the world.
    return this.showMap ? (this.next?.picture ?? this.picture)?.minimap : undefined;
  }
}
