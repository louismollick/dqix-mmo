import { filmStart } from "@dqix/rom/film";
import { latin1 } from "@dqix/rom/rom";
import { FADE, GLYPH, MESSAGE, QUAD, TRIANGLE, WINDOW } from "@dqix/wire/commands";
import type { Dialogue, StorySummary } from "@dqix/wire/facts";
import { MODEL } from "@dqix/wire/model";
import type { MovieStart } from "@dqix/wire/movies";
import type { NativeList, Scene } from "@dqix/wire/picture";
import type { Cover, FieldFrame, Shown } from "@dqix/wire/stream";
import type { PartyVitals } from "@dqix/wire/vitals";
import type { Console } from "./console.ts";
import { nativeFieldModels } from "./field-view.ts";
import {
  readFieldWindow,
  readMapDetail,
  readMaps,
  readRecordStats,
  readRecords,
  readSkillPanel,
} from "./field-window.ts";
import { fieldHero } from "./ghost.ts";
import { fieldSpeech, flatSpeech, skillQuestion } from "./speech-surface.ts";
import { heroSlot, readVitals } from "./vitals.ts";

/** Where the game keeps the numbers of the overlays loaded now: a byte for each place, above 0x3f for none. */
const OVERLAYS = 0x01ffd364;
/** The game's Zone3D: the place's number, and at 8 a pointer to its map, whose name starts at 5. */
const ZONE = 0x020fb3f0;
const empty = new Uint32Array();

// isOpen remains set through the final draw, after the typing state resets.
function openMessage(view: DataView) {
  const window = view.getUint32(0x0210781c, true);
  return window >= 0x02000000 && window + 0x1e30 <= 0x02400000 && view.getUint32(window + 0x998, true)
    ? window
    : 0;
}

// Read the page prepared by ConvertTextToMessageGlyphs. The browser needs
// the whole page to match a local translation before the first letter appears.
export function dialogueGlyphs(view: DataView, window = openMessage(view)) {
  if (!window) return;
  const codes = view.getUint32(window + 0x4c, true);
  const count = view.getUint32(window + 0x6c, true);
  if (codes < 0x02000000 || count > 320 || codes + 2 * count > 0x02400000) return;
  const glyphs: number[] = [];
  // Like the drawing pass, skip the separate nameplate and scrolled lines.
  const start = Math.max(view.getUint32(window + 0x88, true), view.getUint32(window + 0x74, true));
  for (let i = start; i < count; i++) {
    const code = view.getUint16(codes + 2 * i, true);
    if (code >= 0xff01 && code <= 0xff0d) break;
    if (code >= 0xff00) {
      // GetControlCodeParamCount: skip the arguments too, even a small
      // number could otherwise look like a glyph slot.
      if (code >= 0xff20 && code <= 0xff25) i += code === 0xff22 || code === 0xff25 ? 2 : 1;
    } else if (code < 128) {
      glyphs.push(view.getUint8(window + 0x9b8 + 28 * code + 0x17));
    } else return;
  }
  return glyphs.length ? glyphs : undefined;
}

function subDisplay(view: DataView) {
  const resources = view.getUint32(0x020f33d8, true);
  return resources >= 0x02000000 && resources <= 0x023fc000 ? view.getUint32(resources + 0x36d0, true) : 0;
}

// Use the display the game has set up for this frame. Overlay 0 can stay
// loaded for an entire walk outside, long before there is a BattleScene.
function screen(
  c: Console,
  movie: MovieStart | null,
  vitals: PartyVitals | null,
  menu: boolean,
  talking: boolean,
): Scene["screen"] {
  if (movie) {
    // The title movie alternates pictures on the top screen only.
    if (!movie.upper) return "lower";
    const title = "TD_nouhin_DS_form.mods";
    if (!movie.lower || movie.upper.endsWith(title) || movie.lower.endsWith(title)) return "upper";
    return "stacked";
  }
  const { memory, view } = c;
  if (memory[OVERLAYS + 2] !== 17 || !view.getUint16(ZONE, true)) return "pages";
  // Post-battle skill allocation keeps BattleScene alive but turns off 3D BG0.
  const world = view.getUint16(0x04000000, true) & 0x100;
  if (vitals?.battle) return world ? "battle" : "pages";
  if (memory[OVERLAYS] === 1) return "cutscene";

  // The field map sets BG0 and BG1 priorities to 1 and 2 (func_02020838).
  // Battle Records keeps BG0 at 1 but replaces BG1 with the statistics page.
  const sub = view.getUint16(0x04001000, true);
  const map =
    (sub & 0x108) === 0x100 && (view.getUint8(0x04001008) & 3) === 1 && (view.getUint8(0x0400100a) & 3) === 2;
  // BG3 alone is the blank display between scenes.
  if ((!map || !world) && (sub & 0x700) !== 0) {
    // DrawSubScreenDisplay checks these flags before choosing between
    // treasure map details and the regular party/map display.
    const display = subDisplay(view);
    // The Y summary keeps the map. UpdateFieldMenuButtons hides the party
    // on it until func_ov004_0216acf8 closes the page. Wait for 3D to stop.
    if (!world && display && (memory[display + 0xa97] ?? 0) & 1) return "pages";
    if (!map && (view.getUint8(0x02114e04) & 0x41 || (display && memory[display + 0x764]))) return "pages";
  }
  if (menu) return "menu";
  if (c.game.shop_root()) return "shop";
  return talking ? "dialogue" : "field";
}

