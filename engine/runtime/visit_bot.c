/* The Visit bot: starts a Visit (CONTEXT.md) by pressing the buttons a
 * player would, so joining one is "click, loading screen, you're there".
 *
 * Every console of a Visit runs its own bot, on every PC (session.c calls
 * visit_bot_frame each frame, hidden consoles included). It decides from
 * this console's own RAM only, and that RAM is the same on every PC, so
 * every PC presses the same buttons for it: no inputs travel while it plays,
 * and the start can run as fast as the PC goes. Console 0 is the Host, the
 * others are Guests. It is on with DQIX_VISIT_BOT=1 (the same on every PC).
 *
 * What it does, from power-on:
 *   - the title: tap "Begin your adventure", then A on the menu (Continue
 *     is the first line). The save is in the Quester's Rest 1F (the page
 *     moves it there, apps/web/src/visit/save.ts), so the Hero starts at
 *     Erinn's counter, the map's start point.
 *   - any line waiting for a button: A. A Yes/No: No (B) while Pavo
 *     explains things, Yes (A) once his menu has been answered ("Could this
 *     be your destination?").
 *   - free on the field and not yet together: walk right along the counter
 *     to Pavo and talk to him. His menu: the Host taps "Invite friends from
 *     other worlds", a Guest "Visit another world", then A once the hand is
 *     on it. The game then saves, and opens the Rapportal or searches.
 *   - the Host then stands still (a Guest can't bridge to a Host in a
 *     dialogue) and only answers lines ("Bdenine has arrived!").
 *   - a Guest whose bridge failed ("Something hinders the bridging of the
 *     void") is back on the field, so it talks to Pavo again.
 *   - done once this console's party holds every player and it is free on
 *     the field. The page then hands the buttons to the players.
 *
 * RAM it reads (USA addresses, from RAM diffs and the DQIX wiki):
 *   0x020F33E0  a table of the field's interface parts: 0 until a save is
 *               loaded (input.c's FIELD_PTR)
 *   0x02109DA4  1 free to walk (also on the title menu), 2 in dialogue/menus
 *   0x020FB3F0  the Map (u16)
 *   0x0210781C  the message window; its +0x9a0 state: 0 closed, 5 typing,
 *               1 waiting for a button, 6 a Yes/No, 3 waiting for the next
 *               message (Pavo's menu, saving), 2 between pages
 *   0x020F8AF9  Heroes in the Visit's party (u8): 1 alone; a Guest counts
 *               from the moment it connects, before its arrival plays
 *   the Hero's position (ghost_read_hero), in the map's units
 *   main OAM: the menu's hand, palette 11, its y = 4 + 20 x the line
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "session.h"
#include "ghost.h"
#include "visit_bot.h"

#define FIELD_PTR   0x020F33E0u
#define WALK_FLAG   0x02109DA4u
#define PLACE       0x020FB3F0u
#define MSG_WINDOW  0x0210781Cu
#define PARTY_SIZE  0x020F8AF9u
#define QUESTERS_REST_1F 50101

/* Keys, as session_pack packs them */
enum { K_A = 1 << 0, K_B = 1 << 1, K_RIGHT = 1 << 4, K_LEFT = 1 << 5, K_UP = 1 << 6, K_DOWN = 1 << 7 };
/* Where the Hero talks to Pavo, from the counter: x right, z down, 1/16 units */
#define PAVO_X 83
#define PAVO_Z (-17)
#define ARRIVAL 900         /* Host: frames from a full count to the last Guest's arrival */
#define SETTLE 120          /* frames free on the field with everyone there before it is done */
#define STILL 40            /* frames free on the field before it counts as free (lines can pause that long) */

VisitBotState g_visit_bot;

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
/* The page's loading screen (apps/web/src/visit/console-worker.ts), told
 * only when something changes: hidden consoles have no per-frame hook. */
