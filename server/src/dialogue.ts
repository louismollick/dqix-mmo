import { kerning, readFont } from "@dqix/rom/glyph";
import { member, strings } from "@dqix/rom/strings";
import type { Dialogue, Page, Prompt } from "@dqix/wire/facts";
import type { ActionReply, MenuAnswer } from "@dqix/wire/messages";
import type { Console, Input, Program } from "./console.ts";
import { readList } from "./lists.ts";
import { readVitals } from "./vitals.ts";

const SPACE = -1,
  BREAK = -2,
  SILENT = -3;
function text(c: Console, codes: number[]) {
  return codes
    .map((g) => (g === SPACE ? " " : g === BREAK ? "\n" : g === SILENT ? "\t" : c.models.program.letters[g]))
    .join("");
}
function pageOf(c: Console, revision: string, codes: number[], speaker: number[], end: Page["end"]): Page {
  return { revision, text: text(c, codes), ...(speaker.length && { speaker: text(c, speaker) }), end };
}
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
  const prefix = speaker.length ? `//${text(c, speaker)}// ` : "";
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
        pages.push(pageOf(c, revision(c.messagePage + pages.length + 1), tokens, speaker, stop));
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
  const end = half(0x230);
  if (end > 128) return;
  for (let i = 0; i < count; i++) {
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
    const codes: number[] = [];
    let j = half(0x220 + 2 * i);
    for (;;) {
      if (j >= end) return;
      const code = half(0x120 + 2 * j++);
      if (code === 0xff01) break;
      if (code === 0xff19) codes.push(SPACE);
      else if (code < 128) codes.push(m[w + 0x9cf + 28 * code] ?? 0);
      else return;
    }
    if (!codes.length) return;
    options.push({ id, label: text(c, codes) });
  }
  return {
    options,
    cancel: true,
    cursor: word(0x8c),
    wrap: !!m[at + 0xad],
  };
}

// A service (for example a priest) has a separate canvas and may
// never ask for B.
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
  const language = v.getUint32(host + 28, true);
  const label = strings(member(c.models.program.rom, "data/bin/strstd.gp2", [4, 3, 0, 2, 1], language));
  return {
    options: [
      { id: "yes", label: label(27) },
      { id: "no", label: label(28) },
    ],
    cancel: !!v.getUint32(host + 52, true),
    cursor,
    wrap: true,
    service: true,
  };
}

// The conversion can span multiple ticks. Only publish a complete run.
// Timers and other cues split the reveal, even inside a single page.
function read(
  c: Console,
  frame: number,
  revision: (page: number) => string,
  presentation = false,
): Dialogue | undefined {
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
    (!presentation && (v.getUint32(rect + 8, true) !== 2 || byte(0x19d1))) ||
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
      const page = pageOf(c, revision(c.messagePage), glyphs, speaker, stop);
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
      const layer = byte(0x19cc) ? "background" : "world";
      if (word(0x185c) !== (layer === "background" ? 124 : 126)) return;
      return {
        page,
        muted: !!byte(0x19d3),
        layer,
        frame,
        position: pos - first,
        limit: Math.min(limit, glyphs.length),
        waiting: state !== 5,
        ...(state !== 5 && page.end === "script" && c.game.shop_greeting() && { shopGreeting: true }),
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
      (code >= 0xff1a && code <= 0xff1c) || // Timed pause, healing and party status.
      code === 0xff1e ||
      (code >= 0xff35 && code <= 0xff48) ||
      code === 0xff4b || // Play a sound effect.
      (code >= 0xff4d && code <= 0xff50) || // Set its volume.
      (code >= 0xff0f && code <= 0xff13) ||
      code === 0xff2a ||
      code === 0xff2c ||
      code === 0xff2d
    ) {
      if (i >= pos) limit = Math.min(limit, glyphs.length);
      glyphs.push(SILENT);
    } else return;
  }
}

function same(a: MenuAnswer, b: MenuAnswer) {
  return (
    a.type === b.type &&
    a.revision === b.revision &&
    (a.type === "advance" ||
      (a.type === "pick" && b.type === "pick" && a.row === b.row) ||
      (a.type === "choose" && b.type === "choose" && a.option === b.option))
  );
}

// A native list behind the browser must neither offer nor accept picks.
function browserMenu(c: Console) {
  return c.fieldMenu || c.game.shop_greeting() || c.game.battle_choosing();
}

/** The socket owns a single unacknowledged answer. Recheck it before
 * every input and acknowledge only after the solo or group transaction. */
export class Conversation {
  private current: Dialogue | undefined;
  private lastPage: Dialogue | undefined;
  private active: ReturnType<typeof readList>;
  private scope = crypto.randomUUID();
  private console: Console | undefined;
  private visiting = false;
  private attempts = 0;
  get list() {
    return this.active?.list;
  }
  private pending: MenuAnswer | undefined;
  private key = "";
  private owner = "";
  constructor(private hero: string) {}

