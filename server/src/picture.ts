import { latin1 } from "@dqix/rom/rom";
import type { Dialogue } from "@dqix/wire/dialogue";
import type { Movie, Scene } from "@dqix/wire/picture";
import type { Shown } from "@dqix/wire/stream";
import type { PartyVitals } from "@dqix/wire/vitals";
import type { Console } from "./console.ts";
import { FieldModels } from "./ghost.ts";
import { heroSlot, readVitals } from "./vitals.ts";

/** Where the game keeps the numbers of the overlays loaded now: a byte for each place, above 0x3f for none. */
const OVERLAYS = 0x01ffd364;
/** The game's Zone3D: the place's number, and at 8 a pointer to its map, whose name starts at 5. */
const ZONE = 0x020fb3f0;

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

function sceneOf(console: Console, vitals: PartyVitals | null, dialogue?: Dialogue): Scene {
  const { memory, view, game } = console;
  const window = openMessage(view);
  // Keep the field HUD hidden through the last line without delaying game controls.
  if (window && !vitals?.battle) vitals = null;
  // A fresh connection inside dialogue has never seen the party panel.
  const hidden = !vitals && readVitals(console, true);
  const english = view.getUint32(game.gInput.value + 28, true) === 1;
  const glyphs = !dialogue && english && dialogueGlyphs(view, window);
  const mapHero = heroSlot(view);
  const map = view.getUint32(ZONE + 8, true);
  return {
    vitals,
    ...(game.field_root() !== 0 && { fieldMenu: true }),
    ...(mapHero > 0 && mapHero < 4 && { mapHero }),
    ...(hidden && { dialogueNames: hidden.members.map((m) => m.name) }),
    english,
    ...(glyphs && { dialogueGlyphs: glyphs }),
    ...(dialogue && { dialogue }),
    overlays: [...memory.subarray(OVERLAYS, OVERLAYS + 6)].filter((id) => id < 0x40),
    map: map ? textAt(memory, map + 5, 7) : "",
    place: view.getUint16(ZONE, true),
  };
}

/** Reads the host's gMovie (game/host/host.h). */
function movieOf({ memory, view, game }: Console): Movie | null {
  const at = game.gMovie.value;
  const [upper, lower] = [textAt(memory, at, 0x50), textAt(memory, at + 0x50, 0x50)];
  if (!upper && !lower) return null;
  return {
    upper,
    lower,
    frame: view.getInt32(at + 0xa0, true),
    subtitle: {
      text: textAt(memory, at + 0xac, 0x200),
      visible: view.getInt32(at + 0xa8, true),
      isLower: view.getInt32(at + 0xa4, true) !== 0,
    },
  };
}

/** Text that ends with a 0. */
function textAt(memory: Uint8Array, at: number, most: number): string {
  const bytes = memory.subarray(at, at + most);
  const end = bytes.indexOf(0);
  return latin1(end < 0 ? bytes : bytes.subarray(0, end));
}

/** What the encoder compares with what a client has. `frame` counts the game's frames. */
export function shownBy(
  game: Console,
  frame: number,
  fields = new FieldModels(),
  dialogue?: Dialogue,
): Shown {
  const { memory, view } = game;
  const at = view.getUint32(game.game.gDrawn.value, true);
  const field = fields.get(game);
  const scene = sceneOf(game, field.vitals, dialogue);
  const hero = field.hero;
  if (hero) scene.hero = [hero.begin, hero.end];
  return {
    frame,
    ...(game.fieldMenu && (!game.fieldMenu.returning || game.fieldMenu.route) && { hold: true }),
    video: game.video,
    guests: game.guests,
    bindings: game.textures.bindings(),
    origins: game.origins.ranges,
    memory,
    drawing: new Uint32Array(memory.buffer, at + 4, view.getUint32(at, true)),
    drawingNumber: view.getUint32(game.game.gDrawnCount.value, true),
    scene,
    movie: movieOf(game),
  };
}
