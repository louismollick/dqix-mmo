import type { PlayerId } from "@dqix-mmo/protocol";
import type { NameLabel } from "../game/ghosts";

/**
 * Draws the game's two screens into one desktop view: the bottom screen
 * (DQIX's field, and the touch screen) as large as the window allows, where
 * the mouse acts as the stylus, and the top screen (the map) small in the
 * bottom-right corner. Ghosts' names go over whichever screen they are on;
 * clicking one calls `onPlate` instead of touching the screen.
 *
 * This is the stopgap layout until the engine's single-screen mode (the
 * game's own windows moved over the field) runs in the browser. With the
 * engine's GPU renderer on (`glCanvas`, Enhanced mode) the engine draws the
 * screens itself and this canvas only carries the nameplates over them.
 */
/**
 * Where a screen is shown, in canvas pixels, and which DS columns it shows:
 * from `off` over `cols` columns of a picture whose DS x 0 is at `side`
 * (widescreen: the 3D screen shows x -side..256+side). `w` 0: not shown.
 */
type Shown = { x: number; y: number; w: number; h: number; off: number; cols: number; side: number };
const NONE: Shown = { x: 0, y: 0, w: 0, h: 0, off: 0, cols: 256, side: 0 };
export class Screens {
  private readonly ctx: CanvasRenderingContext2D;
  private readonly src = document.createElement("canvas");
  private readonly srcCtx: CanvasRenderingContext2D;
  private readonly img = new ImageData(256, 384);
  private readonly px = new Uint32Array(this.img.data.buffer);
  private bottom: Shown = NONE;
  private pointer: { x: number; y: number } | null = null;
  /** Where the nameplates were drawn last frame (canvas pixels). */
  private plates: Array<{ id: PlayerId; x: number; y: number; w: number; h: number }> = [];
  private readonly onDown: (e: PointerEvent) => void;
  private readonly onUp: () => void;

  /** Where the stylus is on the bottom screen (DS pixels), or null. */
  touch: { x: number; y: number } | null = null;
  /** A click on a Ghost's nameplate (at that point of the page). */
  onPlate: ((id: PlayerId, at: { x: number; y: number }) => void) | null = null;

  constructor(
    private readonly canvas: HTMLCanvasElement,
    private readonly glCanvas: HTMLCanvasElement | null = null,
  ) {
    const ctx = canvas.getContext("2d");
    this.src.width = 256;
    this.src.height = 384;
    const srcCtx = this.src.getContext("2d");
    if (!ctx || !srcCtx) throw new Error("no 2D canvas");
    this.ctx = ctx;
    this.srcCtx = srcCtx;
    this.onDown = (e) => {
      const at = { x: e.offsetX * devicePixelRatio, y: e.offsetY * devicePixelRatio };
      const plate = this.plates.find(
        (r) => at.x >= r.x && at.x < r.x + r.w && at.y >= r.y && at.y < r.y + r.h,
      );
      if (plate && this.onPlate) return this.onPlate(plate.id, { x: e.clientX, y: e.clientY });
      canvas.setPointerCapture(e.pointerId);
      this.pointer = at;
      canvas.onpointermove = (m) => {
        this.pointer = { x: m.offsetX * devicePixelRatio, y: m.offsetY * devicePixelRatio };
      };
    };
    this.onUp = () => {
      this.pointer = null;
      canvas.onpointermove = null;
    };
    canvas.addEventListener("pointerdown", this.onDown);
    canvas.addEventListener("pointerup", this.onUp);
    canvas.addEventListener("pointercancel", this.onUp);
  }