// ShowStorySoFar chooses the guest entry and writes the count to message
// parameter zero before it makes the page visible. Leave Y and dismissal to
// the game, including the case where Y puts away a treasure map instead.
function storySummary({ view, game, memory }: Console, count?: number): StorySummary {
  const state = 0x020f33d8;
  const word = (at: number) => view.getUint32(at, true);
  const member = (slot: number) => word(word(state + 8 + slot * 4) + 0x150);
  const hero = member(heroSlot(view));
  const leader = member(view.getUint8(0x020f8af5));
  const guest = word(0x020fefec) && view.getUint16(0x021015a0, true);
  return {
    chapter: guest ? 1000 : view.getInt16(state + 0x5cbc, true),
    count: count ?? word(word(0x0210781c) + 0x8b0),
    language: word(game.gInput.value + 28),
    hero: textAt(memory, hero + 0x3c, 12),
    leader: textAt(memory, leader + 0x3c, 12),
    female: !!(view.getUint8(hero + 0x49c) & 1),
  };
}

// UpdateFieldMenuButtons gives putting away a treasure map priority over Y.
// Only offer the shortcut on a controllable field with no competing action.
function readyStory(c: Console) {
  const { view, memory } = c;
  if (c.fieldMenu || !(c.game.field_menu() & 1)) return;
  const state = 0x020f33d8;
  const word = (p: number) => view.getUint32(p, true);
  const resources = word(state);
  const leader = word(state + 8 + 4 * view.getUint8(state + 0x397c));
  if (
    !leader ||
    memory[leader + 0x26c] ||
    word(resources + 0x41c0) ||
    word(resources + 0x42e4) ||
    (memory[state + 0x63e4] && !(view.getUint8(word(ZONE + 8) + 12) & 15))
  )
    return;
  // ShowStorySoFar reads these seven flags before filling message parameter zero.
  const module = c.models.program.modules.find((m) => m.name === "ov004");
  if (!module) return;
  const flags = new DataView(module.bytes.buffer, module.bytes.byteOffset, module.bytes.byteLength);
  let count = 0;
  for (let i = 0; i < 7; i++) {
    const flag = flags.getInt32(0x02170138 - module.base + 4 * i, true);
    if (flag >= 0 && view.getUint8(0x02108844 + 0x8c + (flag >> 3)) & (1 << (flag & 7))) count++;
  }
  return storySummary(c, count);
}

function sceneOf(
  console: Console,
  vitals: PartyVitals | null,
  movie: MovieStart | null,
  dialogue?: Dialogue,
  caption?: Dialogue,
  question?: Scene["skillQuestion"],
): Scene {
  const { memory, view, game } = console;
  const window = openMessage(view);
  // Keep the field HUD hidden through the last line without delaying game controls.
  if (window && !vitals?.battle) vitals = null;
  // A fresh connection inside dialogue has never seen the party panel.
  const hidden = vitals ? null : readVitals(console, true);
  const english = view.getUint32(game.gInput.value + 28, true) === 1;
  const glyphs = !question && !dialogue && !caption && english && dialogueGlyphs(view, window);
  const mapHero = heroSlot(view);
  const map = view.getUint32(ZONE + 8, true);
  const menu = game.field_root() !== 0;
  return {
    screen: screen(console, movie, vitals, menu, !!(dialogue || hidden)),
    vitals,
    ...(menu && { fieldMenu: true }),
    ...(mapHero > 0 && mapHero < 4 && { mapHero }),
    ...(hidden && { dialogueNames: hidden.members.map((m) => m.name) }),
    english,
    ...(glyphs && { dialogueGlyphs: glyphs }),
    ...(window &&
      !dialogue &&
      !caption &&
      !vitals?.battle &&
      !hidden?.battle && { nativeTyping: view.getUint32(window + 0x9a0, true) === 5 }),
    ...(dialogue && { dialogue }),
    ...(caption && { caption }),
    map: map ? textAt(memory, map + 5, 7) : "",
    place: view.getUint16(ZONE, true),
  };
}

