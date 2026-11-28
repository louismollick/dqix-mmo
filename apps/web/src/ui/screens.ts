/**
 * Draws the game's two screens into one desktop view: the top screen (the
 * field) as large as the window allows, the bottom screen (map, commands)
 * small in the bottom-right corner, where the mouse acts as the stylus.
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
  private readonly onDown: (e: PointerEvent) => void;
  private readonly onUp: () => void;

  /** Where the stylus is on the bottom screen (DS pixels), or null. */
  touch: { x: number; y: number } | null = null;

  constructor(private readonly canvas: HTMLCanvasElement) {
    const ctx = canvas.getContext("2d");
    this.src.width = 256;
    this.src.height = 384;
    const srcCtx = this.src.getContext("2d");
    if (!ctx || !srcCtx) throw new Error("no 2D canvas");
    this.ctx = ctx;
    this.srcCtx = srcCtx;
    this.onDown = (e) => {
      canvas.setPointerCapture(e.pointerId);
      this.pointer = { x: e.offsetX * devicePixelRatio, y: e.offsetY * devicePixelRatio };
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

  /** @param screen 256x384 pixels, 0x00RRGGBB. */
  draw(screen: Uint32Array) {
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
    const tw = 256 * scale;
    const th = 192 * scale;
    ctx.drawImage(this.src, 0, 0, 256, 192, (w - tw) / 2, (h - th) / 2, tw, th);
    const bs = Math.max(1, Math.min(scale / 2.5, 2.5));
    this.bottom = { x: w - 256 * bs - 8, y: h - 192 * bs - 8, w: 256 * bs, h: 192 * bs };
    ctx.globalAlpha = 0.9;
    ctx.drawImage(this.src, 0, 192, 256, 192, this.bottom.x, this.bottom.y, this.bottom.w, this.bottom.h);
    ctx.globalAlpha = 1;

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
