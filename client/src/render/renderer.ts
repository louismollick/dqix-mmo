/**
 * Shows a game on a canvas. The server's game leaves what it wants to show in the DS's own terms (see
 * @dqix/wire/picture); this is where that becomes pixels.
 *
 *   const renderer = new Renderer(canvas, { rom, mostScale: 12 });
 *   renderer.memory.now++;
 *   renderer.memory.write(0x06000800, bytes);
 *   renderer.show(update);                         // of the Decoder that also gave the bytes
 *   renderer.draw();                               // on the canvas, at the size it has now
 *
 * `show` once for each of the game's pictures (60 a second), `draw` after it. What didn't change isn't drawn
 * again. The 3D commands are run when `drawing` is another array than before: pass the same one while the game
 * has no new 3D picture.
 */
import type { Rom } from "@dqix/rom/rom";
import type { Point } from "@dqix/rom/walk";
import type { Drawing } from "@dqix/wire/model/drawing";
import type { Scene } from "@dqix/wire/picture";
import type { DisplayGhost, Update } from "@dqix/wire/stream";
import type { BattleWindows } from "../game/battle-menu.ts";
import type { Speech } from "../game/dialogue.ts";
import { visitorHeads } from "../game/field.ts";
import { FieldPlayback } from "../game/field-playback.ts";
import { readerLines } from "../game/reader-text";
import type { Dictionary } from "../language";
import { ColourSelection } from "./colour.ts";
import { Composer, type Screen, Screens } from "./compose.ts";
import { FieldWindowArt, recordRows } from "./field-window.ts";
import { FlatChip, type FlatPicture } from "./flat.ts";
import type { GameFont } from "./fonts.ts";
import { Geometry, type Polygons } from "./geometry.ts";
import { GhostModel } from "./ghost.ts";
import { Ink, LetterDrawer } from "./ink.ts";
import { battleWindow, Layout, type Plan, placePages, type Rect, type Shown } from "./layout.ts";
import { Fonts } from "./letters.ts";
import { Memory } from "./memory.ts";
import { FieldMap, type MapImage } from "./minimap.ts";
import { Movies } from "./movies.ts";
import { nameplate } from "./portrait.ts";
import { type Cut, fit, Presenter } from "./present.ts";
import { backgroundCrop, extraWidth, stylus } from "./screens.ts";
import { SpeechArt } from "./speech.ts";
import { previewStory } from "./story.ts";
import { VolumeSelection } from "./volume.ts";
import { findFlatParts, findWorldParts } from "./windows.ts";
import { World } from "./world.ts";

export function fieldPlan(layout: Layout, shown: Shown, side: number, held?: Polygons) {
  const plan = layout.update(shown, side);
  // A held stride may have a different number of actors before the X hint.
  if (held) plan.world = findWorldParts(held);
  // A fresh tab can see the greeting before the shop takes over. The same
  // goes for the original X windows returning from a native page.
  if (shown.scene.dialogue?.shopGreeting || (shown.scene.fieldMenu && plan.flat.windows))
    plan.keepsWorld = false;
  return plan;
}

// A stride can settle after the last field picture. Hide the X hint
// from the polygons actually being drawn, even when no new picture is due.
export function menuPlan(plan: Plan, preview: FlatPicture, held?: Polygons): Plan {
  return { ...plan, flat: findFlatParts(preview), world: held ? findWorldParts(held) : plan.world };
}

export type Options = {
  /** Pin a width for reference captures. Normally the world fills the canvas. */
  side?: number;
  /** The most pixels to draw for each of the DS's: 4 on phones, whose screens hide the difference. */
  mostScale: number;
  smallField?: boolean;
  /** The game's fonts (typefaces.ts): text is drawn sharp. */
  fonts?: readonly GameFont[];
  labels?: Dictionary | undefined;
  /** The player's ROM: movies are played from it. */
  rom: Rom;
};

/** For how many pictures a new size must stay before the 3D is drawn at another scale. */
const SETTLED = 30;

