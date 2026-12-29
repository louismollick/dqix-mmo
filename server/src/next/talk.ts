import { kerning, readFont } from "@dqix/rom/glyph";
import { latin1, type Rom } from "@dqix/rom/rom";
import { member, strings } from "@dqix/rom/strings";
import type { Dialogue, Page } from "@dqix/wire/facts";
import type { FieldAction } from "@dqix/wire/room";
import type { Area } from "@dqix/world/field/trip";
import type { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import type { StoryData } from "@dqix/world/story";
import type { World } from "./load.ts";

export function messageFont(rom: Rom) {
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const glyphs = readFont(table, rom.file("data/pack_lv5/fd_me.bin"));
  const ids = new Map(glyphs.map(({ code }, i) => [code, i] as const).reverse());
  return { glyphs, ids, kern: kerning(table) };
}

// Only the selected span can be visible. The page cursor, choices and
// deadlines stay with the room. Never forward a script or the next branch.
function line(story: StoryData, h: Hero, bytes: Uint8Array) {
  const parts: string[] = [];
  let skip = 0;
  for (const token of latin1(bytes).split(/(<[^>]*>)/g)) {
    if (token.startsWith("<")) {
      const tag = story.controls[token.slice(1, -1).split("=")[0] ?? ""];
      if (tag === "male" || tag === "heroMale") {
        if (skip || h.party(tag === "male" ? 0 : h.order.indexOf(0)).sex) skip++;
      } else if (tag === "female" || tag === "heroFemale") {
        if (skip <= 1) skip = 1 - skip;
      } else if ((tag === "endIf" || tag === "heroEndIf") && skip) skip--;
    } else if (!skip) parts.push(token);
  }
  const text = parts.join("").trim();
  const heading = /^\/\/([^/]+)\/\/\s*/.exec(text);
  return { text: text.slice(heading?.[0].length ?? 0), ...(heading?.[1] && { speaker: heading[1] }) };
}

function wrap(font: ReturnType<typeof messageFont>, text: string) {
  const out: string[] = [];
  let width = 0,
    previous = 255,
    space = -1,
    through = 0;
  for (const char of text) {
    if (char === "\n") {
      width = 0;
      previous = 255;
      space = -1;
    } else if (char === " ") {
      width += 4;
      previous = 255;
      space = out.length;
      through = width;
    } else {
      const id = font.ids.get(char);
      if (id === undefined) continue;
      const step = (font.glyphs[id]?.width ?? 3) + (font.kern.get(previous + (id << 8)) ?? 0);
      if (width + step > 227 && space >= 0) {
        out[space] = "\n";
        width -= through;
        space = -1;
      }
      width += step + 1;
      previous = id;
    }
    out.push(char);
  }
  return out.join("");
}

export class Talk {
  #label;
  #owner = crypto.randomUUID().slice(0, 12).replaceAll("-", "");
  #page = 0;
  #key = "";
  #offer: Dialogue | undefined;
  #answers = new Map<string, FieldAction>();
  constructor(
    private world: World,
    language: number,
  ) {
    this.#label = strings(member(world.places.rom, "data/bin/strstd.gp2", [4, 3, 0, 2, 1], language));
  }
  answer(revision: string, option: string) {
    if (this.#offer?.page.revision === revision) return this.#answers.get(option);
  }
  show(h: Hero, seat: Seat, area: Area, size: number, frame: number): Dialogue | undefined {
    const scene = seat.trip?.scene;
    if (scene?.type !== "dialogue" && !(scene?.type === "service" && scene.name !== "shop")) {
      this.#key = "";
      this.#offer = undefined;
      this.#answers.clear();
      return;
    }
    const key = JSON.stringify([area.id, scene, !!seat.serviceWait]);
    if (key === this.#key) return this.#offer;
    this.#key = key;
    this.#answers.clear();
    const revision = `${this.#owner}-${++this.#page}`;
    const options: { id: string; label: string }[] = [];
    const add = (id: string, label: string, action: FieldAction) => {
      options.push({ id, label });
      this.#answers.set(id, action);
    };
    let page: Page;
    if (scene.type === "dialogue") {
      const story = required(this.world.room.field.desks).script(area, seat, size);
      const { start, end, prompt } = scene.cursor;
      const file = story.talk(scene.npc, h.story.chapter);
      const span = new Uint8Array(file.buffer, file.byteOffset + start, end - start);
      const message = line(story, h, span);
      const question = prompt === "yesNo" || prompt === "accept";
      if (question) {
        const positive = prompt === "accept" ? "accept" : "yes",
          negative = prompt === "accept" ? "decline" : "no";
        add(positive, this.#label(27), { kind: "reply", choice: positive });
        add(negative, this.#label(28), { kind: "reply", choice: negative });
        this.#answers.set("cancel", { kind: "reply", choice: negative });
      } else if (prompt !== "time") this.#answers.set("advance", { kind: "reply", choice: "continue" });
      page = {
        revision,
        ...message,
        text: wrap(this.world.font, message.text),
        end: question ? "choice" : prompt === "time" ? "timer" : prompt === "page" ? "next" : "close",
      };
    } else {
      const close = { kind: "close" } as const;
      const church = scene.name === "church";
      if (church) {
        add("save", "Save", { kind: "save" });
        add("leave", "Leave", close);
        this.#answers.set("cancel", close);
      } else this.#answers.set("advance", close);
      page = { revision, text: scene.name, end: church ? "choice" : "close" };
    }
    this.#offer = {
      page,
      ahead: [],
      muted: false,
      layer: "world",
      frame,
      position: 0,
      limit: Math.min(320, page.text.length),
      waiting: true,
      ...(options.length && { prompt: { options, cancel: true, cursor: 0, wrap: true } }),
    };
    return this.#offer;
  }
}
