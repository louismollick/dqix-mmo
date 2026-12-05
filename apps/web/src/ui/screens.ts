import type { PlayerId } from "@dqix-mmo/protocol";
import type { NameLabel } from "../game/ghosts";
import { touchMode } from "../game/touch";
import { gamePoint } from "./turn";

/**
 * The canvas over the game: Ghosts' nameplates, and the mouse. Clicking a
 * nameplate calls `onPlate` instead of touching the screen. A finger only
 * picks nameplates: on a touch screen the touch controls play the game
 * (game/touch.ts), so a stray thumb never presses the game's screen.
 *
 * Enhanced (the engine's GPU renderer, engine/runtime/web_gl.c): the engine
 * draws the screens into its canvas under this one, and maps the mouse
 * (`pointer`) to the touch screen itself. Classic (or no WebGL2): this canvas
 * draws both screens, the bottom one (DQIX's field, and the touch screen) as
 * large as the window allows and the top one (the map) small in the
 * bottom-right corner (in portrait: above the big one, clear of the chat;
 * on a touch screen top right, clear of the buttons),
 * and `touch` is where the mouse is on the bottom one.
 */
/**
 * Where a screen is shown, in canvas pixels, and which DS columns it shows:
 * from `off` over `cols` columns of a picture whose DS x 0 is at `side`
 * (widescreen: the 3D screen shows x -side..256+side). `w` 0: not shown.
 */
type Shown = { x: number; y: number; w: number; h: number; off: number; cols: number; side: number };
const NONE: Shown = { x: 0, y: 0, w: 0, h: 0, off: 0, cols: 256, side: 0 };
/** Frames without a nameplate before Enhanced's canvas here lets its pixels go (one flickering at the edge doesn't reallocate it). */
const BARE_AFTER = 60;
export class Screens {
  private readonly ctx: CanvasRenderingContext2D;
  private readonly src = document.createElement("canvas");
  private readonly srcCtx: CanvasRenderingContext2D;
  private readonly img = new ImageData(256, 384);
  private readonly px = new Uint32Array(this.img.data.buffer);
  private bottom: Shown = NONE;
  /** Frames drawn in a row without a nameplate. */
  private unlabeled = 0;
  /** The top screen as last drawn, and whether the GPU drew both (Enhanced) or this page (Classic). */
  private top: Shown = NONE;
  private gpu = false;
  private down: { x: number; y: number } | null = null;
  /** Where the nameplates were drawn last frame (canvas pixels). */
  private plates: Array<{ id: PlayerId; x: number; y: number; w: number; h: number }> = [];
  private readonly onDown: (e: PointerEvent) => void;
  private readonly onUp: () => void;
  private readonly onHover: (e: PointerEvent) => void;