EM_JS(void, bot_news, (int phase, int party, int tries, int frame), {
    if (Module.onVisitBot) Module.onVisitBot(phase, party, tries, frame);
});
#else
static void bot_news(int phase, int party, int tries, int frame) { (void)phase; (void)party; (void)tries; (void)frame; }
#endif

static struct {
    int on, host, n;
    uint64_t busy_until;    /* a press or its release still running */
    uint32_t press;         /* what is held until then */
    uint64_t release_at;    /* from here to busy_until, nothing is held */
    int still;              /* frames free on the field in a row */
    int stuck;              /* frames in dialogue with no message state */
    int chose;              /* answered Pavo's menu since the last time free */
    uint64_t full_at;       /* when the party count reached every player */
    int opened;             /* Host: the Rapportal is open */
    int log;
} B;

static int is_ram(uint32_t a) { return (a >> 22) == (0x02000000u >> 22); }

static void say(const char* what) {
    if (B.log) fprintf(stderr, "bot c%d f%llu: %s\n", session_console(), (unsigned long long)g_frame, what);
}

/* Press for `hold` frames, then let go for `gap` (the field reads the pad at 30 Hz). */
static void press(uint32_t v, int hold, int gap) {
    B.press = v;
    B.release_at = g_frame + (uint64_t)hold;
    B.busy_until = B.release_at + (uint64_t)gap;
}

/* The hand that points at a menu's line or a Yes/No: 1 and where it is, or 0. */
static int hand(int* x, int* y) {
    for (int e = 0; e < 128; e++) {
        uint16_t a0, a1, a2;
        memcpy(&a0, &g_oam[e * 8], 2); memcpy(&a1, &g_oam[e * 8 + 2], 2); memcpy(&a2, &g_oam[e * 8 + 4], 2);
        if ((a0 & 0x300) == 0x200 || (a2 >> 12) != 11) continue;
        *x = a1 & 511; *y = a0 & 255;
        return 1;
    }
    return 0;
}
/* Pavo's menu's line under the hand, or -1. */
static int menu_line(void) {
    int x, y;
    if (!hand(&x, &y) || x < 32 || x >= 128 || (y - 4) % 20 || y >= 120) return -1;
    return (y - 4) / 20;
}

static uint32_t tap(int x, int y) { return session_pack(0, 1, x, y); }

