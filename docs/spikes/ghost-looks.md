# Spike: Ghosts with their own look (native, headless macOS)

(Since then every Ghost gets its own look, for any party size: `ghost-look-limits.md`.)

Verdict: **lead 1 works.** The game's own field spawner builds a full character model from a 28-byte look record: body, legs, arms, feet, face, hair, headgear, weapon, shield, plus skin, eye and hair colours. Three Ghosts beside the live Hero each wear a different look, on two maps (Quester's Rest from a Lv91 save, Observatory from a fresh new game). They animate, carry their weapons, are depth-tested and have nameplates. The HUD and menus still show only the local party.

The limit is **K = 4 minus the local party size**: 3 Ghosts with their own look for a solo player, 0 with a full party. K = 8 is not possible with the game's builder alone (see Limits).

Everything is in this directory. Upstream is dqix-enhanced v34 (21dd0a1) plus the previous spike's Ghosts patch. Nothing ROM-derived leaves this machine.

## How it works

The field keeps a pool of **4 character slots**, one per party member. A slot has its own model heap and its own texture arena in VRAM, reserved when the map loads whether the party has 1 member or 4. With a party of 1, three slots sit empty.

`func_ov017_0218f064(field, char index, kind, build, [sp] 0)` is the game's "put a character on the field". Field load calls it for each party member: kind 0x200 for the Hero, 0x1000 for a follower. It does the following:

1. Takes a free slot (`func_ov017_021a11b4`).
2. Makes the GameObject (`func_02054664`, 0x2d4 bytes) in object-table slot `index`, and its 11 part objects (one 0x764 block) in slots `0x13 + 12*index ..`.
3. Points `obj+0x150` at the live character record whose id (`+0x568`) equals the index (`func_02053c74`).
4. Queues the model build (`func_ov017_0218f5a4`). The build runs asynchronously over about 15 frames: part files load and colours come from the look.

The spike (in `runtime/ghost.c`) does this once the Hero is free to walk:

1. For each Ghost, it finds a free character index (1..3) and a free character record (id < 0).
2. It copies the Hero's 0x964-byte record into it, writes the Ghost's 28-byte look at `+0x488`, and sets the id.
3. It calls the spawner with kind 0x1000.
4. About 120 frames later the model is made. The Ghost's object is then taken out of the object table and its record's id is cleared, so the party frame, HUD, menus and the game's own draw no longer see it. (The game handles a canvassed lounge guest the same way: it builds it as index 5, then removes it from the table.)
5. When the game draws the Hero (`func_ov017_0218eafc(field, 0)`), each Ghost is drawn as before, by swapping the pose into an object and calling the game's draw. The difference is that the object is now the Ghost's own (index 1..3). Its table entry and record id are put back only for the length of that call.

### Functions and addresses (USA)

| What                                                                                 | Where                                                                                     |
| ------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------- |
| Spawn a character on the field                                                       | `func_ov017_0218f064(field, index, kind, build, [sp])` (wrapped as `spawn`)               |
| Free slot from the pool of 4 (`field+0x12c8`, 0x5ec each, index s16 at +0, < 0 free) | `func_ov017_021a11b4`                                                                     |
| Slot's model heap / texture arena                                                    | SafeAllocator `field+0x38+(slot+1)*0x14`, TextureArena `field+0x2cc+(slot+1)*0x70`        |
| Follower GameObject constructor (0x2d4)                                              | `func_02054664`                                                                           |
| Record for an index (index must be < 4) / free record                                | `func_020108f0` / `func_02010954`; 4 records at GameState+0x474, 0x964 each, id at +0x568 |
| Set an object's record                                                               | `func_02053c4c(obj, rec)` (`+0x150`, `+0x130/134/138`)                                    |
| Look list from the record                                                            | `func_02072afc(index, ids[11], items[11])`                                                |
| Queue/force a model build                                                            | `func_ov017_0218f5a4(field, index, 0, 0, [sp] force)`; jobs at `field+0x373c`, 12 x 0x48  |
| Draw one character, body and parts                                                   | `func_ov017_0218eafc(field, index)`                                                       |
| Field pointer (QR and Observatory)                                                   | `0x022a6c28`                                                                              |
| Lounge guest path                                                                    | kind 0x4000: record from field globals +0x1840+0xb58, own heap `field+0x1dc`, arena 21    |