  /** Where the mouse is pressed on the canvas (canvas pixels), or null. */
  get pointer(): { x: number; y: number } | null {
    return this.down;
  }
  /** Classic: where the screens are drawn here (canvas pixels: the big one, then the top one), for the HUD to keep clear of. */
  classicScreens: { x: number; y: number; w: number; h: number }[] = [];
  /** Classic: where the stylus is on the bottom screen as drawn here (DS pixels), or null. */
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
    /** The nameplate at a point of the page (the canvas fills the game's page), if one is clickable there. */
    const plateAt = (page: { x: number; y: number }) => {
      if (!this.onPlate) return undefined;
      const at = { x: page.x * devicePixelRatio, y: page.y * devicePixelRatio };
      return this.plates.find((r) => at.x >= r.x && at.x < r.x + r.w && at.y >= r.y && at.y < r.y + r.h);
    };
    this.onDown = (e) => {
      const page = gamePoint(e.clientX, e.clientY);
      const plate = plateAt(page);
      if (plate && this.onPlate) return this.onPlate(plate.id, page);
      const at = { x: page.x * devicePixelRatio, y: page.y * devicePixelRatio };
      if (e.pointerType === "touch") return;
      canvas.setPointerCapture(e.pointerId);
      this.down = at;
      canvas.onpointermove = (m) => {
        this.down = { x: m.offsetX * devicePixelRatio, y: m.offsetY * devicePixelRatio };
      };
    };
    this.onUp = () => {
      this.down = null;
      canvas.onpointermove = null;
    };
    // a nameplate opens a Hero card: the mouse shows it can be clicked
    this.onHover = (e) => {
      if (e.pointerType === "mouse")
        canvas.style.cursor = plateAt(gamePoint(e.clientX, e.clientY)) ? "pointer" : "";
    };
    canvas.addEventListener("pointermove", this.onHover);
    canvas.addEventListener("pointerdown", this.onDown);
    canvas.addEventListener("pointerup", this.onUp);
    canvas.addEventListener("pointercancel", this.onUp);
  }

  /**
   * @param screen 256x384 pixels, 0x00RRGGBB.
   * @param labels Ghosts' names, centred above their point (in the 256x384 picture of both screens).
   * @param layout Enhanced: the engine drew the screens on the GPU canvas, here (engine/runtime/web_gl.c dqix_gl_layout).
   */
  draw(screen: Uint32Array, labels: readonly NameLabel[] = [], layout: Float32Array | null = null) {
    const c = this.canvas;
    // Enhanced draws nothing here but nameplates: BARE_AFTER frames after the last one, the canvas has no pixels at
    // all (a canvas the size of the window, at the screen's density, is tens of MB here and in the GPU's process)
    this.unlabeled = labels.length ? 0 : this.unlabeled + 1;
    const bare = layout && this.unlabeled > BARE_AFTER;
    const w = bare ? 0 : Math.round(c.clientWidth * devicePixelRatio);
    const h = bare ? 0 : Math.round(c.clientHeight * devicePixelRatio);
    if (c.width !== w || c.height !== h) {
      c.width = w;
      c.height = h;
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
      if (!bare) ctx.clearRect(0, 0, w, h);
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
      // the top screen small in the bottom right corner; in portrait, above the big one where
      // there is room (as on the DS), so the chat along the bottom stays clear of it; on touch,
      // top right (the buttons are bottom right)
      const above = big.y >= 192 * ss + 16;
      top = {
        ...NONE,
        x: w - 256 * ss - 8,
        y: above ? big.y - 192 * ss - 8 : touchMode.get() ? 8 : h - 192 * ss - 8,
        w: 256 * ss,
        h: 192 * ss,
      };
      this.bottom = big;
      ctx.drawImage(this.src, 0, 192, 256, 192, big.x, big.y, big.w, big.h);
      ctx.globalAlpha = 0.9;
      ctx.drawImage(this.src, 0, 0, 256, 192, top.x, top.y, top.w, top.h);
      ctx.globalAlpha = 1;
      this.classicScreens = [big, top].map(({ x, y, w, h }) => ({ x, y, w, h }));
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
      const size = Math.max(11, Math.round(k * 6));
      ctx.font = `800 ${size}px "Nunito Variable", ui-sans-serif, system-ui, sans-serif`;
      ctx.lineWidth = Math.max(2, k);
      const y = r.y + (l.y % 192) * k;
      ctx.strokeText(l.name, x, y);
      ctx.fillText(l.name, x, y);
      let w = ctx.measureText(l.name).width + 8;
      let h = size + 6;
      // The title above the name, smaller, in the titles' colour (styles.css --color-title).
      if (l.title) {
        const small = Math.max(10, Math.round(size * 0.8));
        ctx.font = `800 ${small}px "Nunito Variable", ui-sans-serif, system-ui, sans-serif`;
        ctx.fillStyle = "#8fd6ff";
        ctx.strokeText(l.title, x, y - size - 1);
        ctx.fillText(l.title, x, y - size - 1);
        ctx.fillStyle = "#fff";
        w = Math.max(w, ctx.measureText(l.title).width + 8);
        h += small + 1;
      }
      this.plates.push({ id: l.id, x: x - w / 2, y: y - h + 2, w, h });
    }

    this.top = top;
    this.gpu = !!layout;
    const p = this.down;
    const b = this.bottom;
    this.touch =
      !layout && p && p.x >= b.x && p.y >= b.y && p.x < b.x + b.w && p.y < b.y + b.h
        ? { x: Math.floor(((p.x - b.x) / b.w) * 256), y: Math.floor(((p.y - b.y) / b.h) * 192) }
        : null;
  }

  /**
   * Draws the Hero, as just drawn, into `out` (3:4): around `box`
   * (dqix_hero_box: on, x, above the head, the feet, in the 256x384 picture),
   * from the GPU's canvas `gl` in Enhanced, else from the DS's own pixels.
   * False when the Hero isn't wholly in view on one screen.
   */
  portrait(box: Int32Array, gl: HTMLCanvasElement, out: HTMLCanvasElement): boolean {
    const [on = 0, x = 0, head = 0, feet = 0] = box;
    const tall = feet - head;
    if (!on || tall < 16) return false;
    // from just above the head (its nameplate's point) to just below the feet, 3:4 around the Hero
    const h = tall * 1.08;
    const w = (h * out.width) / out.height;
    const top = (head % 192) - tall * 0.02;
    const left = x - w / 2;
    const r = feet >= 192 ? this.bottom : this.top;
    if (top < 0 || top + h > 192) return false;
    // within what this screen shows (Enhanced: its columns of the widened picture; none when not shown)
    if (
      this.gpu
        ? !r.w || left + r.side < r.off || left + w + r.side > r.off + r.cols
        : left < 0 || left + w > 256
    )
      return false;
    const c = out.getContext("2d");
    if (!c) return false;
    c.imageSmoothingQuality = "high";
    if (this.gpu) {
      const k = r.w / r.cols;
      const at = glPixels(gl, r.x + (left + r.side - r.off) * k, r.y + top * k, w * k, h * k);
      if (!at) return false;
      c.drawImage(at.canvas, at.dx, at.dy, at.w, at.h, 0, 0, out.width, out.height);
    } else c.drawImage(this.src, left, (feet >= 192 ? 192 : 0) + top, w, h, 0, 0, out.width, out.height);
    return true;
  }

  /** Lets go of the mouse (the page lost focus or was hidden: no pointerup may come). */
  release() {
    this.down = null;
    this.touch = null;
    this.canvas.onpointermove = null;
  }

  /** Enhanced in a Visit (the console's Worker draws the canvas under this one): nothing here, no pixels (see draw). */
  clear() {
    const c = this.canvas;
    if (c.width || c.height) {
      c.width = 0;
      c.height = 0;
    }
    this.touch = null;
  }

  dispose() {
    this.canvas.removeEventListener("pointermove", this.onHover);
    this.canvas.removeEventListener("pointerdown", this.onDown);
    this.canvas.removeEventListener("pointerup", this.onUp);
    this.canvas.removeEventListener("pointercancel", this.onUp);
  }
}

