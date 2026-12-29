import { firstEndingAfter, type Origin } from "@dqix/wire/art";
import { GLYPH, MESSAGE, SKY, TRIANGLE, WINDOW } from "@dqix/wire/commands";
import type { Dialogue, SkillQuestion } from "@dqix/wire/facts";
import type { Cover } from "@dqix/wire/stream";
import type { Console } from "./console.ts";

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
  let body = false;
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
    if (top === 116) body = raw[i] === GLYPH;
    while (raw[i] === GLYPH) {
      const slot = raw[i + 4] ?? 0;
      if (slot < 0x10000 || slot >= 0x14000 || slot % 128 || raw[i + 5] !== 0x3990) return false;
      i += 9;
    }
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
    body,
    dialogue: opening ? { ...d, opening: true as const } : more ? { ...d, more: true as const } : d,
  };
}

const closing = new WeakMap<Console, Dialogue["prompt"]>();
// The reference stages the words, frame mask and pointer on different
// ticks. A pending question may already accept input before it appears.
// A closed canvas can remain in video memory until a later menu reuses
// the same tile slots. Do not send those stamped letters on the next tick.
// Keep the exact source identity, never the address alone.
const retired = new WeakMap<Console, Map<number, Origin>>();
const merchants = new WeakSet<Console>();
export function flatSpeech(
  c: Console,
  d: Dialogue | undefined,
  frame: number,
  merchant = false,
  story = false,
  windows: Cover[] = [],
) {
  const scene = planes(c, d, frame);
  scene.covers.push(...windows);
  // A published merchant owns both main text planes and the first cursor
  // group. LeaveShop withdraws the offer two ticks before the old maps clear.
  // Keep the field and map, and never cover an unsupported exchange.
  if (merchant) merchants.add(c);
  else if (!d?.shopGreeting) merchants.delete(c);
  if (
    merchants.has(c) &&
    c.view.getUint32(0x04000008, true) === 0x1d020003 &&
    c.view.getUint32(0x0400000c, true) === 0x1f081e01
  ) {
    scene.covers.push(
      { at: 0x06000000, size: 0x4000 },
      { at: 0x0600e800, size: 0x1000 },
      { at: 0x07000000, size: 8 * 8, objects: true },
    );
  }
  // Story owns both main planes, including the heading and palette uploaded
  // under the opening fade. The other screen still draws the live map.
  if (story)
    scene.covers.push(
      { at: 0x05000000, size: 0x200 },
      { at: 0x06000000, size: 0x6060 },
      { at: 0x06008000, size: 0x2400 },
      { at: 0x0600f000, size: 0x1000 },
    );
  if (!scene.covers.length && !retired.has(c)) return scene;
  const old = retired.get(c) ?? new Map<number, Origin>();
  const { covers } = scene;
  for (const { at, size, objects } of covers) {
    // The field still reads its backdrop colour after the story closes.
    if (objects || at < 0x06000000) continue;
    for (const o of c.origins.overlapping(at, at + size)) {
      if (o.start < at || o.end > at + size) continue;
      if (story ? !(o.start & 3) && !(o.end & 3) : o.tile && !(o.start & 31) && o.end === o.start + 32)
        old.set(o.start, o);
    }
  }
  const spans = covers.slice();
  for (const [at, o] of old) {
    if (c.origins.ranges[firstEndingAfter(c.origins.ranges, at)] !== o) {
      old.delete(at);
      continue;
    }
    if (spans.some((s) => at >= s.at && at < s.at + s.size)) continue;
    const last = covers.at(-1);
    if (last && !last.objects && last.at + last.size === at) last.size += o.end - at;
    else covers.push({ at, size: o.end - at });
  }
  if (old.size) retired.set(c, old);
  else retired.delete(c);
  return scene;
}

