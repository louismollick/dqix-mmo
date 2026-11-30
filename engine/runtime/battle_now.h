/* Battle now (battle_now.c): a test switch that starts a battle on the
 * field through the game's own encounter. */
#pragma once

/* Start a battle now, as if the Hero had walked into the nearest monster on
 * the field. 1 if one is on its way, 0 if not possible here. */
int battle_now(void);

/* Once a frame (input.c): DQIX_BATTLE=frame, and "battle: in battle" /
 * "over" on stderr as monsters join or leave a battle (tests). */
void battle_now_frame(void);

/* The party to that map's start point, on the field's next frame (the Visit
 * bot, and tests). The game then says a priest's line, closed with A. */
void warp_to(int map);
/* The Hero on that spot of its map (fx32), as battle_now moves a monster;
 * its companions catch up by themselves. 0 without a Hero. */
int place_hero(int32_t x, int32_t y, int32_t z);
/* transmog.c's wrap_party_frame, the field's frame: a warp asked for (DQIX_WARP=frame,map or warp_to). */
#include "cpu.h"
void battle_now_field(Cpu* c);
