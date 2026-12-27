import { characterOf } from "./render/fonts.ts";

export type Language = number | `file:${string}`;
export const languages = ["English", "Français", "Deutsch", "Italiano", "Español"];
export function languageChoice(value: string | null): Language {
  if (value?.startsWith("file:") && value.length > 5) return `file:${value.slice(5)}`;
  const n = Number(value);
  return languages[n - 1] ? n : 1;
}

export function header(text: string, fileName: string) {
  const lines = text.replace(/^\uFEFF/, "").split(/\r?\n/);
  if (lines[0]?.trim() !== "#dqix-language 1") throw new Error("Choose a DQIX language file.");
  let name = fileName.replace(/\.[^.]*$/, "");
  for (const line of lines.slice(1)) {
    if (!line.startsWith("#")) break;
    if (line.startsWith("#name ")) name = line.slice(6).trim();
  }
  name = name.replace(/[/\\\0]/g, "-").slice(0, 60);
  if (!name || name === "." || name === "..") throw new Error("This language needs a name.");
  return name;
}

// The game draws separate dots and drops spaces, even between a full
// stop and the next sentence's ellipsis. Use dots for all lookup keys.
export function normalizeEllipses(text: string) {
  return text.replaceAll("…", "...");
}

// Strip only layout and timing controls. Unknown choices and variables
// must keep the original page instead of silently losing words.
function literal(text: string) {
  const value = text.replace(/\\n/g, "\n").replace(/<[^<>]*>/g, (tag) => {
    if (
      /^<(?:SIZE|H|W|X|Y|TITLE|WH|CHURCH|TIME|AUTO)=[\d,]+>$|^<(?:\/TITLE|ADD|PAD_WAIT(?:_NOCUR)?|N_TURN|R_TURN|TURN_P|Cap|CEN|CLOSE|END(?:_R_TURN)?|SE_\d+|ME_\d+)>$/.test(
        tag,
      )
    )
      return "";
    if (/^<(?:HERO|LEADER)>$/.test(tag)) return "\x01";
    if (/^<(?:DEF_ART_)?ACTOR>$/.test(tag)) return "\x02";
    return characterOf(tag) || tag;
  });
  return value.includes("<") ? "" : value.normalize("NFC").trim().replaceAll("'", "’");
}

function page(text: string) {
  const speaker = /^\/\/([^/]+)\/\/\s*/.exec(text);
  return { name: speaker?.[1]?.trim(), text: text.slice(speaker?.[0].length ?? 0) };
}

// Keep the prompt and each possible answer separate. Never pair two
// branches just because they have the same number of pages.
const boundary = /(<(?:PAGE|YESNO|YES|NO|UKEYAME|UKE|YAME)>)/;
const gender = /<IF_(HERO_)?MALE>([^<>]*)<ELSE_\1NOT_MALE>([^<>]*)<ENDIF_\1MALE>/g;

