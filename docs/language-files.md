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
  base64. Made by `engine/tools/lang_pictures.py` from the player's
  own two ROMs:

  ```
  python3 engine/tools/lang_pictures.py <USA rom.nds> <Japan rom.nds> <language file>
  ```

  A file whose pictures were made before character creation's were fixed
  (version 2: an English highlighted line, blue faces), or before the name
  page's heading was (an English "Name"), needs them made again.

## How the overlay finds the text

engine/runtime/langpack.c (the text) and pics.h (the pictures).
`DQIX_PICLOG=1` logs each picture found and gone.

## Making the Japanese file

From the player's own US and Japanese ROMs:

```
python3 engine/tools/lang_text.py <USA rom.nds> <Japan rom.nds> <language file> [--keep <older file>]...
python3 engine/tools/lang_pictures.py <USA rom.nds> <Japan rom.nds> <language file>
```

`DQIX_LANGMISS=<file>`: the overlay appends each text shown that the file has
no line for (a menu unit, a page), once: what's left to translate, from
playing.

## Known gaps

- The text is drawn only by the GPU renderer with HD text (Enhanced): Classic
  shows the English text (the pictures show in both). A display capture (the
  game copying the screen into its VRAM) is made without the pictures.
- Picture words with no Japanese picture in their file and no HD text label
  stay English: the Tag-mode profile editor's (Confirm, Cancel, Front, Back,
  Colour, Sort, By Name, By Type). "HP", "MP" and "Lv." stay as they are (the
  Japanese game writes them so too).
- Pictures in 3D textures aren't swapped (HD text's labels cover "Menu" by
  the X button), nor 256-colour ones.
- The Tag-mode profile's greeting ("Hee hee! Hello, I'm Adenine the
  Herbalist.") stays English: the Japanese one is a single page where the
  English has two.
- Box sizes and typing speed are the English game's: a line wider than its
  window is drawn narrower (down to 60%).
- Names the players type (the Hero, other players) stay as typed, and
  character creation's name page keeps its English keyboard: the US game
  takes only those letters.
- The Japanese pictures are DS pixels: a little softer than the HD text
  around them.
- Lines the Japanese game doesn't have (the US-only quest 167, the profile's
  country list, the US's skill-message templates where the Japanese game has
  a line per skill, menus it draws as pictures) are translated by an AI and
  flagged `ai`.
- The same English with different Japanese in different places (the US
  game reuses one shopkeeper's line where each Japanese shop has its own)
  shows the most common one.
