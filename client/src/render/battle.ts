import { GLYPH_SIZE, glyphTextures } from "@dqix/rom/glyph";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { GLYPH } from "@dqix/wire/commands";
import { PALETTES } from "@dqix/wire/ghost";
import type { Textures } from "@dqix/wire/textures";
import { chainSprites } from "../game/battle/chain.ts";
import { numberSprites } from "../game/battle/numbers.ts";
import { type BattlePlayback, openingFade } from "../game/battle/player.ts";
import { BattleScene } from "../game/battle/scene.ts";
import { screenDrawing } from "../game/battle/stage.ts";
import { battleViewport, projectTarget, type Target } from "../game/battle/targets.ts";
import type { BattleWindows } from "../game/battle-menu.ts";
import { SpeechFont } from "../game/dialogue.ts";
import { member, strings } from "../game/menu-data.ts";
import { accoladeTransition, BattleAccolades } from "./battle-accolades.ts";
import { BattleSkills, skillTransition } from "./battle-skills.ts";
import { Composer, type Screen } from "./compose.ts";
import { FlatPicture, HOW } from "./flat.ts";
import type { GameFont } from "./fonts.ts";
import { Polygons } from "./geometry.ts";
import { GhostModel } from "./ghost.ts";
import { Ink, LetterDrawer } from "./ink.ts";
import {
  BACKDROP_INTERVAL,
  battleWindow,
  commandWindows,
  isBattleNotice,
  type Piece,
  placePages,
  type Rect,
} from "./layout.ts";
import { Fonts } from "./letters.ts";
import { Memory } from "./memory.ts";
import { Panel } from "./panel.ts";
import { Presenter } from "./present.ts";
import { stylus } from "./screens.ts";
import { Sprites } from "./sprite.ts";
import { World } from "./world.ts";

function messageText(face: SpeechFont, text: string, countWrap = false) {
  const body = text.replace(/.\xff/gs, (m) => ([2, 10, 0x18].includes(m.charCodeAt(0)) ? "\n" : ""));
  const rows: string[] = [];
  for (const paragraph of body.split("\n")) {
    let row = "";
    for (const word of paragraph.split(" ")) {
      const next = row ? `${row} ${word}` : word;
      if (row && face.line(next, 0, 0).width > 252 - 24) {
        rows.push(countWrap ? `${row} ` : row);
        row = word;
      } else row = next;
    }
    rows.push(row);
  }
  return rows.join("\n");
}

// The reward message lives on the 2D layer. Changing the page clears
// its lettering one update before the new glyphs start appearing.
function rewardPage(panel: Panel, face: SpeechFont, state: BattlePlayback, tick: number) {
  // Reattaching to a result starts with the awards. The closing combat
  // animation (and its release tick) belongs to the previous attachment.
  const resume = state.release?.resume ?? state.results?.closed;
  if (resume === undefined || tick < resume + 2 || !state.line) return;
  const line = state.heldLine && tick <= state.heldLine.tick + 2 ? state.heldLine.line : state.line;
  const opening = !line.continued;
  if (opening && tick < line.tick + 2) return;
  const updates = Math.floor((tick - line.tick - 1) / 2) - (opening ? 2 : 1);
  panel.clear();
  panel.window(2, 116, 252, 74);
  // A soft wrap consumes the separating space as well as a line break.
  const text = messageText(face, line.text, true);
  panel.picture.letters = face
    .line(text, 14, 126)
    .letters.slice(0, Math.max(0, updates) * 2)
    .filter((l) => !!l);
  if (line.waiting !== undefined) {
    // The marker blinks every sixteen updates. Its tiles reach the
    // display one update after the counter changes.
    const counter = Math.floor((tick - line.waiting - 3) / 2);
    if (counter >= 0 && counter & 16)
      for (let i = 0; i < 4; i++) panel.rect(125 + i, 182 + i, 7 - 2 * i, 1, 0x3e3e3e);
  }
  return panel.finish();
}

