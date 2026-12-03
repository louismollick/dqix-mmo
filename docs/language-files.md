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
- `#pictures`, last: the rest of the file is the other game's pictures, in
  base64 (below). Made by `engine/tools/lang_pictures.py` from the player's
  own two ROMs:

  ```
  python3 engine/tools/lang_pictures.py <USA rom.nds> <Japan rom.nds> <language file>
  ```

## How the overlay finds the text (engine/runtime/langpack.c)

- Dialogue and battle messages: the game keeps the page it types, in full and
  filled in, in a buffer (its address at 0x02107828, USA and European ROM
  alike). The page is matched against the file's English, so its translation
  shows from the first letter. Its letters on screen are 3D quads (dialogue)
  or 2D (battle results): the box whose letters spell most of the page is
  replaced (not a name in a list the page starts with), and the translation
  is revealed as the English types. A page no entry matches whole is matched
  sentence by sentence ("Adenine casts Midheal. Emmett's wounds are
  healed!": two messages in one box), each on its own line. A value never
  runs over a sentence's end. A translation's name tag the English doesn't
  have (`<str_1>` for the English's `<DEF_ART_ACTOR>`) takes the English
  name the translation uses nowhere else.
- Menus, lists and descriptions: the letters on screen (HD text's list),
  looked up by their letters (numbers as wildcards); text the game wraps over
  several rows by the rows' letters together (3 rows or more: the start of
  the text is enough, its box may cut the rest). A row a window covers the
  start of is looked up by its end (6 letters or more, one translation only).
  A row with a name in it ("Adenine the Herbalist's battle records.") is
  matched with the names as wildcards (short entries without new lines,
  each name ending at a word gap) and its names filled in: a title or other
  game word (`<str_N>`) translated when the file has it, a person's name
  (`<TARGET>`, the Hero's) as typed. A row whose name
  runs into its number ("Shield Skill 100") is looked up by the name; the
  number stays. Text placed in parts (`<XY=x,y>`) is looked up part by part
  ("MP Required:"). Lines of an entry with a name in it aren't paired one by
  one (a sentence's lines don't line up between languages).
- Words the game draws as pictures (menu buttons, screen titles, the monster
  card, the guestbook...): the Japanese game's own pictures, from the file's
  `#pictures` (`engine/runtime/pics.c`). The English game's picture packs
  (`X_en.pac`, and packs both ROMs have under one name) are paired with the
  Japanese ROM's. Each frame, the English pictures in VRAM are found (by a
  32-byte block only one of them has), and the renderer draws instead:
  - a screen map's cells from the Japanese one, cell by cell, while a cell
    still shows the English picture's tile (a cell the game writes its text
    into stays the game's);
  - a sprite sheet's tiles with each English cell showing its Japanese twin
    at the same place (the English cell's size: a longer word is cut).

  Its colours are the closest in the English palette (the game's palette
  stays English). Where the layouts clash (the English game writes a value
  where the Japanese picture has a word) the tool keeps the English cells or
  blanks the Japanese ones (`RULES`); sprite files whose cells don't line up
  are paired by hand (`PAIRS`).
- Words drawn as pictures the Japanese pictures don't cover (HD text's labels,
  `fonts/labels.bin`: "Rotate", "Buy price:", "Menu"...): the label's English
  text is looked up as a name and drawn in the label's place, over all of the
  label's box (the English word's outlines go too).
- Drawn by the GPU renderer with HD text (Enhanced). Classic shows the
  English text (the pictures show in both). A display capture (the game
  copying the screen into its VRAM) is made without the pictures, as on
  every other copy of the console.

## Known gaps

- Picture words with no Japanese picture in their file and no HD text label
  stay English: the Tag-mode profile editor's (Confirm, Cancel, Front, Back,
  Colour, Sort, By Name, By Type). "HP", "MP" and "Lv." stay as they are (the
  Japanese game writes them so too).
- Pictures in 3D textures aren't swapped (HD text's labels cover "Menu" by
  the X button), nor 256-colour ones.
- A covered row with fewer than 6 letters showing stays English ("c." of
  "Misc."), and so does a row a window covers the end of ("Midhea").
- A spell cast outside battle: the message box keeps the English letters'
  dark outlines under the translation (the game draws them as sprites the
  text-free picture can't leave out).
- The Tag-mode profile's greeting ("Hee hee! Hello, I'm Adenine the
  Herbalist.") stays English: the Japanese one is a single page where the
  English has two.
- Box sizes and typing speed are the English game's: a line wider than its
  window is drawn narrower (down to 60%).
- Names the players type (the Hero, other players) stay as typed.
- The Japanese pictures are DS pixels: a little softer than the HD text
  around them.
- The Japanese file is built from the player's own US and Japanese ROMs (text
  tables, map names and profile words paired by their ids, picture labels
  read off the Japanese game's pictures, the tips and Stella's hints of
  `data/scenario/cmt*`, the region names of `data/map/maplist9.bin`); lines
  the Japanese game doesn't have, or keeps in its code instead of a table
  (the US-only quest 167, the profile's country list, some menus, "Menu" by
  the X button), are translated by an AI and flagged `ai`.
