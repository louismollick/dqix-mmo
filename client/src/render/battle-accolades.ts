import { type Rom, view } from "@dqix/rom/rom";
import { string, strings } from "@dqix/rom/strings";
import { namedArchive } from "@dqix/rom/unfold";
import type { BattlePlayback } from "../game/battle/player.ts";
import type { GameFont } from "./fonts.ts";
import { Panel, pac, tint } from "./panel.ts";

type Awards = NonNullable<BattlePlayback["accolades"]>;

export function accoladeTransition(awards: Awards, tick: number) {
  const age = 2 * Math.floor((tick - awards.tick) / 2);
  const exit = 2 * Math.floor((tick - (awards.end ?? Infinity)) / 2);
  if (age < 0 || exit >= 40) return;
  if (age < 24) return { pages: false, fade: Math.max(-16, Math.min(0, 2 - age)) };
  if (exit >= 24) return { pages: false, fade: exit === 24 ? -16 : exit - 39 };
  return { pages: true, fade: age < 30 ? -16 : Math.min(0, age - 43, 6 - exit) };
}

function labels(rom: Rom, language: number, gender: number) {
  const code = ["en", "fr", "de", "it", "es"][language - 1];
  function localized(stem: string, extension = "nat") {
    const name = stem.slice(stem.lastIndexOf("/") + 1);
    const file = namedArchive(rom.file(`data/bin/${stem}.gp2`))(`${name}_${code}.${extension}`);
    if (!file) throw Error("Missing accolade text");
    return file;
  }
  const read = strings(localized("menu/str_tg"));
  const names = strings(localized(`ttlname${gender}`));
  const table = localized("ttldata", "bin");
  const data = view(table);
  const base = data.getUint32(4, true);
  const entries = new Map<number, { plate: number; description: string }>();
  // The entry script stores a plate index and a text-pool offset after
  // the two names and category. Only the localized display fields are used.
  for (let i = 0, at = 16; i < data.getUint32(0, true); i++) {
    const op = data.getUint16(at, true),
      n = data.getUint8(at + 2);
    at += (6 + Math.ceil(n / 4)) & ~3;
    if (op === 103 && n >= 6)
      entries.set(data.getUint32(at, true), {
        plate: data.getUint32(at + 16, true),
        description: string(table, base + data.getUint32(at + 20, true)),
      });
    at += 4 * n;
  }
  const background = read(3),
    ink = pac(rom.file(background))[1];
  if (!ink) throw Error("Missing accolade palette");
  return { entries, names, background, palette: view(ink), shine: read(4), message: read(100) };
}

function lines(p: Panel, text: string, y: number) {
  let row = "";
  for (const word of text.split(" ")) {
    const next = row ? `${row} ${word}` : word;
    if (row && p.width(next) > 226) {
      p.text(15, y, row);
      y += 12;
      row = word;
    } else row = next;
  }
  p.text(15, y, row);
}

// The banner slides down from above the page. A moving highlight then
// reveals the name before the description and announcement appear.
export class BattleAccolades {
  readonly #upper;
  readonly #lower;
  #labels?: ReturnType<typeof labels> & { language: number; gender: number };
  constructor(
    private readonly rom: Rom,
    font: GameFont,
  ) {
    this.#upper = new Panel(rom, font, 1, "battle");
    this.#lower = new Panel(rom, font, 1, "battle");
  }
  draw(state: BattlePlayback, awards: Awards, tick: number, fade: number) {
    const { language } = state;
    const actor = state.actors.find((a) => a.id === awards.member);
    const gender = actor && "look" in actor.rig ? actor.rig.look.gender : 0;
    if (this.#labels?.language !== language || this.#labels.gender !== gender)
      this.#labels = { ...labels(this.rom, language, gender), language, gender };
    const { entries, names, background, palette, shine, message } = this.#labels;
    const upper = this.#upper,
      lower = this.#lower;
    upper.background(background, 0);
    upper.picture.fade = fade;
    lower.background("data/ani/bg_btl3.pac", 0);
    const exit = tick - (awards.end ?? Infinity);
    if (tick >= awards.tick + 44 && exit < 4) {
      const f = lower.picture.front;
      for (let i = 0; i < f.length; i++) f[i] = ((f[i] ?? 0) >>> 1) & 0x1f1f1f;
    }
    const index = awards.pages.findLastIndex((p) => tick >= p.start);
    const page = awards.pages[index],
      id = awards.ids[index];
    const entry = id === undefined ? undefined : entries.get(id);
    if (page && entry && id !== undefined) {
      const age = 2 * Math.floor((tick - page.start) / 2);
      const skipped = tick - (page.skip ?? Infinity);
      const large = entry.plate === 2;
      const y = large ? 8 : 24;
      let offset = 96;
      for (let i = 2; i <= age && offset > 0; i += 2) offset = Math.trunc(offset * (1 - i / 60) ** 2);
      if (skipped >= 2) offset = 0;
      const crop = Math.max(0, Math.trunc((offset - y - 65) / 8) + 2);
      upper.banner(
        background,
        3 + entry.plate,
        large ? 0 : 24,
        y - offset,
        large ? 256 : 208,
        large ? 88 : 56,
        crop * 8,
      );
      const name = names(id);
      const sweep = age - 24;
      const x = Math.trunc((sweep * 292) / 60) - 36;
      if (sweep >= 0 && sweep <= 60 && skipped < 2) {
        // All pages reuse the same shine animation, paused between sweeps.
        const earlier = awards.pages
          .slice(0, index)
          .reduce((sum, p) => sum + Math.max(0, Math.min(62, (p.skip ?? Infinity) - p.start - 22)), 0);
        const frame = Math.ceil((sweep + earlier) / 4) % 6;
        upper.obj(shine, 0, Math.min(frame, 6 - frame) * 32, 0, x, 36, 64, 32);
      }
      const revealed = skipped >= 4 || (skipped >= 2 && age >= 28);
      if (sweep >= 0 || revealed) {
        upper.text(48 + Math.max(0, Math.floor((161 - upper.width(name)) / 2)), 46, name);
        if (!revealed && sweep < 62) upper.revealText(x + 36);
      }
      if (skipped >= 4 || age >= 90) {
        const who = actor?.name ?? "";
        const description = entry.description
          .replaceAll("<ADDRESSEE>", who)
          .replace(
            /<IF_ADDRESSEE_MALE>(.*?)<ELSE_ADDRESSEE_NOT_MALE>(.*?)<ENDIF_ADDRESSEE_MALE>/g,
            gender ? "$2" : "$1",
          );
        upper.window(8, 104, 240, 80, 0, (_x, _y, i) => tint(palette.getUint16(12 + 2 * i, true)));
        lines(upper, description, 112);
        if (exit < 6) {
          lower.window(8, 72, 240, 56, 0x0c0c0c);
          lines(lower, message.replace("<Cap>", "").replace("<ACTOR>", who).replace("<str_2>", name), 82);
        }
      }
    }
    return { upper: upper.finish(), lower: lower.finish() };
  }
}