function resultPanel(panel: Panel, title: string, { x, y, w, h }: Rect) {
  panel.background("data/ani/bg_btl3.pac", 0);
  panel.window(x, y, w, h, 0x0c0c0c);
  panel.text(x + ((w - panel.width(title) + 1) >> 1), y + 3, title);
  panel.rect(x + 1, y + 16, w - 2, 1, 0x3e3e3e);
}

function attributeWindow(rom: Rom, panel: Panel, state: BattlePlayback, tick: number) {
  const level = state.awards.findLast((a) => a.reward === "level");
  if (!level?.attributes || (state.results?.closed ?? 0) >= level.tick || tick < level.tick + 6) return;
  const label = strings(member(rom, "data/bin/menu/str_btl.gp2", [2, 1, 3, 0, 4], state.language));
  const title = label(0x7602);
  const x = 24,
    y = 16,
    w = 208,
    h = 160;
  resultPanel(panel, title, { x, y, w, h });
  for (const [i, { before, after }] of level.attributes.entries()) {
    if (tick < level.tick + 10 + 8 * i) break;
    const row = y + 21 + 15 * i;
    panel.text(x + 24, row, label(0x760c + i));
    panel.number(x + 131, row, before);
    panel.text(x + 139, row, "<r_arrow>");
    panel.number(x + 178, row, after, after > before ? 0x063014 : undefined);
  }
  return { picture: panel.finish(), bounds: { x, y, w, h } };
}

function experienceWindow(rom: Rom, panel: Panel, state: BattlePlayback, tick: number) {
  const { results } = state;
  if (!results || (results.closed !== undefined && tick >= results.closed)) return;
  const xp = state.awards.filter((a) => a.reward === "xp" && a.amount);
  const first = xp[0];
  if (!first || tick < first.tick + 6) return;
  const h = ([0, 5, 7, 10, 12][xp.length] ?? 12) * 8;
  const x = 32,
    y = 8 * Math.floor((192 - h) / 16),
    w = 192;
  if (!isBattleNotice({ w, h })) return;
  const stringsFor = strings(member(rom, "data/bin/menu/str_btl.gp2", [2, 1, 3, 0, 4], state.language));
  const title = stringsFor(0x75f8);
  const format = stringsFor(0x75f9);
  resultPanel(panel, title, { x, y, w, h });
  const gap = xp.length > 1 ? Math.trunc((h - 29 - xp.length * 10) / (xp.length - 1)) : 0;
  for (const [i, reward] of xp.entries()) {
    // Row one arrives with the panel. Later rows redraw on the
    // fourth update of the countdown, without reopening the panel.
    if (i && tick < first.tick + 10 + (i - 1) * 8) break;
    const person = state.actors.find((a) => a.id === reward.recipient);
    const row = y + 21 + i * (10 + gap);
    const amount = String(reward.amount);
    const label = format
      .replace("<DEF_ART_TARGET>", person?.name ?? "")
      .replace("%d", String(148 - (panel.width(amount) - 1)))
      .replace("<val_2>", amount);
    let at = x;
    for (const token of label.split(/(<[XW]=\d+>)/)) {
      if (token.startsWith("<X=")) at = x + Number(token.slice(3, -1));
      else if (token.startsWith("<W=")) at += Number(token.slice(3, -1));
      else {
        panel.text(at, row, token);
        at += panel.width(token);
      }
    }
  }
  return { picture: panel.finish(), bounds: { x, y, w, h } };
}