// A walk is a fresh array even on refreshes between two identical poses.
// Model resources are resolved from the commands in this same array.
function sameCommands(a: Uint32Array, b?: Uint32Array) {
  if (a.length !== b?.length) return false;
  for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) return false;
  return true;
}

export class Renderer {
  readonly memory = new Memory();
  readonly world: World;
  readonly geometry = new Geometry();
  private walkGeometry?: Geometry;
  private walkCommands?: Uint32Array;
  private fieldOnScreen: { key: string; held: boolean } | undefined;
  private actor?: GhostModel;
  private outfit?: DisplayGhost;
  private angle = 0;
  private showing = this.geometry;
  /** The layout now: where the screens are on the canvas. */
  plan: Plan | undefined;
  /** How many pixels are drawn for each of the DS's. */
  scale = 0;
  fieldMenu = false;
  screen: Scene["screen"] = "field";
  showHud = false;

  private readonly art: SpeechArt | undefined;
  private story: Scene["story"];
  private readyStory: Scene["readyStory"];
  private party: Scene["vitals"];
  private opening:
    | { page: FlatPicture; map: FlatPicture | undefined; number: number; since?: number }
    | undefined;
  private storyField: { plan: Plan; map: MapImage | null; closed: boolean } | undefined;
  get keepingStoryField() {
    return !!this.storyField;
  }
  get openingStory() {
    return !!this.opening;
  }
  openStory(number: number) {
    if (!this.readyStory || this.opening || this.storyField || !this.options.fonts || !this.showHud) return;
    const canvas = this.art?.flat(undefined, false, this.readyStory);
    if (!canvas) return;
    // Keep the last field in the same texture the two-page layout uses
    // behind the paper. Back can restore it while the game finishes its fades.
    if (this.plan && this.shown.main.hasWorld) {
      this.plan.keepsWorld = true;
      this.draw(false);
      if (this.held) {
        const pieces = this.plan.pieces
          .filter((p) => p.from === "main")
          .map((p) => ({ ...p, from: "held" as const }));
        this.storyField = {
          plan: { ...this.plan, pieces, keepsWorld: false },
          map: this.minimap(),
          closed: false,
        };
      }
    }
    const font = this.options.fonts[0];
    const map = font && this.party ? this.field.map?.preview(font, this.party) : undefined;
    this.opening = { page: previewStory(canvas, this.options.fonts, !!this.ink?.book), map, number };
    this.screen = "pages";
    this.showHud = false;
    this.draw();
  }
  closeStory() {
    if (!this.storyField || this.storyField.closed) return false;
    this.storyField.closed = true;
    this.screen = "field";
    this.showHud = true;
    this.draw();
    return true;
  }
  private windowsArt?: FieldWindowArt;
  private settings: Update["fieldWindow"];
  private readonly levels = new VolumeSelection();
  private readonly colours = new ColourSelection();
  previewSetting(buttons: number, number: number) {
    const v = this.settings;
    if (!v || this.listCursor) return;
    const next =
      "music" in v
        ? this.levels.press(v, buttons, number)
        : "colour" in v
          ? this.colours.press(v, buttons, number)
          : undefined;
    if (!next) return;
    this.settings = next;
    this.main.speech = this.canvasFor(this.turning);
    this.main.draw();
    this.draw();
  }
  private windowArt() {
    const font = this.options.fonts?.[0];
    if (font) this.windowsArt ??= new FieldWindowArt(this.options.rom, font);
    return this.windowsArt;
  }
  list({ fieldWindow, scene }: Update) {
    if (fieldWindow && "records" in fieldWindow) return recordRows(fieldWindow, scene);
    return fieldWindow?.input ? this.windowArt()?.list(fieldWindow) : scene.list;
  }
  private canvasFor(turning: boolean) {
    const menu = this.settings && this.windowArt()?.show(this.settings, this.listCursor?.to);
    if (menu && this.art?.choiceArrow) return { ...menu, sprites: [...menu.sprites, this.art.choiceArrow] };
    if (menu && this.settings && !("records" in this.settings)) return menu;
    const speech = this.art?.flat(this.dialogue, turning, this.story);
    if (menu && speech) return { ...speech, sprites: [...speech.sprites, ...menu.sprites] };
    return menu ?? speech;
  }
  private commands: Uint32Array | undefined;
  private waiting: string | undefined;
  speech: Speech | undefined;
  listCursor: { second: boolean; x: number; y: number; to: number; toX: number } | undefined;
  private mapHero = 0;
  private mapOffset: { x: number; y: number } | undefined;
  private readonly fieldMap = new FieldMap();
  readonly field: FieldPlayback;

