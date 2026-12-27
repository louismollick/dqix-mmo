import { kerning, readFont } from "@dqix/rom/glyph";
import { BREAK, type Dialogue, type Page, type Prompt, SILENT, SPACE } from "@dqix/wire/dialogue";
import type { ActionReply, DialogueAction } from "@dqix/wire/messages";
import type { Console, Input, Program } from "./console.ts";
import { readVitals } from "./vitals.ts";

const fonts = new WeakMap<Program, ReturnType<typeof metrics>>();
function metrics({ rom }: Program) {
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const glyphs = readFont(table, rom.file("data/pack_lv5/fd_me.bin"));
  const ids = new Map(glyphs.map(({ code }, i) => [code, i] as const).reverse());
  const kern = kerning(table);
  return { glyphs, ids, kern };
}

// The script already substituted names, counts and nouns in this buffer.
// Follow only plain runs after an unconditional page break. Never look up
// branch labels or evaluate another script to predict a reply.
function following(c: Console, w: number, revision: (page: number) => string, speaker: number[]) {
  const { view, memory } = c;
  const start = view.getUint32(w + 0x48, true);
  const end = start + view.getUint32(w + 0x68, true);
  let at = view.getUint32(w + 0x58, true);
  if (start < 0x02000000 || end > 0x02400000 || end - start > 0x960 || at < start || at + 2 > end) return [];
  const { program } = c.models;
  const font = fonts.get(program) ?? metrics(program);
  fonts.set(program, font);
  const { glyphs, ids, kern } = font;
  // Only reuse the nameplate if the next page repeats it verbatim.
  const prefix = speaker.length
    ? `//${speaker.map((id) => (id === SPACE ? " " : c.models.program.letters[id])).join("")}// `
    : "";
  const pages: Page[] = [];
  while (at + 2 < end && view.getUint16(at, true) === 0xff0d) {
    at += 2;
    if (prefix) {
      if (
        at + prefix.length >= end ||
        String.fromCharCode(...memory.subarray(at, at + prefix.length)) !== prefix
      )
        return pages;
      at += prefix.length;
    }
    const tokens: number[] = [];
    let x = 0,
      previous = 255,
      space = -1,
      width = 0,
      rows = 1;
    let margin = memory[at] === 42 ? 2 : 0;
    for (;;) {
      if (at + 1 >= end || tokens.length >= 318 || rows > 3) return pages;
      const code = view.getUint16(at, true);
      if (code >= 0xff00) {
        if (code === 0xff18) {
          tokens.push(BREAK);
          x = margin = 0;
          previous = 255;
          space = -1;
          rows++;
          at += 2;
          continue;
        }
        if (!tokens.some((t) => t >= 0)) return pages;
        const stop = ending(code);
        if (!stop || stop === "timer") return pages;
        pages.push({ revision: revision(c.messagePage + pages.length + 1), glyphs: tokens, end: stop });
        break;
      }
      if (memory[at] === 32) {
        x += 4;
        previous = 255;
        tokens.push(SPACE);
        space = tokens.length;
        width = x;
        at++;
        continue;
      }
      // A nameplate, unknown tag or embedded layout instruction needs
      // the original page setup, even when the words look printable.
      if (code === 0x2f2f) return pages;
      let next = at + 1;
      if (memory[at] === 60) {
        while (next < end && next - at < 16 && memory[next] !== 62) next++;
        if (next >= end || memory[next] !== 62) return pages;
        next++;
      }
      const id = ids.get(String.fromCharCode(...memory.subarray(at, next)));
      if (id === undefined) return pages;
      const glyph = glyphs[id];
      if (!glyph) return pages;
      const step = glyph.width + (kern.get(previous + (id << 8)) ?? 0);
      if (x + step > 227 + margin) {
        if (space < 0) return pages;
        tokens.splice(space, 0, BREAK);
        rows++;
        x -= width;
        margin = 0;
        space = -1;
      }
      tokens.push(id);
      x += step + 1;
      previous = id;
      at = next;
      if (glyph.code === "-") {
        space = tokens.length;
        width = x;
      }
    }
  }
  return pages;
}

