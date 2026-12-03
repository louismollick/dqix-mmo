import { expect, test, vi } from "vitest";

// (the build module reads the page's URL as it loads; the font fetch isn't what these test)
vi.mock("./game/build", () => ({ loadFont: async () => null }));
const { gameLanguage, languageName, parseLanguageHeader } = await import("./language");

test("a language file's headers: its name, and the bundle font it needs", () => {
  expect(parseLanguageHeader("#dqix-language 1\n#name 日本語\n#font jp.ttf\nSOME LINE\n", "ja.txt")).toEqual({
    name: "日本語",
    font: "jp.ttf",
  });
  // a byte order mark and Windows line ends; no #name: the file's
  expect(parseLanguageHeader("﻿#dqix-language 1\r\nline\r\n#name later\r\n", "pt-br.txt")).toEqual({
    name: "pt-br",
    font: null,
  });
  // a name can't leave lang/
  expect(parseLanguageHeader("#dqix-language 1\n#name a/../b\n", "x.txt").name).toBe("a-..-b");
});

test("a file without the #dqix-language 1 header, or with a font path, isn't taken", () => {
  expect(() => parseLanguageHeader("#name Klingon\n", "k.txt")).toThrow(/#dqix-language 1/);
  expect(() => parseLanguageHeader("#dqix-language 2\n", "k.txt")).toThrow(/#dqix-language 1/);
  expect(() => parseLanguageHeader("#dqix-language 1\n#font ../rom.nds\n", "k.txt")).toThrow(/font/);
  // only a font: the bundle's other files aren't
  expect(() => parseLanguageHeader("#dqix-language 1\n#font labels.bin\n", "k.txt")).toThrow(/font/);
});

test("the game's own language: the ROM's five, and English under a language file", () => {
  expect(gameLanguage("en")).toBe(1);
  expect(gameLanguage("fr")).toBe(2);
  expect(gameLanguage("de")).toBe(3);
  expect(gameLanguage("it")).toBe(4);
  expect(gameLanguage("es")).toBe(5);
  expect(gameLanguage("file:日本語")).toBe(1);
  expect(languageName("es")).toBe("Español");
  expect(languageName("file:日本語")).toBe("日本語");
});
