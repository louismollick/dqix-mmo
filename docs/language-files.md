# Language files

A language file shows the game in a language the ROM doesn't have (Japanese,
or any other): the game keeps running in English, and the page draws the
file's text over it, on this player's screen only. Nothing of it reaches the
game's memory, so the Shadow, the other PCs on a Visit and the saves are the
same as without it (checked: main RAM and the save byte for byte, with and
without a file). The ROM's own languages (French, German, Spanish, Italian)
don't need one: the game runs in them (Controls panel > Language).

The site never hosts language files: they hold the game's text. A player
loads one in the Controls panel (? > Language > Load a language file); it is
kept in their browser (OPFS) and applies the next time the game starts.

## The format

UTF-8 text, one entry per line:

```
#dqix-language 1
#name 日本語
#font jp.ttf
# any other line starting with # is a comment
English<TAB>translation[<TAB>flags]
```

- `#name`: what the Controls panel calls it. `#font`: a font in the toolchain
  bundle's fonts/ (engine/fonts: jp.ttf for Japanese); without one, HD text's
  main.ttf.
- The English is the USA game's own text, tags and all, as in its files:
  `<HERO>`, `<LEADER>`, `<val_1>` (a number), `<str_1>`, `<DEF_ART_TARGET>`
  (a name the game fills in), `<IF_SING val_1>a<ELSE_NOT_SING>b<ENDIF_SING>`
  (a choice), `<PAGE>` (the next box), `\n` (a new line, written as two
  characters), `//Erinn//` (the speaker, shown in the nameplate), `<,>` and
  `<1>` (a comma, an apostrophe).
- The translation uses the same tags for what the game fills in. A value tag
  is matched to the English's by its role: `<M_NAME>` takes the English's
  `<INDEF_ART_SGL_M_NAME>` (a monster), `<TARGET>` its `<DEF_ART_TARGET>`;
  `a`/`the` are left out and the name itself is looked up in the file (a
  monster's or item's own entry), so it shows translated. A choice takes the
  branch the English took (by its condition's name; `MALE` matches
  `HERO_MALE`). `<HERO>` and `<str_N>` that the English page lacks show the
  Hero's name. Other tags show nothing.
- `//name//` at a page's start is that page's speaker (the nameplate shows
  it); `「` and the indenting are the translation's own.
- Flags: `ai` marks an entry translated by an AI rather than taken from an
  official translation (informational).
- An entry with several `<PAGE>`s needs as many in its translation.

## How the overlay finds the text (engine/runtime/langpack.c)

- Dialogue and battle messages: the game keeps the page it types, in full and
  filled in, in a buffer (its address at 0x02107828, USA and European ROM
  alike). The page is matched against the file's English, so its translation
  shows from the first letter. Its letters on screen are 3D quads (dialogue)
  or 2D (battle results): the box whose letters begin the page is replaced,
  and the translation is revealed as the English types.
- Menus, lists and descriptions: the letters on screen (HD text's list),
  looked up by their letters (numbers as wildcards); text the game wraps over
  several rows by the rows' letters together. A row a window covers the start
  of is looked up by its end (6 letters or more, one translation only).
- Words the game draws as pictures (HD text's labels, `fonts/labels.bin`:
  "Back", "Rarity", "Buy price:", "Menu"...): the label's English text is
  looked up as a name and drawn in the label's place, over all of the label's
  box (the English word's outlines go too).
- Drawn by the GPU renderer with HD text (Enhanced). Classic shows English.

## Known gaps

- Words drawn as pictures that HD text has no label for stay English: about
  95 of them (character creation, the stats page, vocation names, the guest
  list, the monster card, Krak Pot's buttons, Confirm and Cancel). So do "HP",
  "MP" and "Lv." (no entries for them).
- A translated label's English descenders below its box can show ("y" and
  "p" of "Buy price:").
- A covered row with fewer than 6 letters showing stays English ("c." of
  "Misc.").
- Box sizes and typing speed are the English game's: a line wider than its
  window is drawn narrower (down to 60%).
- Names the players type (the Hero, other players) stay as typed.
- The Japanese file is built from the player's own US and Japanese ROMs (text
  tables, map names and profile words paired by their ids, picture labels
  read off the Japanese game's pictures); lines the Japanese game doesn't
  have, or keeps in its code instead of a table (the US-only quest 167, the
  profile's country list, some menus, "Menu" by the X button), are translated
  by an AI and flagged `ai`.
