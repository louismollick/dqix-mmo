# Spike: DQIX MMO "Ghosts" (native, headless macOS)

Verdict: both parts work. Ghosts are drawn by the game's own character draw code. They have full equipment, are animated, depth-tested and have nameplates, with no object-count limit. They do not change the local game: the Hero's recorded state is identical frame for frame, and main RAM differs by only 54 bytes, all in the Hero's model matrix cache. The open problem is per-player appearance. Today every Ghost wears the local Hero's look.

Everything lives in this directory. Upstream is dqix-enhanced v34 (21dd0a1). My changes are in `ghosts.patch` (+366 lines: `runtime/ghost.c`, `ghost.h`, `ghost_font.h`, small hooks in `input.c`, `dispatch.c`, `gpu2d.c`, `gpu3d.c`, and 4 entries in `wrap.txt`). Nothing derived from the ROM leaves this machine.

## Build and run

The recipe is the same as the sibling spike, with my own venv (pyyaml):

```
tools/extract_rom.py ROM build/extract
recomp/build.py ... --wrap wrap.txt
recomp/arm7.py
make -f build.mk OUT=build/dqix-native DEFS=-DRECOMP_TRACE TLS=0
```

`tools/run.sh <dir> <frames> [save]` runs the build headless. It runs at about 460 fps.

Getting into the field from a new game, with no save: `runs/to_field.txt`, also copied to `../saves/dqix-usa-new-game-to-observatory.input.txt`. It creates the Hero "mira", plays through the opening, and leaves her free to walk in Observatory L1 (map 4105) at about frame 23700, roughly 55 s of run time.

Input gotcha: after any touch, menus switch to "touch mode" and ignore A until a D-pad press. The robust mash pattern is DOWN, UP, A every 40 frames.

Post-game test: `../saves/qr-adenine.sav` with `runs/qr_in.txt` puts you in Quester's Rest (map 50101) by frame 3523. It has a party of 4 and full equipment.

## A. Hero state, read every frame (USA addresses)

| What                | Where                                                                                                                                                                                                                                                                                                                |
| ------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| GameState           | `0x020f33d8`. Object table at `+8`; object 0 is the Hero (`0x022bbbdc` in both runs).                                                                                                                                                                                                                                |
| Object3D fields     | Layout from the decomp's `Object3D.h`, checked in RAM: `+0x08` Model3D*, `+0x10` active AnimationPackage*, `+0x18` anim index (0 stand, 1 run on the field), `+0x1c` anim time (fx32), `+0x2c` blend, `+0x44` position (fx32 x,y,z; 4096 = 1 unit), `+0x50` rotation (`+0x54` = facing, 0x6488 = 2π), `+0x5c` scale. |
| GameObject fields   | `+0xbe` movement state (0 stand, 1 walk), `+0xc0` animation kind, `+0x98` child (weapon).                                                                                                                                                                                                                            |
| Live character data | `obj+0x150`. Fields below are offsets into it.                                                                                                                                                                                                                                                                       |
| Name                | `+0x3c`                                                                                                                                                                                                                                                                                                              |
| Look                | `+0x488`: 10 halfwords (torso, legs, face, hairstyle, arms, feet, head, weapon, shield, accessory; item ids as in the save editor). `+0x49c`: sex bit 0, skin bits 1-3, eyes bits 4-7. `+0x49d`: hair colour. `+0x49e`: sleeves. `+0x4a0`: body build (2 halfwords). 28 bytes is the whole "appearance packet".      |
| Level per vocation  | `+0x16c` (13 halfwords)                                                                                                                                                                                                                                                                                              |
| Current vocation id | `+0x950`                                                                                                                                                                                                                                                                                                             |
| Experience          | `+0x138`, 13 words (inferred)                                                                                                                                                                                                                                                                                        |
| Map id              | Zone3D `0x020fb3f0` `+0` (u16). `Zone3D::SwitchZone` `0x0201383c` is wrapped and logs changes. Examples: 4105 Observatory L1, 50101 Quester's Rest 1F.                                                                                                                                                               |
| Free to walk        | byte `0x02109da4` == 1 (2 in dialogue and menus)                                                                                                                                                                                                                                                                     |

Vocation and level are checked against two states: a new game reads id 6, Lv 1, and the demo save reads id 10, Lv 91. The id to vocation name mapping is not checked.

`DQIX_GHOST_REC=file` writes one line per frame, for example:

```
f 4700 zone 50101 walk 1 pos -4744 412 18756 rot 0 19302 0 state 1 kind 1 anim 022b4e74 1 3180 pkgid 0
look f3451 name=Adenine parts=13309,16231,9027,9008,15024,17189,12422,20016,21010,18035 sex=1 skin=1 eyes=0 hair=1 sleeves=14308 build=3641,4091 vocation=10 level=91
```

A `look` line is written only when the look changes.

