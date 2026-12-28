import { GLYPH, MESSAGE, TRIANGLE, WINDOW } from "@dqix/wire/commands";
import type { Dialogue } from "@dqix/wire/facts";

// The field submits the entire message last, just before swapping buffers.
// Require the whole production, including the frame material and optional
// page marker. An unrelated window or letter stays with its own drawing.
export function fieldSpeech(raw: Uint32Array, d: Dialogue) {
  const end = raw.length - 2;
  if (raw[end] !== 0x150) return;
  let i = 0;
  while (i < end && raw[i] !== WINDOW) {
    const h = raw[i] ?? 0;
    if (h === GLYPH || h === MESSAGE) return;
    i += (h >>> 8) + 1;
  }
  const start = i;
  function window(top: number, height: number) {
    if (
      raw[i] !== WINDOW ||
      raw[i + 1] !== 2 << 12 ||
      raw[i + 2] !== top << 12 ||
      raw[i + 4] !== height << 12 ||
      raw[i + 5] !== 0x7fff ||
      raw[i + 6] !== 511 ||
      raw[i + 7] !== 0x177e0 ||
      raw[i + 8] !== 0x3ad0
    )
      return false;
    i += 23;
    while (raw[i] === GLYPH) i += 9;
    return true;
  }
  if (d.page.speaker && !window(97, 22)) return;
  const opening = i === end;
  if (!opening && (raw[i + 3] !== 252 << 12 || !window(116, 74))) return;
  const more =
    i + 26 === end &&
    raw[i] === 0x11 &&
    raw[i + 1] === 0x11 &&
    raw[i + 2] === 0x31c &&
    raw[i + 6] === 0x31b &&
    raw[i + 10] === TRIANGLE &&
    raw[i + 11] === 0x3e1f00c0 &&
    raw[i + 22] === 0x112 &&
    raw[i + 24] === 0x112;
  if (i !== end && !more) return;
  const drawing = raw.slice(0, start + 2);
  drawing.set(raw.subarray(end), start);
  return {
    drawing,
    dialogue: opening ? { ...d, opening: true as const } : more ? { ...d, more: true as const } : d,
  };
}

import type { Cover } from "@dqix/wire/stream";
import type { Console } from "./console.ts";

const closing = new WeakMap<Console, Dialogue["prompt"]>();
// The reference stages the words, frame mask and pointer on different
// ticks. A pending question may already accept input before it appears.
export function flatSpeech(c: Console, d: Dialogue | undefined, frame: number) {
  const covers: Cover[] = [];
  if (!d) {
    closing.delete(c);
    return { covers, dialogue: d };
  }
  const { view: v, memory: m } = c;
  const half = (at: number) => v.getUint16(at, true);
  const bg = d.layer === "background";
  let dialogue = d;
  let visible = false;
  if (bg) {
    // Only the dedicated message planes. A shared text canvas must
    // be converted together with the menu which owns it.
    if (v.getUint32(0x0400000c, true) !== 0x1f081e01 || (half(0x600f380) !== 6 && !d.page.speaker))
      return { covers, dialogue: undefined };
    covers.push({ at: 0x6009800, size: 0x4800 }, { at: 0x600f000, size: 0x1000 });
    if ((m[0x6008000 + 22 * 1024 + 16 * 32 + 24] ?? 0) & 15) dialogue = { ...d, more: true };
    visible = half(0x600f000 + 9 * 64 + 62) === 16;
    // The mask leads the first label by two ticks.
    if (visible && d.prompt && frame - d.frame < 3) dialogue = { ...dialogue, unfolding: true };
  }
  const prompt = d.prompt ?? closing.get(c);
  if (!prompt) return { covers, dialogue };
  const obj = 0x7000000;
  if (prompt.service) {
    const at = obj + 64 * 8;
    const base = half(at + 4);
    visible =
      half(at) === 72 &&
      base >>> 12 === 14 &&
      half(at + 12) === base + 16 &&
      half(at + 20) === base + 24 &&
      half(at + 28) === base + 32 &&
      half(at + 36) === base + 36;
    if (visible) {
      covers.push({ at: 0x6400000 + (base & 1023) * 32, size: 52 * 32 }, { at, size: 8 * 8, objects: true });
    }
  }
  if (!bg && !prompt.service) return { covers, dialogue };
  if (visible) {
    closing.set(c, prompt);
    if (!d.prompt) dialogue = { ...dialogue, leaving: prompt };
  } else {
    closing.delete(c);
    if (d.prompt) dialogue = { ...dialogue, pending: true };
  }
  // The pointer sheet is shared by the rest of the menu. Only its
  // animation phase belongs to this question, never its coordinates.
  const cursorTop = 78 + 16 * prompt.cursor;
  const stride = prompt.service ? 4 : 1;
  for (let i = 0; i < 8; i += stride) {
    const at = obj + 8 * i;
    const tile = half(at + 4);
    if (half(at) !== cursorTop || tile >= 24 || tile % 4 || half(at + 2) >> 14 !== (prompt.service ? 0 : 1))
      continue;
    covers.push({ at, size: stride * 8, objects: true });
    if (dialogue.pointer === undefined)
      dialogue = {
        ...dialogue,
        pointer: tile >> 2,
        ...(!visible && !d.prompt && { leaving: prompt, pending: true as const }),
      };
  }
  return { covers, dialogue };
}