function ending(code: number): Page["end"] | undefined {
  if (code === 0xff0d) return "next";
  if (code === 0xff01 || code === 0xff02) return "close";
  if (code >= 0xff04 && code <= 0xff08) return "choice";
  if (code === 0xff0a) return "script";
  if (code === 0xff03 || code === 0xff0b || code === 0xff0c) return "timer";
}

function list(c: Console, w: number, at: number, script: boolean): Prompt | undefined {
  const { memory: m, view: v } = c;
  const word = (i: number) => v.getUint32(at + i, true);
  const half = (i: number) => v.getUint16(at + i, true);
  const count = word(0xdc);
  if (
    count < 2 ||
    count > (script ? 6 : 2) ||
    count !== word(0x7c) ||
    count !== m[at + 0x232] ||
    !m[at + 0x233] ||
    !m[at + 0x234] ||
    word(0xbc) !== 2 ||
    !m[at + 0xb1] ||
    word(0x78) !== 1 ||
    word(0x8c) >= count
  )
    return;
  const quest = v.getUint32(w + 0x98c, true) === 1;
  const options = [];
  for (let i = 0; i < count; i++) {
    const glyphs: number[] = [];
    for (let j = half(0x220 + 2 * i); j < half(0x230) && j < 128; j++) {
      const code = half(0x120 + j * 2);
      if (code === 0xff01) break;
      if (code === 0xff19) glyphs.push(SPACE);
      else if (code < 128) glyphs.push(v.getUint8(w + 0x9cf + 28 * code));
      else return;
    }
    const id = script
      ? i === count - 1
        ? "leave"
        : `stop-${m[at - 0x2c + 0x18 + i]}`
      : quest
        ? i
          ? "decline"
          : "accept"
        : i
          ? "no"
          : "yes";
    options.push({ id, glyphs });
  }
  return {
    options,
    cancel: true,
    cursor: word(0x8c),
    wrap: !!m[at + 0xad],
    x: half(0xb4),
    y: half(0xb6),
    width: half(0xb8),
    step: word(0xd8),
  };
}

// A service (for example a priest) has a separate canvas and may
// never ask for B. Its option names are global game strings.
function service(c: Console): Prompt | undefined {
  const { view: v, memory: m } = c;
  const host = c.game.gInput.value;
  const at = v.getUint32(host + 48, true);
  if (at < 0x02000000 || at > 0x023fff00) return;
  const cursor = v.getUint8(at + 0x14);
  const canvas = v.getUint32(at + 0x10, true);
  if (cursor > 1 || canvas < 0x02000000 || canvas > 0x023fff00 || m[canvas + 8] !== 2) return;
  const layout = v.getUint32(canvas + 4, true);
  if (layout < 0x02000000 || layout > 0x023fff00) return;
  return {
    options: [
      { id: "yes", stringId: 27 },
      { id: "no", stringId: 28 },
    ],
    cancel: !!v.getUint32(host + 52, true),
    cursor,
    wrap: true,
    x: v.getUint8(layout + 0x38),
    y: v.getUint8(layout + 0x39),
    width: v.getUint8(layout + 0x3a),
    step: 16,
  };
}

function sourceOf(c: Console) {
  const at = c.view.getUint32(c.game.gInput.value + 56, true);
  for (const span of c.origins.overlapping(at, at + 1)) {
    if (!span.map && !span.tile && span.archive >= 0)
      return { archive: span.archive, offset: span.offset + at - span.start };
  }
}