/**
 * A rectangle of the GPU canvas as the engine just drew it (in the same task:
 * its picture isn't kept after), in a canvas of its own: where it is in it,
 * from (dx, dy), w x h. Read with readPixels, not drawImage(gl, ...): that
 * keeps a copy of the whole canvas for good (tens of MB, here and in the GPU's
 * process). Null without the engine's WebGL2 context.
 */
function glPixels(gl: HTMLCanvasElement, x: number, y: number, w: number, h: number) {
  const ctx = gl.getContext("webgl2"); // (the engine's own: a canvas has one context)
  if (!ctx) return null;
  // whole pixels around it, within the canvas
  const x0 = Math.max(0, Math.floor(x));
  const y0 = Math.max(0, Math.floor(y));
  const x1 = Math.min(ctx.drawingBufferWidth, Math.ceil(x + w));
  const y1 = Math.min(ctx.drawingBufferHeight, Math.ceil(y + h));
  if (x1 <= x0 || y1 <= y0) return null;
  const pw = x1 - x0;
  const ph = y1 - y0;
  const px = new Uint8ClampedArray(pw * ph * 4);
  // from the window's picture, whatever the engine has bound (put back after)
  const read = ctx.getParameter(ctx.READ_FRAMEBUFFER_BINDING) as WebGLFramebuffer | null;
  const pack = ctx.getParameter(ctx.PIXEL_PACK_BUFFER_BINDING) as WebGLBuffer | null;
  ctx.bindFramebuffer(ctx.READ_FRAMEBUFFER, null);
  ctx.bindBuffer(ctx.PIXEL_PACK_BUFFER, null);
  ctx.readPixels(x0, ctx.drawingBufferHeight - y1, pw, ph, ctx.RGBA, ctx.UNSIGNED_BYTE, px); // (rows bottom up)
  ctx.bindFramebuffer(ctx.READ_FRAMEBUFFER, read);
  ctx.bindBuffer(ctx.PIXEL_PACK_BUFFER, pack);
  const img = new ImageData(pw, ph);
  for (let row = 0; row < ph; row++)
    img.data.set(px.subarray((ph - 1 - row) * pw * 4, (ph - row) * pw * 4), row * pw * 4);
  const canvas = document.createElement("canvas");
  canvas.width = pw;
  canvas.height = ph;
  canvas.getContext("2d")?.putImageData(img, 0, 0);
  return { canvas, dx: x - x0, dy: y - y0, w, h };
}
