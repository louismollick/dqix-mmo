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
 *     moves it there, packages/protocol/src/visit-save.ts), so the Hero starts at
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
 *     the field (the Host's companions count: DQIX_VISIT_HOST_PARTY is the
 *     Host's party size, the same on every console; a Guest comes alone).
 *     With DQIX_VISIT_MEET=map,x,y,z (the Host's spot from before the
 *     Visit: a town or a field), every console first goes there (warp_to,
 *     the priest's line, place_hero). The page then hands the buttons to
 *     the players.
 *   - End Visit, before the ending below: a console whose input carries
 *     VISIT_GO_HOME_BIT goes back to the Quester's Rest 1F once its player is
 *     free to walk (a battle, a line, a menu are theirs to finish), and
 *     stands still there (BOT_READY): the page waits for every console to be
 *     ready before it ends the Visit.
 *
 * Ending, when this console's input carries VISIT_LEAVE_BIT (the page asks
 * every console once any player ends the Visit):
 *   - every Guest walks to Pavo in the Host's Quester's Rest and, at the
 *     same frame (from the input, see VISIT_LEAVE_FRAME), talks to him:
 *     "Return to your own world". (One at a time, the Guests still there
 *     often lost their link to the Host once the first one had left, with
 *     3-4 players: docs/spikes/visit-ending.md. The Host can't close the
 *     Rapportal on its Guests: Pavo refuses.) Going home writes no save, so:
 *   - the Host waits for its party to be just its Hero again. HOST_WAIT
 *     frames after the end began (its Guests are home by then, it is
 *     usually closing its Rapportal) its DS goes out of range
 *     (wifi_out_of_range, the same frame on every PC), as if switched off:
 *     in the browser a Guest's going home sometimes never reached the
 *     Host's game, and Pavo won't close the Rapportal on a Guest it counts.
 *   - home (a Guest back in its world; the Host once every Guest is gone),
 *     it asks Pavo to "Visit another world"
 *     only for the save he makes first ("commit your story to the adventure
 *     log": Yes). The save file is written once he says "I have made a
 *     record of your deeds": BOT_HOME, and the page closes the Visit. (The
 *     search he starts next is never answered. Cancelling it was tried:
 *     with several Guests cancelling at once, some consoles never came back.)
 *
 * RAM it reads (USA addresses, from RAM diffs and the DQIX wiki):
 *   0x020F33E0  a table of the field's interface parts: 0 until a save is
 *               loaded (input.c's FIELD_PTR)
 *   0x02109DA4  1 free to walk (also on the title menu), 2 in dialogue/menus
 *   0x020FB3F0  the Map (u16)
 *   0x0210781C  the message window; its +0x9a0 state: 0 closed, 5 typing,
 *               1 waiting for a button, 6 a Yes/No, 3 waiting for the next
 *               message (Pavo's menu, saving), 2 between pages
 *   0x020F8AF9  the party's size (u8), companions included: a Guest counts
 *               from the moment it connects, before its arrival plays
 *   the Hero's position (ghost_read_hero), in the map's units
 *   main OAM: the menu's hand, palette 11, its y = 3 or 4 + 20 x the line
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "session.h"
#include "ghost.h"
#include "visit_bot.h"
#include "battle_now.h"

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
#define HOST_WAIT 1500      /* ending: frames after which the Host, if not saved yet, goes out of range */
#define GONE_STUCK 1800     /* a gone console never free this long goes back anyway */

VisitBotState g_visit_bot;
uint32_t g_visit_leave;
int g_visit_go_home;

#ifdef __EMSCRIPTEN__
void bot_news(int phase, int party, int tries, int frame);   /* web_export.c: tells the page */
#else
static void bot_news(int phase, int party, int tries, int frame) { (void)phase; (void)party; (void)tries; (void)frame; }
#endif

static struct {
    int on, host, n;
    int own;                /* this console's own party size: the Host's (companions stay), a Guest's 1 */
    int full;               /* everyone here: the Host's party and every Guest */
    int meet, met;          /* DQIX_VISIT_MEET: going to the Host's spot; there */
    int32_t meet_map, meet_x, meet_y, meet_z;
    int going, warped;      /* asked to go home (VISIT_GO_HOME_BIT); warped to the Quester's Rest 1F */
    int gone;               /* its player's PC is gone (VISIT_GONE): the bot has its buttons from now on */
    int beat;               /* gone, not free: presses so far (A, and B now and then for a menu) */
    int busy_frames;        /* gone and going home, not free for this many frames */
    uint64_t ready_frame;   /* when it stood ready (BOT_READY) */
    int delay;              /* the Visit's input delay (DQIX_DELAY) */
    uint64_t busy_until;    /* a press or its release still running */
    uint32_t press;         /* what is held until then */
    uint64_t release_at;    /* from here to busy_until, nothing is held */
    int still;              /* frames free on the field in a row */
    int stuck;              /* frames in dialogue with no message state */
    int chose;              /* answered Pavo's menu since the last time free */
    uint64_t full_at;       /* when the party count reached every player */
    int leaving;            /* ending the Visit (VISIT_LEAVE_BIT) */
    uint64_t leave_at;      /* the frame it started ending */
    uint64_t go_at;         /* ending, a Guest: the frame it talks to Pavo, the same for every Guest */
    int away;               /* Host: gone out of range (HOST_WAIT) */
    int faced;              /* at Pavo: turned to him, A next */
    int home;               /* ending: a Guest back in its own world, the Host with its Guests gone */
    int closed, saving;     /* ending: the Host's Rapportal is closed; asked Pavo for the save */
    int yes, saved;         /* home: said yes to Pavo's save; it's written */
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
/* Pavo's menu's line under the hand, or -1. Lines are 20 pixels apart from
 * the top; the hand's y is 3 or 4 over a line's top, depending on the menu. */
static int menu_line(void) {
    int x, y;
    if (!hand(&x, &y) || x < 32 || x >= 128 || y >= 120) return -1;
    return (y + 6) / 20;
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
    if (B.log > 1) fprintf(stderr, "bot c%d f%llu: field %d walk %d st %d party %d still %d hand %d,%d map %d\n", session_console(), (unsigned long long)g_frame, field, walk, st, party, B.still, hx, hy, mem_read16(PLACE));

    if (!field) {                                   /* the title */
        g_visit_bot.phase = BOT_TITLE;
        if (walk == 1) press(K_A, 4, 20);           /* the menu: Continue */
        else press(tap(128, 160), 4, 26);           /* "Begin your adventure" (the logos ignore it) */
        return;
    }
    if (g_visit_bot.phase == BOT_TITLE) g_visit_bot.phase = BOT_FIELD;
    B.still = walk == 1 && st == 0 ? B.still + 1 : 0;
    B.stuck = walk == 2 && st == 0 ? B.stuck + 1 : 0;

    if (party < B.full) B.full_at = 0;
    else if (!B.full_at) B.full_at = g_frame;
    /* Everyone here, and nothing more to show. The count goes up as a Guest
     * connects; its arrival plays on for about 900 frames after that, and
     * the Host keeps answering lines ("X has arrived!") until then. */
    if (B.leaving) {
        /* A Guest back in its own world, alone; the Host once every Guest has
         * gone: now save. */
        if (!B.home && party <= B.own && (B.host || B.chose)) {
            B.home = 1; B.chose = 0; B.yes = 0; B.saved = 0;
            say("home: saving");
        }
        if (B.host && !B.away && !B.saved && g_frame >= B.leave_at + HOST_WAIT) {
            B.away = 1; wifi_out_of_range(); say("not saved yet: out of range");
        }
        if (B.saved) {
            g_visit_bot.phase = BOT_HOME;
            say("home and saved");
            return;
        }
    } else if (party >= B.full && B.still >= SETTLE && (!B.host || g_frame >= B.full_at + ARRIVAL)) {
        if (B.meet && !B.met) {                     /* everyone here, every arrival played: now to the Host's spot */
            if (g_frame < B.full_at + ARRIVAL) return;
            if (!B.warped || mem_read16(PLACE) != (uint32_t)B.meet_map) {   /* (again if it landed elsewhere) */
                B.warped = 1; B.still = 0;
                warp_to(B.meet_map);
                say("to the Host's spot");
            }
            return;
        }
        g_visit_bot.phase = BOT_DONE;
        g_visit_bot.done_frame = (int32_t)g_frame;
        say("done: everyone is here");
        return;
    }
    if (B.meet && B.warped && !B.met && mem_read16(PLACE) == (uint32_t)B.meet_map && B.still >= STILL) {
        B.met = place_hero(B.meet_x, B.meet_y, B.meet_z);   /* free on its map, after the priest's line */
        B.still = 0;
        if (B.met) say("at the Host's spot");
        return;
    }
    if (st == 1 || st == 2) {                       /* a line waiting for a button */
        if (B.yes) { B.saved = 1; return; }         /* home: "I have made a record of your deeds" (the next decision ends it) */
        press(K_A, 4, 6); return;
    }
    if (B.stuck > 45) { press(K_A, 4, 6); B.stuck = 0; return; }   /* a line's last page, closed by a button too */
    if (st == 6) { press(B.chose ? K_A : K_B, 4, 10); say(B.chose ? "Yes" : "No"); return; }
    if (st == 3 && hx >= 128) {                     /* Pavo's own Yes/No ("...the adventure log. Do you accept?") */
        press(B.chose ? K_A : K_B, 4, 10); say(B.chose ? "Yes" : "No");
        if (B.saving) B.yes = 1;
        return;
    }
    if (st == 3 && hx >= 0 && hx < 32) {            /* Guest: the worlds found ("Could this be your destination?"): the Host's is the only one */
        press(K_A, 4, 20); say("this world"); return;
    }
    if (st == 3) {                                  /* Pavo's menu, when its hand shows */
        /* Starting: the Host "Invite friends from other worlds", a Guest
         * "Visit another world". Ending: a Guest in the Host's world "Return
         * to your own world" (the first line there); the Host "Stop inviting
         * friends" (where "Invite" was); then both "Visit another world",
         * only for the save it makes first. */
        int line = menu_line(), want = B.host && (!B.leaving || !B.closed) ? 1 : 0;
        if (line < 0) return;
        if (line == want) {
            press(K_A, 4, 20); B.chose = 1;
            if (B.home && B.host && !B.closed) { B.closed = 1; say("Stop inviting friends"); }
            else if (B.home) { B.saving = 1; say("Visit another world (to save)"); }
            else say(B.leaving ? "Return to your own world" : B.host ? "Invite friends" : "Visit another world");
        }
        else press(tap(130, 14 + 20 * want), 4, 16);
        return;
    }
    if (B.still < STILL) return;
    /* free on the field. Going home, the Guest stands free a few seconds
     * before the Rapportal takes it: only then is it a failure. */
    if (B.leaving && B.chose && !B.home && B.still < 3 * SETTLE) return;
    if (B.leaving && B.host && !B.home) return;     /* the Host waits for its Guests to go */
    if (B.chose) {
        B.chose = 0;
        if (B.leaving) say(B.home ? "not saved yet: Pavo again" : "still here: Pavo again");
        else if (B.host) { B.opened = 1; g_visit_bot.phase = BOT_WAITING; say("the Rapportal is open"); }
        else if (party < 2) say("not there yet: Pavo again");
    }
    if (!B.host && party > B.own && !B.opened) { B.opened = 1; g_visit_bot.phase = BOT_WAITING; say("arrived"); }
    if (B.opened && !B.leaving) return;             /* the Host, and Guests who arrived, wait standing still */
    if (mem_read16(PLACE) != QUESTERS_REST_1F) return;
    GhostHero h;
    if (!ghost_read_hero(&h)) return;
    int x = h.pose.x >> 8, z = h.pose.z >> 8;
    if (!B.leaving) g_visit_bot.phase = BOT_PAVO;
    if (x < PAVO_X - 3) press(K_RIGHT, 1, 0);
    else if (x > PAVO_X + 3 && z > -8) press(K_LEFT, 1, 0);
    else if (x > PAVO_X + 3) press(K_DOWN, 1, 0);  /* past the counter's end, level with Pavo: down first, then left */
    else if (z > PAVO_Z + 2) press(K_UP, 1, 0);
    else if (z < PAVO_Z - 4) press(K_DOWN, 1, 0);
    else {
        /* Going home, every Guest talks to Pavo at the same frame, so they say
         * Yes together: one gone while another still talked to Pavo wedged
         * that one (3-4 players). */
        if (B.leaving && !B.host && !B.home && g_frame < B.go_at) return;
        /* face him first: a Hero that stood there a while may look elsewhere
         * (seen: a Host pressing A at Pavo's back for minutes); Up only turns
         * it, the counter is in the way */
        if (!B.faced) { B.faced = 1; press(K_UP, 2, 4); return; }
        B.faced = 0;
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

/* End Visit asked (VISIT_GO_HOME_BIT): once the player is free to walk, to the
 * Quester's Rest 1F, the priest's line closed, then still there (BOT_READY).
 * 1 while it has the buttons. */
static int go_home(uint64_t frame, uint32_t* v) {
    uint32_t win = mem_read32(MSG_WINDOW);
    int st = is_ram(win) ? (int)mem_read32(win + 0x9a0) : -1;
    int walk = mem_read8(WALK_FLAG);
    int free = walk == 1 && st == 0 && mem_read32(FIELD_PTR) != 0;   /* (in a battle the walk flag is 2) */
    B.still = free ? B.still + 1 : 0;
    B.busy_frames = free ? 0 : B.busy_frames + 1;
    if (!B.warped && !free && B.gone && B.busy_frames > GONE_STUCK) {
        /* never free (a shop, a scene nobody answers): back anyway */
        B.warped = 1; B.still = 0;
        warp_to(QUESTERS_REST_1F);
        say("gone and stuck: to the Quester's Rest 1F anyway");
    }
    if (!B.warped && !free && B.gone) {
        /* nobody to finish a battle, a line or a menu: A through them (commands, lines), B now and then (a menu) */
        if (frame >= B.busy_until) press(++B.beat % 4 ? K_A : K_B, 4, 8);
        *v = frame < B.release_at ? B.press : 0;
        return 1;
    }
    if (!B.warped) {
        if (B.still < STILL) return B.gone ? (*v = 0, 1) : 0;   /* the player's, until they are free */
        B.warped = 1; B.still = 0;
        warp_to(QUESTERS_REST_1F);
        say("End Visit: to the Quester's Rest 1F");
    }
    B.stuck = walk == 2 && st == 0 ? B.stuck + 1 : 0;
    if (frame >= B.busy_until) {
        if (st == 1 || st == 2 || B.stuck > 45) { press(K_A, 4, 6); B.stuck = 0; }   /* the priest's line */
        else if (mem_read16(PLACE) != QUESTERS_REST_1F && B.still >= SETTLE) {
            /* landed elsewhere (seen: the Host right after a battle came back on the field's start) */
            B.still = 0;
            warp_to(QUESTERS_REST_1F);
            say("not there: to the Quester's Rest 1F again");
        }
        else if (mem_read16(PLACE) == QUESTERS_REST_1F && B.still >= SETTLE) {
            g_visit_bot.phase = BOT_READY;
            B.still = 0; B.ready_frame = frame;
            bot_news(g_visit_bot.phase, g_visit_bot.party, g_visit_bot.tries, (int)frame);
            say("ready to end the Visit");
            return 0;
        }
    }
    *v = frame < B.release_at ? B.press : 0;
    return 1;
}

int visit_bot_gone(void) { return B.gone; }

void visit_bot_input(uint32_t v) {
    if (!B.on || B.leaving) return;
    if ((v == VISIT_GONE || v == VISIT_GONE_STAY) && !B.gone) { B.gone = 1; say("its player is gone: the bot plays it"); }
    /* A gone console's ring also got this PC's own 0s for `delay` frames after it stood ready (session.c):
     * an end's LEAVE word there may not be on every PC, so only from then on. Every console alike (whether
     * a PC has seen it gone yet can differ); no LEAVE word comes that soon anyway (the page hears of READY
     * after that frame, and its buttons are `delay` frames ahead). */
    if (g_visit_bot.phase == BOT_READY && g_frame < B.ready_frame + (uint64_t)B.delay + 1) return;
    if (g_visit_bot.phase == BOT_DONE && (v & VISIT_GO_HOME_BIT) && !(v & VISIT_LEAVE_BIT) && !B.going) {
        B.going = 1; B.warped = 0; B.still = 0;
        say("End Visit asked");
    }
    if ((g_visit_bot.phase != BOT_DONE && g_visit_bot.phase != BOT_READY) || !(v & VISIT_LEAVE_BIT)) return;
    B.leaving = 1; B.chose = 0; B.still = 0; B.faced = 0; B.leave_at = g_frame; B.go_at = v & VISIT_LEAVE_FRAME;
    g_visit_bot.phase = BOT_LEAVING;
    say("going home");
}

int visit_bot_frame(uint64_t frame, uint32_t* v) {
    if (!B.on) {
        static int init;
        if (init) return 0;
        init = 1;
        const char* e = getenv("DQIX_VISIT_BOT");
        if (!e || atoi(e) != 1 || !session_running()) return 0;
        B.on = 1; B.host = session_console() == 0; B.n = session_players();
        B.delay = getenv("DQIX_DELAY") ? atoi(getenv("DQIX_DELAY")) : 0;
        const char* hp = getenv("DQIX_VISIT_HOST_PARTY");
        int host_party = hp && atoi(hp) >= 1 && atoi(hp) <= 4 ? atoi(hp) : 1;
        B.own = B.host ? host_party : 1;
        B.full = host_party + B.n - 1;
        const char* m = getenv("DQIX_VISIT_MEET");
        B.meet = m && sscanf(m, "%d,%d,%d,%d", &B.meet_map, &B.meet_x, &B.meet_y, &B.meet_z) == 4 && B.meet_map > 0;
        B.log = getenv("DQIX_BOTLOG") ? atoi(getenv("DQIX_BOTLOG")) : 0;
        g_visit_bot.phase = BOT_TITLE;
    }
    {   static long long leave_at = -2;            /* tests: DQIX_VISIT_LEAVE=frame, everyone ends the Visit then */
        if (leave_at == -2) { const char* e = getenv("DQIX_VISIT_LEAVE"); leave_at = e ? atoll(e) : -1; }
        if (leave_at >= 0 && (long long)frame == leave_at) visit_bot_input(VISIT_LEAVE_BIT | (uint32_t)(frame + VISIT_LEAVE_AFTER));
    }
    {   /* tests: DQIX_POKE=console,frame,address,value writes that u32 on that
         * console then, e.g. a Guest's gold (020f6d48) to see that what it earns
         * on a Visit is in the save it keeps */
        static long long k = -2, at; static unsigned addr, val;
        if (k == -2) { const char* e = getenv("DQIX_POKE"); if (!e || sscanf(e, "%lld,%lld,%x,%u", &k, &at, &addr, &val) != 4) k = -1; }
        if (k == session_console() && (long long)frame == at && is_ram(addr)) { mem_write32(addr, val); say("poke"); }
    }
    if (g_visit_bot.phase == BOT_DONE && B.going) return go_home(frame, v);
    if (g_visit_bot.phase == BOT_DONE && B.gone) {    /* a gone Host before the Guests are back: battles and lines only */
        uint32_t win = mem_read32(MSG_WINDOW);
        int st = is_ram(win) ? (int)mem_read32(win + 0x9a0) : -1;
        int free = mem_read8(WALK_FLAG) == 1 && st == 0;
        if (!free && frame >= B.busy_until) press(++B.beat % 4 ? K_A : K_B, 4, 8);
        *v = !free && frame < B.release_at ? B.press : 0;
        return 1;
    }
    if (g_visit_bot.phase == BOT_DONE || g_visit_bot.phase == BOT_HOME || g_visit_bot.phase == BOT_READY) return 0;
    step(frame);
    if (g_visit_bot.phase == BOT_DONE || g_visit_bot.phase == BOT_HOME) return 0;
    *v = frame < B.release_at ? B.press : 0;
    return 1;
}
