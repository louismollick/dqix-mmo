import { kerning } from "@dqix/rom/glyph";
import type { SoundMessage } from "@dqix/sound/messages";
import { BREAK, type Dialogue, type Page, SPACE } from "@dqix/wire/dialogue";
import { type ActionReply, type DialogueAction, FRAME_MS } from "@dqix/wire/messages";
import type { ShownLetter } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";

type Point = { x: number; y: number };

function layout(glyphs: number[], font: GameFont, kern: Map<number, number>, offset: number) {
  let x = 14 + offset,
    y = 126 + offset,
    previous = 255;
  return glyphs.map((glyph): ShownLetter | undefined => {
    if (glyph === BREAK) {
      x = 14 + offset;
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
      x: x + shape.left,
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
  private readonly kern;
  private source: Dialogue | undefined;
  private page: Page | undefined;
  private ahead: Page[] = [];
  private letters: (ShownLetter | undefined)[] = [];
  private prepared = "";
  private start = 0;
  private limit = 0;
  private visible = -1;
  private cursor = 0;
  private touched = -1;
  private held = 0;
  private sent = false;
  private answered = "";
  private removed = "";
  private gap = 0;
  private echoes = 0;
  speech: Speech | undefined;
  constructor(
    table: Uint8Array,
    private font: GameFont,
    private queue: DialogueAction[],
    private save: (actions: DialogueAction[]) => void,
    private send: (a: DialogueAction) => void,
    private play: (messages: SoundMessage[]) => void,
  ) {
    this.kern = kerning(table);
  }
  private offer(page: Page, now: number, position: number, limit: number) {
    this.page = page;
    this.limit = limit;
    this.start = now - position * FRAME_MS;
    this.visible = -1;
    this.letters = layout(page.glyphs, this.font, this.kern, this.source?.layer === "world" ? 1 : 0);
    this.prepared = page.glyphs
      .filter((g) => g >= 0)
      .map((g) => this.font.glyphs[g]?.text || "\0")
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
      this.source = this.page = this.speech = undefined;
      this.flush();
      return;
    }
    const previous = this.source;
    this.source = d;
    const id = d.page.revision;
    if (previous?.page.revision !== id) {
      this.gap = 0;
      if (this.page?.revision === id) {
        this.ahead = d.ahead;
        if (this.page.end !== d.page.end || this.page.glyphs.join() !== d.page.glyphs.join()) {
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
      if (d.prompt && !previous?.prompt) {
        this.cursor = d.prompt.cursor;
        this.visible = -1;
      }
    }
    this.flush();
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
    if (reply.reason) {
      this.queue.length = 0;
      this.answered = "";
      this.source = this.page = this.speech = undefined;
      this.echoes = 0;
    } else {
      this.removed = a.revision;
      this.gap = performance.now() + 150;
    }
    this.save(this.queue);
    return true;
  }
  tick(now: number) {
    if (!this.page) return false;
    const count =
      this.page.revision === this.answered && this.page.end === "close"
        ? 0
        : Math.max(0, Math.min(this.limit, Math.floor((now - this.start) / FRAME_MS)));
    if (count === this.visible) return false;
    this.visible = count;
    const p = this.page.revision === this.source?.page.revision ? this.source.prompt : undefined;
    this.speech = {
      letters: this.letters.slice(0, count).filter((l) => !!l),
      prepared: this.prepared,
      turning: this.source?.page.revision !== this.page.revision || this.answered === this.page.revision,
      ...(p && {
        cursor: { x: p.x - 4, y: p.y + 6 + p.cursor * p.step, to: p.y + 6 + this.cursor * p.step },
      }),
    };
    return true;
  }
  input(buttons: number, point: Point | undefined, now: number) {
    if (!buttons && !point) {
      const used = !!this.held;
      this.held = 0;
      return used;
    }
    const page = this.page;
    if (!page || !this.source) return false;
    const mask = buttons | (point ? 4096 : 0);
    if (this.held) {
      const edge = mask & ~this.held;
      this.held = mask;
      if (!edge) return true;
      if (!(edge & 4096)) point = undefined;
      buttons &= edge;
    }
    const active = this.source.page.revision === page.revision;
    const prompt = active ? this.source.prompt : undefined;
    if (
      !prompt &&
      this.visible >= this.limit &&
      (page.end === "script" || page.end === "choice") &&
      active &&
      this.source.waiting
    )
      return false;
    if (!point && !(buttons & 0x4f3)) return false;
    this.held = mask;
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
    if (prompt) {
      const { x, y, width, step, options, wrap } = prompt;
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
        const next = this.cursor + (buttons & 64 ? -1 : 1);
        this.cursor = wrap
          ? (next + options.length) % options.length
          : Math.max(0, Math.min(options.length - 1, next));
        this.touched = -1;
        this.visible = -1;
        return true;
      } else if (!(buttons & 0x403)) return true;
      const option = options[this.cursor];
      if (!option || (buttons & 2 && !prompt.cancel)) return true;
      answer = { ...base, type: "choose", option: buttons & 2 ? "cancel" : option.id };
    } else {
      if (this.visible < this.limit) {
        this.start = now - (this.limit + 1) * FRAME_MS;
        return true;
      }
      if (this.limit < page.glyphs.length || !(page.end === "next" || page.end === "close")) return true;
      answer = { ...base, type: "advance" };
      const next = this.ahead[0];
      if (next) {
        this.ahead = this.ahead.slice(1);
        this.offer(next, now, 1, next.glyphs.length);
      } else {
        this.visible = -1;
      }
      if (page.end === "next" && !this.source.muted) {
        const player = 15;
        this.play([
          { type: "prepare", archive: "se_norm", sequence: 0, offset: 324, bank: 279, player },
          { type: "trackChannels", player, tracks: 65535, channels: 15 },
          { type: "player", player, parameter: "priority", value: 96 },
          { type: "player", player, parameter: "fade", value: -99 },
          { type: "startPrepared", player },
        ]);
        this.echoes++;
      }
    }
    this.answered = page.revision;
    this.queue.push(answer);
    this.save(this.queue);
    this.flush();
    return true;
  }
  sound(messages: SoundMessage[]) {
    if (!this.echoes) return messages;
    let skip = -1;
    return messages.filter((m) => {
      if (
        this.echoes &&
        m.type === "prepare" &&
        m.archive === "se_norm" &&
        m.sequence === 0 &&
        m.offset === 324 &&
        m.bank === 279
      ) {
        this.echoes--;
        skip = m.player;
      }
      if (!("player" in m) || m.player !== skip) return true;
      if (m.type === "startPrepared") skip = -1;
      return false;
    });
  }
}
