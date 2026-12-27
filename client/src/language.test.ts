import { expect, test } from "bun:test";
import { dialogue, dictionary, header, languageChoice, lookup } from "./language";
import type { ShownLetter } from "./render/flat.ts";
import { Polygons } from "./render/geometry";
import { captions, localize } from "./render/labels";
import type { Letter } from "./render/letters";

test("language files are local choices with safe names, distinct from native languages", () => {
  expect(languageChoice("2")).toBe(2);
  expect(languageChoice("200")).toBe(1);
  expect(languageChoice("file:sample")).toBe("file:sample");
  expect(header("\ufeff#dqix-language 1\r\n#name a/b\n#font sample.ttf", "test.txt")).toBe("a-b");
  expect(header("#dqix-language 1\n# comment", "test.txt")).toBe("test");
  expect(() => header("#dqix-language 2", "test.txt")).toThrow();
  expect(() => header("#dqix-language 1\n#name ..", "test.txt")).toThrow();
});

test("local labels, pages and speaker substitutions preserve names and unsupported tags fall back", () => {
  const book = dictionary(
    [
      "#dqix-language 1",
      "b<:a>r\t<WH=7,1>熊\tai",
      "//Oak// Hi<,> <HERO>!<PAGE>Bye!\t//木//「<HERO>さん！<PAGE>またね！",
      "<DEF_ART_ACTOR> rolls.\t<ACTOR>が\\n転がる。",
      "Wait <val_1>.\t待つ。",
      "Stop<PAGE>Run\t止める",
      "#pictures",
      "Late\t遅い",
    ].join("\r\n"),
  );
  expect(lookup(book.labels, "Bär")).toBe("熊");
  expect(book.labels.get("Oak")).toBe("木");
  const names = new Set(["Bär", "$&"]);
  expect(dialogue(book, "Hi, $&!", names)).toBe("「$&さん！");
  expect(dialogue(book, "Hi, Other!", names)).toBeUndefined();
  expect(dialogue(book, "Bye!", names)).toBe("またね！");
  expect(dialogue(book, "The bär rolls.", names)).toBe("熊が\n転がる。");
  expect(dialogue(book, "Bär rolls.", names)).toBe("Bärが\n転がる。");
  for (const key of ["Wait .", "Stop", "Late", "Hi,"]) expect(dialogue(book, key, names)).toBeUndefined();
});

test("overlapping literal and party templates must agree on the complete page", () => {
  const names = new Set(["Rose"]);
  const hero = "Hi <HERO>!\t<HERO>さん！";
  const actor = "Hi <ACTOR>!\tこんちは<ACTOR>！";
  for (const extra of [actor, "Hi Rose!\t花！"])
    expect(dialogue(dictionary([hero, extra].join("\n")), "Hi Rose!", names)).toBeUndefined();
  expect(dialogue(dictionary([hero, "Hi Rose!\tRoseさん！"].join("\n")), "Hi Rose!", names)).toBe(
    "Roseさん！",
  );
});

