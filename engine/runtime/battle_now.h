/* Battle now (battle_now.c): a test switch that starts a battle on the
 * field through the game's own encounter. */
#pragma once

/* Start a battle now, as if the Hero had walked into the nearest monster on
 * the field. 1 if one is on its way, 0 if not possible here. */
int battle_now(void);

/* Once a frame (input.c): DQIX_BATTLE=frame, and "battle: in battle" /
 * "over" on stderr as monsters join or leave a battle (tests). */
void battle_now_frame(void);

/* The party to that map's start point, on the field's next frame (tests). */
void warp_to(int map);
/* transmog.c's wrap_party_frame, the field's frame: a warp asked for (DQIX_WARP=frame,map or warp_to). */
#include "cpu.h"
void battle_now_field(Cpu* c);
