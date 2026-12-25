import { type SegmentToken, type TermDictionaryEntry, tokenAt, type Yomitan } from "yomitan-core";
import { addNote, importSettings } from "./anki";
import type { Request, Result } from "./dictionary";
import { removeFile } from "./storage";

const dictionaries = ["Jitendex", "KANJIDIC", "JPDB Frequency", "JPDB Kanji"];

async function install(client: Yomitan, progress: (message: string) => void) {
  // Imports commit one at a time and removal runs backwards, so the completed
  // dictionaries are always a prefix, even if a tab closed during a write.
  const installed = await client.dictionaries.list();
  for (const [index, title] of dictionaries.entries()) {
    if (index < installed.length) continue;
    const label = `${index + 1}/${dictionaries.length} ${title}`;
    progress(`Downloading ${label}`);
    const response = await fetch(`/api/dictionaries/${index}`);
    if (response.status === 404) throw new Error("Dictionaries are unavailable on this server.");
    if (!response.ok) throw new Error(`${title} download failed (${response.status})`);
    const source = await response.arrayBuffer();
    progress(`Indexing ${label}`);
    await client.dictionaries.import({ source });
  }
}

type Gloss = TermDictionaryEntry["definitions"][number]["entries"][number];
type Content = Extract<Gloss, { type: "structured-content" }>["content"];

function plain(node?: Content): string {
  if (!node) return "";
  if (typeof node === "string") return node;
  if (Array.isArray(node)) return node.map(plain).join("");
  if (
    node.tag === "rt" ||
    node.tag === "rp" ||
    ("data" in node && node.data?.content === "attribution-footnote")
  )
    return "";
  return plain(node.content);
}

// Keep each Jitendex example with its sense. Skip tags, attributions and
// cross-references, which include definitions of other words.
function senses(node?: Content): string[] {
  if (!node || typeof node === "string") return [];
  if (Array.isArray(node)) return node.flatMap(senses);
  const kind = "data" in node ? node.data?.content : undefined;
  if (kind === "glossary") {
    const items = Array.isArray(node.content) ? node.content : [node.content];
    return [items.map(plain).join("; ")];
  }
  if (kind === "info-gloss-content" || kind === "example-sentence-a" || kind === "example-sentence-b")
    return [plain(node.content)];
  if (kind === "sense") return [senses(node.content).join("\n")];
  return senses(node.content);
}

function meanings(gloss: Gloss): string[] {
  if (typeof gloss === "string") return [gloss];
  if (gloss.type === "text") return [gloss.text];
  if (gloss.type === "image") return [];
  return senses(gloss.content);
}

async function describe(client: Yomitan, text: string, token?: SegmentToken): Promise<Result | null> {
  const entry = token?.entries[0];
  const head = entry?.headwords[0];
  if (!token || !entry || !head) return null;
  const rank = entry.frequencies.find((f) => f.headwordIndex === head.headwordIndex);
  const definitions = entry.definitions.flatMap((d) => d.entries.flatMap(meanings));
  const characters = await client.lookup.kanji(head.term);
  const kanji = characters
    .filter((c) => c.dictionary.startsWith("KANJIDIC"))
    .map(({ character, definitions }) => {
      // JPDB Kanji contains common words using the character, not rank data.
      const words =
        characters.find((c) => c.character === character && c.dictionary === "JPDB Kanji")?.definitions ?? [];
      return [character, definitions.join(", "), [...new Set(words)].slice(0, 3).join("、")]
        .filter(Boolean)
        .join(" · ");
    });
  return {
    word: head.term,
    reading: head.reading,
    meanings: [...new Set(definitions.filter(Boolean))],
    kanji,
    ...(rank && { frequency: rank.displayValue ?? String(rank.frequency) }),
    entry,
    sentence: { text, offset: token.range.start },
  };
}

export function reader(client: Yomitan) {
  // Share each line's segmentation with lookup, so tapping a short word
  // never selects a longer match that overlaps the next button.
  const lines = new Map<string, Promise<SegmentToken[]>>();
  function tokens(text: string) {
    const known = lines.get(text);
    if (known) return known;
    if (lines.size >= 32) lines.delete(lines.keys().next().value ?? "");
    const pending = client.lookup.segment(text).catch((error) => {
      lines.delete(text);
      throw error;
    });
    lines.set(text, pending);
    return pending;
  }
  return async (request: Request, progress: (message: string) => void) => {
    switch (request.type) {
      case "refresh":
        lines.clear();
        await client.profile.syncDictionaries();
        return;
      case "install":
        lines.clear();
        return install(client, progress);
      case "remove": {
        lines.clear();
        await removeFile("anki.json").catch((error: unknown) => {
          if (!(error instanceof DOMException && error.name === "NotFoundError")) throw error;
        });
        const profile = await client.profile.defaults();
        profile.options.audio.enableDefaultAudioSources = false;
        profile.options.audio.sources = [];
        await client.profile.set(profile);
        for (const { title } of (await client.dictionaries.list()).reverse())
          await client.dictionaries.delete(title);
        return;
      }
      case "importAnki":
        return importSettings(client, request.json);
      case "segment":
        return (await tokens(request.text)).map((token) => token.text);
      case "lookup":
        return describe(client, request.text, tokenAt(await tokens(request.text), request.offset));
      case "add":
        return addNote(client, request.result, request.screenshot, request.revision);
    }
  };
}