const finder = {
  glyphOf({ glyph }: Letter) {
    const text = String.fromCharCode(glyph);
    return { text, code: text, columns: [1, 1, 1, 1], width: 4, left: 0, ink: 4 };
  },
};
function word(text: string, x: number): ShownLetter[] {
  return Array.from(text, (ch, i) => ({
    x: x + i * 5,
    y: 12,
    font: 0,
    glyph: ch.charCodeAt(0),
    colour: 1,
    outline: -1,
    place: 3,
    isSprite: false,
    shown: 1,
  }));
}
test("a cropped menu label stays in the source language, other columns and party names are independent", () => {
  const book = dictionary("Lake\t湖\nPine\t松\nAsh\t灰");
  const letters = [...word("ake", 10), ...word("Pine", 54), ...word("Ash", 95)];
  const result = localize(letters, finder, book, new Set(["Ash"]));
  expect(result.map((l) => l.label ?? finder.glyphOf(l).text).join("")).toBe("ake松Ash");
  expect(result[3]?.x).toBe(54);
  expect(letters).toHaveLength(10);
  const punctuated = [...word("Lake", 10), ...word(".", 30).map((l) => ({ ...l, font: 1 }))];
  expect(localize(punctuated, finder, book, new Set())).toEqual(punctuated);
});
test("local captions only replace matching upright quads and preserve the original stream", () => {
  const p = new Polygons();
  p.viewports.push([0, 0, 256, 192]);
  p.count = 3;
  for (let i = 0; i < 4; i++) {
    p.textures[i] = 0x6c900000 + i;
    for (let k = 0; k < 4; k++) {
      const v = i * 4 + k;
      p.corners[v] = v;
      const x = k === 1 || k === 2 ? 16 : 0,
        y = k > 1 ? 16 : 0;
      p.coordinates.set([x * 16, y * 16], v * 2);
      p.positions.set([(14 + 5 * i + x - 128) * 3, (96 - 126 - y) * 4, 0, 384], v * 4);
    }
  }
  const glyphAt = (image: number) => ({
    glyph: "Tea.".charCodeAt(image & 255),
    x: 1,
    y: 1,
    font: (image & 255) === 3 ? 0 : 1,
    colour: 55,
  });
  const run = () => captions(p, glyphAt, finder, dictionary("Tea\tお茶\\n一つ"), new Set());
  expect(run().get(0)).toEqual({ text: "お茶\n一つ", width: 226, height: 36, colour: 55 });
  expect(run().get(2)).toBeNull();
  p.count = 4;
  p.textures[3] = 0x6c900003;
  expect(run().size).toBe(0);
  expect(
    captions(
      p,
      (image) => ((image & 255) === 3 ? undefined : glyphAt(image)),
      finder,
      dictionary("Tea\tお茶"),
      new Set(),
    ).size,
  ).toBe(0);
  p.count = 3;
  p.coordinates[0] = 256;
  expect(run().size).toBe(0);
  expect(p.count).toBe(3);
});

test("conflicting whitespace and speaker matches, unshaped scripts and malformed tags stay untouched", () => {
  const book = dictionary(
    [
      "Far off\t遠い",
      "Faroff\t遠方",
      "Faroff\t遠方",
      "//Oak// Well?\t//木//どう？",
      "//Sea// Well?\t//海//なに？",
      "Rose\tزهرة",
      "Note\te\u0301",
      `Sap\t${"<".repeat(8000)}`,
    ].join("\n"),
  );
  expect(dialogue(book, "Faroff", new Set())).toBeUndefined();
  expect(dialogue(book, "Well?", new Set())).toBeUndefined();
  expect(book.labels.has("Sap")).toBeFalse();
  expect(book.labels.get("Note")).toEqual("é");
  const source = word("Rose", 18);
  expect(localize(source, finder, book, new Set())).toEqual(source);
});

test("centred narration can change line count and retains the original fade", () => {
  const book = dictionary("<CEN>One...\t<CEN>森\\n川");
  const original = word("One...", 16).map((letter) => ({
    ...letter,
    font: 1,
    blend: { own: 9, other: 7, backdrop: null },
  }));
  const first = original[0];
  if (!first) throw new Error("Missing first letter");
  const sign = { ...first, glyph: 0, x: 50 };
  const unknown = {
    glyphOf(l: Letter) {
      return { ...finder.glyphOf(l), text: l.glyph === 0 ? "" : finder.glyphOf(l).text };
    },
  };
  const withSign = [...original, sign];
  expect(localize(withSign, unknown, book, new Set())).toEqual(withSign);
  const result = localize(original, finder, book, new Set());
  expect(result.map((l) => [l.label, l.x, l.y, l.blend?.own])).toEqual([
    ["森", 122, 86, 9],
    ["川", 122, 106, 9],
  ]);
});

test("labels match both printed dots and a single ellipsis", () => {
  const book = dictionary("wait…\t待って...\nHere. ...Now!\tここだ！");
  expect(lookup(book.labels, "Wait...")).toBe("待って…");
  expect(lookup(book.labels, "Wait…")).toBe("待って…");
  expect(dialogue(book, "Here....Now!", new Set())).toBe("ここだ！");
});

