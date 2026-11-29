import type { DqixModule } from "../engine/engine";
import { type Ram, ram } from "./ram";

/** A rect on the page, in CSS pixels or canvas pixels (said where used). */
export interface Rect {
  x: number;
  y: number;
  w: number;
  h: number;
}

/** What the engine tells the HUD each frame (engine/runtime/web_gl.c dqix_hud). */
export interface EngineHud {
  /** The top screen shows the field's map (dqix_hud_map has it). */
  map: boolean;
  /** The top screen is black: a cutscene or a fade. */
  topBlank: boolean;
  battle: boolean;
  /** Enhanced only: a dialogue box shows. */
  dialogue: boolean;
  /** Enhanced only: two pages in a panel (Equip, records, an item's card...). */
  menuPage: boolean;
  /** Enhanced only: a movie or a 2D story screen, one screen alone or both stacked. */
  story: boolean;
  /** A new character's name's keyboard shows: typed letters go to it (dqix_type). */
  nameKeys: boolean;
  /** Enhanced only: a scene of the story (black sides; the starry sky's narration). */
  scene: boolean;
  /** The game's mark of the Hero on the top screen's map (DS pixels), or null. */
  heroMark: { x: number; y: number } | null;
  /** The party member choosing commands in a battle (0-3), or -1. Enhanced only. */
  active: number;
  /** Where the game's own windows are on the canvas (canvas pixels). Enhanced only. */
  windows: Rect[];
}

const FLAG = {
  map: 1,
  topBlank: 2,
  battle: 4,
  dialogue: 8,
  menuPage: 16,
  story: 32,
  nameKeys: 64,
  scene: 128,
} as const;

/** dqix_hud's int32s (web_gl.c): flags, the Hero's mark, the one choosing commands, then up to 64 rects. */
export const HUD_INTS = 5 + 4 * 64;

/**
 * What the HUD reads each frame, wherever the game runs: the page's own
 * engine (engineHud), or a Visit's own console in its Worker (visit/hud-mirror.ts).
 */
export interface HudSource {
  frame: number;
  /** dqix_hud's int32s (HUD_INTS). */
  hud: Int32Array;
  /** Enhanced: dqix_gl_layout's floats (engine.ts layoutMode); null when the page draws the screens (Classic). */
  layout: Float32Array | null;
  /** Both DS screens as the game drew them, 256x384, 0x00RRGGBB (the top one's place name plate). */
  screen: Uint32Array;
  /** The top screen's map layer (dqix_hud_map): RGBA, 256x192. */
  map: Uint8Array;
  /** The two-page panel's title ("" none). */
  title: string;
  /** Main RAM (the party's cards, the map's scale): maybe a few frames old. */
  ram: Pick<Ram, "u8" | "u16" | "u32">;
}

/** A NUL-terminated UTF-8 string in `bytes` from `at`. */
export function cText(bytes: Uint8Array, at: number, end = bytes.length): string {
  const nul = bytes.subarray(at, end).indexOf(0);
  return new TextDecoder().decode(bytes.slice(at, nul < 0 ? end : at + nul)); // (a copy: never a shared buffer)
}

/** The HUD's source from the page's own engine, this frame. */
export function engineHud(
  m: DqixModule,
  f: { frame: number; screen: Uint32Array; layout: Float32Array | null },
): HudSource {
  return {
    frame: f.frame,
    hud: new Int32Array(m.HEAPU8.buffer, m._dqix_hud(), HUD_INTS),
    layout: f.layout,
    screen: f.screen,
    map: new Uint8Array(m.HEAPU8.buffer, m._dqix_hud_map(), 256 * 192 * 4),
    title: f.layout ? cText(m.HEAPU8, m._dqix_page_title()) : "",
    ram: ram(m),
  };
}

/** Reads dqix_hud (valid this frame only). */
export function readEngineHud(v: Int32Array): EngineHud {
  const i32 = (i: number) => v[i] ?? 0;
  const f = i32(0);
  const windows: Rect[] = [];
  for (let i = 0; i < i32(4); i++) {
    const r = 5 + 4 * i;
    windows.push({ x: i32(r), y: i32(r + 1), w: i32(r + 2), h: i32(r + 3) });
  }
  const hx = i32(1);
  return {
    map: !!(f & FLAG.map),
    topBlank: !!(f & FLAG.topBlank),
    battle: !!(f & FLAG.battle),
    dialogue: !!(f & FLAG.dialogue),
    menuPage: !!(f & FLAG.menuPage),
    story: !!(f & FLAG.story),
    nameKeys: !!(f & FLAG.nameKeys),
    scene: !!(f & FLAG.scene),
    heroMark: hx < 0 ? null : { x: hx, y: i32(2) },
    active: i32(3),
    windows,
  };
}

/** One of the game's party members, as the menus show them. */
export interface PartyMember {
  name: string;
  level: number;
  hp: number;
  hpMax: number;
  mp: number;
  mpMax: number;
}

