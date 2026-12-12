/* The game's main-RAM addresses (USA ROM) that more than one of our files
 * reads, named once (the page's: apps/web/src/game/ram.ts). Writing one of
 * these numbers anywhere else fails `bun run check` (scripts/check-rules.ts).
 * Upstream's own files keep theirs (input.c, transmog.c). */
#pragma once
#include <stdint.h>
#include "cpu.h"

#define GAMESTATE   0x020F33D8u   /* GameState (func_0200f398): its objects at +8 (0xE9 of them), the Hero's index at +0x3AC */
#define FIELD_PTR   0x020F33E0u   /* the field's interface parts: 0 until a save is loaded */
#define PLACE       0x020FB3F0u   /* the Map the Hero is on (u16); the guests canvassed at +0x840 */
#define WALK_FLAG   0x02109DA4u   /* 1 free to walk, 2 in menus and some talks (also 1 while the title takes presses, and while an ordinary person talks: talk.h) */
#define MSG_WINDOW  0x0210781Cu   /* the message window; its +0x9a0 state, 0 closed */
#define LOADER      0x02104308u   /* BackgroundLoader*: +0x124 its task count, +0x128 its tasks of 0x44 bytes (+0x34 the task's allocator) */
#define NOT_BATTLE  0x02116CC5u   /* 1 on the field and in towns, 0 from an encounter to the battle's end (inferred from RAM diffs; also 0 while a map loads) */

/* The Hero's object (func_0200fdcc(GameState)), or 0; its data at [object + 0x150].
 * Only the index is checked: ghost.c's hero_with_model also wants it drawn. */
static inline uint32_t hero_object(void) {
    uint32_t i = mem_read32(GAMESTATE + 0x3ACu);
    return i < 0xE9 ? mem_read32(GAMESTATE + 8 + 4 * i) : 0;
}

/* The background loader's tasks: files queued, loading, or loaded and not yet taken (RemoveTask); 0 before it exists. */
static inline uint32_t loader_tasks(void) {
    uint32_t ld = mem_read32(LOADER);
    return (ld >> 22) == (0x02000000u >> 22) ? mem_read32(ld + 0x124u) : 0;
}