export function dictionary(text: string) {
  const labels = new Map<string, string>();
  const speakers = new Map<string, string>();
  // The drawing may not retain a speaker or spaces. A conflicting
  // translation makes that key unusable, even if a later entry repeats.
  function add(map: Map<string, string>, key: string, value: string) {
    const previous = map.get(key);
    map.set(key, previous === undefined || previous === value ? value : "");
  }
  const pages = new Map<string, string>();
  const centered = new Map<string, string>();
  for (const line of text.split(/\r?\n/)) {
    if (line === "#pictures") break;
    if (!line || line.startsWith("#")) continue;
    const [source, target] = line.split("\t", 2);
    if (
      !source ||
      !target ||
      source.length > 8192 ||
      target.length > 8192 ||
      line.includes("\0") ||
      line.includes("\x01") ||
      line.includes("\x02")
    )
      continue;
    const original = source.split(boundary);
    const translated = target.split(boundary);
    if (original.length !== translated.length || original.some((part, i) => i % 2 && part !== translated[i]))
      continue;
    original.forEach((value, i) => {
      if (i % 2) return;
      const other = translated[i] ?? "";
      if (value.includes("<IF_")) {
        for (const branch of ["$2", "$3"])
          index(value.replace(gender, branch), other.replace(gender, branch));
      } else index(value, other);
    });
  }
  function index(value: string, other: string) {
    const a = page(normalizeEllipses(literal(value))),
      b = page(literal(other).replaceAll("...", "…"));
    if (a.name && b.name && b.name.length < 80) add(speakers, a.name, b.name);
    if (
      !a.text ||
      !b.text ||
      (a.text.includes("\x02") && b.text.includes("\x01")) ||
      a.text.includes("\x02") !== b.text.includes("\x02")
    )
      return;
    const key = a.text.replace(/\s/g, "");
    if (key.length < 2 || !/\p{L}/u.test(key)) return;
    if (value.includes("<CEN>") && !key.includes("\x01") && !key.includes("\x02") && !b.text.includes("\x01"))
      add(centered, key, b.text);
    if (b.text.length <= 256) add(pages, key, b.text);
    if (
      a.name ||
      a.text.includes("\n") ||
      a.text.includes("\x01") ||
      b.text.includes("\x01") ||
      a.text.includes("\x02") ||
      b.text.includes("\n") ||
      b.text.length >= 80
    )
      return;
    add(labels, a.text, b.text);
  }
  // Speaker tags can abbreviate the standalone label.
  for (const [name, value] of speakers) if (!labels.has(name)) labels.set(name, value);
  return { labels, pages, centered, japanese: /^#font jp\.ttf\r?$/m.test(text) };
}

export type Dictionary = ReturnType<typeof dictionary>;

/** Match a whole page. A named party member is never translated, even
 * with the same spelling as an item or monster in the local dictionary. */
export function dialogue(book: Dictionary, message: string, names: ReadonlySet<string>) {
  const key = normalizeEllipses(message.replace(/\s/g, ""));
  if (message.includes("\0") || names.has(message)) return;
  // A literal, Hero and actor template can all match the same displayed text.
  // Choose only if every matching source agrees after substitution.
  const possible = new Set<string>();
  const plain = book.pages.get(key);
  if (plain !== undefined) {
    // Japanese can address the Hero by name where English uses a title.
    if (!plain.includes("\x01")) possible.add(plain);
    else {
      const hero = names.size === 1 && names.values().next().value;
      if (hero) possible.add(plain.replaceAll("\x01", () => hero));
    }
  }
  for (const name of names)
    for (const spelling of new Set([name, name.charAt(0).toUpperCase() + name.slice(1)])) {
      const match = spelling.replace(/\s/g, "");
      if (!match || !key.includes(match)) continue;
      for (const slot of ["\x01", "\x02"]) {
        // The name can also occur inside an ordinary word.
        const candidates = new Set([key.replaceAll(match, slot)]);
        for (let i = key.indexOf(match); i >= 0; i = key.indexOf(match, i + 1))
          candidates.add(key.slice(0, i) + slot + key.slice(i + match.length));
        for (const candidate of candidates) {
          const line = book.pages.get(candidate);
          if (line !== undefined && !line.includes(slot === "\x01" ? "\x02" : "\x01"))
            possible.add(line.replaceAll(slot, () => name));
        }
      }
    }
  // An enemy's English article is separate from its dictionary entry.
  if (/^the/i.test(key)) {
    for (let i = 4; i < Math.min(key.length, 48); i++) {
      const template = book.pages.get(`\x02${key.slice(i)}`);
      if (template === undefined || template.includes("\x01")) continue;
      const name = lookup(book.pages, key.slice(3, i));
      if (name !== undefined && !name.includes("\n") && !name.includes("\x01"))
        possible.add(name && template.replaceAll("\x02", () => name));
    }
  }
  if (possible.size === 1) return possible.values().next().value || undefined;
}

export function lookup(labels: ReadonlyMap<string, string>, text: string) {
  const key = normalizeEllipses(text);
  return labels.get(key) ?? labels.get(key.charAt(0).toLowerCase() + key.slice(1));
}

async function folder(create = false) {
  return (await navigator.storage.getDirectory()).getDirectoryHandle("lang", { create });
}
export async function savedLanguages() {
  const files: string[] = [];
  try {
    for await (const entry of (await folder()).values()) if (entry.kind === "file") files.push(entry.name);
  } catch {
    // No files yet, or local storage is unavailable.
  }
  return files.sort();
}
export async function loadLanguage(name: string) {
  const directory = await folder();
  const file = await (await directory.getFileHandle(name)).getFile();
  if (file.size > 32 << 20) throw new Error("Language file too large.");
  return dictionary(await file.text());
}
export async function storeLanguage(file: File) {
  if (file.size > 32 << 20) throw new Error("Choose a language file smaller than 32 MB.");
  const text = await file.text();
  const name = header(text, file.name);
  if (!dictionary(text).pages.size) throw new Error("No translatable labels in this file.");
  const handle = await (await folder(true)).getFileHandle(name, { create: true });
  const writable = await handle.createWritable();
  await writable.write(file);
  await writable.close();
  return name;
}