  // Input, labels and window bounds always use native canvas coordinates.
  private viewport?: { width: number; height: number; density: number };
  private bareSince = 0;
  private get size() {
    return this.viewport ?? this.canvas;
  }
  resize(width: number, height: number, density: number) {
    this.viewport = { width, height, density };
    this.bareSince = 0;
  }

  nameplates(labels: Scene["ghosts"], visitors?: Scene["visitors"]) {
    const plan = this.displayed;
    const { width, height } = this.size;
    if (!plan || !width || !height) return [];
    const plates = this.ghosts.flatMap((model, i) => {
      const id = labels?.[i];
      if (!id) return [];
      const point = nameplate(model.polygons, plan, width, height);
      return point ? [{ id, ...point }] : [];
    });
    const drawing = this.showing === this.geometry ? this.drawing?.drawing : this.walkCommands;
    const main = plan.pieces.find((p) => p.from === "main");
    if (visitors && drawing && main && this.showHud && !this.speech && !this.fieldMenu) {
      const { part, to } = main;
      const { x, y, zoom } = fit(plan, width, height);
      for (const point of visitorHeads(drawing, visitors)) {
        const u = (point.x - part.x) / part.w,
          v = (point.y - part.y) / part.h;
        if (u < 0 || u >= 1 || v < 0 || v >= 1) continue;
        plates.push({
          id: point.id,
          x: Math.round(x + zoom * (to.x + u * to.w)) / width,
          y: Math.round(y + zoom * (to.y + v * to.h)) / height,
        });
      }
    }
    return plates;
  }

  readerText() {
    if (!this.displayed || !this.ink?.book) return [];
    const main = this.shown.main.hasWorld
      ? [...this.mainScreen.text, ...this.world.textures.text]
      : this.mainScreen.text;
    return readerLines(this.displayed, this.size.width, this.size.height, main, this.secondScreen.text);
  }

  minimap() {
    if (this.storyField?.closed) return this.storyField.map;
    if (this.memory.mainOnTop || !this.shown.main.hasWorld) return null;
    if (this.field.map)
      return this.mapOffset
        ? this.field.map.imageAt(this.mapOffset.x, this.mapOffset.y)
        : this.field.map.image;
    return this.fieldMap.read(this.second, this.memory, this.mapHero, this.ink, this.mapOffset);
  }

  /** Bounds in canvas pixels of game windows that can cover the HUD. */
  windows(): Rect[] {
    const plan = this.displayed;
    if (!plan) return [];
    const { zoom, x, y } = fit(plan, this.size.width, this.size.height);
    const rects = plan.pieces.filter((p) => p.from === "second").map((p) => p.to);
    for (const box of [...plan.world.boxes, ...plan.flat.boxes])
      rects.push({
        x: box.left + plan.side,
        y: box.top,
        w: box.right - box.left,
        h: box.bottom - box.top,
      });
    return rects.map((r) => ({ x: x + r.x * zoom, y: y + r.y * zoom, w: r.w * zoom, h: r.h * zoom }));
  }

  /** The layout actually on the canvas is also the coordinate system for clicks. */
  displayed: Plan | undefined;
  pen(point: { x: number; y: number }) {
    return (
      this.displayed &&
      stylus(this.displayed, this.size.width, this.size.height, this.memory.mainOnTop, point)
    );
  }