Recordings: `runs/rec.txt` (Observatory, new Hero) and `runs/qr_rec.txt` (Quester's Rest, Lv91, 4-member party).

## B. Drawing Ghosts: how far it got

**Approach.** I wrap `func_ov017_0218eafc(field, object index)`, the game's field draw for one party member. It draws the body through `func_02032fdc` and `Object3D::Draw` (`0x02035a2c`). It then draws the parts that hang off the body's bones: face, hair, halo, wings, weapon and shield. These are Object3Ds sitting next to the GameObject in RAM.

When the game draws the Hero (index 0), the wrapper does this for each Ghost:

1. Snapshot 0x2100 bytes of the Hero's object window.
2. Write in the Ghost's position, facing, state, animation index and time, and clear the blend.
3. Call the original draw.
4. Restore the snapshot.

The Hero's real draw runs last.

Result: Ghosts use the game's own model assembly, skeleton and animation, lighting, toon shading and the DS 3D pipeline. That gives depth testing against scenery and NPCs, clipping and fog for free. Ghosts are not game objects, so there is no object-table limit and no collision or AI.

**Lessons on the way:**

- Wrapping `Object3D::Draw` alone gives a headless body. The parts are drawn by the party draw, not as Object3D children.
- Each Ghost costs about 130k ARM9 cycles, mostly GXFIFO DMA. Run naively, three Ghosts made the live game lag about 5%.
- Fix (`DQIX_GHOST_FREEZE`): while Ghosts are drawn, `recomp_budget_expired` hands out free 512-cycle syncs. It still services IRQs, because the draw blocks on DMA-completion IRQs; without that it deadlocks.
- With the fix, the Hero's 18,252 recorded frames are byte-identical with and without Ghosts. A full 4 MB RAM diff at frame 24301 shows only 54 bytes, all in the Hero's Model3D bone-matrix cache (`0x022ad2xx`-`5xx`), which is recomputed on every draw.
- Animation: a Ghost's pose is (package, index, time). The spike only takes poses from the package the Hero has active, which on the field holds both stand and run. A remote client should send the package id plus index, and the local side should resolve the id in the Hero's loaded package list (`obj+0x0c`).
- Ghosts are only drawn while both the Ghost and the Hero are "free to walk" on the same map. `DQIX_GHOST_FROM` guards the opening, where the walk flag is also 1.
- **Nameplates (bonus):** each Ghost's head is projected with the field camera matrix (`0x0210a05c`, world to camera) and the geometry engine's projection. It is painted in the runtime over the composed 3D screen with a 5x7 font. Only the picture changes.
- **Polygons:** a character is 135-170 polygons. The Classic renderer's limit is 2048 per frame, so a light scene fits roughly 8-10 Ghosts. Enhanced (GL) was not checked.

**Not done: per-player appearance.** Every Ghost wears the local Hero's model. Only one Model3D exists. In the Observatory, objects 1-7 are null; in Quester's Rest only the party members exist.

Ways forward, cheapest first:

1. **Palette-only variants.** Colours (hair, skin, eyes) are palette writes (`func_02099e18` / `02099d34`). `Object3D` has `alternativeTexturePaletteOffset_` (`+0xa4`), which `Draw` honours, so each Ghost could get recoloured palettes in spare palette VRAM. Equipment would not change.
2. **The game's own model builder.** Make extra Model3D instances for other looks with the game's builder: the look list `02072afc`, part names `02072e94`, the item cache `020deef4` (transmog.c already drives these), and `ov017 0218f5a4` to rebuild models. These would go on private game objects, a few at a time, cached per look. This keeps full fidelity. The work is RE of object and model creation, async file loads, and a heap budget.
3. **Host-side models.** Draw extracted part models in the runtime's renderer, like the Modern fork's `npc3d.c`, using the dq9-rust HeroRig assembly and recolour rules. This gives unlimited looks and is browser friendly, but it re-implements assembly and animation.

## Demo outputs

Paths are relative to this directory.

**Observatory** (record a walk, replay it as 3 Ghosts):

- Ghosts: Ann (+1.5 x), Bob (-1.5 x), Cy (40 frames behind)
- Still: `demo-observatory.jpg`
- Video: `ghosts-observatory.mp4`
- 300 frames: `runs/demo/dump/f0239xx-f0244xx.ppm`
- Contact sheet: `runs/demo/sheet.jpg`
- Commands: `runs/walk.txt`, `DQIX_GHOST_*` as in `ghost.c`'s header

**Quester's Rest, Lv91 equipped Hero, party of 4:**

- Still: `demo-questers-rest.jpg`
- Video: `ghosts-questers-rest.mp4`
- Frames: `runs/qrplay/dump/*.ppm`
- Shows the Ghosts carrying hat, robe, weapon and shield. The real followers walk alongside them.

## Easy / hard

**Easy:**

- Reading and broadcasting state: about 60 bytes of pose a frame, plus a 28-byte look and a name.
- Drawing extra copies through the game's own draw: depth, lighting and animation come for free.
- Keeping Ghosts out of the game's state.
- Nameplates.

**Hard:**

- Distinct appearance per Ghost (above).
- Deciding when Ghosts may draw: cutscenes swap models, battles and menus need a policy, and the "free to walk" flag is too coarse in the opening.
- Animation beyond stand and run: emotes, ladders and other packages need package-id resolution.
- The DS polygon budget in Classic mode.
- Followers: the party's companions might be broadcast too.
- The EU ROM: main-code addresses move by +0x10, overlays don't.
- The headless DS-time freeze relies on runtime cooperation. Fine on PC and WASM, but not a "real DS" behaviour.

## Rough production estimate

Networking excluded, one developer:

| Piece                                                                                                                                                                                            | Estimate                                                                                                                                              |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------- |
| Hardened state reader and "when to draw" policy: field-only gating, map transitions, battle/menu/cutscene hide, interpolation between network updates, package-id animation lookup, EU addresses | 1-1.5 weeks                                                                                                                                           |
| Palette variants (hair, skin, eyes per Ghost)                                                                                                                                                    | ~1 week                                                                                                                                               |
| Full per-player equipment via the game's model builder (option 2)                                                                                                                                | 3-5 weeks, with RE risk on object and model creation and the heap budget. The host-side renderer (option 3) is similar effort, lower risk, unlimited. |
| Nameplates polished (game font, both renderers)                                                                                                                                                  | 2-3 days                                                                                                                                              |

MVP: Ghosts that look like your own Hero but recoloured, with names, in about 2-3 weeks. Full-fidelity looks: about 6-8 weeks total.
