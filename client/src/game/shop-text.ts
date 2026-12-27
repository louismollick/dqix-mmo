import { latin1, type Rom, view } from "@dqix/rom/rom";
import type { Member } from "@dqix/wire/menu";
import type { Panel } from "../render/panel.ts";
import { type MenuData, member, strings } from "./menu-data.ts";

// Like the field menu, the shop has a separate language order per GP2 file.
const scripts = [
  [1, 0, 3, 2, 4],
  [4, 3, 0, 2, 1],
  [2, 1, 3, 0, 4],
  [3, 2, 0, 4, 1],
  [3, 2, 0, 4, 1],
];
export function shopText(rom: Rom, language: number, script: number, d: MenuData) {
  const order = scripts[script];
  if (!order) throw Error("Unknown merchant");
  const read = strings(member(rom, `data/bin/menu/str_s0${script}.gp2`, order, language));
  const labels = member(rom, "data/bin/menu/bm_shop.gp2", [3, 4, 2, 6, 0], language);
  const words = latin1(labels.subarray(view(labels).getUint32(4, true) + 26)).split("\0");
  function say(id: number, item: number, count: number, total: number, party: Member[], target = party[0]) {
    const noun = d.shopNoun(item, false, undefined, "");
    const vowel = (s: string) => /^(?:[aeiouhy]|<.[aeiouy]>)/i.test(s);
    const conditions: Record<string, boolean> = {
      I_NAME_PLRNOUN: noun.plural,
      SOLO: party.length === 1,
      MALE: !party[0]?.female,
      FEMALE_PARTY: party.every((m) => m.female),
      VOWEL_FR_I: vowel(noun.word),
      VOWEL_FR_TARGET: vowel(target?.name ?? ""),
    };
    let text = read(id)
      .replaceAll("<ENDIF_PLRNOUN>", "<ENDIF_I_NAME_PLRNOUN>")
      .replace(
        /<IF_(TARGET|I_NAME)_M>(.*?)<IF_\1_F>(.*?)<IF_\1_N>(.*?)<ENDIF_\1_MFN>/g,
        (_, who, a, b, n) => [a, b, n][who === "TARGET" ? Number(!!target?.female) : noun.gender],
      );
    // Evaluate nested singular/plural and gender clauses from inside out.
    for (let i = 0; i < 5 && text.includes("<IF_"); i++) {
      text = text.replace(
        /<IF_([A-Z_]+)(?: val_(\d))?>((?:(?!<IF_|<ELSE_|<ENDIF_).)*)<ELSE_[A-Z_]+>((?:(?!<IF_|<ELSE_|<ENDIF_).)*)<ENDIF_\1>/g,
        (_, name, value, yes, no) => {
          const test = value
            ? (value === "1" ? total : count) === (name === "SING_FR" && total === 0 ? 0 : 1)
            : conditions[name];
          return test ? yes : no;
        },
      );
    }
    return text
      .replace(
        /<(?:(INDEF|DEF)_ART_)?(SGL|PLR)_(?:(ACC|NOM|DAT)_)?I_NAME>/g,
        (_, art, number, form) => d.shopNoun(item, number === "PLR", art?.toLowerCase(), form).word,
      )
      .replaceAll("<val_1>", String(total))
      .replaceAll("<val_2>", String(count))
      .replaceAll("<TARGET>", target?.name ?? "")
      .replace(/<Cap>(.)/g, (_, c: string) => c.toUpperCase())
      .replaceAll("<,>", ",")
      .replaceAll("<?>", "?")
      .replaceAll("<:>", ":")
      .replace(/<ADD>|<TIME=\d+>|<PAD_WAIT>/g, "")
      .replaceAll("\\n", "\n")
      .split("<PAGE>")
      .map((line) => line.trim())
      .filter(Boolean);
  }
  return { label: (i: number) => words[i] ?? "", say };
}

export function linesOf(text: string, face: Panel) {
  const lines: string[] = [];
  for (const raw of text.split("\n")) {
    let current = "";
    for (const word of raw.split(/\s+/)) {
      const next = current ? `${current} ${word}` : word;
      if (current && face.width(next) > 228) {
        lines.push(current);
        current = word;
      } else current = next;
    }
    lines.push(current);
  }
  return lines;
}
