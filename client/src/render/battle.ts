import type { Rom } from "@dqix/rom/rom";
import { type BattlePlayback, popupTicks } from "../game/battle/player.ts";
import { BattleScene } from "../game/battle/scene.ts";
import { battleViewport, projectTarget, type Target } from "../game/battle/targets.ts";
import { member, strings } from "../game/menu-data.ts";
import { characterOf } from "./fonts.ts";
import { Polygons } from "./geometry.ts";
import { GhostModel } from "./ghost.ts";
import { Memory } from "./memory.ts";
import { World } from "./world.ts";

function lines(text: string) {
  // Formatting and wait tokens are little-endian pairs ending in ff.
  return text
    .replace(/.\xff/gs, (token) => ([2, 10].includes(token.charCodeAt(0)) ? "\n" : ""))
    .replace(/<[^<>]+>/g, (tag) => characterOf(tag) || tag)
    .trim();
}

type Canvas = OffscreenCanvasRenderingContext2D | CanvasRenderingContext2D;

/** Standalone battle surface. It only receives local assets and playback state. */
export class BattleView {
  readonly #canvas = new OffscreenCanvas(1, 1);
  readonly #gl;
  readonly #world;
  readonly #scene;
  readonly #models: GhostModel[] = [];
  readonly #empty = new Polygons();
  readonly #memory = new Memory();
  #language = 0;
  #experience: { title: string; format: string } | undefined;
  constructor(private readonly rom: Rom) {
    const gl = this.#canvas.getContext("webgl2", { alpha: false, antialias: false });
    if (!gl) throw Error("Battle view requires WebGL 2");
    this.#gl = gl;
    this.#scene = new BattleScene(rom);
    const memory = this.#memory;
    memory.tables.halves[0x24 >> 1] = 0x7fff;
    this.#world = new World(gl, memory);
  }

  draw(ctx: Canvas, state: BattlePlayback, tick: number, selected?: number) {
    const { width, height } = ctx.canvas;
    const viewport = battleViewport(width, height);
    const { side, columns, scale, zoom, x, y } = viewport;
    const gl = this.#gl;
    if (this.#canvas.width !== columns * scale || this.#canvas.height !== 192 * scale) {
      this.#canvas.width = columns * scale;
      this.#canvas.height = 192 * scale;
    }
    const targets: Target[] = [];
    const pieces = this.#scene.frame(state, tick);
    const models = pieces.map(({ drawing, actor }, i) => {
      this.#models[i] ??= new GhostModel(gl);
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
    this.#world.draw(this.#empty, { scale, side }, models);
    const screen = this.#world.screen;
    if (!screen) throw Error("Incomplete battle scene");
    gl.bindFramebuffer(gl.READ_FRAMEBUFFER, screen.framebuffer);
    gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER, null);
    gl.disable(gl.SCISSOR_TEST);
    gl.blitFramebuffer(
      0,
      0,
      screen.width,
      screen.height,
      0,
      0,
      screen.width,
      screen.height,
      gl.COLOR_BUFFER_BIT,
      gl.NEAREST,
    );
    ctx.save();
    ctx.fillStyle = "#000";
    ctx.fillRect(0, 0, width, height);
    ctx.drawImage(this.#canvas, x, y, columns * zoom, 192 * zoom);
    ctx.beginPath();
    ctx.rect(x, y, columns * zoom, 192 * zoom);
    ctx.clip();
    for (const { shadow } of pieces) {
      if (!shadow) continue;
      ctx.save();
      ctx.translate(x + (shadow.x + side) * zoom, y + shadow.y * zoom);
      ctx.scale(shadow.radius * zoom, shadow.radius * zoom * 0.26);
      const fade = ctx.createRadialGradient(0, 0, 0, 0, 0, 1);
      fade.addColorStop(0, "rgba(0,0,0,0.46)");
      fade.addColorStop(1, "rgba(0,0,0,0)");
      ctx.fillStyle = fade;
      ctx.fillRect(-1, -1, 2, 2);
      ctx.restore();
    }
    const hit = state.impact;
    if (hit?.amount && tick - hit.tick < 32) {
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
        if (p.target !== target.id || age < 0 || age >= popupTicks) continue;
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
    if (state.line) {
      const boxed = !!state.awards.length;
      const elapsed = Math.max(0, tick - state.line.tick);
      const text = lines(state.line.text).slice(
        0,
        boxed ? Math.floor(elapsed / 2) : Math.max(0, elapsed - 3) * 2,
      );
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
        h = Math.max(boxed ? 4 : 2, rows.length) * line + 14 * zoom;
      const top = y + 188 * zoom - h;
      if (boxed) {
        ctx.fillStyle = "rgba(0,0,0,0.72)";
        ctx.strokeStyle = "white";
        ctx.lineWidth = Math.max(1, zoom);
        ctx.beginPath();
        ctx.roundRect(left, top, w, h, 4 * zoom);
        ctx.fill();
        ctx.stroke();
      }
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