  private readonly gl: WebGL2RenderingContext;
  private readonly main: FlatChip;
  private readonly second: FlatChip;
  private readonly mainScreen: Composer;
  private readonly secondScreen: Composer;
  private readonly presenter: Presenter;
  private readonly layout: Layout;
  private readonly ink: Ink | undefined;
  private readonly movies: Movies;
  /** What the two chips show, or the movies in their place. */
  private shown: { main: FlatPicture; second: FlatPicture };
  private readonly ghosts: GhostModel[] = [];
  private drawing: Drawing | undefined;
  private turning = false;
  private dialogue: Scene["dialogue"];
  private readonly backgrounds = new Screens();
  private held?: Screen;
  private heldHint = false;
  private scaleWanted = { scale: 0, since: 0 };
  private worldKey = "";

  constructor(
    private readonly canvas: HTMLCanvasElement | OffscreenCanvas,
    private readonly options: Options,
  ) {
    const gl = canvas.getContext("webgl2", { alpha: false, antialias: false, depth: false, stencil: false });
    if (!gl) throw new Error("This browser has no WebGL2");
    this.gl = gl;
    this.field = new FieldPlayback(options.rom);
    const fonts = options.fonts && new Fonts(options.fonts);
    const ink = fonts && new Ink(fonts, options.labels);
    const drawer = ink && new LetterDrawer(gl, ink);
    this.ink = ink;
    if (options.fonts?.[1]) this.art = new SpeechArt(options.rom, options.fonts[1]);
    this.world = new World(gl, this.memory, ink);
    this.main = new FlatChip(this.memory, this.memory.main, fonts);
    this.second = new FlatChip(this.memory, this.memory.second, fonts);
    this.mainScreen = new Composer(gl, drawer);
    this.secondScreen = new Composer(gl, drawer);
    this.presenter = new Presenter(gl);
    this.layout = new Layout();
    this.movies = new Movies(options.rom, options.fonts ?? []);
    this.shown = { main: this.main.picture, second: this.second.picture };
  }

