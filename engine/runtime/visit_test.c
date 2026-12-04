/* Visit tests: what every console does once everyone has arrived (tests
 * only, the native Visit harness engine/tests/visit/run.sh).
 *
 *   DQIX_VISIT_TEST="after:what[:frames][@consoles];..."   the scenario
 *   DQIX_VISIT_TEST_AT=frame                                 its start (the anchor)
 *   DQIX_TEST_CONTROL=file                                   or: the anchor is in this file
 *
 * Every step runs `after` frames after the anchor, on the consoles listed
 * (digits, e.g. @0 or @12; all without it). `what` is buttons as in
 * DQIX_INPUT (A+UP, touch=x,y), held for `frames` (default 6), or:
 *   battle   a battle now, from the game's own encounter (battle_now.c)
 *   warp=M   the party to map M's start point (battle_now.c: e.g. 20002,
 *            a field with monsters; 50101 the Quester's Rest 1F). The game
 *            then says a priest's line, which a step must close (A)
 *   gone     this console's player's PC is gone (VISIT_GONE): its bot plays
 *            it home by itself from here (put it on that console only)
 *   gohome   End Visit asked (VISIT_GO_HOME_BIT): the console goes back to
 *            the Quester's Rest 1F once free to walk, then stands ready
 *   end      End Visit: every Guest goes home, everyone saves (visit_bot.c);
 *            put it on every console, as the page does. On one Guest only
 *            (end@2), only that Guest goes home and the others play on
 *   look     log this console's party size, Map, Hero position and message state
 *
 * The anchor is the same frame on every console, so a step happens at the
 * same frame everywhere and a run can be replayed exactly. The harness
 * writes it into the control file once every console's bot is done (each
 * console reads it from there; one that reads it too late says so), and
 * passes it as DQIX_VISIT_TEST_AT to replay the run exactly. Each console
 * waits for its own bot to be done before its scenario starts, so a step
 * before that never happens (it says so). While the scenario runs it has
 * the buttons, like the bot: nothing travels between PCs.
 *
 * What it logs (stderr, for the harness): "test cK fF: anchor A", one line
 * per step, "scenario done". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "nds.h"
#include "session.h"
#include "visit_bot.h"
#include "battle_now.h"
#include "ghost.h"
#include "dqix_ram.h"

enum { STEP_KEYS, STEP_BATTLE, STEP_WARP, STEP_END, STEP_GO_HOME, STEP_GONE, STEP_LOOK };
typedef struct { long long after; int kind; uint32_t v; int len; unsigned consoles; } Step;

#define MAX_STEPS 256
#define TAIL 30        /* frames after the last step before the scenario is done */

static struct {
    int init, on, done;
    long long anchor;           /* -1: not known yet */
    const char* control;
    Step s[MAX_STEPS];
    int n;
    long long end;              /* frames after the anchor it is done */
} T;

/* One whole line per call: consoles on other threads write to stderr too, and the harness reads it line by line. */
static void say(const char* fmt, ...) {
    char msg[512];
    va_list ap; va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    fprintf(stderr, "test c%d f%llu: %s\n", session_console(), (unsigned long long)g_frame, msg);
}

static const char* const KEYS[] = { "A", "B", "SELECT", "START", "RIGHT", "LEFT", "UP", "DOWN", "R", "L", "X", "Y" };

/* "A+UP", "touch=x,y": a packed input (session_pack), or 0 if nothing in it is a button */
static uint32_t parse_what(const char* w) {
    uint16_t keys = 0; int touch = 0, x = 0, y = 0;
    for (const char* k = w; *k;) {
        const char* plus = strchr(k, '+');
        size_t n = plus ? (size_t)(plus - k) : strlen(k);
        if (n > 6 && !strncmp(k, "touch=", 6)) { touch = 1; sscanf(k + 6, "%d,%d", &x, &y); }
        else for (int i = 0; i < 12; i++) if (strlen(KEYS[i]) == n && !strncmp(KEYS[i], k, n)) keys |= (uint16_t)(1u << i);
        k += n + (plus ? 1 : 0);
    }
    return keys || touch ? session_pack(keys, touch, x, y) : 0;
}

