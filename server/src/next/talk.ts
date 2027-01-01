import { kerning, readFont } from "@dqix/rom/glyph";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { actionNames, member, strings } from "@dqix/rom/strings";
import type { Dialogue, Page } from "@dqix/wire/facts";
import type { FieldAction } from "@dqix/wire/room";
import { chapterPath } from "@dqix/world/chapters";
import { readTravel, zoomList } from "@dqix/world/field/travel";
import type { Area } from "@dqix/world/field/trip";
import { type Hero, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { eventPage, type StoryData } from "@dqix/world/story";
import { localized } from "@dqix/world/tables";
import { counter, type Next, type Receipt, type Window } from "./counter.ts";
import type { World } from "./load.ts";
import { personalPrompt } from "./prompt.ts";

export function messageFont(rom: Rom) {
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const glyphs = readFont(table, rom.file("data/pack_lv5/fd_me.bin"));
  const ids = new Map(glyphs.map(({ code }, i) => [code, i] as const).reverse());
  return { glyphs, ids, kern: kerning(table) };
}

type Font = ReturnType<typeof messageFont>;

// The message decoder maps SE tags to the same effect. A party status
// entry always spends one tick, but only a positive kind makes a sound.
function inlineEffect(tag: string) {
  if (/^<SE_\d+>$/.test(tag)) return 14;
  const status = /^<ST=-?\d+,(-?\d+)>$/.exec(tag);
  if (status) return Number(status[1]) > 0 ? 101 : 0;
  if (tag.startsWith("<ALL_RECOVER=")) return 0;
}

// Keep named signs as single glyphs. Width, wrapping, and the reveal limit
// need the same unit as the browser's SpeechFont.
function lines(font: Font, text: string) {
  const out: string[][] = [[]];
  let width = 0,
    previous = 255,
    space = -1,
    through = 0;
  let row = required(out[0]);
  for (const char of text.match(/<[^<>]+>|\/\/|[\s\S]/g) ?? []) {
    if (char === "\n") {
      row = [];
      out.push(row);
      width = 0;
      previous = 255;
      space = -1;
      continue;
    }
    const id = font.ids.get(char);
    if (char === " ") {
      width += 4;
      previous = 255;
      space = row.length;
      through = width;
    } else if (id !== undefined) {
      const step = (font.glyphs[id]?.width ?? 3) + (font.kern.get(previous + (id << 8)) ?? 0);
      if (width + step > 227 && space >= 0) {
        row = row.splice(space + 1);
        out.push(row);
        width -= through;
        space = -1;
      }
      width += step + 1;
      previous = id;
    } else if (char !== "\t" && inlineEffect(char) === undefined) continue;
    row.push(char);
  }
  return out;
}

export function format(story: StoryData, h: Hero, font: Font, raw: string) {
  const parts: string[] = [];
  const leader = h.party(0),
    hero = h.party(h.order.indexOf(0));
  const visible: boolean[] = [];
  let cap = false;
  for (const token of raw
    .replaceAll("\\n", "\n")
    .replaceAll("[-]", "")
    .split(/(<[^<>]*>)/g)) {
    let chunk = token;
    if (token.startsWith("<")) {
      const name = token.slice(1, -1).split("=")[0] ?? "";
      const tag = story.controls[name];
      if (tag === "male" || tag === "heroMale") {
        visible.push(!(tag === "male" ? leader : hero).sex);
        continue;
      }
      if (name === "IF_FEMALE_PARTY") {
        visible.push(Array.from(h.order).every((_, i) => h.party(i).sex === 1));
        continue;
      }
      if (name === "IF_SOLO" || name === "IF_ALONE") {
        visible.push(h.order.length === 1);
        continue;
      }
      if (
        tag === "female" ||
        tag === "heroFemale" ||
        name === "ELSE_NOT_SOLO" ||
        name === "ELSE_NOT_ALONE" ||
        name === "ELSE_NOT_FEMALE_PARTY"
      ) {
        if (visible.length) visible[visible.length - 1] = !visible.at(-1);
        continue;
      }
      if (
        tag === "endIf" ||
        tag === "heroEndIf" ||
        name === "ENDIF_SOLO" ||
        name === "ENDIF_ALONE" ||
        name === "ENDIF_FEMALE_PARTY"
      ) {
        visible.pop();
        continue;
      }
      if (visible.includes(false)) continue;
      if (name === "Cap") {
        cap = true;
        continue;
      }
      if (name === "HERO" || name === "LEADER")
        chunk = readName((name === "HERO" ? hero : leader).nameGlyphs) ?? "";
      else if (name === "PAGE" || name === "PAD_WAIT") chunk = "\f";
      else if (!font.ids.has(token) && inlineEffect(token) === undefined) continue;
    }
    if (!chunk || visible.includes(false)) continue;
    if (cap) chunk = chunk.charAt(0).toUpperCase() + chunk.slice(1);
    parts.push(chunk);
    cap = false;
  }
  const pages = [];
  let speaker: string | undefined;
  for (const block of parts.join("").trim().split("\f")) {
    const value = block.trim();
    const heading = /^\/\/([^/]+)\/\/\s*/.exec(value);
    if (heading?.[1]) speaker = heading[1].trim();
    const rows = lines(font, value.slice(heading?.[0].length ?? 0));
    for (let i = 0; i < rows.length; i += 3) {
      const part = rows.slice(i, i + 3);
      // Inline effects take one silent reveal tick. Keep the unexpanded
      // spelling for later pages until wrapping has fixed their offsets.
      const source = part.map((r) => r.join("")).join("\n");
      const sounds: NonNullable<Page["sounds"]> = [];
      let position = 0;
      const text = part
        .map((row) => {
          const rendered = row
            .map((char) => {
              const at = position++;
              const id = inlineEffect(char);
              if (id === undefined) return char;
              if (id) sounds.push({ position: at, id });
              return "\t";
            })
            .join("");
          position++;
          return rendered;
        })
        .join("\n");
      pages.push({
        text,
        source,
        ...(sounds.length && { sounds }),
        ...(speaker && { speaker }),
        limit: part.reduce((n, r) => n + r.length, part.length - 1),
      });
    }
  }
  return pages;
}

// Only the line held by the chapter is public. Read its localized text
// separately for each viewer, even when the host owns the event clock.
export function chapterLine(
  rom: Rom,
  language: number,
  event: number,
  message: number,
  index: number,
  h: Hero,
  story: StoryData,
) {
  const data = localized(rom, chapterPath(rom, event), language),
    file = view(data);
  let page = eventPage(h, file, story.controls, message);
  for (let i = 0; i < index && file.getUint8(page.next); i++)
    page = eventPage(h, file, story.controls, message, page);
  return latin1(data.subarray(page.start, page.end));
}

export class Talk {
  #label;
  #owner = crypto.randomUUID().slice(0, 12).replaceAll("-", "");
  #page = 0;
  #key = "";
  #choice: number | undefined;
  #offer: Dialogue | undefined;
  #answers = new Map<string, Next>();
  #next: Window | undefined;
  #receipt: Receipt | undefined;
  #attached = false;
  constructor(
    private world: World,
    private language: number,
  ) {
    this.#label = strings(member(world.places.rom, "data/bin/strstd.gp2", [4, 3, 0, 2, 1], language));
  }
  answer(revision: string, option: string) {
    if (this.#offer?.page.revision !== revision) return;
    const next = this.#answers.get(option);
    if (typeof next !== "function") return next;
    this.#next = next();
    this.#key = "";
    return "page" as const;
  }
  settled(action: FieldAction, success: boolean) {
    this.#receipt = success ? action : undefined;
    this.#key = "";
  }
  private destinations(h: Hero): Window {
    const rom = this.world.places.rom;
    const destinations = zoomList(h, readTravel(rom, this.language));
    const spell = required([...this.world.actions.actions.values()].find((a) => a.effect === 82));
    const text = required(actionNames(rom, this.language).get(spell.id));
    const cancel: FieldAction = { kind: "zoom", id: null };
    const list = (start: number): Window => {
      const options: NonNullable<Window["options"]> = destinations
        .slice(start, start + 4)
        .map(({ id, name }) => ({ id: `zoom-${id}`, label: name, next: { kind: "zoom", id } }));
      if (start) options.push({ id: "previous", label: "<l_arrow>", next: () => list(start - 4) });
      if (start + 4 < destinations.length)
        options.push({ id: "next", label: "<r_arrow>", next: () => list(start + 4) });
      if (options.length === 1) options.push({ id: "back", label: this.#label(28), next: cancel });
      return { text, options, cancel };
    };
    return list(0);
  }
  show(h: Hero, seat: Seat, area: Area, size: number, frame: number, watching = false): Dialogue | undefined {
    const attach = !this.#attached;
    this.#attached = true;
    const scene = seat.trip?.scene;
    const prompt = personalPrompt(seat, watching);
    const caption = seat.showing?.stage?.caption;
    const message = prompt?.kind === "event" ? (caption?.message ?? prompt.message) : undefined;
    const travel =
      prompt?.kind === "shore" ||
      prompt?.kind === "cabin" ||
      prompt?.kind === "guestHelm" ||
      prompt?.kind === "flight" ||
      prompt?.kind === "zoom"
        ? prompt
        : undefined;
    if (
      !scene ||
      (!travel &&
        message === undefined &&
        scene.type !== "dialogue" &&
        !(scene.type === "service" && scene.name !== "shop"))
    ) {
      this.#key = "";
      this.#offer = undefined;
      this.#answers.clear();
      this.#next = undefined;
      this.#receipt = undefined;
      return;
    }
    const key = JSON.stringify([
      area.id,
      scene.type === "dialogue"
        ? [scene.npc, scene.key, scene.cursor.start, scene.cursor.end, scene.cursor.prompt]
        : scene,
      seat.serviceWait && "mix" in seat.serviceWait ? seat.serviceWait.mix.phase : !!seat.serviceWait,
      message,
      caption?.start,
      travel,
      prompt?.kind === "event" && prompt.page,
      watching,
    ]);
    // A countdown replaces the scene each tick. Only a non-interactive timer
    // can keep its revision when the room advances the choice token.
    const counting =
      scene.type === "dialogue" && scene.cursor.prompt === "time" && this.#offer?.page.end === "timer";
    if (key === this.#key && (counting || seat.choice === this.#choice)) return this.#offer;
    this.#choice = seat.choice;
    this.#key = key;
    const story = required(this.world.room.field.desks).script(area, seat, {
      size: h.order.length + size - 1,
      visiting: size > 1,
    });
    let window = this.#next;
    this.#next = undefined;
    if (!window && travel) {
      if (travel.kind === "zoom") window = this.destinations(h);
      else if (travel.kind === "guestHelm")
        window = { text: this.#label(0x3c), advance: { kind: "reply", choice: "continue" } };
      else {
        const text =
          travel.kind === "flight"
            ? strings(localized(this.world.places.rom, "data/bin/menu/str_ark", this.language, "nat"))(
                { carriage: 0x23, land: 0x24, return: travel.blocked ? 0x26 : 0x25 }[travel.choice],
              )
            : this.#label(travel.kind === "shore" ? 0x3a : 0x3b);
        const cancel: FieldAction = { kind: "reply", choice: "no" };
        window = {
          text,
          options: [
            { id: "yes", label: this.#label(27), next: { kind: "reply", choice: "yes" } },
            { id: "no", label: this.#label(28), next: cancel },
          ],
          cancel,
        };
      }
    }
    if (!window && (prompt?.kind === "dialogue" || (prompt?.kind === "event" && message !== undefined))) {
      if (prompt.kind === "event") {
        window = {
          text: chapterLine(
            this.world.places.rom,
            this.language,
            prompt.id,
            required(message),
            prompt.page ?? 0,
            h,
            story,
          ),
        };
      } else {
        const { start, end } = prompt;
        const file = story.talk(prompt.npc, h.story.chapter);
        if (start < 0 || end > file.byteLength || end < start) throw Error("Invalid page span");
        window = { text: latin1(new Uint8Array(file.buffer, file.byteOffset + start, end - start)) };
      }
      const kind = watching || caption ? "time" : prompt.prompt;
      if (kind === "yesNo" || kind === "accept") {
        const yes = kind === "accept" ? "accept" : "yes",
          no = kind === "accept" ? "decline" : "no";
        window.options = [
          { id: yes, label: this.#label(27), next: { kind: "reply", choice: yes } },
          { id: no, label: this.#label(28), next: { kind: "reply", choice: no } },
        ];
        window.cancel = { kind: "reply", choice: no };
      } else if (kind !== "time") window.advance = { kind: "reply", choice: "continue" };
    }
    if (!window && scene.type === "service") {
      window = counter(this.world, h, scene, seat.serviceWait, this.language, this.#label, this.#receipt);
      // A new connection can join midway through a paid stay or blessing.
      // Remember the completion message even if this peer never sent the choice.
      const wait = seat.serviceWait;
      if (wait && "mix" in wait && wait.mix.phase !== "confirm")
        this.#receipt = { kind: "mixed", mix: wait.mix };
      if (wait && "request" in wait) this.#receipt = wait.request;
      if (wait && "until" in wait) this.#receipt = { kind: "stay", until: wait.until };
      if (wait && "treatment" in wait)
        this.#receipt = { kind: "prayer", member: wait.treatment.member, treatment: wait.treatment.kind };
    }
    const current = required(window);
    const pages = format(story, h, this.world.font, current.text);
    const { limit, source: _source, ...content } = required(pages[0]);
    const options = current.options;
    this.#answers.clear();
    let end: Page["end"] = "timer";
    if (!caption && pages.length > 1) {
      // A local page break never consumes a second story action.
      const tail = pages
        .slice(1)
        .map((p) => p.source)
        .join("<PAGE>");
      const rest = { ...current, text: (content.speaker ? `//${content.speaker}// ` : "") + tail };
      this.#answers.set("advance", () => rest);
      end = "next";
    } else if (options) {
      for (const row of options) this.#answers.set(row.id, row.next);
      if (current.cancel) this.#answers.set("cancel", current.cancel);
      end = scene.type === "service" || travel?.kind === "zoom" ? "script" : "choice";
    } else if (current.advance) {
      this.#answers.set("advance", current.advance);
      end =
        typeof current.advance === "function" ||
        ((prompt?.kind === "dialogue" || prompt?.kind === "event") && prompt.prompt === "page")
          ? "next"
          : "close";
    }
    const revision = `${this.#owner}-${++this.#page}`;
    // A held page is already at its input wait on attachment. A chapter
    // can still be revealing text, even when nobody was watching it.
    const held = scene.type === "dialogue" && scene.held;
    const since = seat.showing?.page?.prompt === "time" ? seat.showing.page.since : undefined;
    const position =
      !attach && !caption && !held
        ? 0
        : since === undefined
          ? limit
          : Math.min(limit, Math.max(0, ((seat.showing?.state.tick ?? 0) - 1 - since) * 2));
    this.#offer = {
      page: { revision, ...content, end },
      ahead: [],
      muted: !!caption,
      layer: prompt?.kind === "event" ? "background" : "world",
      frame,
      position,
      limit,
      waiting: !!caption || !!held || (attach && position === limit),
      ...(options &&
        pages.length === 1 && {
          prompt: {
            options: options.map(({ id, label }) => ({ id, label })),
            cancel: !!current.cancel,
            cursor: 0,
            wrap: true,
            ...((scene.type === "service" || travel?.kind === "zoom") && { service: true as const }),
          },
        }),
    };
    return this.#offer;
  }
}
