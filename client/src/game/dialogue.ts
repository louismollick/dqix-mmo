import { kerning } from "@dqix/rom/glyph";
import { cursor } from "@dqix/sound/cues";
import type { SoundMessage } from "@dqix/sound/messages";
import type { Dialogue, Page, Prompt } from "@dqix/wire/facts";
import {
  type ActionReply,
  type ClientMessage,
  type DialogueAction,
  FRAME_MS,
  type MenuAnswer,
  type PickRow,
  stickButtons,
} from "@dqix/wire/messages";
import type { ShownLetter } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";
import { MenuRepeat, stepRow } from "./menu-choice.ts";

type Point = { x: number; y: number };

const PEN = 4096;
const USED = PEN | 0xc0f; // everything but directions and shoulders

/** The worker receives changes only. Keep the physical buttons across
 * windows, but don't carry a confirm, cancel or tap back into the field. */
export class HeldButtons {
  private nativeTyping = false;
  private lastTyping = -Infinity;

  nativeText(typing: boolean | undefined, frame: number) {
    // The game can finish typing four ticks before it draws the
    // final glyph. Leaving the window clears the guard immediately.
    if (typing === undefined) this.lastTyping = -Infinity;
    else if (typing) this.lastTyping = frame;
    this.nativeTyping = frame - this.lastTyping <= 4;
  }

  private raw = 0;
  private angle: number | undefined;
  // Buttons (and the pen) that went down in the latest change.
  edges = 0;
  private ignored = 0;

  // A direction already held in the field is not a new menu press.
  beginMenu() {
    this.ignored = this.raw;
    this.capture(true);
  }
  get directionHeld() {
    return !!(this.raw & 240);
  }
  get held() {
    return this.raw & ~this.ignored & ~this.blocked;
  }
  get tapped() {
    return !!(this.edges & PEN);
  }
  private blocked = 0;
  private captured = false;

  // Menus and speech can submit a release while a direction is still
  // physically held. A new field must resume from the actual wire input.
  private last: Extract<ClientMessage, { type: "input" }> = { type: "input", number: 0, buttons: 0 };
  get sent() {
    return this.last;
  }
  get pressed() {
    return !!(this.last.buttons || this.last.touch);
  }
  submit(buttons: number, touch?: Point) {
    this.last = {
      type: "input",
      number: this.last.number + 1,
      buttons,
      ...(touch && { touch }),
      // Native menus can replay a queued direction after the stick has turned.
      ...(this.angle !== undefined && (buttons & 240) === stickButtons(this.angle) && { angle: this.angle }),
    };
    return this.last;
  }

  change(buttons: number, point?: Point, angle?: number) {
    this.angle = angle;
    const mask = buttons | (point ? PEN : 0);
    const pressed = mask & ~this.raw;
    this.edges = pressed;
    this.raw = mask;
    this.ignored &= mask;
    this.blocked &= mask;
    if (this.captured) {
      this.blocked |= mask & USED;
      return { buttons: pressed & buttons, point: pressed & PEN ? point : undefined };
    }
    // A raw press could reach the game after it finished typing. Keep
    // that press blocked until release, even if another button changes.
    if (this.nativeTyping) this.blocked |= mask & (3 | PEN);
    return { buttons: buttons & ~this.blocked, point: this.blocked & PEN ? undefined : point };
  }

  connecting() {
    this.blocked |= this.raw & ~240;
  }

  capture(active: boolean) {
    if (this.captured === active) return;
    this.captured = active;
    if (active) {
      this.blocked |= this.raw & USED;
      return 0;
    }
    return this.raw & ~(this.blocked | PEN);
  }
}

const SPACE = -1,
  BREAK = -2,
  SILENT = -3;
function layout(
  glyphs: number[],
  font: GameFont,
  kern: Map<number, number>,
  left: number,
  top: number,
  origin: "ink" | "cell",
) {
  let x = left,
    y = top,
    previous = 255;
  const letters = glyphs.map((glyph): ShownLetter | undefined => {
    if (glyph === BREAK) {
      x = left;
      y += 20;
      previous = 255;
      return undefined;
    }
    if (glyph === SPACE) {
      x += 4;
      previous = 255;
      return undefined;
    }
    const shape = font.glyphs[glyph];
    if (!shape) return undefined;
    x += kern.get(previous + (glyph << 8)) ?? 0;
    previous = glyph;
    const letter = {
      x: x + (origin === "ink" ? shape.left : 0),
      y,
      font: 1,
      glyph,
      colour: 65535,
      shown: 0x3e3e3e,
      place: 0,
      isSprite: false,
      outline: -1,
    };
    x += shape.width + 1;
    return letter;
  });
  return { letters, width: x - left };
}