// The conversion can span multiple ticks. Only publish a complete run.
// Timers and other cues split the reveal, even inside a single page.
function read(c: Console, frame: number, revision: (page: number) => string): Dialogue | undefined {
  const { view: v } = c;
  const w = v.getUint32(0x0210781c, true);
  if (w < 0x02000000 || w + 0x1e30 > 0x02400000) return;
  const word = (i: number) => v.getUint32(w + i, true);
  const byte = (i: number) => v.getUint8(w + i);
  // The text can be ready several ticks before the window opens.
  // Start the local clock at the same gate as UpdateMessageWindow.
  const rect = word(0x1e20);
  if (
    !word(0x998) ||
    rect < 0x02000000 ||
    rect + 12 > 0x02400000 ||
    v.getUint32(rect + 8, true) !== 2 ||
    byte(0x19d1) ||
    !byte(0x19b1) ||
    byte(0x19dc) !== 1 ||
    byte(0x19b4) ||
    byte(0x19b8) ||
    byte(0x19c5) ||
    byte(0x19ce) ||
    byte(0x195b) & 4 ||
    word(0x1858) !== 2 ||
    word(0x1864) !== 20 ||
    word(0x74) > word(0x88)
  )
    return;
  // Battle results can use a field-sized box. The encounter also
  // consumes its dismiss button, so keep that entire task on its path.
  if (readVitals(c, true)?.battle) return;
  const at = word(0x4c),
    count = word(0x6c),
    pos = word(0x78),
    first = word(0x88),
    state = word(0x9a0);
  if (!count || count > 320 || at < 0x02000000 || at + 2 * count > 0x02400000 || pos > count || first > count)
    return;
  const glyphs: number[] = [],
    speaker: number[] = [];
  const controls: Dialogue["controls"] = [];
  let wait = byte(0x19ac);
  let limit = Infinity;
  for (let i = 0; i < count; i++) {
    const code = v.getUint16(at + i * 2, true);
    const stop = ending(code);
    if (stop) {
      if (i < first || i < pos || !glyphs.length) return;
      if (speaker.length) {
        const { letters } = c.models.program;
        if (speaker.at(-1) === SPACE) speaker.pop();
        if (letters[speaker[0] ?? -1] !== "//" || letters[speaker.at(-1) ?? -1] !== "//") return;
        speaker.pop();
        speaker.shift();
      }
      const page: Page = { revision: revision(c.messagePage), glyphs, end: stop };
      if (stop === "close" && byte(0x19be)) page.end = "script";
      const fieldList = v.getUint32(c.game.gInput.value + 44, true);
      const prompt =
        state === 6 && byte(0x19ba) && stop === "choice"
          ? list(c, w, w + 0x90, false)
          : state === 3 && fieldList >= 0x02000000 && fieldList < 0x023ff000
            ? list(c, w, fieldList, true)
            : state === 3
              ? service(c)
              : undefined;
      if (stop === "timer") {
        const ticks =
          code === 0xff0c
            ? byte(0x1960)
            : code === 0xff0b
              ? v.getInt16(w + 0x19da, true) >= 0
                ? word(0x19da) & 65535
                : byte(0x195e)
              : 0;
        controls.push({ at: glyphs.length, kind: "timer", ticks });
      }
      const source = sourceOf(c);
      const layer = byte(0x19cc) ? "background" : "world";
      if (word(0x185c) !== (layer === "background" ? 124 : 126)) return;
      return {
        page,
        controls,
        muted: !!byte(0x19d3),
        ...(source && { source }),
        layer,
        speaker,
        frame,
        position: pos - first,
        limit: Math.min(limit, glyphs.length),
        waiting: state !== 5,
        ahead: stop === "next" ? following(c, w, revision, speaker) : [],
        ...(prompt && { prompt }),
      };
    }
    if (i < first) {
      if (code < 128) speaker.push(byte(0x9cf + 28 * code));
      else if (code === 0xff19) speaker.push(SPACE);
      continue;
    }
    if (code < 128) glyphs.push(byte(0x9cf + 28 * code));
    else if (code === 0xff18) glyphs.push(BREAK);
    else if (code === 0xff19) glyphs.push(SPACE);
    else if (code >= 0xff14 && code <= 0xff17) glyphs.push(SILENT);
    else if (
      code === 0xff1a ||
      code === 0xff1e ||
      (code >= 0xff35 && code <= 0xff48) ||
      code === 0xff0f ||
      code === 0xff10 ||
      code === 0xff11 ||
      code === 0xff12 ||
      code === 0xff13 ||
      code === 0xff2a ||
      code === 0xff2c ||
      code === 0xff2d
    ) {
      if (i >= pos) {
        const at = glyphs.length;
        limit = Math.min(limit, at);
        if (code === 0xff1a || code === 0xff1e) {
          controls.push({ at, kind: "pause", ticks: word(0x186c + 4 * (wait++ & 3)) });
        } else controls.push({ at, kind: code >= 0xff35 ? "jingle" : "script" });
      }
      glyphs.push(SILENT);
    } else return;
  }
}

