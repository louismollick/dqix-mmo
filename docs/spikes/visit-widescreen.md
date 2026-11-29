# Spike: 16:9 during Visits (wide culling in lockstep)

**Verdict: it works.** Every console on every PC can use wide culling at one
fixed side S, agreed when the Visit starts. Lockstep then holds whether the
console is drawn or hidden, and whether it has the GPU renderer, the 16:9
picture, the software renderer or no 3D at all. The only place where drawing
feeds back into the game is display capture. The game does read captured
pixels back into its RAM, so every capture is now drawn in software, every
polygon included, whatever the console shows. The engine changes are small
(about 30 lines). The real work is the WebGL renderer port, which this spike
doesn't cover.

Machine: M4 Pro, macOS 25.6. Engine: our vendored dqix-enhanced 21dd0a1.
Upstream main (v34.1, 0d7ec27 plus README commits) changes no runtime code
since then (README, release notes, version, build scripts only), so no subtree
pull was needed. Saves: `saves-party1/qr0..3.sav`. Native runs use
`DQIX_RTC=1760000000 DQIX_UTC_OFFSET=0` and the Visit bot. "PC" means a
separate process: `DQIX_SESSION=host`/`join` over TCP, each running every
console.

## What wide culling depends on

`box_test` (gpu3d.c, the BOX_TEST command; the game reads the answer in
GXSTAT bit 1) retries a box the DS's view rejects with x scaled by
256 / (256 + 2·g_wide_cull). Huge boxes (16384+) get a second, looser retry.
Its inputs are the game's own geometry state (clip matrix, viewport) and
`g_wide_cull`. Upstream sets `g_wide_cull` per frame in
`frontend_sdl.c:present_gl_state`:

- `g_wide_side`, which comes from the settings (GL renderer on, layout wide,
  not classic, not side by side), the scene (0 in movies shown stacked), and
  in fullscreen the window's aspect (otherwise 43).
- 0 when `session_requested()` or `DQIX_NO_WIDE_CULL` is set.
- Hidden consoles (`dqixcore`, `frontend_none`) and the browser build
  (`FRONTEND=none`) never set it, so it stays 0 there.

The rest of the widescreen path is picture only:

- `wide_submit` builds a separate polygon list. The game's polygon count
  (RAM_COUNT, 0x4000604) reads the normal list.
- `g_newobj_hide` (a newly widened object left out for one frame) only sets
  `hidden` on polygons.
- The UI shifting changes vertex positions in the renderer's copy.

**Change:** `DQIX_WIDE_CULL=S` (`gpu3d_wide_cull_fixed`) pins `g_wide_cull`
to S inside `box_test` itself, for the whole run, ignoring the frontend.
`session.c` passes it on to hosted consoles, and the browser runner gives it
to every Worker. So the box test depends only on S and the game's state.

## What feeds back from drawing into the game

| path                                                      | reaches game state? | notes                                                                                                                                                                        |
| --------------------------------------------------------- | ------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| box test                                                  | yes                 | fixed S on every console (above)                                                                                                                                             |
| GX reads 0x600-0x6A4 (GXSTAT, RAM_COUNT, matrices, tests) | yes                 | geometry only; the renderer never touches them. RDLINES (0x320) isn't emulated                                                                                               |
| GL renderer (`gl_render.c`)                               | no                  | reads VRAM and game RAM (scene rules), writes nothing. With it on, the software rasterizer only runs for captures                                                            |
| **display capture (DISPCAPCNT)**                          | **yes**             | `DQIX_CAP_SCRAMBLE` (XORs every captured pixel) changes console 0's main-RAM fingerprint by frame 2040, after the capture at 1982. The game copies what it captured into RAM |

Where captures happen (`DQIX_CAPLOG`, every console): **once** across all
runs. That was loading the Quester's Rest lounge with a canvassed guest:
`812b0010`, the 3D alone, 256x128, into VRAM D (upstream's comment: "the
inn's guests: each is drawn once by the 3D engine and captured into a
texture"). There were **none** in: the Visit start (N=2 and N=4), the whole
new-game opening (cutscenes, character creation, about 24,000 frames), the
field menu, walking around the Quester's Rest and Stornway, turning the
camera, and End Visit. I couldn't get a battle by script (Stornway's streets
to the field are a maze for a blind script), so battles and their transitions
are unmeasured.

Upstream already draws the 3D in software for a 3D-only capture when the GPU
renderer is on. Two gaps were left, and both could make copies of the same
console capture different pixels:

1. A capture of the 2D+3D picture (bit 24 clear) with the GPU renderer got
   no 3D layer.
2. Picture-only hiding leaked into the captured picture: `g_newobj_hide`
   (wide culling), and `g_gx_hide` (the stylus arrow, hidden while the
   _local_ stick walks, so it differs between the drawn copy of a console and
   its hidden copies on other PCs).

**Change:** every capture that uses the screen as a source re-draws the 3D
in software with every polygon (`render_frame(1)`), whatever draws the
screen: GPU, software or `DQIX_NO3D`. That costs one software frame per
capture, and captures are rare. It also settles browser-visits.md's NO3D
caveat: hidden consoles can skip the 3D raster. In the lounge, NO3D and
software give equal fingerprints through the capture.

