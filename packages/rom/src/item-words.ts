import { type Rom, view } from "./rom.ts";
import { member, string, strings } from "./strings.ts";

export function itemWords(rom: Rom, language: number, fallback: (id: number) => string = () => "--------") {
  const read = (name: string, order: number[]) => member(rom, `data/${name}.gp2`, order, language);
  const articles = strings(read("prm/article", [2, 3, 1, 4, 0]));
  const nouns = read("prm/itemname", [1, 0, 3, 2, 4]),
    grammar = view(nouns);
  const nounCount = grammar.getUint16(0, true) & 4095;
  const nounIndex = new Map<number, number>();
  for (let i = 0; i < nounCount; i++) nounIndex.set(grammar.getUint16(16 + i * 16, true), 4 + i * 16);
  function shopNoun(id: number, plural: boolean, article: "def" | "indef" | undefined, form: string) {
    const at = nounIndex.get(id);
    if (!at) return { word: fallback(id), gender: 0, plural: false };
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
  }
  return { nounIndex, shopNoun };
}