/* One decision, when nothing is being pressed. */
static void decide(void) {
    uint32_t win = mem_read32(MSG_WINDOW);
    int field = mem_read32(FIELD_PTR) != 0, walk = mem_read8(WALK_FLAG);
    int st = is_ram(win) ? (int)mem_read32(win + 0x9a0) : -1;
    int party = mem_read8(PARTY_SIZE);
    g_visit_bot.party = party;
    int hx = -1, hy = -1; hand(&hx, &hy);
    if (B.log > 1) fprintf(stderr, "bot c%d f%llu: field %d walk %d st %d party %d still %d hand %d,%d\n", session_console(), (unsigned long long)g_frame, field, walk, st, party, B.still, hx, hy);

    if (!field) {                                   /* the title */
        g_visit_bot.phase = BOT_TITLE;
        if (walk == 1) press(K_A, 4, 20);           /* the menu: Continue */
        else press(tap(128, 160), 4, 26);           /* "Begin your adventure" (the logos ignore it) */
        return;
    }
    if (g_visit_bot.phase == BOT_TITLE) g_visit_bot.phase = BOT_FIELD;
    B.still = walk == 1 && st == 0 ? B.still + 1 : 0;
    B.stuck = walk == 2 && st == 0 ? B.stuck + 1 : 0;

    if (party < B.n) B.full_at = 0;
    else if (!B.full_at) B.full_at = g_frame;
    /* Everyone here, and nothing more to show. The count goes up as a Guest
     * connects; its arrival plays on for about 900 frames after that, and
     * the Host keeps answering lines ("X has arrived!") until then. */
    if (party >= B.n && B.still >= SETTLE && (!B.host || g_frame >= B.full_at + ARRIVAL)) {
        g_visit_bot.phase = BOT_DONE;
        g_visit_bot.done_frame = (int32_t)g_frame;
        say("done: everyone is here");
        return;
    }
    if (st == 1 || st == 2) { press(K_A, 4, 6); return; }   /* a line waiting for a button */
    if (B.stuck > 45) { press(K_A, 4, 6); B.stuck = 0; return; }   /* a line's last page, closed by a button too */
    if (st == 6) { press(B.chose ? K_A : K_B, 4, 10); say(B.chose ? "Yes" : "No"); return; }
    if (st == 3 && hx >= 128) {                     /* Pavo's own Yes/No ("...the adventure log. Do you accept?") */
        press(B.chose ? K_A : K_B, 4, 10); say(B.chose ? "Yes" : "No"); return;
    }
    if (st == 3 && hx >= 0 && hx < 32) {            /* Guest: the worlds found ("Could this be your destination?"): the Host's is the only one */
        press(K_A, 4, 20); say("this world"); return;
    }
    if (st == 3) {                                  /* Pavo's menu, when its hand shows */
        int line = menu_line(), want = B.host ? 1 : 0;
        if (line < 0) return;
        if (line == want) { press(K_A, 4, 20); B.chose = 1; say(B.host ? "Invite friends" : "Visit another world"); }
        else press(tap(130, 14 + 20 * want), 4, 16);
        return;
    }
    if (B.still < STILL) return;
    /* free on the field */
    if (B.chose) {
        B.chose = 0;
        if (B.host) { B.opened = 1; g_visit_bot.phase = BOT_WAITING; say("the Rapportal is open"); }
        else if (party < 2) say("not there yet: Pavo again");
    }
    if (!B.host && party >= 2 && !B.opened) { B.opened = 1; g_visit_bot.phase = BOT_WAITING; say("arrived"); }
    if (B.opened) return;                           /* the Host, and Guests who arrived, wait standing still */
    if (mem_read16(PLACE) != QUESTERS_REST_1F) return;
    GhostHero h;
    if (!ghost_read_hero(&h)) return;
    int x = h.pose.x >> 8, z = h.pose.z >> 8;
    g_visit_bot.phase = BOT_PAVO;
    if (x < PAVO_X - 3) press(K_RIGHT, 1, 0);
    else if (x > PAVO_X + 3 && z > -8) press(K_LEFT, 1, 0);
    else if (z > PAVO_Z + 2) press(K_UP, 1, 0);
    else if (z < PAVO_Z - 4) press(K_DOWN, 1, 0);
    else {
        press(K_A, 4, 30);
        if (!B.host) g_visit_bot.tries++;
        say("talk to Pavo");
    }
}

static void step(uint64_t frame) {
    VisitBotState was = g_visit_bot;
    if (frame >= B.busy_until) decide();
    if (memcmp(&was, &g_visit_bot, sizeof was))
        bot_news(g_visit_bot.phase, g_visit_bot.party, g_visit_bot.tries, (int)frame);
}

int visit_bot_frame(uint64_t frame, uint32_t* v) {
    if (!B.on) {
        static int init;
        if (init) return 0;
        init = 1;
        const char* e = getenv("DQIX_VISIT_BOT");
        if (!e || atoi(e) != 1 || !session_running()) return 0;
        B.on = 1; B.host = session_console() == 0; B.n = session_players();
        B.log = getenv("DQIX_BOTLOG") ? atoi(getenv("DQIX_BOTLOG")) : 0;
        g_visit_bot.phase = BOT_TITLE;
    }
    if (g_visit_bot.phase == BOT_DONE && B.log < 3) return 0;
    step(frame);
    if (g_visit_bot.phase == BOT_DONE) return 0;
    *v = frame < B.release_at ? B.press : 0;
    return 1;
}