## Limits and costs

Measured per character (the same for the Hero, followers and Ghosts):

| Resource                                      | Reserved per slot | Used by one character                   |
| --------------------------------------------- | ----------------- | --------------------------------------- |
| Texture VRAM                                  | 16 KB (0x4000)    | ~11.6 KB (0x2e40)                       |
| Palette VRAM                                  | 1.5 KB (0x600)    | ~0.6 KB                                 |
| Main RAM (model heap, incl. 3 KB object heap) | ~70 KB            | (not measured)                          |
| Object table                                  | 1 + 12 entries    |                                         |
| ARM9 draw                                     |                   | ~110k cycles, same as a Hero-look Ghost |
| Polygons                                      |                   | 120-180                                 |

Ghosts in free slots cost **nothing extra**: the field reserved that memory anyway.

What limits K:

- **4 slots, 4 records, character index < 4** (`func_020108f0` rejects index >= 4). So K = 4 - P, where P is the local party size.
- **Going past 4 needs new memory.** Main RAM is 4 MB and the map uses it. Texture VRAM tops out at 512 KB and the map uses it. Each extra Ghost needs about 70 KB of RAM and 17.5 KB of VRAM. The slot number also indexes heaps and arenas stored inline in the field struct, so a 5th slot would collide with other heaps.
- The runtime routes every memory access through `resolve()`, so it could in principle give the game a second 4 MB. That still leaves the VRAM and the field-struct indexing. High RE risk; not recommended.
- The lounge-guest path (kind 0x4000) has its own heap and arena, so it may give one more slot outside the lounge. Not tried.

Realistic ways to K = 8:

- **Hide the local followers on shared maps**, as the game's own Visit mode does: each player is just their Hero. That gives K = 3 for everyone.
- **Level of detail.** The nearest 3 Ghosts get their own look. The rest borrow the closest look already built, or the Hero's. When nearness changes, rebuild a slot by rewriting its record's look and forcing `0218f5a4`, the way transmog does. A rebuild takes about 2 s.

## Side effects checked

- **HUD and menu:** with the Ghost objects detached and their ids cleared between draws, the party HUD shows 1 tab and Items lists only Adenine (`demo-hud-menu.png`). Without detaching, the HUD showed 4 tabs.
- **Draw cost:** 3 own-look Ghosts take ~325k ARM9 cycles a frame, the same as 3 Hero-look Ghosts. `DQIX_GHOST_FREEZE` must allow about 700 syncs (the demo env used 400, so some cost leaked into game time).
- **Timing:** the Hero's recorded state is no longer frame-identical to a run without Ghosts. Spawning loads part files, which costs about one frame of game time, so dialogue opens one frame later and later positions drift slightly. Nothing breaks, and an MMO doesn't run in lockstep. Spawning during the map's fade-in would hide this.
- **Not checked:** saving with Ghosts spawned (the party list is separate and the ids are cleared, so this is probably fine), battles and cutscenes, map changes. The spike spawns once and never re-spawns after `SwitchZone`. The field is torn down on a map change, so production must re-spawn on every map.

## Leads 2 and 3 (assessed only)

