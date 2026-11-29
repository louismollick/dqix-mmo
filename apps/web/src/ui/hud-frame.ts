import type { FrameContext } from "../engine/engine";
import {
  type EngineHud,
  type HudShown,
  hudShown,
  mapScale,
  overlaps,
  type PartyMember,
  type Rect,
  readEngineHud,
  readParty,
} from "../game/hud";
import { ram } from "../game/ram";

/** The game's party and who is choosing commands: what the party cards show (React reads it). */
export interface GameParty {
  members: readonly PartyMember[];
  /** Battles: the one choosing commands (0-3), or -1. */
  active: number;
}

/** A dot on the minimap: someone else on this Map (fx32 world units), and whether they are in our Party. */
export interface MapDot {
  x: number;
  z: number;
  mate: boolean;
}

/** The HUD's parts the frame shows, hides and keeps clear of the game's windows (not the Classic/Enhanced switch: it is the way back). */
export type HudPart = keyof HudShown;

/** Map pixels from the Hero's mark to the minimap's edge. */
const MINIMAP_RADIUS = 60;
/** The key that shows and hides the minimap (M is the game's map, game/input.ts). */
export const MINIMAP_KEY = "KeyN";

/**
 * The HUD's per-frame side (Hud parts are React, in Social.tsx): reads what
 * the engine and the game's RAM say, draws the minimap, and hides each part
 * when the rules say so (game/hud.ts hudShown) or when it would cover one of
 * the game's own windows (the engine's rects). The party cards' data goes to
 * React through `subscribe`/`party`, only when it changes.
 */
export class HudFrame {
  /** The HUD's parts, set by their elements' refs. */
  readonly parts: Partial<Record<HudPart, HTMLElement | null>> = {};
  private minimap: HTMLCanvasElement | null = null;
  private minimapOn = true;
  /** Classic: the --hud-side set ("" none). */
  private side = "";
  private current: GameParty = { members: [], active: -1 };
  private readonly listeners = new Set<() => void>();
  private readonly map = document.createElement("canvas");
  private readonly mapCtx: CanvasRenderingContext2D;
  private readonly mapImg = new ImageData(256, 192);
  private readonly onKey: (e: KeyboardEvent) => void;
  private readonly refs = new Map<HudPart, (el: HTMLElement | null) => void>();

  constructor() {
    this.map.width = 256;
    this.map.height = 192;
    const ctx = this.map.getContext("2d");
    if (!ctx) throw new Error("no 2D canvas");
    this.mapCtx = ctx;
    this.onKey = (e) => {
      if (e.code !== MINIMAP_KEY || e.repeat || e.ctrlKey || e.metaKey || e.altKey) return;
      if (e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement) return;
      this.minimapOn = !this.minimapOn;
    };
    addEventListener("keydown", this.onKey);
  }

  /** A ref for one of the HUD's parts' elements (the same function each time). */
  ref(part: HudPart): (el: HTMLElement | null) => void {
    let r = this.refs.get(part);
    if (!r) {
      r = (el) => {
        this.parts[part] = el;
        if (part === "minimap") this.minimap = el instanceof HTMLCanvasElement ? el : null;
      };
      this.refs.set(part, r);
    }
    return r;
  }

  get party(): GameParty {
    return this.current;
  }

  subscribe(fn: () => void): () => void {
    this.listeners.add(fn);
    return () => this.listeners.delete(fn);
  }

  /**
   * Once a frame.
   * @param hero where the Hero is (fx32), or null
   * @param dots everyone else on this Map with a known place
   * @param classic Classic: where the page drew the screens (canvas pixels: the big one first), to keep clear of
   */
  tick(
    f: FrameContext,
    inGame: boolean,
    hero: { x: number; z: number } | null,
    dots: readonly MapDot[],
    classic: readonly Rect[],
  ) {
    const e = readEngineHud(f.module);
    const shown = hudShown(e, inGame);
    if (f.frame % 10 === 0 || e.active !== this.current.active) this.readParty(f, e, inGame);
    const mapShown = shown.minimap && this.minimapOn && !!e.heroMark;
    if (mapShown) this.drawMinimap(f, e, hero, dots);
    this.fitClassic(classic[0]);
    this.place({ ...shown, minimap: mapShown }, [...e.windows, ...classic]);
  }

