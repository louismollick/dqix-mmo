import { layoutMode } from "../engine/engine";
import {
  type EngineHud,
  type HudShown,
  type HudSource,
  hudShown,
  mapScale,
  overlaps,
  type PartyMember,
  PLATE_H,
  placePlate,
  type Rect,
  readEngineHud,
  readParty,
} from "../game/hud";
import { touchMode } from "../game/touch";
import { gameRect } from "./turn";

/** The game's party and who is choosing commands: what the party cards show (React reads it). */
export interface GameParty {
  members: readonly PartyMember[];
  /** Battles: the one choosing commands (0-3), or -1. */
  active: number;
}

/** A dot on the minimap: someone else on this Map (fx32 world units), and whether they are on our Visit. */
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
  /** The two-page panel's title bar (GameView), placed over the engine's panel each frame. */
  pageBar: HTMLElement | null = null;
  private pageTitle = "";
  /** Who's here's place name: the game's own plate, cut from the top screen's map (data-shown once there is one for this Map). */
  placeCanvas: HTMLCanvasElement | null = null;
  /** A new character's name's keyboard shows: the keys typed go to it (GameView), not to the game's buttons. */
  typing = false;
  private plateMap: number | null = null;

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
   * Once a frame, from the page's own engine or a Visit's own console.
   * @param map the Map the Hero is on, or null (no game loaded)
   * @param hero where the Hero is (fx32), or null
   * @param dots everyone else on this Map with a known place
   * @param classic Classic: where the page drew the screens (canvas pixels: the big one first), to keep clear of
   */
  tick(
    f: HudSource,
    map: number | null,
    hero: { x: number; z: number } | null,
    dots: readonly MapDot[],
    classic: readonly Rect[],
  ) {
    const e = readEngineHud(f.hud);
    const inGame = map !== null;
    this.typing = e.nameKeys;
    const shown = hudShown(e, inGame);
    if (map !== this.plateMap || (e.map && f.frame % 30 === 0)) this.drawPlate(f, e, map);
    if (f.frame % 10 === 0 || e.active !== this.current.active) this.readParty(f, e, inGame);
    const mapShown = shown.minimap && this.minimapOn && !!e.heroMark;
    if (mapShown) this.drawMinimap(f, e, hero, dots);
    this.fitClassic(classic[0]);
    this.place({ ...shown, minimap: mapShown }, [...e.windows, ...classic]);
    this.placePageBar(f, inGame);
  }

  /**
   * The title bar over the two pages (the engine's LAYOUT_PAGES, mockup B):
   * where the engine left room for it, the page's name if the game tells it,
   * and how to close it in a game (Esc is the game's B; on touch, the B button).
   */
  private placePageBar(f: HudSource, inGame: boolean) {
    const bar = this.pageBar;
    if (!bar) return;
    const l = f.layout ? layoutMode(f.layout) : null;
    if (l?.mode !== "pages" || !l.bar.w) {
      bar.hidden = true;
      return;
    }
    const title = f.title;
    const touch = touchMode.get();
    const close = this.typing
      ? touch
        ? ""
        : "Type the name · Enter when done"
      : inGame
        ? `${touch ? "B" : "Esc"} to close`
        : "";
    if (`${title}|${close}` !== this.pageTitle) {
      this.pageTitle = `${title}|${close}`;
      (bar.firstElementChild as HTMLElement).textContent = title;
      (bar.lastElementChild as HTMLElement).textContent = close;
    }
    const dpr = devicePixelRatio;
    Object.assign(bar.style, {
      left: `${l.bar.x / dpr}px`,
      top: `${l.bar.y / dpr}px`,
      width: `${l.bar.w / dpr}px`,
      height: `${l.bar.h / dpr}px`,
    });
    bar.hidden = false;
  }

  dispose() {
    removeEventListener("keydown", this.onKey);
  }

  private readParty(f: HudSource, e: EngineHud, inGame: boolean) {
    const members = inGame ? readParty(f.ram, e.battle) : []; // no game loaded (title screen): no party
    const next = { members, active: e.battle ? e.active : -1 };
    if (JSON.stringify(next) === JSON.stringify(this.current)) return;
    this.current = next;
    for (const fn of this.listeners) fn();
  }

  /**
   * Each part shown or not; never over the game's windows unless it is being
   * typed in (the chat) or holds something the player must see (data-urgent:
   * a Visit's "on the way home" or why it stopped). Classic's whole
   * picture counts as the game's windows (the page has no finer ones there).
   */
  private place(shown: HudShown, windows: readonly Rect[]) {
    const dpr = devicePixelRatio;
    for (const [part, el] of Object.entries(this.parts) as [HudPart, HTMLElement | null][]) {
      if (!el) continue;
      const r = gameRect(el.getBoundingClientRect());
      const box = { x: r.x * dpr, y: r.y * dpr, w: r.w * dpr, h: r.h * dpr };
      const keep =
        (document.activeElement instanceof HTMLInputElement && el.contains(document.activeElement)) ||
        !!el.querySelector("[data-urgent]");
      const off = !keep && (!shown[part] || overlaps(box, windows));
      el.classList.toggle("off", off);
    }
  }

  /** The place name's plate for this Map, cut from the top screen while it shows the map (kept until the Map changes). */
  private drawPlate(f: HudSource, e: EngineHud, map: number | null) {
    const c = this.placeCanvas;
    if (!c) return;
    if (map !== this.plateMap) {
      this.plateMap = map;
      delete c.dataset.shown;
    }
    const plate = e.map ? placePlate(f.screen) : null;
    if (!plate) return;
    c.width = plate.w;
    c.height = PLATE_H;
    const img = new ImageData(plate.w, PLATE_H);
    const px = new Uint32Array(img.data.buffer);
    for (let y = 0; y < PLATE_H; y++)
      for (let x = 0; x < plate.w; x++) {
        const p = f.screen[y * 256 + plate.x + x] ?? 0;
        px[y * plate.w + x] = 0xff000000 | ((p & 0xff) << 16) | (p & 0xff00) | ((p >> 16) & 0xff);
      }
    c.getContext("2d")?.putImageData(img, 0, 0);
    c.dataset.shown = "";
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
    f: HudSource,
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
    this.mapImg.data.set(f.map);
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
    const scale = mapScale(f.ram);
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
