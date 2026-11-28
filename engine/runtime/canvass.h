/* Canvassing: guest cards swapped with other players in the Quester's Rest (canvass.c). */
#pragma once
#include <stdint.h>

enum { CANVASS_CARD_SIZE = 232 };            /* a guest record, as the game keeps it */

/* The Hero's card into out, sharing map (an index into their map list, or -1
 * for none). 0 if not in the Quester's Rest yet, or that map can't be shared
 * (only cleared maps can). */
int canvass_card(uint8_t* out, int map);
/* Queues another player's card; the game checks it in at its next field
 * frame. 0 (skipped) if it is the Hero's own, already a guest, 30 are queued,
 * or not a card the game could have made (its map alone is dropped if only
 * that is wrong). */
int canvass_inject(const uint8_t* card);
int canvass_in_rest(void);                   /* the Hero is in the Quester's Rest (lobby or lounge) */
uint64_t canvass_player_id(void);            /* the Hero's 48-bit player ID */
