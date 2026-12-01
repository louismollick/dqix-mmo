# Spike: every Ghost in its own look, full parties too (native, headless macOS)

Before: a Ghost's look lived in one of the field's 4 character slots for as
long as it was shown (`ghost-looks.md`), so a solo player saw 3 Ghosts in their
own look and a full party of 4 saw none; the rest were copies of the Hero.
Now every Ghost (up to 8) wears its own look, for every party size, and the
game never sees them. How it works is in `engine/runtime/ghost.c` ("looks").

## What was measured

Party of 1 and of 4, the demo save at Stornway's church and on its field, 7
Ghosts with different looks (`engine/tests/ghosts/run.sh` has the same setup).

| Way                                                        | Result                                                                                                                                                                                               |
| ---------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Keep each built look outside the DS and draw it from there | Works. A look is built once in a slot, its model stays in memory of its own, and it is drawn by putting it back for the one draw call. 7 looks at once from one slot, about 23 frames to build each. |
| Hide the local followers on shared Maps (frees 3 slots)    | Breaks battles: the game builds a battle's party from the followers on the field, so the Hero fought alone.                                                                                          |
| More memory for the game (`resolve()`)                     | Used: 1 MB at `0x02400000` (a DS mirrors main RAM there; the game never touched it through boot, walking and a battle). The ARM7 needs it mapped too (`mem7.c`): card reads land there.              |
| The lounge-guest slot (kind `0x4000`)                      | Dead end: its heap (`field+0x1DC`) is empty outside the Quester's Rest lounge.                                                                                                                       |
| Building a look in one call (no slot needed for long)      | No: part files load on the game's background loader thread over 20-60 frames.                                                                                                                        |
| Fallbacks (a neutral look, faster swapping)                | Not needed once every look builds; a neutral look needs a slot to build in too.                                                                                                                      |

## What the build needed (all in ghost.c)

- Slot 3, character index 3 and one party record are lent around each spawn,
  build step and draw only (byte for byte back after), with the slot's frame
  heap header pointed at the look's own heap. A companion in slot 3 is never
  touched.
- The build job moves out of the field's list into the look's memory right
  after the spawn, and ghost.c steps it once a frame: the game finds a
  character's unfinished job by its index (`func_ov017_021a4658`), so a
  companion's rebuild at index 3 would otherwise share it.
- The loader allocates later, between frames, through the allocator it was
  given: each look gives it proxies (copies of the allocator in the look's own
  memory), whose `Allocate`/`Free` run with the look lent.
- The loader thread runs inside build steps (it holds the allocators' mutex),
  and emulated time can pass during one (the frame may end): every ARM9
  thread switch, interrupt and passing of time steps a lent look out
  (`threads.c`, `cpu_bios.c`, `dispatch.c`).
- Textures are queued for VRAM at the next VBlank
  (`StageTexFileImageData`/`StageTexFilePaletteData`); a look's go into its
  own copy, and its polygons read them from there (`gpu3d.h` texture banks,
  both renderers).
- The auto-save waits for builds (#17): its quick save overwrites the part
  files a build is loading.

Cost: about 20 KB of host memory per look besides its 112 KB heap; drawing a
Ghost costs what it did (its ARM9 syncs are free). The Shadow computes the same
game: `engine/tests/shadow/run.sh` agrees on every fingerprint with a party of
1 and of 4, with both builds.
