import { GLYPH_SIZE, glyphTextures } from "@dqix/rom/glyph";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { GLYPH } from "@dqix/wire/commands";
import { PALETTES } from "@dqix/wire/ghost";
import type { Textures } from "@dqix/wire/textures";
import { chainSprites } from "../game/battle/chain.ts";
import { numberSprites } from "../game/battle/numbers.ts";
import { type BattlePlayback, openingFade, popupTicks } from "../game/battle/player.ts";
import { BattleScene } from "../game/battle/scene.ts";
import { screenDrawing } from "../game/battle/stage.ts";
import { battleViewport, projectTarget, type Target } from "../game/battle/targets.ts";
import type { BattleWindows } from "../game/battle-menu.ts";
import { SpeechFont } from "../game/dialogue.ts";
import { member, strings } from "../game/menu-data.ts";
import { Composer, type Screen } from "./compose.ts";
import { FlatPicture, HOW } from "./flat.ts";
import { characterOf, type GameFont } from "./fonts.ts";
import { Polygons } from "./geometry.ts";
import { GhostModel } from "./ghost.ts";
import { Ink, LetterDrawer } from "./ink.ts";
import { commandWindows, type Piece } from "./layout.ts";
import { Fonts } from "./letters.ts";
import { Memory } from "./memory.ts";
import { Presenter } from "./present.ts";
import { Sprites } from "./sprite.ts";
import { World } from "./world.ts";

function lines(text: string) {
  // Formatting and wait tokens are little-endian pairs ending in ff.
  return text
    .replace(/.\xff/gs, (token) => ([2, 10].includes(token.charCodeAt(0)) ? "\n" : ""))
    .replace(/<[^<>]+>/g, (tag) => characterOf(tag) || tag)
    .trim();
}

