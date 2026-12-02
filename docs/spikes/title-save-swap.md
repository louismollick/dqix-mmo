# Spike: a save put in on the title screen (native, headless macOS)

Question: can the game that runs behind the sign-in and the Hero list take
the picked Hero's save without starting again, and does the server's copy
(ADR 0006), which boots with that save, still compute the same?

Verdict: **yes, before START.** The game reads 16 bytes of the card as it
boots (its name, frame 38) and the rest only once START is pressed on the
title screen (the slot headers, then the slot). A save swapped into the card
before that is used as if it had been there at power-on: main RAM after
loading is identical, byte for byte, to booting with that save.

## What was run

A test hook (not kept): `DQIX_SWAP_SAVE=frame,path` replaced the card's
image at that frame (card.c `backup_replace`), and `DQIX_CARDLOG=1` printed
every card command that moved data. Two saves with different Heroes on
different maps (Western Stornway, the Quester's Rest), the title's presses
(engine/tests/autosave's), RAM dumped once in the field.

| booted with   | swapped in            | when                          | RAM vs booting with it     |
| ------------- | --------------------- | ----------------------------- | -------------------------- |
| a Hero's save | another Hero's save   | during the logos (frame 400)  | identical                  |
| a Hero's save | another Hero's save   | "Begin your adventure" (1500) | identical                  |
| a Hero's save | the empty card        | "Begin your adventure" (1500) | identical (new game)       |
| a blank card  | a Hero's save         | frame 400                     | 28 KB differ               |
| a Hero's save | a blank card (all FF) | frame 400                     | "quick save log corrupted" |

On the "Begin your adventure" screen, before START, RAM was identical
whichever card the game booted with (a Hero's save, another's, the empty
card).

## What it needs

- Boot with the card as the game sets it up on first start (save.ts
  `emptyCard`: its name and two empty, sealed slot headers), never a blank
  one: with nothing on the card the game writes those itself as it boots,
  which leaves its memory unlike a copy that booted with a save. A new Hero
  is that same empty card, in both copies.
- Swap only before START: the engine refuses once the game has read past the
  card's name (card.c `backup_insert`).
- The server's copy replays the journal from power-on, the title screen's
  frames included, on the clock the page booted with: it takes a clock up to
  an hour old (TITLE_WAIT_S), and DQVC's week from then.
