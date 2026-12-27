import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";

// Each localized archive has its own member order, independent of
// firmware order. Resolve names in the worker from the player's ROM.
export function member(rom: Rom, file: string, order: number[], language: number) {
  const part = unfold(rom.file(file))[order[language - 1] ?? 0]?.()[0];
  if (!part) throw Error("Missing menu resource");
  return part;
}
function string(bytes: Uint8Array, start: number) {
  return latin1(bytes.subarray(start, bytes.indexOf(0, start))).replaceAll("[-]", "");
}
export function strings(bytes: Uint8Array) {
  const v = view(bytes),
    n = v.getUint32(0, true) & 4095;
  const entries = new Map<number, number>();
  for (let i = 0; i < n; i++)
    entries.set(v.getUint32(4 + 8 * i, true), 4 + 8 * n + v.getUint32(8 + 8 * i, true));
  return (id: number) => {
    const at = entries.get(id);
    return at === undefined ? "" : string(bytes, at);
  };
}
// Status scripts share strings across IDs. Their text pool is not an index.
function labels(bytes: Uint8Array) {
  const v = view(bytes),
    base = v.getUint32(4, true);
  const entries = new Map<number, string>();
  for (let at = 40; at + 12 <= base && v.getUint16(at, true) === 0x67; at += 12) {
    const offset = v.getUint32(at + 8, true);
    if (offset !== 0xffffffff) entries.set(v.getUint32(at + 4, true), string(bytes, base + offset));
  }
  return (id: number) => entries.get(id) ?? "";
}