export class SpeechFont {
  private readonly codes;
  private readonly kern;
  constructor(
    table: Uint8Array,
    private font: GameFont,
  ) {
    this.kern = kerning(table);
    this.codes = new Map(font.glyphs.map(({ code }, i) => [code, i] as const).reverse());
  }
  glyphs(text: string) {
    const ids: number[] = [];
    for (let i = 0; i < text.length; ) {
      const c = text.charAt(i++);
      if (c === " ") ids.push(SPACE);
      else if (c === "\n") ids.push(BREAK);
      else if (c === "\t") ids.push(SILENT);
      else {
        // Some named signs contain the closing bracket themselves.
        let code = c;
        if (c === "<" || (c === "/" && text[i] === "/")) {
          for (let j = i + 1; j <= text.length && j <= i + 16; j++) {
            const token = text.slice(i - 1, j);
            if (this.codes.has(token)) {
              code = token;
              i = j;
              break;
            }
          }
        }
        ids.push(this.codes.get(code) ?? SILENT);
      }
    }
    return ids;
  }
  advance(previous: number, glyph: number) {
    return (this.font.glyphs[glyph]?.width ?? 3) + 1 + (this.kern.get(previous + 256 * glyph) ?? 0);
  }
  line(text: string, x: number, y: number, origin: "ink" | "cell" = "ink") {
    return layout(this.glyphs(text), this.font, this.kern, x, y, origin);
  }
  // Nameplates use unkerned advances. The opening sign adds a dot to
  // the origin but does not contribute to the width of the window.
  heading(text: string) {
    const glyphs = this.glyphs(text);
    const advance = (g: number) => (this.font.glyphs[g]?.width ?? 3) + 1;
    const width = glyphs.reduce((n, g) => n + advance(g), 0),
      padding = 26 - (width & 7);
    let x = 2 + (padding >> 1);
    const letters = [...this.glyphs("//"), ...glyphs].map((glyph) => {
      const letter = { x, glyph };
      x += advance(glyph);
      return letter;
    });
    return { width: width + padding, letters };
  }
  question(p: Prompt, speaker?: string) {
    const lines = p.options.map((o) => this.line(o.label, 0, 0));
    const max = Math.max(...lines.map((l) => l.width));
    const width = p.service ? max + 23 : ((max + 31) & ~7) - 4;
    const step = 16,
      x = 254 - width,
      height = 12 + step * lines.length;
    // Lift short service menus three tiles clear of the nameplate when
    // they would overlap. Leave room at the top for the field controls.
    const left = Math.min((x & ~7) + 2, x - 4);
    const lift = p.service && speaker && 92 - height >= 24 && left < 2 + this.heading(speaker).width;
    const y = (lift ? 92 : 116) - height;
    return { x, y, width, height, step, lines };
  }
}
export type Speech = {
  letters: ShownLetter[];
  prepared: string;
  turning: boolean;
  cursor?: { x: number; y: number; to: number };
};

/** Presentation follows the local clock. The next answer only leaves
 * once the native task has actually offered its page. */