**Correction (review of PR #3):** that change fixed gap 2 but not gap 1.
The software 3D was drawn, yet with the GPU renderer the 2D picture is
composed with the 3D left out for the GPU, so a 2D+3D capture (bit 24
clear) still got no 3D on the Enhanced console. It only went unseen because
the lounge's capture is of the 3D alone, with BG0 off. Fixed in
`gpu2d.c`: a capture takes the line composed again on the CPU with the
software 3D. `engine/tests/capture/run.sh` forces a 2D+3D capture
(`DQIX_CAP_XOR`, `DQIX_CAP_DISPCNT`) and checks software, NO3D and
Enhanced's composition capture the same pixels and leave the same RAM; it
fails without the fix.

## Numbers

| run                                                                                     | frames | result                                                                                |
| --------------------------------------------------------------------------------------- | ------ | ------------------------------------------------------------------------------------- |
| local:2, S=43 vs no wide culling                                                        | 9000   | fingerprints differ from frame 1440 on, both consoles. The test is meaningful         |
| local:4, S=43 vs none                                                                   | 6000   | differ from frame 1440, all 4 consoles                                                |
| 2 PCs: A = SDL, GL renderer, 16:9 (1368x768, wide_dynamic), B = headless software; S=43 | 7000   | Visit start: 116/116 fingerprints equal, session check "same" 59 times                |
| same, A at S=43 and B with no wide culling                                              | 4000   | **OUT OF SYNC at frame 1440** (session check)                                         |
| same 2 PCs, S=43, lounge save (the capture)                                             | 5000   | all common fingerprints equal, 42 "same"                                              |
| same, S=43, new-game opening from no save                                               | 25000  | 416 console/frame pairs, 0 conflicting, 208 "same", 0 captures                        |
| same, S=43, Visit, menus, walk out into Stornway and back, camera, End Visit            | 14000  | 232 pairs, 0 conflicting, 116 "same"; Visit ended ("going home", Host "home: saving") |
| 4 PCs (PC 0 SDL GL 16:9, 3 headless), S=43                                              | 13000  | 432 fingerprints per PC, 0 conflicting, 0 "different"\*                               |
| browser N=2 (`e2e/visit.ts --wide 43 --fast`)                                           | ~5400  | passes; 90 fingerprints agree on both PCs **and equal native S=43**                   |
| browser N=2 without `--wide`, against the native S=43 reference                         | ~5400  | 68 of 90 differ, from frame 1440 (they equal native without wide culling)             |
| local:2 lounge, `DQIX_CAP_SCRAMBLE`                                                     | 6000   | console 0 differs from frame 2040: captured pixels reach RAM                          |

\* The 4-PC TCP run's Visit bot never got past "arrived" (all 3 Guests at the
same frame, never "done"), so the scripted walk and the ending didn't run
there. That's the TCP host/join path at 4 PCs, which the product doesn't use.
Lockstep held throughout.

- **Box tests**, Quester's Rest: the drawn console's frontend logs about one
  widened box per frame (60 of 540 tests per 60 frames). Through the fixed
  side, the Host's console widens 600 and a Guest's 300 per 600 frames.
- **Cost**: none measurable. local:2 for 9000 frames took 33.9 s without
  wide culling and 33.6 s with it.
- **Bot**: unaffected. "Done" came at the same frames with and without
  (N=2: 4578/4606).

## What production needs

1. **S per Visit.** The room's start message carries it (like `rtc` and
   `delay`). The runner passes `DQIX_WIDE_CULL` to every Worker. S=43 for
   16:9. A PC whose picture is wider (an ultrawide window) should draw at
   most S each side during a Visit, or objects past S pop in at the edges.
   A mismatch shows within 2 s as OUT OF SYNC, as measured.
2. **Keep the two engine changes** from this spike: the fixed side and
   captures drawn in software with every polygon. Worth offering upstream:
   it would let them keep wide culling on in sessions.
3. **Hidden consoles can now use `DQIX_NO3D`** (about a third less CPU each,
   browser-visits.md).
4. **The GPU renderer in the browser** (a WebGL2 port of `gl_render.c`, or
   the software renderer at 16:9) is separate work. Nothing in it can reach
   game state, as long as it keeps `g_renderer3d`'s contract (draw only)
   and captures keep going through the software path.

**Effort, excluding the renderer port:** half a day to a day. Plumbing S
through the room, protocol and runner, clamping the picture to S, turning on
NO3D for hidden consoles, and running the Visit e2e with S on by default.
Still to test before shipping: a battle with its transition, and a capture
during a real Visit (canvassed guests in the Host's lounge).

Since then (branch feat/webgl2-widescreen, in production): a battle with its
transition ran in a browser Visit of 2 at S=43, the Host's console in
Enhanced from its Worker: the Host walks out of the Quester's Rest, Zooms to
Stornway and walks into a funghoul (`e2e/visit.ts --input`); 236
fingerprints agreed on both PCs. A capture in a real Visit is still untested.

## Changes in this branch

- `engine/runtime/gpu3d.c`, `gpu3d.h`: `DQIX_WIDE_CULL` (`gpu3d_wide_cull_fixed`).
  `render_frame(all)`: captures always drawn in software, hidden polygons
  included. `DQIX_BOXLOG` per console with a fixed side (tests).
- `engine/runtime/gpu2d.c`: every capture that uses the screen asks for
  that 3D. `DQIX_CAPLOG` names the console. `DQIX_CAP_SCRAMBLE` (tests).
- `engine/runtime/frontend_sdl.c`: a fixed side wins over the window's.
- `engine/runtime/session.c`: hosted consoles get `DQIX_WIDE_CULL` and the
  test switches. The env table grows from 23 to 31 entries (it was full).
- `apps/web/src/visit/runner.ts`: `DQIX_WIDE_CULL` from the page's dev env
  goes to every console (stand-in for the room's S).
  `apps/web/e2e/visit.ts`: `--wide S`.

The runners (`run.sh`, `run2pc.sh`, `runNpc.sh`, `explore.sh`) and the logs
are in this spike's scratchpad, not the repo.