/**
 * The party from main RAM (USA; found by the Modern fork, partyhud.c): the
 * names in the menus' order, 0x34 apart from 0x020FB258, the level at +0x32;
 * each one's record among the party's four, 0x964 apart from 0x020F3888,
 * found by its name: max HP and MP at +0x30 and +0x32, HP and MP now at
 * -0x20 and -0x1E. In battles those wait for the battle's end: the battle's
 * own HP, MP and maxima are at +0x58, +0x5A, +0x5C and +0x5E (the Modern
 * fork's "HP stay full in battle" code; checked against the game's panels
 * after a Heal: +0x58 481 -> 607 while -0x20 stayed 481). Empty until a game
 * is loaded (or while the numbers make no sense: the RAM isn't the game's
 * party yet).
 */
export function readParty(read: Pick<Ram, "u8" | "u16">, battle = false): PartyMember[] {
  const NAMES = 0x020fb258;
  const RECORDS = 0x020f3888;
  const name = (at: number) => {
    let s = "";
    for (let i = 0; i < 12; i++) {
      const c = read.u8(at + i);
      if (!c) break;
      s += String.fromCharCode(c);
    }
    return s;
  };
  const party: PartyMember[] = [];
  for (let slot = 0; slot < 4; slot++) {
    const at = NAMES + 0x34 * slot;
    const n = name(at);
    if (!n) break;
    let rec = 0;
    for (let i = 0; i < 5 && !rec; i++) if (name(RECORDS + 0x964 * i) === n) rec = RECORDS + 0x964 * i; // (up to 5, the Hero's last)
    if (!rec) break;
    const live = battle && read.u16(rec + 0x5c) > 0; // (0 once the battle is over, while its overlay is still loaded)
    const m = {
      name: n.trim(),
      level: read.u16(at + 0x32),
      hp: read.u16(live ? rec + 0x58 : rec - 0x20),
      mp: read.u16(live ? rec + 0x5a : rec - 0x1e),
      hpMax: read.u16(live ? rec + 0x5c : rec + 0x30),
      mpMax: read.u16(live ? rec + 0x5e : rec + 0x32),
    };
    if (m.hpMax > 9999 || m.mpMax > 9999 || m.hp > m.hpMax || m.mp > m.mpMax || m.level < 1 || m.level > 99)
      return [];
    party.push(m);
  }
  return party;
}

/**
 * How many top-screen map pixels one world unit (fx32 4096) is: the map
 * picture shown, its descriptor at the pointer 0x020FDC5C, pixels per unit
 * at +0x38 (20.12; Modern fork's mapmarks.c). 0 when there is none.
 */
export function mapScale(read: Pick<Ram, "u32">): number {
  const at = read.u32(0x020fdc5c);
  if (at < 0x02000000 || at + 0x3c > 0x02400000) return 0;
  const k = (read.u32(at + 0x38) | 0) / 4096;
  return k > 0.1 && k < 64 ? k : 0;
}

/** Which parts of the HUD show (Social.tsx; hud-frame.ts shows and hides them). */
export interface HudShown {
  party: boolean;
  minimap: boolean;
  who: boolean;
  chat: boolean;
}

/**
 * The HUD's rules: nothing in cutscenes (the top screen black), movies and
 * on the game's two-page menus; while someone talks only the minimap;
 * in battles the party cards and the chat (there is no map). Before a game is loaded (title
 * screen) the chat and our Party (the game's party cards are empty then).
 * Invites and Visit questions show whatever the game shows (hud-frame.ts, data-urgent).
 */
export function hudShown(e: EngineHud, inGame: boolean): HudShown {
  if (!inGame) return { party: true, minimap: false, who: false, chat: true };
  if (e.menuPage || e.story || e.scene || (e.topBlank && !e.battle))
    return { party: false, minimap: false, who: false, chat: false };
  const talking = e.dialogue && !e.battle;
  return { party: !talking, minimap: e.map && !e.battle, who: !talking && !e.battle, chat: !talking };
}

/**
 * The place name's plate on the top screen's map (its top right corner: a
 * dark plate with a gold line along its top, row 1, 0xd39230; the game's own
 * text, in whichever language it is): its left edge and width, or null when
 * there is none (no map, a page).
 * @param top the top screen, 256x192, 0x00RRGGBB
 */
export function placePlate(top: Uint32Array): { x: number; w: number } | null {
  const gold = (x: number) => ((top[256 + x] ?? 0) & 0xffffff) === 0xd39230;
  let right = 255;
  while (right > 240 && !gold(right)) right--; // (its dark rim first)
  let x = right;
  while (x > 0 && gold(x)) x--;
  const w = 256 - x;
  return right - x >= 24 && w < 200 ? { x, w } : null;
}
/** The plate's height (rows 0-15). */
export const PLATE_H = 16;

/** Does `a` overlap any of `rects`? (Same units.) */
export function overlaps(a: Rect, rects: readonly Rect[]): boolean {
  return rects.some((r) => a.x < r.x + r.w && r.x < a.x + a.w && a.y < r.y + r.h && r.y < a.y + a.h);
}
