import type { readProgram } from "@dqix/rom/program";
import { latin1, type Rom } from "@dqix/rom/rom";
import { learnRecipe, readRecipes } from "../alchemy.ts";
import type { Hero } from "../hero.ts";
import { required } from "../records.ts";
import { localized } from "../tables.ts";
import { commands } from "./archive.ts";

export function shelfFile(rom: Rom, modules: ReturnType<typeof readProgram>, letter: string) {
  const { bytes, base } = required(modules.find((m) => m.name === "ov017"));
  const at = 0x21d792f - base;
  const path = latin1(bytes.subarray(at, bytes.indexOf(0, at))).replace("%c", letter);
  if (rom.paths.has(path)) return localized(rom, path.slice(0, -4), 1);
}

function entries(bytes: Uint8Array) {
  const books = [];
  for (const row of commands(bytes)) {
    if (row.op !== 102 || row.number(1) < 0) continue;
    // The message window types one glyph per tick. Inline controls
    // such as a line break occupy one code in the stream (02065990).
    function glyphs(i: number) {
      const text = row.args[i];
      return typeof text === "string" ? text.replace(/<[^>]*>/g, " ").length : 0;
    }
    books.push({
      map: row.number(0),
      id: row.number(1),
      flag: row.number(2) === 1 ? 0x114c + row.number(3) : null,
      glyphs: { ordinary: glyphs(4), recipe: glyphs(5), known: glyphs(6) },
      ordinary: !!row.args[4],
      recipe: !!row.args[5],
      known: !!row.args[6],
      recipes: row.args.slice(7).map((_, i) => row.number(i + 7)),
    });
  }
  return books;
}
export function readBooks(rom: Rom, modules: ReturnType<typeof readProgram>) {
  const recipes = readRecipes(rom);
  const files = new Map<string, ReturnType<typeof entries>>();
  function lookup(name: string, map: number, id: number) {
    const letter = name.charAt(0).toUpperCase();
    let books = files.get(letter);
    if (!books) {
      const file = shelfFile(rom, modules, letter);
      books = file ? entries(file) : [];
      files.set(letter, books);
    }
    return books.find((b) => b.map === map && b.id === id);
  }
  return {
    lookup,
    page(hero: Hero, name: string, map: number, id: number) {
      const book = lookup(name, map, id);
      if (!book) return "missing";
      if (book.flag === null || !hero.flags.has(0x777)) return book.ordinary ? "ordinary" : "empty";
      if (hero.flags.has(book.flag) && book.known) return "known";
      return book.recipe ? "recipe" : "empty";
    },
    close(hero: Hero, name: string, map: number, id: number) {
      const book = lookup(name, map, id);
      if (!book || book.flag === null || !hero.flags.has(0x777) || hero.flags.has(book.flag)) return [];
      const events = book.recipes.flatMap((recipe) => learnRecipe(hero, required(recipes.get(recipe))));
      hero.flags.set(book.flag);
      return events;
    },
  };
}
