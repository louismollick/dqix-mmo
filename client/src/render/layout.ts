/**
 * Puts the DS's two screens on the one window. Most of the time the screen with the world fills it, wider
 * than on the DS, and the other one isn't shown: the page has its own map and party. Menus that use both
 * screens show them side by side over the darkened world; a battle's commands lie over the battle.
 *
 * Everything here is measured in the DS's pixels.
 */

import type { Scene } from "@dqix/wire/picture";
import type { BattleWindows } from "../game/battle-menu.ts";
import { BRUSH, type FlatPicture, HEIGHT, HOW, WIDTH } from "./flat.ts";
import type { Polygons } from "./geometry.ts";
import { type FlatParts, findFlatParts, findWorldParts, type WorldParts } from "./windows.ts";

/** Each picture the layout can show parts of: the main chip's (with the world), the second's, the kept world. */
export type Source = "main" | "second" | "held";

export type Rect = { x: number; y: number; w: number; h: number };

export function isBattleNotice({ w, h }: Pick<Rect, "w" | "h">) {
  return w > 100 && h > 40;
}

/** A part of a picture, and where it goes. */
export type Piece = {
  from: Source;
  /** In the picture's own pixels, 0 to 256 across (less and more in a wide one) and 0 to 192 down. */
  part: Rect;
  to: Rect;
  /** How bright, 0 to 1. */
  light: number;
  /** How solid its colours are, 0 to 1; white lines and letters always are. */
  solid: number;
  /** Only the pixels where these backgrounds are (bits 0 to 3); 0 for all. */
  only: number;
};

/** What the window shows. */
export type Plan = {
  /** The whole layout's size; as large as fits in the window, black around it. */
  width: number;
  height: number;
  /** In the order they are drawn. */
  pieces: Piece[];
  /** What is added on each side of the world's 256 pixels. */
  side: number;
  /** The world was made for the DS's width: its sides stay black. */
  isNarrow: boolean;
  /** Original window bounds in the centred DS picture, for HUD overlap. */
  world: WorldParts;
  flat: FlatParts;
  /** The world as it is now has to be kept, to be shown behind pages later. */
  keepsWorld: boolean;
};

/** What the game shows, as far as the layout cares. */
export type Shown = {
  main: FlatPicture;
  second: FlatPicture;
  isMainOnTop: boolean;
  polygons: Polygons;
  scene: Scene;
  backdropSide?: number | undefined;
};

/** Maps made only for the DS's width: the starry sky, the way up to the Observatory. */
export const NARROW_MAPS = ["M01M12", "X01M01"];
/** The background a battle's command windows are drawn on. */
const COMMANDS = 1 << 2;
export const BACKDROP_INTERVAL = 10;

export class Layout {
  private held: { place: number; isBare: boolean; isThere: boolean } = {
    place: 0,
    isBare: false,
    isThere: false,
  };
  private pictures = 0;
  private commands: Rect | undefined;
  private notice: Rect | undefined;
  private parts: { world: WorldParts; flat: FlatParts; polygons: string; picture: number } | undefined;

  constructor(private readonly defaultSide = 0) {}

  /** Call once for each of the game's pictures. */
  update(shown: Shown, side = this.defaultSide): Plan {
    const { world, flat } = this.findParts(shown);
    this.pictures++;
    this.findBattle(shown);
    const screen = shown.scene.screen;
    const isWorld = screen !== "pages" && screen !== "upper" && screen !== "lower" && screen !== "stacked";
    const isNarrow = NARROW_MAPS.includes(shown.scene.map) || side > (shown.backdropSide ?? Infinity);
    const plan: Plan = {
      width: 256 + 2 * side,
      height: HEIGHT,
      pieces: [],
      side,
      isNarrow,
      world,
      flat,
      keepsWorld: false,
    };

    if (this.held.place !== shown.scene.place)
      this.held = { place: shown.scene.place, isBare: false, isThere: false };
    if (!isWorld) this.held.isBare = false;
    else if (shown.scene.place !== 0 && shown.main.hasWorld && !isFading(shown) && visibleWorld(shown.main)) {
      // rather without the game's windows: from before a menu opened. A few times a second is enough
      const { held } = this;
      const isBare = world.windows < 1 && flat.windows === 0;
      const isBetter = !held.isThere || (isBare && !held.isBare);
      if (isBetter || (this.pictures % BACKDROP_INTERVAL === 0 && isBare === held.isBare)) {
        plan.keepsWorld = true;
        this.held.isBare = isBare;
        this.held.isThere = true;
      }
    }
    this.place(plan, shown);
    return plan;
  }

  private findParts({ main, polygons }: Shown) {
    const key = `${polygons.version} ${main.hasWorld}`;
    if (this.parts?.polygons !== key || this.parts.picture !== main.version) {
      const isNew = this.parts?.polygons !== key;
      const world = isNew || !this.parts ? findWorldParts(polygons) : this.parts.world;
      const flat = main.hasWorld ? findFlatParts(main) : NO_PARTS;
      this.parts = { world, flat, polygons: key, picture: main.version };
    }
    return this.parts;
  }