  show(c: Console, frame: number) {
    if (c !== this.console || !!c.receiveParty !== this.visiting) {
      this.current = this.lastPage = undefined;
      this.scope = crypto.randomUUID();
      this.console = c;
      this.visiting = !!c.receiveParty;
    }
    const speech = this.speech(c, frame);
    if (speech) this.lastPage = speech;
    const previous = this.active;
    this.active = speech?.prompt || browserMenu(c) ? undefined : readList(c, this.scope);
    if (previous && !this.active) this.scope = crypto.randomUUID();
    return speech;
  }
  // An embedded window keeps its own input. Never intercept a press
  // for a question the publisher could not separate from its owner.
  nativeWindow() {
    this.current = this.lastPage = undefined;
  }
  // The dialogue task withdraws input before clearing its picture. Between
  // pages the old line can remain for one frame while the next is composed.
  caption(c: Console, frame: number): Dialogue | undefined {
    const v = c.view,
      w = v.getUint32(0x0210781c, true);
    if (w < 0x02000000 || w + 0x1e30 > 0x02400000) return;
    const word = (i: number) => v.getUint32(w + i, true);
    const loading = word(0x9a0) === 5;
    const closing = word(0x9a0) === 0 && v.getUint8(w + 0x19d1);
    if (!(loading && word(0x78) <= word(0x88)) && !closing) {
      this.lastPage = undefined;
      return;
    }
    const last = this.lastPage;
    if (!word(0x998)) this.lastPage = undefined;
    const source = last ?? read(c, frame, (n) => String(n), true);
    if (!source || (source.layer === "background" && !word(0x998))) return;
    return {
      page: source.page,
      layer: source.layer,
      waiting: !!closing,
      frame: source.frame,
      position: 0,
      limit: source.limit,
      ahead: [],
      muted: true,
    };
  }
  private speech(c: Console, frame: number) {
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
    ].join();
    const old = this.current;
    if (key === this.key && old && (old.waiting || pos - word(0x88) <= old.limit)) return old;
    this.key = key;
    this.owner = Bun.hash(
      this.hero + c.models.program.version + v.getBigUint64(c.game.gInput.value, true) + !!c.receiveParty,
    ).toString(36);
    this.current = read(c, frame, (page) => `${this.owner}-${page}`);
    return this.current;
  }
  submit(c: Console, action: MenuAnswer): ActionReply | undefined {
    const reply = { type: "actionReply", id: action.id } as const;
    if (c.answer?.id === action.id) return same(c.answer, action) ? reply : { ...reply, reason: "invalid" };
    if (this.pending)
      return this.pending.id === action.id && same(this.pending, action)
        ? undefined
        : { ...reply, reason: "stale" };
    this.attempts = 0;
    if ((action.type === "pick" && !this.list?.pick) || !this.command(c, action))
      return { ...reply, reason: "stale" };
    this.pending = action;
  }
  private command(c: Console, a: MenuAnswer) {
    if (c !== this.console || !!c.receiveParty !== this.visiting) return;
    if (a.type === "pick") {
      const list = this.list;
      if (!browserMenu(c) && list?.revision === a.revision && list.rows[a.row] && this.attempts < 8)
        return this.active?.generation;
      return;
    }
    const d = this.current;
    if (!d || a.revision !== d.page.revision || a.revision !== `${this.owner}-${c.messagePage}`) return;
    if (a.type === "advance") return d.page.end === "next" || d.page.end === "close" ? 2 : undefined;
    if (!d.prompt) return;
    if (a.option === "cancel") return d.prompt.cancel ? 3 : undefined;
    const i = d.prompt.options.findIndex((o) => o.id === a.option);
    if (i >= 0) return i + 4;
  }
  input(c: Console, keys: Input, idle = true): Input {
    const action = this.pending;
    if (action?.type === "pick") {
      // Let the game apply the queued moves first, including its skip
      // rules and side effects. Never substitute A on another row.
      if (!idle) return keys;
      const revision = this.command(c, action);
      this.attempts++;
      if (revision && this.active?.list.cursor === action.row && this.list?.pick)
        return { buttons: 0, pick: { action, revision, index: this.active.index } };
      return { buttons: 0 };
    }
    if (action && c.answer?.id !== action.id && this.current?.waiting) {
      const command = this.command(c, action);
      if (command) return { buttons: 0, dialogue: { page: c.messagePage, command, action } };
    }
    // A press sent before the browser saw the prompt cannot answer it.
    return this.current?.prompt ? { buttons: 0 } : keys;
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
