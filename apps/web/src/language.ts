/**
 * The game's language, the player's choice kept in this browser: one of the
 * five the ROM holds (the game's own text, DQIX_LANGUAGE), or a language file
 * they loaded (a translation shown over the game in English, kept in OPFS at
 * lang/<name> and never uploaded). Either applies when the game next starts.
 *
 * The game's memory differs by language, so its native language goes
 * wherever this console runs: the server's copy (ShadowStart) and every PC on
 * a Visit (the join). A language file changes only what this page shows: its
 * game runs in English, and only this page's own console gets the file.
 */
import type { GameLanguage } from "@dqix-mmo/protocol/visit";
import { loadFont } from "./game/build";
import { listFiles, readFile, writeFile } from "./storage";

/** The ROM's own languages, in the order the Controls panel lists them. */
export const NATIVE_LANGUAGES = [
  { code: "en", name: "English", n: 1 },
  { code: "fr", name: "Français", n: 2 },
  { code: "de", name: "Deutsch", n: 3 },
  { code: "es", name: "Español", n: 5 },
  { code: "it", name: "Italiano", n: 4 },
] as const satisfies readonly { code: string; name: string; n: GameLanguage }[];

type NativeCode = (typeof NATIVE_LANGUAGES)[number]["code"];
/** What localStorage "dqix.language" holds: a native language's code, or `file:<name>` (OPFS lang/<name>). */
export type LanguageChoice = NativeCode | `file:${string}`;

const KEY = "dqix.language";
const FILE = "file:";

const native = (c: LanguageChoice) => NATIVE_LANGUAGES.find((l) => l.code === c);

/** The choice stored in this browser; English when there is none (or it isn't one). */
export function loadLanguage(): LanguageChoice {
  try {
    const c = localStorage.getItem(KEY);
    if (c?.startsWith(FILE) && c.length > FILE.length) return c as `file:${string}`;
    return NATIVE_LANGUAGES.find((l) => l.code === c)?.code ?? "en";
  } catch {
    return "en";
  }
}

export function saveLanguage(c: LanguageChoice) {
  try {
    localStorage.setItem(KEY, c);
  } catch {
    // (private windows: it holds for this page only)
  }
}

/** The game's own language for a choice: a language file's game runs in English. */
export const gameLanguage = (c: LanguageChoice): GameLanguage => native(c)?.n ?? 1;

/** A choice's name, as the Controls panel shows it. */
export const languageName = (c: LanguageChoice) => native(c)?.name ?? c.slice(FILE.length);

/** The language files the player loaded, as choices. */
export async function languageFiles(): Promise<`file:${string}`[]> {
  return (await listFiles("lang")).map((name) => `${FILE}${name}` as const);
}

/** What a language file's headers say: its name (the file's, without one) and the bundle font it needs. */
export interface LanguageHeader {
  name: string;
  font: string | null;
}

/**
 * A language file's headers, its first lines: `#dqix-language 1`, then
 * `#name <display name>` and optionally `#font <file>` (in the toolchain
 * bundle's fonts/ dir). Throws why it isn't a language file.
 */
export function parseLanguageHeader(text: string, fileName: string): LanguageHeader {
  const lines = text.replace(/^﻿/, "").split(/\r?\n/);
  if (lines[0]?.trim() !== "#dqix-language 1")
    throw new Error("That isn't a language file: its first line must be #dqix-language 1.");
  let name = fileName.replace(/\.[^.]*$/, "");
  let font: string | null = null;
  for (const line of lines.slice(1)) {
    const m = /^#(\w+)\s+(.+)$/.exec(line.trim());
    if (!m) break;
    const value = m[2]?.trim() ?? "";
    if (m[1] === "name") name = value;
    else if (m[1] === "font") font = value;
  }
  // its name is its file's name in OPFS (a newer file of the same language replaces it)
  name = name.replace(/[/\\\0]/g, "-").slice(0, 64);
  if (!name) throw new Error("That language file has no name (#name).");
  if (font !== null && !/^\w[\w-]*\.(ttf|otf)$/i.test(font))
    throw new Error(`That language file's font isn't a font's file name (.ttf, .otf): ${font}`);
  return { name, font };
}

/** Keeps a language file the player picked (in OPFS) and returns its choice; throws why it can't. */
export async function storeLanguageFile(file: File): Promise<`file:${string}`> {
  const { name } = parseLanguageHeader(await file.text(), file.name);
  await writeFile(`lang/${name}`, file);
  return `${FILE}${name}`;
}

/** Where this page's own engine finds a language file and its font. */
const PACK = "/lang/pack.txt";
const PACK_FONT = "/lang/font.ttf";

/** A choice as a game starts with it. */
export interface LanguageSetup {
  /** What the player had chosen when it started (the Controls panel shows when they chose another since). */
  choice: LanguageChoice;
  /** The game's own language: for every copy of this console (the server's, the other PCs'). */
  language: GameLanguage;
  /** For this page's own console only: a language file's DQIX_LANGPACK and DQIX_LANGFONT (the game's language is a boot setting: protocol boot.ts). */
  env: Record<string, string>;
  /** For this page's own console only: files for its file system (absolute paths), a language file's. */
  files: ReadonlyMap<string, Uint8Array>;
}

/** The stored choice as the game starts with it: a language file read (and its font fetched) now. Missing: English. */
export async function languageSetup(choice = loadLanguage()): Promise<LanguageSetup> {
  const language = gameLanguage(choice);
  const env: Record<string, string> = {};
  const files = new Map<string, Uint8Array>();
  if (choice.startsWith(FILE)) {
    const name = choice.slice(FILE.length);
    const pack = await readFile(`lang/${name}`);
    const header = pack && headerOf(pack, name);
    if (pack && header) {
      files.set(PACK, pack);
      env.DQIX_LANGPACK = PACK;
      const font = header.font && (await loadFont(header.font));
      if (font) {
        files.set(PACK_FONT, font);
        env.DQIX_LANGFONT = PACK_FONT;
      }
    }
  }
  return { choice, language, env, files };
}

/** A stored file's headers, or null when it isn't one (any more). */
function headerOf(pack: Uint8Array, name: string): LanguageHeader | null {
  try {
    return parseLanguageHeader(new TextDecoder().decode(pack.subarray(0, 4096)), name);
  } catch {
    return null;
  }
}