  /**
   * On the commands' screen of a battle: finds the windows of whoever chooses, or a notice after the battle.
   */
  private findBattle({ main, second, isMainOnTop, scene }: Shown) {
    this.commands = this.notice = undefined;
    if (!main.hasWorld || !isMainOnTop || scene.screen !== "battle") return;
    const { layers, brushes } = second;
    // The party's names and numbers are sprites. They stay up until the
    // last command window closes, even after the active member is cleared.
    const panels = brushes.includes(BRUSH.SPRITE_TEXT);
    const commandLayer = (i: number) => (((layers[i] ?? 0) >> 4) & COMMANDS) !== 0;
    if (panels) this.commands = bounds(commandLayer);
    else {
      const box = bounds((i) => commandLayer(i) && brushes[i] === BRUSH.BORDER);
      if (box && isBattleNotice(box)) this.notice = box;
    }
  }

  /** Places the pieces. */
  private place(plan: Plan, shown: Shown) {
    const { side } = plan;
    const { screen } = shown.scene;
    const { pieces } = plan;
    const screens = (isTop: boolean): Source => (isTop === shown.isMainOnTop ? "main" : "second");
    const whole = { x: 0, y: 0, w: 256, h: 192 };
    const add = (from: Source, part: Rect, to: Rect, more: Partial<Piece> = {}) =>
      pieces.push({ from, part, to, light: 1, solid: 1, only: 0, ...more });
    const wideWorld = { x: -side, y: 0, w: plan.width, h: 192 };
    const window = { x: 0, y: 0, w: plan.width, h: 192 };

    if (screen === "upper" || screen === "lower" || screen === "stacked") {
      plan.width = 256;
      if (screen !== "stacked") add(screens(screen === "upper"), whole, whole);
      else {
        plan.height = 384;
        add(screens(true), whole, whole);
        add(screens(false), whole, { ...whole, y: 192 });
      }
      return;
    }
    if (screen === "pages") {
      const black = Math.max(0, -shown.main.fade, -shown.second.fade) / 16;
      if (this.held.isThere) add("held", wideWorld, window, { light: 0.35 * (1 - black) });
      placePages(plan, shown.isMainOnTop);
      return;
    }
    if (shown.main.hasWorld) add("main", wideWorld, window);
    else add(screens(false), whole, { ...whole, x: side });
    if (this.notice) pieces.push(battleWindow(plan.width, this.notice, true));
    if (this.commands) pieces.push(battleWindow(plan.width, this.commands));
  }
}

export function commandWindows(
  plan: Pick<Plan, "width" | "side">,
  battle: Exclude<BattleWindows, { mode: "waiting" }>,
  now: number,
) {
  const pieces: Piece[] = [];
  const bob = Math.round(3 * Math.sin(now * 0.003));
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
  return pieces;
}

export function battleWindow(width: number, part: Rect, notice = false): Piece {
  const scale = Math.min(notice ? 1 : 0.75, 200 / part.w, 110 / part.h);
  const [w, h] = [part.w * scale, part.h * scale];
  return {
    from: "second",
    part,
    to: { x: (width - w) / 2, y: notice ? 6 : 192 - h - 2, w, h },
    light: 1,
    solid: notice ? 0.7 : 0.85,
    only: notice ? 0 : COMMANDS,
  };
}

const NO_PARTS: FlatParts = { boxes: [], windows: 0 };

const isFading = ({ main, second }: Shown) => main.fade !== 0 || second.fade !== 0;

// A full-screen page can fade over the scene several frames before
// its polygons disappear. Don't keep the page as its own backdrop.
function visibleWorld(main: FlatPicture) {
  for (let y = 16; y < HEIGHT; y += 32) {
    for (let x = 16; x < WIDTH; x += 32) {
      const how = (main.front[y * WIDTH + x] ?? 0) >>> 24;
      if (how & HOW.WORLD || (how & HOW.BLENDED && main.worldWeight === 16)) return true;
    }
  }
  return false;
}

/** The rectangle around the visible part of a layer. */
function bounds(is: (i: number) => boolean): Rect | undefined {
  let [left, right, top, bottom] = [WIDTH, -1, HEIGHT, -1];
  for (let i = 0; i < WIDTH * HEIGHT; i++) {
    if (!is(i)) continue;
    const x = i & 255;
    left = Math.min(left, x);
    right = Math.max(right, x);
    top = Math.min(top, i >> 8);
    bottom = i >> 8;
  }
  return right >= 0 ? { x: left, y: top, w: right - left + 1, h: bottom - top + 1 } : undefined;
}

export function placePages(plan: Pick<Plan, "width" | "pieces">, mainOnTop: boolean) {
  const scale = Math.min((plan.width - 12) / 512, 184 / 192);
  const [w, h] = [256 * scale, 192 * scale];
  const left = (plan.width - 2 * w - 4) / 2;
  for (const top of [true, false])
    plan.pieces.push({
      from: top === mainOnTop ? "main" : "second",
      part: { x: 0, y: 0, w: 256, h: 192 },
      to: { x: top ? left : left + w + 4, y: (192 - h) / 2, w, h },
      light: 1,
      solid: 1,
      only: 0,
    });
}