  /** The game's next picture, once `memory` is up to date. */
  show(
    { drawing, models, scene, fieldWindow, input, frame, movie, ghosts, guests, textures, field }: Update,
    keepWalk = false,
  ) {
    if (!keepWalk) {
      this.showing = this.geometry;
      this.mapOffset = undefined;
    }
    this.mapHero = scene.mapHero ?? 0;
    this.ink?.language(scene);
    this.dialogue = scene.dialogue ?? scene.caption;
    if (scene.caption && !this.speech) this.speech = this.art?.caption(scene.caption);
    textures = this.art?.field(this.dialogue, textures, scene.skillQuestion) ?? textures;
    if (textures !== this.memory.textures) {
      this.memory.textures = textures;
      this.world.textures.bind(textures);
      this.fieldOnScreen = undefined;
      this.worldKey = "";
    }
    if (this.world.showGuests(guests)) {
      this.worldKey = "";
      this.fieldOnScreen = undefined;
    }
    while (this.ghosts.length > ghosts.length) {
      this.ghosts.pop()?.textures.dispose();
      this.worldKey = "";
    }
    ghosts.forEach((ghost, i) => {
      this.ghosts[i] ??= new GhostModel(this.gl);
      if (this.ghosts[i].show(ghost)) this.worldKey = "";
    });
    this.turning = !!this.speech?.turning;
    this.story = scene.story;
    this.readyStory = scene.readyStory;
    this.party = scene.vitals;
    const levels = this.levels.show(
      fieldWindow && "music" in fieldWindow ? fieldWindow : undefined,
      input,
      frame,
    );
    const colours = this.colours.show(
      fieldWindow && "colour" in fieldWindow ? fieldWindow : undefined,
      input,
      frame,
    );
    this.settings = levels ?? colours ?? fieldWindow;
    this.main.speech = this.canvasFor(this.turning);
    this.second.speech = scene.recordStats
      ? this.windowArt()?.recordStats(scene.recordStats)
      : scene.mapDetail
        ? this.windowArt()?.mapDetail(scene.mapDetail)
        : scene.skillPanel
          ? this.windowArt()?.skillPanel(scene.skillPanel)
          : undefined;
    const commands = this.art?.commands(this.turning);
    if (drawing !== this.drawing?.drawing || commands !== this.commands) {
      this.commands = commands;
      this.drawing = { drawing, models };
      this.geometry.run(this.drawing, commands);
    }
    const { upper, lower } = this.movies.show(movie);
    const isMainOnTop = this.memory.mainOnTop;
    const [main, second] = isMainOnTop ? [upper, lower] : [lower, upper];
    this.shown = { main: main ?? this.main.draw(), second: second ?? this.second.draw() };
    this.fieldMenu = !!scene.fieldMenu;
    // Acknowledge the original transition without flashing its black frames.
    // If the game took a different action, drop the preview on the next poll.
    if (this.opening && input >= this.opening.number) {
      this.opening.since ??= frame;
      if (
        scene.story
          ? !this.shown.main.fade
          : scene.screen !== "field" || (!this.shown.main.fade && frame - this.opening.since >= 8)
      )
        this.opening = undefined;
    }
    if (
      this.storyField &&
      !this.opening &&
      !scene.story &&
      (scene.screen !== "field" || !this.shown.main.fade)
    )
      this.storyField = undefined;
    this.screen = this.storyField?.closed ? "field" : this.opening ? "pages" : scene.screen;
    this.showHud =
      !!this.storyField?.closed ||
      scene.screen === "battle" ||
      (!movie &&
        this.screen !== "pages" &&
        scene.screen !== "cutscene" &&
        (field ? field.hud : this.shown.second.isMap));
    this.plan = fieldPlan(
      this.layout,
      {
        ...this.shown,
        isMainOnTop,
        polygons: this.geometry.polygons,
        scene,
      },
      this.options.side ?? extraWidth(this.size.width, this.size.height),
      this.showing !== this.geometry ? this.showing.polygons : undefined,
    );
    return this.shown;
  }

  /** Keep replayed field commands out of the game's persistent matrix state. */
  previewWalk(picture: Drawing & { ghostOffsets: Point[]; map: { x: number; y: number } }) {
    this.mapOffset = picture.map;
    picture.ghostOffsets.forEach((offset, i) => {
      this.ghosts[i]?.move(offset);
    });
    this.walkGeometry ??= new Geometry();
    if (this.ghosts.length || !sameCommands(picture.drawing, this.walkCommands)) {
      this.walkGeometry.run(picture);
      this.walkCommands = picture.drawing;
    }
    this.showing = this.walkGeometry;
  }

  menuPictures() {
    this.main.prepareLetters(!!this.ink?.book);
    this.second.prepareLetters(!!this.ink?.book);
    return this.shown;
  }

  stats?: {
    ratio: number;
    input: number;
    rtt: number;
    cpu: number[];
    gpu: number[];
    fence?: WebGLSync | null;
    at: number;
  };
  measure(ratio: number) {
    this.stats = { ratio, input: 0, rtt: 0, cpu: [], gpu: [], at: 0 };
  }