// Opening messages type two characters per update. Fast action messages
// process sixteen at a time but stay hidden until the page is complete.
function battleLine(rom: Rom, face: SpeechFont, line: NonNullable<BattlePlayback["line"]>, tick: number) {
  let updates = Math.floor((tick - line.tick - 1) / 2);
  if (updates <= 0) return;
  const fast = line.key !== null;
  const [first = "", ...more] = line.text.split("\x0b\xff");
  let body = messageText(face, first, fast);
  for (const page of more) {
    // The automatic wait starts when typing reaches the page marker.
    const next =
      Math.ceil((face.glyphs(body).length + 1) / (fast ? 16 : 2)) + Math.ceil((line.autoTicks ?? 0) / 2);
    if (updates < next) break;
    updates -= next;
    body = messageText(face, page, fast);
  }
  // Even on the fast path a soft wrap advances over both a space and a break.
  if (fast && face.glyphs(body).length > updates * 16) return;
  // The texture contains the glyph's own left bearing.
  const page = face.line(body, 14, 154, "cell").letters;
  const letters = fast ? page : page.slice(0, updates * 2);
  const sheet = glyphTextures(rom, "me")[1];
  if (!sheet) throw Error("Missing shadowed font");
  const textures: Textures[number][] = [];
  const commands: number[] = [];
  for (const letter of letters) {
    if (!letter) continue;
    const { x, y, glyph } = letter;
    const start = textures.length * GLYPH_SIZE;
    textures.push({
      start,
      end: start + GLYPH_SIZE,
      offset: 0,
      size: GLYPH_SIZE,
      name: `message-${glyph}`,
      bytes: sheet.subarray(glyph * GLYPH_SIZE, (glyph + 1) * GLYPH_SIZE),
      glyphs: [{ offset: 0, font: 1, glyph, style: 1 }],
    });
    commands.push(GLYPH, x, y, 0, start, 0, 0x7fff, 31, y);
  }
  const bytes = new Uint8Array(32);
  bytes[30] = 255;
  bytes[31] = 127;
  textures.push({
    start: PALETTES,
    end: PALETTES + bytes.length,
    offset: 0,
    size: bytes.length,
    name: "message-white",
    bytes,
    glyphs: [],
  });
  return screenDrawing(textures, ...commands);
}

type Canvas = OffscreenCanvasRenderingContext2D | CanvasRenderingContext2D;