/** Reads the host's gMovie (game/host/host.h). */
function movieOf({ memory, view, game, movieClock }: Console, tick: number): MovieStart | null {
  const at = game.gMovie.value;
  const [upper, lower] = [textAt(memory, at, 0x50), textAt(memory, at + 0x50, 0x50)];
  if (!upper && !lower) return null;
  const requested = memory[0x020f33d8 + 0x63d6];
  const blank = Number(view.getBigUint64(game.gHost.value + 8, true)) - 560190;
  return {
    ...filmStart(tick, blank, movieClock),
    upper,
    lower,
    script: requested === 4 ? "str_jop" : requested === 8 ? "str_jvs" : null,
    language: view.getUint32(game.gInput.value + 28, true),
  };
}

/** Text that ends with a 0. */
function textAt(memory: Uint8Array, at: number, most: number): string {
  const bytes = memory.subarray(at, at + most);
  const end = bytes.indexOf(0);
  return latin1(end < 0 ? bytes : bytes.subarray(0, end));
}

function nativeLetters(raw: Uint32Array) {
  for (let i = 0; i < raw.length; ) {
    const h = raw[i] ?? 0;
    if (h === GLYPH || h === MESSAGE) return true;
    i += 1 + (h >>> 8);
  }
  return false;
}

// Keep the main chip’s native layers when a panel still needs them.
// A world dialogue can share the screen with a tiled service window, a
// cursor or a banner. Only ignore planes and objects already replaced.
function nativeOverlay({ view }: Console, covers: Cover[], { facts }: FieldFrame) {
  const control = view.getUint32(0x04000000, true);

  if (control & 0x1000) {
    for (let at = 0x07000000; at < 0x07000400; at += 8) {
      const flags = view.getUint16(at, true);
      // The game parks unused objects immediately below the display.
      if (flags === 192 || (flags & 0x300) === 0x200) continue;
      if (!covers.some((c) => c.objects && at >= c.at && at < c.at + c.size)) return true;
    }
  }
  for (let i = 1; i < 4; i++) {
    if (!(control & (0x100 << i))) continue;
    const setup = view.getUint16(0x04000008 + i * 2, true);
    if (facts.tricks && ((i === 1 && setup === 0x1d01) || (i === 2 && setup === 0x1e00))) continue;
    const map = 0x06000000 + ((control >>> 27) & 7) * 0x10000 + ((setup >>> 8) & 31) * 0x800;
    if (setup & 0xc000) return true;
    if (covers.some((c) => map >= c.at && map + 0x800 <= c.at + c.size)) continue;
    // Enabled text planes often have a cleared map. Tile zero must itself
    // be transparent before it is safe to leave that plane out.
    const tiles = 0x06000000 + ((control >>> 24) & 7) * 0x10000 + ((setup >>> 2) & 15) * 0x4000;
    for (let at = tiles; at < tiles + (setup & 0x80 ? 64 : 32); at += 4)
      if (view.getUint32(at, true)) return true;
    // The lower eight rows can already contain the next menu while it is off screen.
    const size = view.getUint16(0x04000012 + 4 * i, true) ? 0x800 : 24 * 64;
    for (let at = map; at < map + size; at += 4) if (view.getUint32(at, true)) return true;
  }
  return false;
}

function nativeWorld(drawing: Uint32Array, { facts }: FieldFrame) {
  let models = false;
  for (let i = 0; i < drawing.length; ) {
    const h = drawing[i] ?? 0;
    if ((h & 255) === MODEL) models = true;
    if (h === MESSAGE || h === QUAD || h === TRIANGLE) return true;
    if (h === WINDOW && facts.notice?.kind !== "floor") return true;
    if (h === GLYPH && !facts.notice) return true;
    if (h === FADE && (!facts.walkingEffect || drawing[i + 1] !== 0)) return true;
    i += 1 + (h >>> 8);
  }
  // The scene can still say field for the cleared frame of a transition.
  return !models;
}

