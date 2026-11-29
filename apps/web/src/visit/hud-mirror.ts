/**
 * The HUD of a Visit's own console (its Worker, console-worker.ts) for the
 * page (VisitView.tsx): what the engine tells the HUD each frame, copied into
 * a SharedArrayBuffer the page reads as a HudSource (ui/hud-frame.ts), as the
 * Home World page reads its own engine. Only the own console writes it, and
 * only from what the engine shows: nothing goes back into the game, so the
 * lockstep is the same with it or without. No lock: the page may read while
 * the Worker writes, a mix of two frames for one frame, which the HUD's own
 * fades hide.
 */
import { type DqixModule, LAYOUT_FLOATS } from "../engine/engine";
import { cText, HUD_INTS, type HudSource } from "../game/hud";
import { ramOf } from "../game/ram";

const MAP_BYTES = 256 * 192 * 4;
const TITLE_BYTES = 64;
/** Byte offsets: dqix_hud's int32s, dqix_gl_layout's floats and whether there are any, the page title, the map layer. */
const AT = (() => {
  const ints = 0;
  const layout = ints + HUD_INTS * 4;
  const hasLayout = layout + LAYOUT_FLOATS * 4;
  const title = hasLayout + 4;
  const map = title + TITLE_BYTES;
  return { ints, layout, hasLayout, title, map, end: map + MAP_BYTES };
})();
export const HUD_MIRROR_BYTES = AT.end;

/** The own console, after each frame: the HUD's data into `buf`. */
export function writeHudMirror(m: DqixModule, buf: SharedArrayBuffer) {
  const heap = m.HEAPU8;
  new Int32Array(buf, AT.ints, HUD_INTS).set(new Int32Array(heap.buffer, m._dqix_hud(), HUD_INTS));
  const layout = m._dqix_gl_layout();
  if (layout)
    new Float32Array(buf, AT.layout, LAYOUT_FLOATS).set(new Float32Array(heap.buffer, layout, LAYOUT_FLOATS));
  new Int32Array(buf, AT.hasLayout, 1)[0] = layout ? 1 : 0;
  const title = m._dqix_page_title();
  const out = new Uint8Array(buf, AT.title, TITLE_BYTES);
  out.fill(0);
  out.set(
    heap.subarray(title, title + TITLE_BYTES - 1).subarray(0, Math.max(0, heap.indexOf(0, title) - title)),
  );
  new Uint8Array(buf, AT.map, MAP_BYTES).set(heap.subarray(m._dqix_hud_map(), m._dqix_hud_map() + MAP_BYTES));
}

/** The page, each display frame: the own console's HUD as a HudSource. */
export function readHudMirror(
  buf: SharedArrayBuffer,
  screen: Uint32Array,
  ram: Uint8Array,
  frame: number,
): HudSource {
  const hasLayout = new Int32Array(buf, AT.hasLayout, 1)[0] === 1;
  return {
    frame,
    hud: new Int32Array(buf, AT.ints, HUD_INTS),
    layout: hasLayout ? new Float32Array(buf, AT.layout, LAYOUT_FLOATS) : null,
    screen,
    map: new Uint8Array(buf, AT.map, MAP_BYTES),
    title: cText(new Uint8Array(buf), AT.title, AT.title + TITLE_BYTES),
    ram: ramOf(ram),
  };
}