/** Standalone battle surface. It only receives local assets and playback state. */
export class BattleView {
  #displayed?: { width: number; height: number; pieces: Piece[] };
  pen(point: { x: number; y: number }) {
    if (this.#displayed) return stylus(this.#displayed, this.#canvas.width, this.#canvas.height, true, point);
  }
  readonly #canvas;
  readonly #gl;
  readonly #presenter;
  readonly #composer;
  readonly #commands;
  readonly #picture = new FlatPicture();
  readonly #world;
  readonly #message;
  readonly #overlays;
  #arrow: Uint8Array | undefined;
  #numbers?: ReturnType<typeof numberSprites>;
  #chain?: ReturnType<typeof chainSprites>;
  readonly #face;
  readonly scene;
  readonly #models: GhostModel[] = [];
  readonly #empty = new Polygons();
  readonly #memory = new Memory();
  #pictures = 0;
  #backdrop: number | undefined;
  #skills?: BattleSkills;
  #accolades?: BattleAccolades;
  #rewardPage?: Composer;
  readonly #ink;
  readonly #rewards;
  readonly #notice;
  constructor(
    private readonly rom: Rom,
    private readonly fonts: readonly GameFont[],
    private readonly mostScale = 4,
    shared?: WebGL2RenderingContext,
  ) {
    const gl = shared ?? new OffscreenCanvas(1, 1).getContext("webgl2", { alpha: false, antialias: false });
    if (!gl) throw Error("Battle view requires WebGL 2");
    this.#gl = gl;
    this.#canvas = gl.canvas;
    const font = fonts[1];
    if (!font) throw Error("Missing battle message font");
    this.#face = new SpeechFont(rom.file("data/pack_lv5/fi_me.bin"), font);
    const ink = new Ink(new Fonts(fonts));
    this.#ink = ink;
    this.#overlays = new GhostModel(gl);
    this.#message = new GhostModel(gl, ink);
    this.#commands = new Composer(gl, new LetterDrawer(gl, ink));
    this.#presenter = new Presenter(gl);
    this.#composer = new Composer(gl, new LetterDrawer(gl, ink));
    this.#rewards = new Panel(rom, font, 1, "battle");
    const small = fonts[0];
    if (!small) throw Error("Missing battle menu font");
    this.#notice = new Panel(rom, small, 0, "battle");
    this.#picture.front.fill((HOW.WORLD << 24) | 0x3e3e3e);
    this.scene = new BattleScene(rom);
    const memory = this.#memory;
    memory.tables.halves[0x24 >> 1] = 0x7fff;
    this.#world = new World(gl, memory);
  }

  draw(
    ctx: Canvas | WebGL2RenderingContext,
    state: BattlePlayback,
    tick: number,
    selected?: number,
    menu?: BattleWindows,
    now = performance.now(),
  ) {
    const { width, height } = ctx.canvas;
    const viewport = battleViewport(width, height, this.mostScale);
    const { side, columns, scale, zoom, x, y } = viewport;
    if (this.#canvas.width !== width || this.#canvas.height !== height) {
      this.#canvas.width = width;
      this.#canvas.height = height;
    }
    const targets: Target[] = [];
    const accolade = state.accolades && accoladeTransition(state.accolades, tick);
    const transition = accolade ?? (state.skills && skillTransition(state.skills, tick));
    // Use the last bare picture retained by the same cadence as Layout.
    this.#pictures++;
    const rewards = rewardPage(this.#rewards, this.#face, state, tick);
    if (
      !state.results ||
      (transition && !transition.pages && (accolade ? state.accolades?.end : state.skills?.end) !== undefined)
    )
      this.#backdrop = undefined;
    else if (
      (!transition || (!transition.pages && transition.fade === 0)) &&
      !rewards &&
      (this.#backdrop === undefined || this.#pictures % BACKDROP_INTERVAL === 0)
    )
      this.#backdrop = tick;
    const start = accolade ? state.accolades?.tick : state.skills?.start;
    const held = start !== undefined && transition?.pages ? (this.#backdrop ?? start - 1) : tick;
    const pieces = this.scene.frame(state, held);
    const models = pieces.map(({ drawing, actor }, i) => {
      this.#models[i] ??= new GhostModel(this.#gl);
      const model = this.#models[i];
      model.show(drawing);
      if (actor) {
        const target = projectTarget(model.polygons, actor, viewport);
        if (target) targets.push(target);
      }
      return model;
    });
    const light = this.scene.lighting;
    if (!light) throw Error("Missing stage lighting");
    const { fog } = light;
    const { main, tables } = this.#memory;
    main.registers.halves[0x60 >> 1] = 0x39 | fog.control;
    tables.halves.fill(light.edge, 0, 8);
    tables.words[0x20 >> 2] = 0x00100000 | light.outer;
    tables.words[0x28 >> 2] = fog.color;
    tables.halves[0x2c >> 1] = fog.offset;
    tables.words.set(fog.density, 0x30 >> 2);
    const orders = state.orders;
    const choices = orders && (tick <= orders.tick ? orders.previous : orders.choices);
    const heads = new Map<number, { x: number; y: number }>();
    for (const { actor, head } of pieces) if (actor && head) heads.set(actor.id, head);
    if (state.chain || choices?.length || state.popups.length) {
      const sprites = new Sprites();
      for (const popup of state.popups) {
        const head = heads.get(popup.target);
        if (!head) continue;
        this.#numbers ??= numberSprites(this.rom);
        this.#numbers(sprites, popup, head, tick);
      }
      if (state.chain) {
        this.#chain ??= chainSprites(this.rom);
        this.#chain(sprites, state.chain, state.language, tick);
      }
      if (choices?.length) {
        this.#arrow ??= unfold(this.rom.file("data/bin/btarc.nsarc"))[29]?.()[0];
        if (!this.#arrow) throw Error("Missing target arrow");
        const colours = view(this.rom.file("data/bin/percol.bin"));
        const offsets = new Map<number, number>();
        for (const { target } of choices) offsets.set(target, (offsets.get(target) ?? 0) - 5);
        for (const { member, target } of choices) {
          const head = heads.get(target);
          const rig = state.actors.find((a) => a.id === member)?.rig;
          if (!head || !rig || !("look" in rig)) continue;
          const tint = colours.getUint16(36 + 76 * rig.look.colour + 15 * 4, true);
          const offset = offsets.get(target) ?? 0;
          sprites.draw("confirmed", this.#arrow, head.x + offset, head.y - 24, 0, 62, 31, tint);
          offsets.set(target, offset + 10);
        }
      }
      const { textures, entries } = sprites.finish();
      if (entries.length) {
        this.#overlays.show(screenDrawing(textures, ...entries));
        models.push(this.#overlays);
      }
    }
    const line = state.heldLine?.tick === tick ? state.heldLine.line : state.line;
    if (line && !rewards && !state.awards.length) {
      const drawing = battleLine(this.rom, this.#face, line, tick);
      if (drawing) {
        this.#message.show(drawing);
        models.push(this.#message);
      }
    }
    this.#world.draw(this.#empty, { scale, side }, models);
    const picture = rewards ?? this.#picture;
    picture.fade = transition
      ? transition.pages
        ? 0
        : transition.fade
      : this.scene.flash || openingFade(state, tick);
    const { texture } = this.#composer.compose(picture, this.#world.texture, {
      scale,
      side,
      isNarrow: false,
    });
    const part = { x: -side, y: 0, w: columns, h: 192 };
    const to = { ...part, x: 0 };
    const layers: Piece[] = [{ from: "main", part, to, light: 1, solid: 1, only: 0 }];
    let second: Screen | undefined;
    const notice =
      attributeWindow(this.rom, this.#notice, state, tick) ??
      experienceWindow(this.rom, this.#notice, state, tick);
    let upper: Screen | undefined;
    if (transition?.pages) {
      this.#rewardPage ??= new Composer(this.#gl, new LetterDrawer(this.#gl, this.#ink));
      let pages: ReturnType<BattleSkills["draw"]>;
      if (accolade && state.accolades) {
        const font = this.fonts[1];
        if (!font) throw Error("Missing accolade font");
        this.#accolades ??= new BattleAccolades(this.rom, font);
        pages = this.#accolades.draw(state, state.accolades, tick, transition.fade);
      } else if (state.skills) {
        this.#skills ??= new BattleSkills(this.rom, this.fonts);
        pages = this.#skills.draw(state, state.skills, tick, transition.fade);
      } else throw Error("Missing reward pages");
      upper = this.#rewardPage.compose(pages.upper, null, { scale, side, isNarrow: false });
      second = this.#commands.compose(pages.lower, null, { scale, side: 0, isNarrow: false });
      layers[0] = { from: "held", part, to, light: 0.35 * (1 + transition.fade / 16), solid: 1, only: 0 };
      placePages({ width: columns, pieces: layers }, true);
    } else if (notice) {
      layers.push(battleWindow(columns, notice.bounds, true));
      second = this.#commands.compose(notice.picture, null, { scale, side: 0, isNarrow: false });
    } else if (menu && menu.mode !== "waiting") {
      layers.push(...commandWindows({ width: columns, side }, menu, now));
      second = this.#commands.compose(menu.picture, null, { scale, side: 0, isNarrow: false });
    }
    this.#displayed = { width: columns, height: 192, pieces: layers };
    this.#presenter.present(this.#displayed, ({ from }) =>
      from === "second" && second
        ? { texture: second.texture, layers: this.#commands.layers, side: 0, scale }
        : from === "main" && upper && this.#rewardPage
          ? { texture: upper.texture, layers: this.#rewardPage.layers, side, scale }
          : { texture, layers: null, side, scale },
    );
    if (!("drawImage" in ctx)) return targets;
    ctx.save();
    ctx.drawImage(this.#canvas, 0, 0);
    ctx.beginPath();
    ctx.rect(x, y, columns * zoom, 192 * zoom);
    ctx.clip();
    const target = targets.find((t) => t.slot === selected);
    if (target) {
      ctx.lineJoin = "round";
      ctx.textAlign = "center";
      ctx.lineWidth = 2 * zoom;
      ctx.strokeStyle = "#000";
      ctx.font = `bold ${13 * zoom}px sans-serif`;
      ctx.fillStyle = "#ffdf41";
      const top = target.y - target.height / 2 - 3 * zoom;
      ctx.strokeText("▼", target.x, top);
      ctx.fillText("▼", target.x, top);
    }
    ctx.restore();
    return targets;
  }
}