- **Host-side models (like the Modern fork's `npc3d.c`)** are no longer needed. `npc3d.c` draws pre-extracted models in the GL renderer only. Doing looks that way would mean redoing what the game's builder already does:
  - part extraction from `chara_pc.gp2`
  - assembly (face, hair and headgear on the head bone; weapons via `wpnpos.bin`; shield placement and the hair variant under headgear are not known)
  - recolouring from `palette.bin`
  - motion packs and skinning
  - depth composition with the game's 3D, in both renderers

  Estimate 5-8 weeks. Its only advantage is unlimited K.
- **Palette swaps on the Hero's model** are superseded. As a fallback past K they don't scale either: each variant needs its own palette VRAM, and the Hero's arena has about 0.9 KB free, enough for about one recoloured set. Reusing an already built look is a better fallback.

## Outputs

- `demo-looks.png` / `.jpg`: Quester's Rest at frame 4100, party of 1. Left: before, every Ghost wears the Hero's look. Right: Zach (his look with the hat removed: blue hair, purple robe), Pali (as saved: red hood, purple robe), Nine (the game's default starter look with skin 5, eyes 3, hair colour 3: pink hair, copper sword). The Hero (green hat) is unchanged.
- `demo-walk.png`, `looks-questers-rest.mp4`: the three Ghosts walking and running a recorded path while the Hero stands.
- `demo-observatory-looks.png`: the same looks in Observatory L1, new game, Hero "mira" (the free records there were 1-3 instead of 0-2).
- `demo-hud-menu.png`: HUD with 1 tab; Items menu lists only Adenine.
- Frames: `runs/final/dump`, `runs/demo/dump` (every 2nd frame, 4150-4520), `runs/obs/dump`, `runs/l2base/dump` (before).

## Patches

- `looks.patch` (187 lines): this spike's change on top of the Ghosts spike: `runtime/ghost.c`, a 1-line hook in `runtime/transmog.c` (`wrap_party_frame` calls `ghost_party_frame`), and 1 entry in `wrap.txt`.
- `ghosts+looks.patch`: everything against upstream v34.

## Running it

Build: `recomp/build.py ... --wrap wrap.txt`, then `make -f build.mk OUT=build/dqix-native DEFS=-DRECOMP_TRACE TLS=0 GEN=build/recomp GEN7=build/recomp7 OBJ=build/obj-native CC=cc`. Run with `tools/run.sh <dir> <frames> <save>`.

```
. runs/looks.env      # DQIX_LOOKS (3 look records, 56 hex chars each) + the DQIX_GHOST_* settings
DQIX_GHOST_PLAY=$PWD/runs/rw/rec.txt DQIX_GHOST_OFFS="1.2,0,0;-1.2,0,25;0,0,50" \
DQIX_INPUT="$(cat runs/qr_free.txt)" tools/run.sh runs/demo 4530 ../saves/visit-qr-party1-A.sav
```

New env: `DQIX_LOOKS` (one look per Ghost, in `DQIX_GHOST_OFFS` order), `DQIX_LOOKS_LOG=1`, `DQIX_LOOKS_DETACH=0` and `DQIX_LOOKS_UNLIST=0` (tests: leave the followers in the game). A look record is the 28 bytes at `obj+0x150+0x488`; `DQIX_GHOST_REC` logs it.

Research tools in `tools/`: `da.py` disassembles a function by address with decomp names; `xref.py` finds callers; `who.py` maps an address to its function; `objs.py` and `arenas.py` dump the object table and the field's heaps and arenas from a RAM dump.

## Production estimate

One developer, networking excluded. This is on top of the Ghosts reader and draw policy (1-1.5 weeks, previous spike).

| Piece                                                                                                                                                                                                                              | Estimate                  |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------- |
| Lifecycle: spawn during map load, re-spawn after `SwitchZone`, wait on the field's build jobs instead of a timer, rebuild on look change (forced `0218f5a4`), hide in battles and cutscenes                                        | ~1 week                   |
| Local party of 2-4: hide or despawn the local followers on shared maps and restore them after (RE of follower teardown)                                                                                                            | ~1 week, moderate RE risk |
| More Ghosts than free slots: nearest-K level of detail, slot rotation, fallback to a built look                                                                                                                                    | 3-5 days                  |
| Safety: validate network look records (wrong-kind items make a broken, invisible model, as transmog found), copy only what the builder needs instead of the whole Hero record, save and battle tests, EU addresses (+0x10 in main) | ~1 week                   |

**Full-fidelity looks for up to 3 Ghosts (solo) take about 3-4 weeks.** That is down from 3-5 weeks with open RE risk: the builder, slot pool and memory budget are now known, and the remaining risk is follower teardown. With the reader and draw policy, Ghosts with their own looks come to about 5 weeks in total.