export function menuData(rom: Rom, language: number) {
  const read = (name: string, order: number[]) => member(rom, `data/${name}.gp2`, order, language);
  const attribute = labels(read("bin/menu/str_sta", [0, 1, 4, 2, 3]));
  const learned = labels(read("bin/menu/sta_skl", [2, 4, 1, 5, 0]));
  const standard = strings(read("bin/strstd", [4, 3, 0, 2, 1]));
  const messages = strings(read("bin/menu/str_tm", [3, 2, 0, 4, 1]));
  const text = (id: number) => messages(id).replace(/<ST=<val_\d+>,\d+>/g, "");
  const equip = strings(read("bin/menu/str_eq", [1, 0, 3, 2, 4]));
  const label = strings(read("bin/menu/str_ii", [2, 1, 3, 0, 4]));
  const itemDescription = strings(read("prm/itemexpl", [2, 3, 1, 4, 0]));
  const actionDescription = strings(read("prm/actexp", [2, 3, 1, 4, 0]));
  const info = `prm/iteminfo_${["en", "fr", "de", "it", "es"][language - 1] ?? "en"}`;
  const area = strings(read(info, [2, 1, 0, 4, 1]));
  const monster = strings(read(info, [0, 0, 3, 0, 4]));
  const summary = strings(read("bin/menu/str_sli", [4, 3, 0, 2, 1]));
  const articles = strings(read("prm/article", [2, 3, 1, 4, 0]));
  const nouns = read("prm/itemname", [1, 0, 3, 2, 4]),
    grammar = view(nouns);
  const nounCount = grammar.getUint16(0, true) & 4095;
  const nounIndex = new Map<number, number>();
  for (let i = 0; i < nounCount; i++) nounIndex.set(grammar.getUint16(16 + i * 16, true), 4 + i * 16);
  function prompt(template: string, id: number) {
    const at = nounIndex.get(id);
    if (!at) return template;
    const flags = grammar.getUint32(at + 8, true);
    const plural = !!(flags & (1 << 26));
    const gender = (flags >>> 24) & 3;
    const noun = string(nouns, 4 + 16 * nounCount + grammar.getUint32(at, true)).replace(/\[[a-z]+\]/g, "");
    // Discard takes the accusative. German stores the case as a tag on the article.
    const article = articles((flags >>> 12) & 63)
      .replace(/\[def(m|f|n)\]/g, (_, g) => (g === "m" ? "den " : g === "f" ? "die " : "das "))
      .replace(/\[[a-z]+\]/g, "")
      .trim();
    const name = article + (!article || article.endsWith("<1>") ? "" : " ") + noun;
    return template
      .replace(/<IF_I_NAME_PLRNOUN>(.*?)<ELSE_NOT_PLRNOUN>(.*?)<ENDIF_PLRNOUN>/g, plural ? "$1" : "$2")
      .replace(
        /<IF_I_NAME_M>(.*?)<IF_I_NAME_F>(.*?)<IF_I_NAME_N>(.*?)<ENDIF_I_NAME_MFN>/g,
        gender === 0 ? "$1" : gender === 1 ? "$2" : "$3",
      )
      .replace(/<DEF_ART_SGL_(?:ACC_)?I_NAME>/g, name)
      .replaceAll("<SGL_I_NAME>", noun)
      .replace(/<Cap>(.)/g, (_, c: string) => c.toUpperCase())
      .replaceAll("<,>", ",")
      .replaceAll("<?>", "?")
      .replaceAll("\n", " ");
  }
  const skills = new Map<number, string>();
  for (const bytes of [read("prm/actdt_a", [3, 2, 4, 1, 5]), read("prm/actdt_b", [5, 4, 1, 3, 2])]) {
    const v = view(bytes),
      n = v.getUint32(0, true) & 4095;
    for (let i = 0; i < n; i++) {
      const at = 4 + 60 * i;
      skills.set(v.getUint16(at + 4, true) & 4095, string(bytes, 4 + n * 60 + v.getUint32(at, true)));
    }
  }
  const bytes = read("prm/itemdt", [0, 1, 4, 2, 3]),
    v = view(bytes);
  const count = v.getUint16(0, true),
    extra = v.getUint16(2, true);
  const names = 12 + (count + (extra & 32767)) * 32 + (extra & 32768 ? 88 : 0);
  const items = new Map<number, number>();
  for (let i = 0; i < count; i++) items.set(v.getUint16(12 + 32 * i + 24, true), 12 + 32 * i);
  const item = (id: number | null) => {
    const at = id === null ? undefined : items.get(id);
    if (at === undefined) return "--------";
    const offset = v.getInt32(at + 4, true);
    if (offset < 0) return "--------";
    return string(bytes, names + offset).replace(/^(?:<.([a-z])>|[a-z])/, (s) => s.toUpperCase());
  };
  const prices = (id: number) => {
    const at = items.get(id);
    if (!at) return { buy: 0, sell: 0 };
    const sell = v.getUint16(at + 26, true);
    const buy = v.getUint16(at + 28, true);
    const derived = [sell * 2, sell * 2 + 1, sell * 2 - 1, sell * 10, sell * 100];
    return { buy: derived[65535 - buy] ?? buy, sell };
  };
  const icon = (id: number) => {
    const at = items.get(id);
    if (!at) return;
    const letter = String.fromCharCode((v.getUint16(at + 18, true) >> 4) & 255);
    const index = v.getUint16(at + 16, true) & 1023;
    return `data/ani/d_${letter}${String(index).padStart(3, "0")}.spr`;
  };
  return {
    place: (id: number) => (id === -1 ? standard(86) : id === -2 ? label(42) : area(id)),
    drop: (id: number) => monster(id).replace(/^(?:<.([a-z])>|[a-z])/, (s) => s.toUpperCase()),
    kind(id: number) {
      const flags = v.getUint32((items.get(id) ?? 0) + 8, true);
      // Each weapon type has its own icon. Armour variants share one per slot.
      const slot = flags & 15;
      const icon = slot === 0 ? (flags >>> 4) & 31 : 11 + Math.min(8, slot);
      return {
        comparison: (v.getUint16((items.get(id) ?? 0) + 12, true) >>> 7) & 15,
        stars: (flags >>> 9) & 7,
        tile: 64 + 4 * icon,
      };
    },
    shopNoun(id: number, plural: boolean, article: "def" | "indef" | undefined, form: string) {
      const at = nounIndex.get(id);
      if (!at) return { word: item(id), gender: 0, plural: false };
      const flags = grammar.getUint32(at + 8, true);
      const offset = grammar.getUint32(at + (plural ? 4 : 0), true);
      const noun = string(nouns, 4 + 16 * nounCount + offset).replace(/\[[a-z]+\]/g, "");
      const shift = (article === "def" ? 12 : 0) + (plural ? 6 : 0);
      const articleId = (article === "def" ? 0 : 100) + (plural ? 200 : 0) + ((flags >>> shift) & 63);
      const prefix = article
        ? articles(articleId)
            .replace(/\[(indef|def)(m|f|n|plr)\]/g, (_, kind, g) => {
              const dat = form === "DAT";
              if (kind === "def")
                return dat
                  ? g === "f"
                    ? "der "
                    : g === "plr"
                      ? "den "
                      : "dem "
                  : g === "m"
                    ? form === "ACC"
                      ? "den "
                      : "der "
                    : g === "n"
                      ? "das "
                      : "die ";
              return dat
                ? g === "f"
                  ? "einer "
                  : "einem "
                : g === "f"
                  ? "eine "
                  : g === "m" && form === "ACC"
                    ? "einen "
                    : "ein ";
            })
            .replace(/\[[a-z]+\]/g, "")
            .trim()
        : "";
      return {
        word: prefix + (!prefix || prefix.endsWith("<1>") ? "" : " ") + noun,
        gender: (flags >>> 24) & 3,
        plural: !!(flags & (1 << 26)),
      };
    },
    summary,
    prompt,
    shopSprites: [1, 2, 4, 0, 3][language - 1] ?? 1,
    infoSprites: [2, 3, 1, 4, 0][language - 1] ?? 2,
    equippedMark: language === 2 ? 36 : language === 3 ? 37 : 35,
    equipmentBackground: [4, 3, 0, 2, 1][language - 1] ?? 0,
    gearInfo: [2, 1, 3, 0, 4][language - 1] ?? 0,
    itemInfo: [4, 3, 0, 2, 1][language - 1] ?? 0,
    learned,
    weapon(id: number | null) {
      const offset = id && items.get(id);
      if (!offset) return 14;
      const at = 12 + (count + v.getUint32(offset, true)) * 32;
      return (at + 4 <= bytes.length && (v.getUint32(at, true) >>> 7) & 15) || 14;
    },
    bonus(id: number, index: number) {
      const offset = items.get(id);
      if (!offset) return 0;
      const at = 12 + (count + v.getUint32(offset, true)) * 32 + 8;
      if (at + 16 > bytes.length) return 0;
      const value = (v.getUint32(at + 4 * Math.floor(index / 3), true) >>> ((index % 3) * 10)) & 1023;
      const signed = value >= 512 ? value - 1024 : value;
      return index >= 2 && index <= 5 ? signed / 10 : signed;
    },
    attribute,
    prices,
    standard,
    text,
    equip,
    label,
    item,
    icon,
    itemDescription,
    actionDescription,
    skill: (id: number) => skills.get(id) ?? "",
  };
}
export type MenuData = ReturnType<typeof menuData>;