  /** Force a fresh back buffer on resize or capture, even if the same picture is on screen. */
  draw(
    present: boolean | "force" | "capture" = true,
    preview?: FlatPicture,
    info?: FlatPicture,
    actor?: DisplayGhost,
    mainFirst = false,
    angle = 0,
    hideMessage = false,
    battle?: BattleWindows,
  ) {
    const { gl, canvas } = this;
    if (!this.plan || gl.isContextLost() || !this.size.width || !this.size.height) return;
    const stats = present ? this.stats : undefined;
    const start = stats ? performance.now() : 0;
    // ?perf samples completion to within a draw. Never wait for the GPU.
    if (stats?.fence && gl.getSyncParameter(stats.fence, gl.SYNC_STATUS) === gl.SIGNALED) {
      stats.gpu.push(performance.now() - stats.at);
      gl.deleteSync(stats.fence);
      stats.fence = null;
    }
    let plan = this.plan;
    if (this.storyField?.closed && !preview) {
      plan = this.storyField.plan;
    } else if (this.opening && !preview) {
      preview = this.opening.page;
      info = this.opening.map ?? { ...this.shown.second, fade: 0 };
    }
    if (preview) {
      plan = menuPlan(plan, preview, this.showing === this.geometry ? undefined : this.showing.polygons);
      if (info) {
        plan.pieces = plan.pieces
          .filter((p) => p.from === "main")
          .map((p) => ({ ...p, from: "held", light: 0.35 }));
        placePages(plan, mainFirst);
      }
    }
    // The game can leave its opener on screen after accepting a round.
    // Keep it covered until the window changes, even if its cursor blinks.
    if (present && (battle?.mode === "waiting" || this.waiting)) {
      const opener = JSON.stringify(plan.pieces.find((piece) => piece.from === "second")?.part);
      if (battle?.mode === "waiting" || (!battle && opener && this.waiting === opener)) {
        this.waiting = opener;
        plan = { ...plan, pieces: plan.pieces.filter((piece) => piece.from !== "second") };
      } else this.waiting = undefined;
    }
    if (battle && battle.mode !== "waiting") {
      info = battle.picture;
      const pieces = plan.pieces.filter((piece) => piece.from !== "second");
      const bob = Math.round(3 * Math.sin(performance.now() * 0.003));
      for (const arrow of battle.arrows) {
        const count = battle.arrows.filter((a) => a.x === arrow.x && !a.active);
        const dx = arrow.active ? 9 + bob : count.indexOf(arrow) * 10 + 5;
        pieces.push({
          from: "second",
          part: { x: 16 * arrow.tile, y: 172, w: 16, h: 16 },
          to: {
            x: plan.side + arrow.x + dx - 5 * count.length - 8,
            y: arrow.y + (arrow.active ? 5 - bob : 0) - 8,
            w: 16,
            h: 16,
          },
          solid: 1,
          light: 1,
          only: 4,
        });
      }
      pieces.push(battleWindow(plan.width, battle.bounds, battle.mode === "joint"));
      plan = { ...plan, pieces };
    }
    if (present) this.displayed = plan;
    this.settleScale(fit(plan, this.size.width, this.size.height).zoom);
    // Only the bare field may use fewer pixels. Restore full resolution
    // on the first frame with a window, including text drawn by the 3D chip.
    const bareField =
      this.screen === "field" &&
      this.shown.main.hasWorld &&
      this.shown.main === this.main.picture &&
      !this.shown.main.fade &&
      !plan.isNarrow &&
      !battle &&
      !preview &&
      !actor &&
      !this.speech &&
      !this.listCursor &&
      !this.fieldMenu &&
      !plan.world.hasOverlay &&
      plan.flat.worldOnly &&
      !this.shown.main.letters.length &&
      plan.pieces.length === 1 &&
      plan.pieces[0]?.from === "main";
    // Resize and present in this one draw. A menu or dialogue must never
    // spend its first frame on a cleared or low-density canvas.
    if (!bareField || present === "capture") this.bareSince = 0;
    else if (!this.bareSince) this.bareSince = performance.now();
    const reduced = this.options.smallField && !!this.bareSince && performance.now() - this.bareSince >= 500;
    if (present && this.viewport) {
      const { width, height, density } = this.viewport;
      const ratio = reduced ? Math.min(1, 2 / density) : 1;
      const w = Math.round(width * ratio),
        h = Math.round(height * ratio);
      if (canvas.width !== w) canvas.width = w;
      if (canvas.height !== h) canvas.height = h;
    }
    const small = !!reduced && this.scale > 3;
    const scale = small ? 3 : this.scale;
    const previous = this.fieldOnScreen;
    this.fieldOnScreen = undefined;
    const uses = (from: string) => plan.pieces.some((piece) => piece.from === from);

    let main: Screen | undefined;
    if (uses("main") || plan.keepsWorld) {
      const cursor = this.speech?.cursor ?? (this.listCursor?.second ? undefined : this.listCursor);
      const turning = !!this.speech?.turning;
      if (this.main.cursor !== cursor || this.turning !== turning) {
        this.main.speech = this.canvasFor(turning);
        this.main.cursor = cursor;
        this.main.draw();
      }
      let picture = preview ?? this.shown.main;
      if (picture === this.main.picture) this.main.prepareLetters(!!this.ink?.book);
      if (this.speech && (picture === this.main.picture || (preview && !hideMessage))) {
        if (this.ink) this.ink.prepared = this.speech.prepared;
        if (this.turning !== this.speech.turning && this.drawing) {
          this.turning = this.speech.turning;
          const commands = this.art?.commands(this.turning);
          if (this.commands !== commands) this.geometry.run(this.drawing, commands);
          this.commands = commands;
        }
        const front = picture.bareFront;
        picture = {
          ...picture,
          letters: [...picture.letters, ...this.speech.letters],
          front,
          bareFront: front,
          back: picture.bareBack,
          version: -2 * picture.version - 2 - Number(this.turning),
        };
      }
      if (actor) this.drawActor(plan, actor, angle);
      else if (picture.hasWorld) {
        const hiddenButton = preview && !this.fieldMenu ? plan.world.menuButton : undefined;
        const worldKey = this.worldStamp(plan, scale, hiddenButton, hideMessage);
        if (bareField && !this.ghosts.length) {
          const key = `${worldKey} ${picture.version} ${canvas.width} ${canvas.height}`;
          const same = previous?.key === key;
          if (typeof present === "boolean" && same && (!plan.keepsWorld || previous.held)) {
            this.fieldOnScreen = previous;
            return;
          }
          if (present) this.fieldOnScreen = { key, held: plan.keepsWorld || (same && previous.held) };
        }
        if (worldKey !== this.worldKey) {
          this.worldKey = worldKey;
          this.world.draw(
            this.showing.polygons,
            { small, scale, side: plan.side, hiddenButton, hideMessage, menuButton: plan.world.menuButton },
            this.ghosts,
          );
        }
      }
      const view = { small, scale, side: plan.side, isNarrow: plan.isNarrow };
      // When X first hides the hint, keep that clean field for two-page
      // menus too, before composing any of the browser windows.
      if (
        preview &&
        picture.hasWorld &&
        !actor &&
        !this.fieldMenu &&
        plan.world.menuButton !== undefined &&
        this.heldHint
      ) {
        this.keep(this.mainScreen.compose(this.shown.main, this.world.texture, view));
        this.heldHint = false;
      }
      // During a walk the 2D screen usually contributes nothing. The
      // presenter and held background can both use the finished world.
      if (
        this.showing === this.walkGeometry &&
        this.screen === "field" &&
        !preview &&
        !cursor &&
        picture === this.main.picture &&
        picture.hasWorld &&
        !picture.fade &&
        !picture.letters.length &&
        plan.flat.worldOnly &&
        !plan.isNarrow &&
        plan.pieces.every((p) => !p.only)
      )
        main = this.world.screen;
      if (main) this.mainScreen.text.length = 0;
      else main = this.mainScreen.compose(picture, this.world.texture, view);
      if (plan.keepsWorld && !preview) {
        this.keep(main, small);
        this.heldHint = plan.world.menuButton !== undefined;
      }
    }
    if (!present) return;
    if (uses("second") && this.shown.second === this.second.picture) {
      const cursor = this.listCursor?.second ? this.listCursor : undefined;
      if (this.second.cursor !== cursor) {
        this.second.cursor = cursor;
        this.second.draw();
      }
      this.second.prepareLetters(!!this.ink?.book);
    }
    const second = uses("second")
      ? this.secondScreen.compose(info ?? this.shown.second, null, { scale, side: 0, isNarrow: false })
      : undefined;

    this.presenter.present(plan, (piece): Cut | undefined => {
      const { from } = piece;
      if (from === "held") {
        if (!this.held) return;
        const { texture, width, height } = this.held;
        const scale = height / 192;
        const side = (width / scale - 256) / 2;
        return { texture, layers: null, side, scale, part: backgroundCrop(plan.side, side) };
      }
      const screen = from === "main" ? main : second;
      const composer = from === "main" ? this.mainScreen : this.secondScreen;
      const side = from === "main" ? plan.side : 0;
      return screen && { texture: screen.texture, layers: composer.layers, side, scale };
    });
    if (stats) {
      stats.cpu.push(performance.now() - start);
      if (!stats.fence) {
        stats.at = performance.now();
        stats.fence = gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE, 0);
      }
    }
  }

  private drawActor(plan: Plan, outfit: DisplayGhost, angle: number) {
    this.actor ??= new GhostModel(this.gl);
    const model = this.actor;
    if (this.outfit !== outfit || this.angle !== angle) {
      this.outfit = outfit;
      this.angle = angle;
      const drawing = outfit.drawing.slice();
      for (let i = 0; i < drawing.length; ) {
        const h = drawing[i] ?? 0;
        // Body, weapon and shield have separate model roots with the same yaw.
        if (h === 0xc19) {
          const yaw = angle + Math.atan2((drawing[i + 7] ?? 0) | 0, (drawing[i + 1] ?? 0) | 0);
          const c = Math.round(4096 * Math.cos(yaw)),
            s = Math.round(4096 * Math.sin(yaw));
          drawing.set([c, 0, -s, 0, 4096, 0, s, 0, c], i + 1);
        }
        i += 1 + (h >>> 8);
      }
      model.show({ ...outfit, drawing });
      this.worldKey = "";
    }
    const key = `actor ${plan.side} ${this.scale}`;
    if (this.worldKey === key) return;
    this.worldKey = key;
    this.world.drawPortrait(model, { side: plan.side, scale: this.scale });
  }

  private worldStamp(plan: Plan, scale: number, hiddenButton?: number, hideMessage = false) {
    const { memory, showing } = this;
    const at = memory.tables.changedAt(0, 0x90);
    const control = memory.main.registers.halves[0x60 >> 1];
    return `${showing === this.geometry} ${showing.polygons.version} ${scale} ${plan.side} ${control} ${hiddenButton} ${hideMessage} ${at}`;
  }

  /**
   * The scale to draw at: half again as fine as the window shows, so that edges come out smooth. While a window
   * is being resized it waits, or everything would be made anew for each step.
   */
  private settleScale(zoom: number) {
    const most = Math.min(
      this.options.mostScale,
      Math.floor(this.gl.getParameter(this.gl.MAX_TEXTURE_SIZE) / 512),
    );
    const normal = Math.max(2, Math.min(most, Math.ceil(zoom * 1.5 - 0.05)));
    const scale = Math.round(normal * (this.stats?.ratio ?? 1));
    const wanted = this.scaleWanted;
    if (scale !== wanted.scale) this.scaleWanted = { scale, since: 0 };
    else wanted.since++;
    if (this.scale === 0 || this.scaleWanted.since >= SETTLED) this.scale = scale;
  }

  /** Keeps the world's picture for later. */
  private keep({ framebuffer, width, height }: Screen, small = false) {
    const { gl } = this;
    this.held = this.backgrounds.get(gl, width, height, small);
    gl.bindFramebuffer(gl.READ_FRAMEBUFFER, framebuffer);
    gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER, this.held.framebuffer);
    gl.blitFramebuffer(0, 0, width, height, 0, 0, width, height, gl.COLOR_BUFFER_BIT, gl.NEAREST);
    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
  }
}