// Opening messages type two characters per update. Fast action messages
// process sixteen at a time but stay hidden until the page is complete.
function battleLine(rom: Rom, face: SpeechFont, line: NonNullable<BattlePlayback["line"]>, tick: number) {
  const updates = Math.floor((tick - line.tick - 1) / 2);
  if (updates <= 0) return;
  const body = line.text.replace(/.\xff/gs, (m) => ([2, 10].includes(m.charCodeAt(0)) ? "\n" : ""));
  const fast = line.key !== null;
  if (fast && face.glyphs(body).length > updates * 16) return;
  const rows: string[] = [];
  for (const paragraph of body.split("\n")) {
    let row = "";
    for (const word of paragraph.split(" ")) {
      const next = row ? `${row} ${word}` : word;
      if (row && face.line(next, 0, 0).width > 252 - 24) {
        rows.push(row);
        row = word;
      } else row = next;
    }
    rows.push(row);
  }
  // The texture contains the glyph's own left bearing.
  const page = face.line(rows.join("\n"), 14, 154, "cell").letters;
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
  readonly #canvas = new OffscreenCanvas(1, 1);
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
  readonly #scene;
  readonly #models: GhostModel[] = [];
  readonly #empty = new Polygons();
  readonly #memory = new Memory();
  #language = 0;
  #experience: { title: string; format: string } | undefined;
  constructor(
    private readonly rom: Rom,
    fonts: readonly GameFont[],
    private readonly mostScale = 4,
  ) {
    const gl = this.#canvas.getContext("webgl2", { alpha: false, antialias: false });
    if (!gl) throw Error("Battle view requires WebGL 2");
    this.#gl = gl;
    const font = fonts[1];
    if (!font) throw Error("Missing battle message font");
    this.#face = new SpeechFont(rom.file("data/pack_lv5/fi_me.bin"), font);
    const ink = new Ink(new Fonts(fonts));
    this.#overlays = new GhostModel(gl);
    this.#message = new GhostModel(gl, ink);
    this.#commands = new Composer(gl, new LetterDrawer(gl, ink));
    this.#presenter = new Presenter(gl);
    this.#composer = new Composer(gl);
    this.#picture.front.fill((HOW.WORLD << 24) | 0x3e3e3e);
    this.#scene = new BattleScene(rom);
    const memory = this.#memory;
    memory.tables.halves[0x24 >> 1] = 0x7fff;
    this.#world = new World(gl, memory);
  }

  draw(
    ctx: Canvas,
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
    const pieces = this.#scene.frame(state, tick);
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
    const light = this.#scene.lighting;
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
    if (line && !state.awards.length) {
      const drawing = battleLine(this.rom, this.#face, line, tick);
      if (drawing) {
        this.#message.show(drawing);
        models.push(this.#message);
      }
    }
    this.#world.draw(this.#empty, { scale, side }, models);
    this.#picture.fade = this.#scene.flash || openingFade(state, tick);
    const { texture } = this.#composer.compose(this.#picture, this.#world.texture, {
      scale,
      side,
      isNarrow: false,
    });
    const part = { x: -side, y: 0, w: columns, h: 192 };
    const to = { ...part, x: 0 };
    const layers: Piece[] = [{ from: "main", part, to, light: 1, solid: 1, only: 0 }];
    let second: Screen | undefined;
    if (menu && menu.mode !== "waiting") {
      layers.push(...commandWindows({ width: columns, side }, menu, now));
      second = this.#commands.compose(menu.picture, null, { scale, side: 0, isNarrow: false });
    }
    this.#presenter.present({ width: columns, height: 192, pieces: layers }, ({ from }) =>
      from === "second" && second
        ? { texture: second.texture, layers: this.#commands.layers, side: 0, scale }
        : { texture, layers: null, side, scale },
    );
    ctx.save();
    ctx.drawImage(this.#canvas, 0, 0);
    ctx.beginPath();
    ctx.rect(x, y, columns * zoom, 192 * zoom);
    ctx.clip();
    const hit = state.impact;
    if (hit?.amount && !heads.has(hit.target) && tick - hit.tick < 32) {
      ctx.fillStyle = "rgba(0,0,0,0.27)";
      ctx.fillRect(x, y, columns * zoom, 192 * zoom);
    }
    ctx.lineJoin = "round";
    ctx.textAlign = "center";
    ctx.lineWidth = 2 * zoom;
    ctx.strokeStyle = "#000";
    const label = (text: string, x: number, y: number, colour: string, size: number) => {
      ctx.font = `bold ${size * zoom}px sans-serif`;
      ctx.fillStyle = colour;
      ctx.strokeText(text, x, y);
      ctx.fillText(text, x, y);
    };
    for (const target of targets) {
      const head = target.y - target.height / 2;
      if (target.slot === selected) label("▼", target.x, head - 3 * zoom, "#ffdf41", 13);
      let stack = 0;
      for (const p of state.popups) {
        const age = tick - p.tick;
        if (heads.has(p.target) || p.target !== target.id || age < 0 || age >= popupTicks) continue;
        const colour = ["#ff8735", "#ffc456", "#7cff76", "#73dfff", "#fff"][p.style] ?? "#fff";
        const lift = 14 + Math.sin(Math.min(age / 18, 1) * Math.PI) * 6;
        const direction = head - y < 72 * zoom ? 1 : -1;
        const first = Math.min(y + 168 * zoom, Math.max(y + 18 * zoom, head - lift * zoom));
        const cy = first + direction * stack++ * 25 * zoom;
        if (age < 36 && p.style < 2) {
          ctx.beginPath();
          for (let i = 0; i < 24; i++) {
            const angle = (i * Math.PI) / 12;
            const size = (i % 2 ? 9 : 16) * zoom * Math.min(1, (age + 1) / 6);
            ctx.lineTo(target.x + Math.cos(angle) * size, cy + Math.sin(angle) * size);
          }
          ctx.fillStyle = "#ffcb42";
          ctx.fill();
        }
        if (age >= 5) label(String(p.value), target.x, cy + 5 * zoom, colour, 14);
      }
    }
    const rewards = state.awards.filter((a) => a.reward === "xp");
    if (rewards.length > 1 && state.awards.at(-1)?.reward === "xp") {
      if (!this.#experience || this.#language !== state.language) {
        this.#language = state.language;
        const text = strings(member(this.rom, "data/bin/menu/str_btl.gp2", [2, 1, 3, 0, 4], state.language));
        this.#experience = { title: lines(text(0x75f8)), format: text(0x75f9) };
      }
      const { title, format } = this.#experience;
      const left = width / 2 - 95 * zoom,
        top = y + 6 * zoom;
      const gap = 19 * zoom;
      ctx.save();
      ctx.fillStyle = "rgba(0,0,0,0.64)";
      ctx.strokeStyle = "#fff";
      ctx.lineWidth = zoom;
      ctx.beginPath();
      ctx.roundRect(left, top, 190 * zoom, gap * (rewards.length + 1), 4 * zoom);
      ctx.fill();
      ctx.stroke();
      ctx.beginPath();
      ctx.moveTo(left, top + gap);
      ctx.lineTo(left + 190 * zoom, top + gap);
      ctx.stroke();
      ctx.fillStyle = "#fff";
      ctx.font = `600 ${10 * zoom}px Nunito,sans-serif`;
      ctx.fillText(title, width / 2, top + 13 * zoom);
      for (const [i, reward] of rewards.entries()) {
        if (tick - reward.tick < 6 * i) break;
        const actor = state.actors.find((a) => a.id === reward.recipient);
        const row = top + gap * (i + 1) + 13 * zoom;
        ctx.textAlign = "left";
        ctx.fillText(actor?.name ?? "", left + 8 * zoom, row);
        ctx.textAlign = "right";
        const amount = format
          .replace("<val_2>", String(reward.amount))
          .replace(/<W=\d+>/g, " ")
          .replace(/<(?:X=[^>]+|DEF_ART_TARGET)>/g, "");
        ctx.fillText(lines(amount), left + 180 * zoom, row);
      }
      ctx.restore();
    }
    if (state.line && state.awards.length) {
      const elapsed = Math.max(0, tick - state.line.tick);
      const text = lines(state.line.text).slice(0, Math.floor(elapsed / 2));
      if (!text) {
        ctx.restore();
        return targets;
      }
      const w = Math.min(250 * zoom, width - 8),
        left = (width - w) / 2;
      ctx.font = `500 ${Math.max(14, 10 * zoom)}px Merriweather, serif`;
      ctx.textAlign = "left";
      const rows: string[] = [];
      for (const paragraph of text.split("\n")) {
        let row = "";
        for (const word of paragraph.split(" ")) {
          if (row && ctx.measureText(`${row} ${word}`).width > w - 20 * zoom) {
            rows.push(row);
            row = "";
          }
          row = row ? `${row} ${word}` : word;
        }
        rows.push(row);
      }
      const line = Math.max(18, 13 * zoom),
        h = Math.max(4, rows.length) * line + 14 * zoom;
      const top = y + 188 * zoom - h;
      ctx.fillStyle = "rgba(0,0,0,0.72)";
      ctx.strokeStyle = "white";
      ctx.lineWidth = Math.max(1, zoom);
      ctx.beginPath();
      ctx.roundRect(left, top, w, h, 4 * zoom);
      ctx.fill();
      ctx.stroke();
      ctx.fillStyle = "white";
      ctx.shadowColor = "#000";
      ctx.shadowBlur = zoom;
      for (const [i, row] of rows.entries())
        ctx.fillText(row, left + 9 * zoom, top + 5 * zoom + (i + 1) * line);
    }
    ctx.restore();
    return targets;
  }
}
