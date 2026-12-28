import { kerning } from "@dqix/rom/glyph";
import type { SoundMessage } from "@dqix/sound/messages";
import { BREAK, type Dialogue, type Page, SPACE } from "@dqix/wire/dialogue";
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
      if (d.prompt && (!previous?.prompt || previous.page.revision !== id)) {
        this.cursor = d.prompt.cursor;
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
    this.visible = count;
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
    if (prompt) {
      const { x, y, width, step, options, wrap } = prompt;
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
