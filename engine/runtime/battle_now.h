/* Battle now (battle_now.c): a test switch that starts a battle on the
 * field through the game's own encounter. */
#pragma once

/* Start a battle now, as if the Hero had walked into the nearest monster on
 * the field. 1 if one is on its way, 0 if not possible here. */
int battle_now(void);