function same(a: DialogueAction, b: DialogueAction) {
  return (
    a.type === b.type &&
    a.revision === b.revision &&
    (a.type === "advance" || (b.type === "choose" && a.option === b.option))
  );
}

/** The socket owns a single unacknowledged answer. Recheck it before
 * every input and acknowledge only after the solo or group transaction. */
export class Conversation {
  private current: Dialogue | undefined;
  private pending: DialogueAction | undefined;
  private key = "";
  private owner = "";
  private console: Console | undefined;
  private linked = false;
  constructor(private hero: string) {}

  show(c: Console, frame: number) {
    const w = c.view.getUint32(0x0210781c, true);
    if (w < 0x02000000 || w + 0x1e30 > 0x02400000 || !c.view.getUint32(w + 0x998, true)) {
      this.key = "";
      this.current = undefined;
      return;
    }
    const { view: v } = c;
    const word = (i: number) => v.getUint32(w + i, true);
    const pos = word(0x78);
    const host = c.game.gInput.value;
    const fieldList = v.getUint32(host + 44, true);
    const key = [
      c.messagePage,
      word(0x6c),
      word(0x74),
      word(0x9a0),
      word(0x185c),
      v.getUint8(w + 0x19d1),
      word(0x14c),
      word(0x11c),
      fieldList,
      fieldList >= 0x02000000 && fieldList < 0x023ff000 && v.getUint32(fieldList + 0xbc, true),
      v.getUint32(host + 48, true),
      v.getUint32(host + 52, true),
      !!c.receiveParty,
    ].join();
    const old = this.current;
    if (c === this.console && key === this.key && old && (old.waiting || pos - word(0x88) <= old.limit))
      return old;
    this.key = key;
    this.console = c;
    this.linked = !!c.receiveParty;
    this.owner = Bun.hash(
      this.hero + c.models.program.version + v.getBigUint64(c.game.gInput.value, true) + !!c.receiveParty,
    ).toString(36);
    this.current = read(c, frame, (page) => `${this.owner}-${page}`);
    return this.current;
  }
  submit(c: Console, action: DialogueAction): ActionReply | undefined {
    const reply = { type: "actionReply", id: action.id } as const;
    if (c.answer?.id === action.id) return same(c.answer, action) ? reply : { ...reply, reason: "invalid" };
    if (this.pending)
      return this.pending.id === action.id && same(this.pending, action)
        ? undefined
        : { ...reply, reason: "stale" };
    if (!this.command(c, action)) return { ...reply, reason: "stale" };
    this.pending = action;
  }
  private command(c: Console, a: DialogueAction) {
    const d = this.current;
    if (
      c !== this.console ||
      !!c.receiveParty !== this.linked ||
      !d ||
      a.revision !== d.page.revision ||
      a.revision !== `${this.owner}-${c.messagePage}`
    )
      return;
    if (a.type === "advance") return d.page.end === "next" || d.page.end === "close" ? 2 : undefined;
    if (!d.prompt) return;
    if (a.option === "cancel") return d.prompt.cancel ? 3 : undefined;
    const i = d.prompt.options.findIndex((o) => o.id === a.option);
    if (i >= 0) return i + 4;
  }
  input(c: Console, keys: Input): Input {
    const action = this.pending;
    if (!action || c.answer?.id === action.id || !this.current?.waiting) return keys;
    const command = this.command(c, action);
    return command ? { buttons: 0, dialogue: { page: c.messagePage, command, action } } : keys;
  }
  committed(c: Console): ActionReply | undefined {
    const a = this.pending;
    if (!a) return;
    const accepted = c.answer?.id === a.id;
    if (!accepted && this.command(c, a)) return;
    this.pending = undefined;
    return { type: "actionReply", id: a.id, ...(!accepted && { reason: "stale" as const }) };
  }
}
