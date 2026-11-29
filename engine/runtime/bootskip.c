/* Boot skip (DQIX_BOOTSKIP=1, dev and tests): from power-on straight to the
 * title's Continue, the way recompsmith's Dragon Quest IX Modern starts
 * (its runtime/bootskip.c): the frames still run, the frontend runs them as
 * fast as it can without showing them.
 *
 * The DS can't skip the logos, so they still play; tapping "Begin your
 * adventure" from the start gets to the title's menu as soon as they end:
 * it is up at about frame 860 instead of 1700, with no opening movie. Boot
 * skip is over once the menu is up (Continue is its first line: the
 * player, or a script, picks it) or after GIVE_UP frames.
 *
 * Deterministic: what it presses depends on the frame and this console's
 * RAM only, so in a session every PC presses the same for a console (the
 * Visit bot taps the same way, and its presses win while it plays).
 *
 * RAM (USA, as visit_bot.c): 0x020F33E0 is 0 until a save is loaded;
 * 0x02109DA4 is 1 on the title's menu. */
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "bootskip.h"

#define FIELD_PTR 0x0F33E0
#define WALK_FLAG 0x109DA4
#define GIVE_UP   4000          /* never longer than this (about a minute of DS time) */
#define TAP_EVERY 30            /* frames; a tap is held for 4 */
#define MENU_IN   60            /* frames the title takes touches before its menu has faded in */

static int g_on = -1;           /* -1 not read yet */
static int g_ready;             /* frames in a row the title has taken touches */

int bootskip_active(void) {
    if (g_on < 0) { const char* e = getenv("DQIX_BOOTSKIP"); g_on = e && atoi(e) == 1; }
    return g_on;
}

/* Once a frame (input.c). The walk flag is 1 from when the title takes
 * touches (about frame 780), its menu shows a little later. Both words are
 * garbage in the first frames, before the game clears RAM. */
void bootskip_input(int* touch, int* x, int* y) {
    if (!bootskip_active()) return;
    uint32_t field; memcpy(&field, &g_main_ram[FIELD_PTR], 4);
    g_ready = g_frame > 120 && g_main_ram[WALK_FLAG] == 1 ? g_ready + 1 : 0;
    if (g_frame >= GIVE_UP || (g_frame > 120 && field) || g_ready >= MENU_IN) {
        g_on = 0;
        LOG_INFO("bootskip: the title's menu at frame %llu\n", (unsigned long long)g_frame);
        return;
    }
    if (g_frame % TAP_EVERY < 4) { *touch = 1; *x = 128; *y = 160; }
}
