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
 * game's own windows moved over the field) runs in the browser.
 */
export class Screens {
  private readonly ctx: CanvasRenderingContext2D;
  private readonly src = document.createElement("canvas");
  private readonly srcCtx: CanvasRenderingContext2D;
  private readonly img = new ImageData(256, 384);
  private readonly px = new Uint32Array(this.img.data.buffer);
  private bottom = { x: 0, y: 0, w: 0, h: 0 };
  private pointer: { x: number; y: number } | null = null;
  /** Where the nameplates were drawn last frame (canvas pixels). */
  private plates: Array<{ id: PlayerId; x: number; y: number; w: number; h: number }> = [];
  private readonly onDown: (e: PointerEvent) => void;
  private readonly onUp: () => void;

  /** Where the stylus is on the bottom screen (DS pixels), or null. */
  touch: { x: number; y: number } | null = null;
  /** A click on a Ghost's nameplate (at that point of the page). */
  onPlate: ((id: PlayerId, at: { x: number; y: number }) => void) | null = null;

  constructor(private readonly canvas: HTMLCanvasElement) {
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
   */
  draw(screen: Uint32Array, labels: readonly NameLabel[] = []) {
    for (let i = 0; i < screen.length; i++) {
      const p = screen[i] ?? 0;
      this.px[i] = 0xff000000 | ((p & 0xff) << 16) | (p & 0xff00) | ((p >> 16) & 0xff);
    }
    this.srcCtx.putImageData(this.img, 0, 0);

    const c = this.canvas;
    const w = Math.round(c.clientWidth * devicePixelRatio);
    const h = Math.round(c.clientHeight * devicePixelRatio);
    if (c.width !== w || c.height !== h) {
      c.width = w;
      c.height = h;
    }
    const ctx = this.ctx;
    ctx.imageSmoothingEnabled = false;
    ctx.fillStyle = "#000";
    ctx.fillRect(0, 0, w, h);
    const scale = Math.min(w / 256, h / 192);
    const big = { x: (w - 256 * scale) / 2, y: (h - 192 * scale) / 2, w: 256 * scale, h: 192 * scale };
    const ss = Math.max(1, Math.min(scale / 2.5, 2.5));
    const small = { x: w - 256 * ss - 8, y: h - 192 * ss - 8, w: 256 * ss, h: 192 * ss };
    this.bottom = big;
    ctx.drawImage(this.src, 0, 192, 256, 192, big.x, big.y, big.w, big.h);
    ctx.globalAlpha = 0.9;
    ctx.drawImage(this.src, 0, 0, 256, 192, small.x, small.y, small.w, small.h);
    ctx.globalAlpha = 1;

    ctx.textAlign = "center";
    ctx.textBaseline = "bottom";
    ctx.strokeStyle = "#000";
    ctx.fillStyle = "#fff";
    ctx.lineJoin = "round";
    this.plates = [];
    for (const l of labels) {
      if (l.x < 0 || l.x >= 256 || l.y < 0 || l.y >= 384 || l.y % 192 < 8) continue; // off its screen
      const r = l.y >= 192 ? big : small;
      const k = r.w / 256;
      ctx.font = `${Math.max(11, Math.round(k * 6))}px ui-sans-serif, system-ui, sans-serif`;
      ctx.lineWidth = Math.max(2, k);
      const x = r.x + l.x * k;
      const y = r.y + (l.y % 192) * k;
      ctx.strokeText(l.name, x, y);
      ctx.fillText(l.name, x, y);
      const size = Number.parseInt(ctx.font, 10);
      const w = ctx.measureText(l.name).width + 8;
      this.plates.push({ id: l.id, x: x - w / 2, y: y - size - 4, w, h: size + 6 });
    }

    const p = this.pointer;
    const b = this.bottom;
    this.touch =
      p && p.x >= b.x && p.y >= b.y && p.x < b.x + b.w && p.y < b.y + b.h
        ? { x: Math.floor(((p.x - b.x) / b.w) * 256), y: Math.floor(((p.y - b.y) / b.h) * 192) }
        : null;
  }

  dispose() {
    this.canvas.removeEventListener("pointerdown", this.onDown);
    this.canvas.removeEventListener("pointerup", this.onUp);
    this.canvas.removeEventListener("pointercancel", this.onUp);
  }
}