static void parse(const char* text) {
    char* buf = strdup(text);
    char* save = NULL;    /* strtok_r: every console parses at about the same time, on its own thread */
    for (char* tok = strtok_r(buf, ";\n", &save); tok; tok = strtok_r(NULL, ";\n", &save)) {
        if (T.n == MAX_STEPS) { say("bad step %s: more than %d steps", tok, MAX_STEPS); break; }
        Step st = { 0 };
        st.len = 6; st.consoles = ~0u;
        char* at = strchr(tok, '@');
        if (at) { *at = 0; st.consoles = 0; for (char* c = at + 1; *c >= '0' && *c <= '3'; c++) st.consoles |= 1u << (*c - '0'); }
        char what[100] = { 0 };
        if (sscanf(tok, "%lld:%99[^:]:%d", &st.after, what, &st.len) < 2) { say("bad step %s", tok); continue; }
        if (!strcmp(what, "battle")) { st.kind = STEP_BATTLE; st.len = 1; }
        else if (!strncmp(what, "warp=", 5)) { st.kind = STEP_WARP; st.v = (uint32_t)atoi(what + 5); st.len = 1; }
        else if (!strcmp(what, "end")) { st.kind = STEP_END; st.len = 1; }
        else if (!strcmp(what, "gohome")) { st.kind = STEP_GO_HOME; st.len = 1; }
        else if (!strcmp(what, "gone")) { st.kind = STEP_GONE; st.len = 1; }
        else if (!strcmp(what, "look")) { st.kind = STEP_LOOK; st.len = 1; }
        else if (!(st.v = parse_what(what))) { say("bad step %s", tok); continue; }
        if (st.consoles & (1u << session_console())) T.s[T.n++] = st;
        if (st.after + st.len > T.end) T.end = st.after + st.len;
    }
    free(buf);
    T.end += TAIL;
}

/* The anchor from the control file (the harness writes it once), checked every few frames. */
static void read_anchor(void) {
    if (!T.control || g_frame % 4) return;
    FILE* f = fopen(T.control, "r");
    if (!f) return;
    long long a;
    if (fscanf(f, "%lld", &a) == 1 && a > 0) {
        T.anchor = a;
        say(a < (long long)g_frame ? "anchor %lld read too late" : "anchor %lld", a);
    }
    fclose(f);
}

/* "look": what this console sees now (the party's size, the message window's state, as visit_bot.c reads them) */
static void look(void) {
    GhostHero h = { 0 };
    int hero = ghost_read_hero(&h);
    uint32_t win = mem_read32(MSG_WINDOW);
    int st = (win >> 22) == (0x02000000u >> 22) ? (int)mem_read32(win + 0x9a0) : -1;
    say("look: party %d map %d at %d,%d free %d msg %d", mem_read8(0x020F8AF9u), hero ? h.map : -1,
        h.pose.x >> 8, h.pose.z >> 8, h.free, st);
}

int visit_test_frame(uint64_t frame, uint32_t* v) {
    if (!T.init) {
        T.init = 1;
        const char* e = getenv("DQIX_VISIT_TEST");
        if (!e || !*e) return 0;
        T.on = 1; T.anchor = -1;
        parse(e);
        const char* at = getenv("DQIX_VISIT_TEST_AT");
        if (at) { T.anchor = atoll(at); say("anchor %lld", T.anchor); }
        else T.control = getenv("DQIX_TEST_CONTROL");
    }
    if (!T.on || T.done) return 0;
    if (T.anchor < 0) read_anchor();
    if (T.anchor < 0 || (g_visit_bot.phase != BOT_DONE && g_visit_bot.phase != BOT_READY)) {
        if (T.anchor >= 0 && (long long)frame == T.anchor) say("not done yet at the anchor %lld", T.anchor);
        return 0;
    }
    long long t = (long long)frame - T.anchor;
    if (t < 0) return 0;
    uint32_t press = 0;
    for (int i = 0; i < T.n; i++) {
        Step* st = &T.s[i];
        if (t < st->after || t >= st->after + st->len) continue;
        if (st->kind == STEP_KEYS) press |= st->v;
        else if (t == st->after && st->kind == STEP_BATTLE) { say("battle (%lld)", (long long)battle_now()); }
        else if (t == st->after && st->kind == STEP_WARP) { say("warp to %u", st->v); warp_to((int)st->v); }
        else if (t == st->after && st->kind == STEP_GONE) { say("gone"); visit_bot_input(VISIT_GONE); }
        else if (t == st->after && st->kind == STEP_GO_HOME) {
            /* the way the page asks: the bit on this console's input, which the bot then has */
            say("go home");
            visit_bot_input(VISIT_GO_HOME_BIT);
        }
        else if (t == st->after && st->kind == STEP_LOOK) look();
        else if (t == st->after && st->kind == STEP_END) {
            /* the end of a Visit, the way the page asks for it */
            say("end");
            T.done = 1;
            visit_bot_input(VISIT_LEAVE_BIT);
            return 0;
        }
    }
    if (t >= T.end) { T.done = 1; say("scenario done"); return 0; }
    *v = press;
    return 1;
}