  /**
   * @param screen 256x384 pixels, 0x00RRGGBB.
   * @param labels Ghosts' names, centred above their point (in the 256x384 picture of both screens).
   * @param layout Enhanced mode: the engine drew the screens on the GPU canvas, here (engine/runtime/web_gl.c dqix_gl_layout).
   */
  draw(screen: Uint32Array, labels: readonly NameLabel[] = [], layout: Float32Array | null = null) {
    const c = this.canvas;
    const w = Math.round(c.clientWidth * devicePixelRatio);
    const h = Math.round(c.clientHeight * devicePixelRatio);
    for (const el of [c, this.glCanvas]) {
      if (el && (el.width !== w || el.height !== h)) {
        el.width = w;
        el.height = h;
      }
    }
    const ctx = this.ctx;
    let top: Shown;
    if (layout) {
      const shown = (i: number): Shown => ({
        x: layout[i] ?? 0,
        y: layout[i + 1] ?? 0,
        w: layout[i + 2] ?? 0,
        h: layout[i + 3] ?? 0,
        off: layout[i + 4] ?? 0,
        cols: layout[i + 5] ?? 256,
        side: layout[13] ?? 0,
      });
      top = shown(0);
      this.bottom = shown(6);
      ctx.clearRect(0, 0, w, h);
    } else {
      for (let i = 0; i < screen.length; i++) {
        const p = screen[i] ?? 0;
        this.px[i] = 0xff000000 | ((p & 0xff) << 16) | (p & 0xff00) | ((p >> 16) & 0xff);
      }
      this.srcCtx.putImageData(this.img, 0, 0);
      ctx.imageSmoothingEnabled = false;
      ctx.fillStyle = "#000";
      ctx.fillRect(0, 0, w, h);
      const scale = Math.min(w / 256, h / 192);
      const ss = Math.max(1, Math.min(scale / 2.5, 2.5));
      const big = {
        ...NONE,
        x: (w - 256 * scale) / 2,
        y: (h - 192 * scale) / 2,
        w: 256 * scale,
        h: 192 * scale,
      };
      top = { ...NONE, x: w - 256 * ss - 8, y: h - 192 * ss - 8, w: 256 * ss, h: 192 * ss };
      this.bottom = big;
      ctx.drawImage(this.src, 0, 192, 256, 192, big.x, big.y, big.w, big.h);
      ctx.globalAlpha = 0.9;
      ctx.drawImage(this.src, 0, 0, 256, 192, top.x, top.y, top.w, top.h);
      ctx.globalAlpha = 1;
    }

    ctx.textAlign = "center";
    ctx.textBaseline = "bottom";
    ctx.strokeStyle = "#000";
    ctx.fillStyle = "#fff";
    ctx.lineJoin = "round";
    this.plates = [];
    for (const l of labels) {
      const r = l.y >= 192 ? this.bottom : top;
      if (!r.w || l.y < 0 || l.y >= 384 || l.y % 192 < 8) continue; // off its screen
      const k = r.w / r.cols;
      const x = r.x + (l.x + r.side - r.off) * k;
      if (x < r.x || x >= r.x + r.w) continue;
      ctx.font = `${Math.max(11, Math.round(k * 6))}px ui-sans-serif, system-ui, sans-serif`;
      ctx.lineWidth = Math.max(2, k);
      const y = r.y + (l.y % 192) * k;
      ctx.strokeText(l.name, x, y);
      ctx.fillText(l.name, x, y);
      const size = Number.parseInt(ctx.font, 10);
      const w = ctx.measureText(l.name).width + 8;
      this.plates.push({ id: l.id, x: x - w / 2, y: y - size - 4, w, h: size + 6 });
    }

    // (Enhanced: windows the engine moved aren't mapped back yet, nor the battle HUD's panels)
    const p = this.pointer;
    const b = this.bottom;
    const tx = p && b.w ? Math.floor(((p.x - b.x) / b.w) * b.cols + b.off - b.side) : -1;
    this.touch =
      p && p.y >= b.y && p.y < b.y + b.h && tx >= 0 && tx < 256
        ? { x: tx, y: Math.floor(((p.y - b.y) / b.h) * 192) }
        : null;
  }

  dispose() {
    this.canvas.removeEventListener("pointerdown", this.onDown);
    this.canvas.removeEventListener("pointerup", this.onUp);
    this.canvas.removeEventListener("pointercancel", this.onUp);
  }
}