  dispose() {
    removeEventListener("keydown", this.onKey);
  }

  private readParty(f: FrameContext, e: EngineHud, inGame: boolean) {
    const members = inGame ? readParty(ram(f.module), e.battle) : []; // no game loaded (title screen): no party
    const next = { members, active: e.battle ? e.active : -1 };
    if (JSON.stringify(next) === JSON.stringify(this.current)) return;
    this.current = next;
    for (const fn of this.listeners) fn();
  }

  /**
   * Each part shown or not; never over the game's windows unless it is being
   * typed in (the chat) or holds a question for the player (an invite, a
   * Visit to join: data-urgent), which must never go unseen. Classic's whole
   * picture counts as the game's windows (the page has no finer ones there).
   */
  private place(shown: HudShown, windows: readonly Rect[]) {
    const dpr = devicePixelRatio;
    for (const [part, el] of Object.entries(this.parts) as [HudPart, HTMLElement | null][]) {
      if (!el) continue;
      const r = el.getBoundingClientRect();
      const box = { x: r.x * dpr, y: r.y * dpr, w: r.width * dpr, h: r.height * dpr };
      const keep =
        (document.activeElement instanceof HTMLInputElement && el.contains(document.activeElement)) ||
        !!el.querySelector("[data-urgent]");
      const off = !keep && (!shown[part] || overlaps(box, windows));
      el.classList.toggle("off", off);
    }
  }

  /**
   * Classic: the HUD's corners as wide as the black side beside the picture
   * (--hud-side, styles.css), when there is a usable one; else as usual (and
   * hidden where they would cover it).
   */
  private fitClassic(big: Rect | undefined) {
    const side = big ? big.x / devicePixelRatio - 16 : 0;
    const want = side >= 130 ? `${Math.floor(side)}px` : "";
    if (want === this.side) return;
    this.side = want;
    document.documentElement.style.setProperty("--hud-side", want || null);
  }

  /** The top screen's map round the Hero's mark, with a dot for the Hero and everyone else on the Map. */
  private drawMinimap(
    f: FrameContext,
    e: EngineHud,
    hero: { x: number; z: number } | null,
    dots: readonly MapDot[],
  ) {
    const c = this.minimap;
    const mark = e.heroMark;
    if (!c || !mark) return;
    const size = Math.round(c.clientWidth * devicePixelRatio);
    if (!size) return;
    if (c.width !== size) {
      c.width = size;
      c.height = size;
    }
    const ctx = c.getContext("2d");
    if (!ctx) return;
    const m = f.module;
    this.mapImg.data.set(new Uint8ClampedArray(m.HEAPU8.buffer, m._dqix_hud_map(), 256 * 192 * 4));
    this.mapCtx.putImageData(this.mapImg, 0, 0);
    const R = MINIMAP_RADIUS;
    const k = size / (2 * R);
    ctx.clearRect(0, 0, size, size);
    ctx.save();
    ctx.beginPath();
    ctx.arc(size / 2, size / 2, size / 2, 0, Math.PI * 2);
    ctx.clip();
    ctx.imageSmoothingEnabled = false;
    ctx.drawImage(this.map, mark.x - R, mark.y - R, 2 * R, 2 * R, 0, 0, size, size);
    const dot = (x: number, y: number, color: string) => {
      ctx.fillStyle = color;
      ctx.beginPath();
      ctx.arc(x, y, Math.max(3, size / 48), 0, Math.PI * 2);
      ctx.fill();
      ctx.strokeStyle = "#000";
      ctx.lineWidth = Math.max(1, size / 160);
      ctx.stroke();
    };
    const scale = mapScale(ram(m));
    if (hero && scale)
      for (const d of dots) {
        const x = size / 2 + ((d.x - hero.x) / 4096) * scale * k;
        const y = size / 2 + ((d.z - hero.z) / 4096) * scale * k;
        if (Math.hypot(x - size / 2, y - size / 2) < size / 2) dot(x, y, d.mate ? "#7d7" : "#6cf");
      }
    dot(size / 2, size / 2, "#fff");
    ctx.restore();
  }
}