test("branch markers separate the prompt and replies, including a capitalized Hero", () => {
  const book = dictionary(
    [
      "#font jp.ttf",
      "Ready <Cap><HERO>?<YESNO><YES>Go!<END><NO>Ask <IF_HERO_MALE>him<ELSE_HERO_NOT_MALE>her<ENDIF_HERO_MALE>.<PAGE>Later.<END_R_TURN>\t<HERO>、いい？<YESNO><YES>行こう！<END><NO>聞いて。<PAGE>あとで。<END_R_TURN>",
      "Go?<YESNO><NO>Stop<END>\tどう？<YESNO><YES>進む<END>",
    ].join("\n"),
  );
  expect(book.japanese).toBeTrue();
  const names = new Set(["rose"]);
  expect(dialogue(book, "Ready Rose?", names)).toBe("rose、いい？");
  expect(dialogue(book, "Go!", names)).toBe("行こう！");
  for (const key of ["Ask him.", "Ask her."]) expect(dialogue(book, key, names)).toBe("聞いて。");
  expect(dialogue(book, "Later.", names)).toBe("あとで。");
  expect(dialogue(book, "Stop", names)).toBeUndefined();
});

test("the first letter uses the prepared page, and the choice list leaves the question visible", () => {
  const book = dictionary("Tea\tお茶\nTeam?\t仲間なの？\nYes\tはい\nNo\tいいえ");
  const row = (text: string, x = 14, y = 126) => word(text, x).map((l) => ({ ...l, font: 1, y }));
  const render = (letters: ShownLetter[]) =>
    localize(letters, finder, book, new Set(), [], "Team?")
      .map((l) => l.label)
      .join("");
  expect(render(row("T"))).toBe("仲");
  expect(render(row("Tea"))).toBe("仲間な");
  expect(render([...row("Yes", 222, 80), ...row("No", 222, 96), ...row("Team?")])).toBe(
    "仲間なの？はいいいえ",
  );
});

test("a name can be part of another word, omitted, or used in place of a title", () => {
  const book = dictionary(
    [
      "Hi <Cap><HERO>, Rosewood awaits!\t<HERO>、行こう！",
      "Wait... <HERO>!\t待って！",
      "//Oak// Captain!\t//木//<HERO>！",
    ].join("\n"),
  );
  const names = new Set(["rose"]);
  expect(dialogue(book, "Hi Rose, Rosewood awaits!", names)).toBe("rose、行こう！");
  expect(dialogue(book, "Wait... rose!", names)).toBe("待って！");
  expect(dialogue(book, "Captain!", names)).toBe("rose！");
  expect(dialogue(book, "Captain!", new Set(["rose", "fir"]))).toBeUndefined();
  expect(book.labels.has("Captain!")).toBeFalse();
});

test("a speaker name stays separate as the first word is typed", () => {
  const book = dictionary("//Oak// Morning!\t//木//おはよう！");
  const body = word("Mo", 14).map((l) => ({ ...l, font: 1, y: 126 }));
  const plate = word("Oak", 14).map((l) => ({ ...l, font: 1, y: 102 }));
  const labels = localize([...plate, ...body], finder, book, new Set(), [], "Morning!");
  expect(
    labels
      .filter((l) => l.y === 102)
      .map((l) => l.label)
      .join(""),
  ).toBe("木");
  expect(
    labels
      .filter((l) => l.y === 126)
      .map((l) => l.label)
      .join(""),
  ).toBe("おは");
});

test("standalone labels take priority over padded or shortened speaker names", () => {
  const book = dictionary(
    "//Oak// Hi<END>\t//　木　//やあ<END>\nOak\tナラ\n//Pine// Bye<END>\t//　松　//またね<END>",
  );
  expect(book.labels.get("Oak")).toBe("ナラ");
  expect(book.labels.get("Pine")).toBe("松");
});