export class DialoguePlayer {
  private readonly typeface: SpeechFont;
  private question: ReturnType<SpeechFont["question"]> | undefined;
  private source: Dialogue | undefined;
  private page: Page | undefined;
  private ahead: Page[] = [];
  private letters: (ShownLetter | undefined)[] = [];
  private prepared = "";
  private start = 0;
  private limit = 0;
  private visible = -1;
  private pulse = 0;
  private heard = 0;
  private cursor = 0;
  private repeat: MenuRepeat | undefined;
  private touched = -1;
  private sent = false;
  private answered = "";
  private removed = "";
  private gap = 0;
  private echoes: string[] = [];
  private expired = "";
  speech: Speech | undefined;
  constructor(
    table: Uint8Array,
    private font: GameFont,
    private queue: MenuAnswer[],
    private save: (actions: MenuAnswer[]) => void,
    private send: (a: MenuAnswer) => void,
    private play: (messages: SoundMessage[]) => void,
    private voice?: (typing: boolean) => void,
    private effect?: (id: number) => void,
  ) {
    this.typeface = new SpeechFont(table, font);
  }
  private offer(page: Page, now: number, position: number, limit?: number) {
    if (this.pulse) this.voice?.(false);
    this.pulse = Math.floor(position / 4);
    this.heard = Math.max(0, position);
    this.page = page;
    this.start = now - position * FRAME_MS;
    this.visible = -1;
    const offset = this.source?.layer === "world" ? 1 : 0;
    this.letters = this.typeface.line(page.text, 14 + offset, 126 + offset).letters;
    this.limit = limit ?? this.letters.length;
    this.prepared = this.letters
      .filter((g) => !!g)
      .map((g) => this.font.glyphs[g.glyph]?.text || "\0")
      .join("");
    this.touched = -1;
  }
  show(d: Dialogue | undefined, frame: number, now: number) {
    if (!frame) return;
    if (!d) {
      // A long page can take two native uploads to be ready.
      if (
        this.gap &&
        now < this.gap &&
        this.page &&
        this.source?.ahead.some((p) => p.revision === this.page?.revision)
      )
        return;
      if (this.pulse) this.voice?.(false);
      this.pulse = 0;
      this.expired = this.source?.page.revision ?? "";
      this.source = this.page = this.speech = undefined;
      this.flush();
      return;
    }
    const previous = this.source;
    this.source = d;
    const id = d.page.revision;
    if (previous?.page.revision !== id) {
      this.expired = previous?.page.revision ?? "";
      this.gap = 0;
      if (this.page?.revision === id) {
        this.ahead = d.ahead;
        if (this.page.end !== d.page.end || this.page.text !== d.page.text) {
          this.offer(d.page, now, Math.max(this.visible, d.position + frame - d.frame), d.limit);
        }
        this.visible = -1;
      } else if (!d.ahead.some((p) => p.revision === this.page?.revision)) {
        this.ahead = d.ahead;
        this.offer(d.page, now, d.position + frame - d.frame, d.limit);
      }
    }
    if (this.page?.revision === id) {
      if (d.limit !== this.limit) {
        this.start = now - (d.position + frame - d.frame) * FRAME_MS;
        this.limit = d.limit;
      }
      if (d.waiting) this.start = now - (this.limit + 1) * FRAME_MS;
      if (d.prompt && (!previous?.prompt || previous.page.revision !== id)) {
        this.cursor = d.prompt.cursor;
        this.question = this.typeface.question(d.prompt, d.page.speaker);
        this.repeat = undefined;
        this.visible = -1;
      }
    }
    this.flush();
  }
  pick(action: PickRow) {
    if (this.queue.length) return false;
    this.queue.push(action);
    this.save(this.queue);
    this.flush();
    return true;
  }
  private flush() {
    const a = this.queue[0];
    if (!a || this.sent) return;
    if (this.source?.ahead.some((p) => p.revision === a.revision)) return;
    this.sent = true;
    this.send(a);
  }
  reply(reply: ActionReply) {
    const a = this.queue[0];
    if (!a || reply.id !== a.id) return false;
    this.sent = false;
    this.queue.shift();
    if (a.type === "pick") {
      this.save(this.queue);
      return true;
    }
    if (reply.reason) {
      this.queue.length = 0;
      this.answered = "";
      this.source = this.page = this.speech = undefined;
      this.echoes.length = 0;
    } else {
      this.removed = a.revision;
      this.gap = performance.now() + 150;
    }
    this.save(this.queue);
    return true;
  }
  tick(now: number, held = 0) {
    if (!this.page) return false;
    const p = this.page.revision === this.source?.page.revision ? this.source.prompt : undefined;
    if (p && held & 192 && this.repeat?.due(now)) {
      const row = stepRow(this.cursor, held & 64 ? -1 : 1, p.options.length, true);
      if (row !== this.cursor) this.visible = -1;
      this.cursor = row;
    }
    // The game still draws the last page for six ticks after accepting
    // Close. Keep its text until the window goes away, or it flashes back.
    const count = Math.max(0, Math.min(this.limit, Math.floor((now - this.start) / FRAME_MS)));
    if (count === this.visible) return false;
    // A redraw or a late snapshot must not repeat a processed command.
    if (!this.source?.muted && this.page.sounds)
      for (const marker of this.page.sounds)
        if (marker.position >= this.heard && marker.position < count) this.effect?.(marker.id);
    this.heard = Math.max(this.heard, count);
    // Speech follows the local reveal. Skipping a page or catching up after
    // reconnect must never play a backlog of syllables.
    if (count === this.limit) {
      if (this.pulse) this.voice?.(false);
      this.pulse = 0;
    } else if (!this.source?.muted && (this.page.speaker || p?.service || this.page.end === "script")) {
      const pulse = Math.floor(count / 4);
      if (pulse > this.pulse) this.voice?.(true);
      this.pulse = pulse;
    }
    this.visible = count;
    const q = this.question;
    this.speech = {
      letters: this.letters.slice(0, count).filter((l) => !!l),
      prepared: this.prepared,
      turning: this.source?.page.revision !== this.page.revision || this.answered === this.page.revision,
      ...(p &&
        q && {
          cursor: { x: q.x - 4, y: q.y + 6 + p.cursor * q.step, to: q.y + 6 + this.cursor * q.step },
        }),
    };
    return true;
  }
  get closing() {
    return this.page?.end === "close" && this.page.revision === this.answered;
  }
  get ownsInput() {
    const page = this.page;
    if (!page || !this.source) return false;
    // Leave unrecognized script menus to the game.
    return (
      this.source.page.revision !== page.revision ||
      !!this.source.prompt ||
      this.visible < this.limit ||
      !this.source.waiting ||
      (page.end !== "script" && page.end !== "choice")
    );
  }
  input(buttons: number, point: Point | undefined, now: number) {
    const page = this.page;
    if (!page || !this.source || !this.ownsInput) return false;
    const prompt = this.source.page.revision === page.revision ? this.source.prompt : undefined;
    const confirm = prompt?.service ? 0x601 : 0x401; // Service windows also accept L.
    if (!point && !(buttons & (confirm | 0xf2))) return true;
    if (
      this.answered === page.revision ||
      this.removed === page.revision ||
      this.queue.some((a) => a.revision === page.revision)
    )
      return true;
    // Bind the nonce to the offer so an older id cannot be reused
    // with a new payload after the journal has moved on.
    const base = { id: `${page.revision}_${crypto.randomUUID()}`, revision: page.revision };
    let answer: DialogueAction;
    if (prompt && this.question) {
      const { x, y, width, step } = this.question;
      const { options, wrap } = prompt;
      this.repeat = undefined;
      if (point) {
        const index = Math.floor((point.y - y - 6) / step);
        if (point.x < x - 4 || point.x >= x + width || !options[index]) return true;
        this.cursor = index;
        this.visible = -1;
        if (this.touched !== index) {
          this.touched = index;
          return true;
        }
      } else if (buttons & 192) {
        this.cursor = stepRow(this.cursor, buttons & 64 ? -1 : 1, options.length, !wrap);
        this.touched = -1;
        this.visible = -1;
        // A message choice confirms the new row in the same poll.
        // Service windows only accept cancel alongside a move.
        if (!(buttons & 2) && !(page.end === "choice" && buttons & confirm)) {
          if (prompt.service) return true;
          this.repeat = new MenuRepeat();
          this.repeat.start(now);
          return true;
        }
      } else if (!(buttons & (confirm | 2))) return true;
      const option = options[this.cursor];
      if (!option || (buttons & 2 && !prompt.cancel)) return true;
      answer = { ...base, type: "choose", option: buttons & 2 ? "cancel" : option.id };
    } else {
      if (this.visible < this.limit) {
        this.start = now - (this.limit + 1) * FRAME_MS;
        return true;
      }
      if (this.limit < this.letters.length || !(page.end === "next" || page.end === "close")) return true;
      answer = { ...base, type: "advance" };
      const next = this.ahead[0];
      if (next) {
        this.ahead = this.ahead.slice(1);
        this.offer(next, now, 1);
      } else {
        this.visible = -1;
      }
      if (page.end === "next" && !this.source.muted) {
        this.play(cursor(324, false, 15));
        this.echoes.push(page.revision);
      }
    }
    this.answered = page.revision;
    this.queue.push(answer);
    this.save(this.queue);
    this.flush();
    return true;
  }
  sound(messages: SoundMessage[]) {
    if (!this.echoes.length) return messages;
    let skip = -1;
    const audible = messages.filter((m) => {
      if (m.type === "state") {
        this.echoes.length = 0;
        skip = -1;
      }
      if (
        this.echoes.length &&
        m.type === "prepare" &&
        m.archive === "se_norm" &&
        m.sequence === 0 &&
        m.offset === 324 &&
        m.bank === 279
      ) {
        this.echoes.shift();
        skip = m.player;
      }
      if (!("player" in m) || m.player !== skip) return true;
      if (m.type === "startPrepared") skip = -1;
      return false;
    });
    // The confirming frame can itself carry the sound, or omit it.
    if (this.echoes[0] === this.expired) this.echoes.shift();
    return audible;
  }
}