/** What the encoder compares with what a client has. `frame` counts the game's frames. */
export function shownBy(
  game: Console,
  frame: number,
  // Only a published picture has a conversation. Raw reference captures
  // include all banks, even materials no active draw currently selects.
  conversation?: {
    field?: (scene: Scene) => FieldFrame | undefined;
    dialogue: Dialogue | undefined;
    caption?: Dialogue | undefined;
    merchant?: boolean;
    list?: NativeList | undefined;
  },
): Shown {
  const { dialogue, caption } = conversation ?? {};
  const { memory, view } = game;
  const at = view.getUint32(game.game.gDrawn.value, true);
  const vitals = readVitals(game);
  const movie = movieOf(game, frame);
  const raw = new Uint32Array(memory.buffer, at + 4, view.getUint32(at, true));
  const display = dialogue ?? caption;
  const story =
    !!conversation &&
    memory[OVERLAYS] === 4 &&
    view.getUint32(0x0400000c, true) === 0x1f091e00 &&
    !!((memory[subDisplay(view) + 0xa97] ?? 0) & 1);
  const windows: Cover[] = [];
  function windowFacts() {
    if (!conversation) return;
    const overlay = memory[OVERLAYS];
    if (overlay === 3 && memory[OVERLAYS + 1] === 8) return readRecords(game, windows);
    if (
      overlay === 2 &&
      (!display || (display.layer === "world" && view.getUint16(0x0400000c, true) === 0x1e00))
    )
      return readFieldWindow(game, windows);
    // The follow-up message draws in 3D over the still-visible action box.
    if (overlay === 4 && memory[OVERLAYS + 1] === 11 && (!display || display.layer === "world"))
      return readMaps(game, windows);
  }
  const fieldWindow = windowFacts();
  const question =
    fieldWindow && "skills" in fieldWindow && fieldWindow.inactive
      ? skillQuestion(game, raw, windows, fieldWindow.language, display)
      : undefined;
  const fieldPage = !question && display?.layer === "world" ? fieldSpeech(raw, display) : undefined;
  const stats =
    conversation &&
    memory[OVERLAYS] === 3 &&
    memory[OVERLAYS + 1] === 8 &&
    readRecordStats(game, subDisplay(view), windows);
  const mapDetail =
    conversation &&
    memory[OVERLAYS] === 4 &&
    memory[OVERLAYS + 1] === 11 &&
    readMapDetail(game, subDisplay(view), windows);
  const panel = conversation && memory[OVERLAYS] === 2 && readSkillPanel(game, windows);
  const flat = conversation
    ? flatSpeech(
        game,
        display?.layer === "world" ? fieldPage?.dialogue : display,
        frame,
        conversation.merchant,
        story,
        windows,
      )
    : { covers: [], dialogue: undefined };
  const visible = fieldPage?.body ?? caption?.waiting;
  const notice = caption && flat.dialogue;
  const scene = sceneOf(
    game,
    vitals,
    movie,
    dialogue && flat.dialogue,
    !notice || visible ? notice : { ...notice, page: { ...notice.page, text: "" } },
    question?.facts,
  );
  if (question) scene.skillQuestion = question.facts;
  if (stats) scene.recordStats = stats;
  if (mapDetail) scene.mapDetail = mapDetail;
  if (panel) scene.skillPanel = panel;
  const list = conversation?.list;
  if (list) {
    if (fieldWindow?.arrow && !("records" in fieldWindow))
      fieldWindow.input = { revision: list.revision, cursor: list.cursor };
    else scene.list = list;
  }
  if (story && scene.screen === "pages") scene.story = storySummary(game);
  if (conversation && scene.screen === "field" && !display && !list) {
    const ready = readyStory(game);
    if (ready) scene.readyStory = ready;
  }
  const hold = game.fieldMenu && (!game.fieldMenu.returning || game.fieldMenu.route);
  if (conversation?.field) {
    const world =
      !hold &&
      !movie &&
      !fieldWindow &&
      !mapDetail &&
      !panel &&
      !scene.fieldMenu &&
      (scene.screen === "field" || scene.screen === "dialogue") &&
      (view.getUint32(0x04000000, true) & 0xc003018f) === 0x10108 &&
      conversation.field(scene);
    const overlay = world && nativeOverlay(game, flat.covers, world);
    if (
      hold ||
      (world &&
        !nativeWorld(fieldPage?.drawing ?? raw, world) &&
        !nativeFieldModels(game, world.facts) &&
        !(overlay && (world.facts.tricks || display?.layer === "background")))
    ) {
      return {
        frame,
        scene,
        movie: null,
        memory,
        drawing: empty,
        drawingNumber: 0,
        ...(world ? { field: overlay ? { ...world, overlay: true } : world } : { hold: true }),
        ...(overlay && { covers: flat.covers, origins: game.origins.ranges, video: game.video }),
      };
    }
  }
  const hero = !conversation && fieldHero(game, vitals);
  if (hero) scene.hero = [hero.begin, hero.end];
  return {
    frame,
    ...(game.fieldMenu && (!game.fieldMenu.returning || game.fieldMenu.route) && { hold: true }),
    video: game.video,
    covers: flat.covers,
    ...(fieldWindow && { fieldWindow }),
    guests: game.guests,
    bindings: game.textures.bindings(!!conversation && (!!fieldPage || !!question || !nativeLetters(raw))),
    origins: game.origins.ranges,
    memory,
    drawing: question?.drawing ?? fieldPage?.drawing ?? raw,
    drawingNumber:
      view.getUint32(game.game.gDrawnCount.value, true) + (fieldPage || question ? 0x100000000 : 0),
    scene,
    movie,
  };
}