function planes(c: Console, d: Dialogue | undefined, frame: number) {
  const covers: Cover[] = [];
  if (!d) {
    // The final staging pass clears the maps but can still upload the
    // old words to the now disabled message plane.
    if (c.view.getUint32(0x0400000c, true) === 0x1f081e01 && !(c.view.getUint32(0x04000000, true) & 0xc00))
      covers.push({ at: 0x6009800, size: 0x4800 });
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
    const frameMask = half(0x600f380);
    if (v.getUint32(0x0400000c, true) !== 0x1f081e01 || (frameMask !== 6 && frameMask !== 17))
      return { covers, dialogue: undefined };
    covers.push({ at: 0x6009800, size: 0x4800 }, { at: 0x600f000, size: 0x1000 });
    if ((m[0x6008000 + 22 * 1024 + 16 * 32 + 24] ?? 0) & 15) dialogue = { ...d, more: true };
    visible = half(0x600f000 + 9 * 64 + 62) === 16;
    // The mask leads the first label by two ticks.
    if (visible && d.prompt && frame - d.frame < 3) dialogue = { ...dialogue, questionPhase: "frame" };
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
    } else if (d.prompt) {
      // The service stages its letter tiles one tick before the sprite list.
      const owner = v.getUint32(c.game.gInput.value + 48, true);
      const canvas = v.getUint32(owner + 16, true);
      const layout = v.getUint32(canvas + 4, true);
      const offset = v.getUint32(layout + 48, true);
      if (offset <= 0x40000 - 52 * 32 && !(offset & 31) && v.getUint32(layout + 52, true) === 36 * 32)
        covers.push({ at: 0x6400000 + offset, size: 52 * 32 });
    }
  }
  if (!bg && !prompt.service) return { covers, dialogue };
  if (visible) {
    closing.set(c, prompt);
    if (!d.prompt) dialogue = { ...dialogue, leaving: prompt };
  } else {
    closing.delete(c);
    if (d.prompt) dialogue = { ...dialogue, questionPhase: "opening" };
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
    if (dialogue.cursorPhase === undefined)
      dialogue = {
        ...dialogue,
        cursorPhase: tile >> 2,
        ...(!visible && !d.prompt && { leaving: prompt, questionPhase: "opening" as const }),
      };
  }
  return { covers, dialogue };
}

const lastQuestion = new WeakMap<Console, string>();

// The allocation task owns both the choice and the message. Its drawing
// still contains the last line for one frame after the task releases input.
export function skillQuestion(
  c: Console,
  raw: Uint32Array,
  covers: Cover[],
  language: number,
  display: Dialogue | undefined,
) {
  const end = raw.length - 6;
  if (raw[end] !== SKY || raw[end + 4] !== 0x150) return;
  let start = 0;
  while (start < end && raw[start] !== WINDOW) start += 1 + ((raw[start] ?? 0) >>> 8);
  if (start >= end) return;
  const { view } = c;
  const text = display?.page.text ?? lastQuestion.get(c);
  if (!text) return;
  lastQuestion.set(c, text);
  const facts: SkillQuestion = { language, text, visible: 0 };
  let body = false,
    row = -1;
  for (let i = start; i < end; i += 1 + ((raw[i] ?? 0) >>> 8)) {
    switch (raw[i]) {
      case WINDOW:
        body = raw[i + 2] === 116 << 12;
        if (!body) facts.choices = { visible: 0 };
        break;
      case 0x11:
        row++;
        break;
      case 0x112:
        break;
      case GLYPH:
        if (body) facts.visible++;
        else if (facts.choices) {
          facts.choices.visible++;
          if (raw[i + 6] === 0xf0a) facts.choices.touched = row;
        }
        break;
      default:
        return;
    }
  }
  if (!body) return;
  if (facts.choices) {
    for (let i = 0; i < 8; i++) {
      const at = 0x07000000 + 8 * i,
        y = view.getUint16(at, true);
      if ((y === 152 || y === 168) && view.getUint16(at + 2, true) >> 14 === 1) {
        facts.choices.arrow = { row: (y - 152) / 16, phase: i };
        covers.push({ at: 0x07000000, size: 64, objects: true });
        break;
      }
    }
  }
  const drawing = raw.slice(0, start + 6);
  drawing.set(raw.subarray(end), start);
  return { facts, drawing };
}
