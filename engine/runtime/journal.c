/* The journal: what the player's game took from outside each frame, so the
 * server's own copy of it (the shadow, apps/shadow, ADR 0006) can run the
 * same session from the same save and tell whether the player's game still
 * computes what the game would.
 *
 * Everything the page can do to the game goes in, at the point of the frame
 * where the game takes it (io.c runs frontend_frame() then input_update() at
 * line 192 of every frame):
 *   - the frame's buttons and touch screen, as the game reads them (after the
 *     sticks, the stylus walk, a typed name's keys: input.c), whenever they change;
 *   - the Ghost table the page writes (ghost.c draws Ghosts with the game's
 *     own code: a slot whenever it changes);
 *   - a quick save asked for (autosave.c), a guest card handed in (canvass.c);
 *   - every 120 frames, a fingerprint of main RAM (FNV-1a 64, as a Visit's).
 * Everything else the page does only reads the game, or only changes the
 * picture. What it can't journal is kept the same at the session's start:
 * the clock (DQIX_RTC, DQIX_UTC_OFFSET) and the wide culling side
 * (DQIX_WIDE_CULL, as a Visit's), which the shadow is started with.
 *
 * Format: records, little-endian, each a type byte and the frame (u32):
 *   0 complete   every record up to and including this frame has been sent
 *   1 inputs     u16 buttons (KEYINPUT order, X=10, Y=11), u8 touch down, u8 x, u8 y
 *   2 ghost      u8 slot, then its page-written fields: on, pose (GhostPose), look
 *   3 quick save
 *   4 guest card CANVASS_CARD_SIZE bytes
 *   5 fingerprint u64
 *
 * Recording: DQIX_JOURNAL=1 (the page takes it with dqix_journal_take, web_export.c)
 * or DQIX_JOURNAL_OUT=file (native tests). Replaying: DQIX_JOURNAL_IN=file or
 * "-" (stdin, the shadow host). The replaying copy writes one line per event
 * to stdout for its host:
 *   ok F                    the fingerprints at frame F agree
 *   mismatch F MINE THEIRS  they don't: the player's game computed something else
 *   save F BASE64           the card's image changed (checked every 120 frames, and at the end)
 *   end F                   the journal ended after frame F (the player left)
 *   error TEXT              the session can't be checked (a bad journal, ...)
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifndef _WIN32
#include <unistd.h>
#endif
#include "nds.h"
#include "journal.h"
#include "ghost.h"
#include "canvass.h"
#include "autosave.h"

enum { J_COMPLETE, J_INPUTS, J_GHOST, J_QUICK_SAVE, J_CARD, J_FINGERPRINT };
enum { EVERY = 120, GHOST_FIELDS = 4 + sizeof(GhostPose) + GHOST_LOOK_SIZE };

static int g_mode = -1;                  /* 0 off, 1 recording, 2 replaying */
static FILE* g_out;                      /* recording natively: the file */
static FILE* g_in;                       /* replaying: the journal */

static int mode(void) {
    if (g_mode >= 0) return g_mode;
    const char* in = getenv("DQIX_JOURNAL_IN");
    const char* out = getenv("DQIX_JOURNAL_OUT");
    g_mode = 0;
    if (in && *in) {
        g_in = strcmp(in, "-") ? fopen(in, "rb") : stdin;
        if (!g_in) { printf("error cannot open %s\n", in); fflush(stdout); exit(2); }
        g_mode = 2;
    } else if (out && *out) {
        g_out = fopen(out, "wb");
        if (g_out) g_mode = 1;
    } else if (getenv("DQIX_JOURNAL")) g_mode = 1;
    return g_mode;
}
int journal_recording(void) { return mode() == 1; }
int journal_replaying(void) { return mode() == 2; }
int shadow_mode(void) { static int on = -1; if (on < 0) on = getenv("DQIX_SHADOW") != NULL; return on; }
int g_unseen;
int unseen_frame(void) { return g_unseen && g_frame % (unsigned)g_unseen != 0; }
int quiet_frame(void) { return shadow_mode() || unseen_frame(); }

static uint64_t ram_hash(void) {
    uint64_t h = 0xcbf29ce484222325ull;
    const uint64_t* p = (const uint64_t*)g_main_ram;
    for (size_t i = 0; i < MAIN_RAM_SIZE / 8; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}

/* ---------------------------------------------------------------- recording */
static uint8_t* g_buf; static uint32_t g_len, g_cap;
static uint8_t* g_taken; static uint32_t g_taken_cap;
static uint32_t g_complete;              /* the last frame whose records are all written */

static void put(const void* p, uint32_t n) {
    if (g_len + n > g_cap) { g_cap = (g_len + n) * 2 + 4096; g_buf = realloc(g_buf, g_cap); }
    memcpy(g_buf + g_len, p, n); g_len += n;
}
static void head(int type) { uint8_t t = (uint8_t)type; uint32_t f = (uint32_t)g_frame; put(&t, 1); put(&f, 4); }

void journal_quick_save(void) { if (journal_recording()) head(J_QUICK_SAVE); }
void journal_canvass_inject(const uint8_t* card) {
    if (!journal_recording()) return;
    head(J_CARD); put(card, CANVASS_CARD_SIZE);
}

uint32_t journal_take(void) {
    uint8_t t = J_COMPLETE; put(&t, 1); put(&g_complete, 4);
    if (g_len > g_taken_cap) { g_taken_cap = g_len * 2; g_taken = realloc(g_taken, g_taken_cap); }
    memcpy(g_taken, g_buf, g_len);
    uint32_t n = g_len; g_len = 0;
    return n;
}
const uint8_t* journal_taken(void) { return g_taken; }

static uint8_t g_ghost_was[GHOST_MAX][GHOST_FIELDS];
static void ghost_fields(int g, uint8_t* out) {
    memcpy(out, &g_ghosts[g].on, 4);
    memcpy(out + 4, &g_ghosts[g].pose, sizeof(GhostPose));
    memcpy(out + 4 + sizeof(GhostPose), g_ghosts[g].look, GHOST_LOOK_SIZE);
}

/* ---------------------------------------------------------------- replaying */
typedef struct { uint8_t type; uint32_t frame; uint8_t data[CANVASS_CARD_SIZE + 1]; } Rec;
static Rec* g_q; static uint32_t g_qn, g_qhead, g_qcap;
static uint32_t g_upto; static int g_have_upto, g_eof;
static uint16_t g_keys; static int g_touch, g_tx, g_ty;
static uint8_t g_save_was[0x10000]; static uint32_t g_save_len;

static void say(const char* fmt, ...) {
    va_list ap; va_start(ap, fmt); vprintf(fmt, ap); va_end(ap); fflush(stdout);
}

/* The card as the session started (the save the host gave it) is not news. */
static void emit_save_if_changed(void) {
    uint32_t n; const uint8_t* img = backup_image(&n);
    if (!img || n > sizeof g_save_was || (n == g_save_len && !memcmp(img, g_save_was, n))) return;
    int first = g_save_len == 0;
    memcpy(g_save_was, img, n); g_save_len = n;
    if (first) return;
    static const char b64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    printf("save %llu ", (unsigned long long)g_frame);
    for (uint32_t i = 0; i < n; i += 3) {
        uint32_t v = (uint32_t)img[i] << 16 | (i + 1 < n ? (uint32_t)img[i + 1] << 8 : 0) | (i + 2 < n ? img[i + 2] : 0);
        char o[4] = { b64[v >> 18 & 63], b64[v >> 12 & 63], i + 1 < n ? b64[v >> 6 & 63] : '=', i + 2 < n ? b64[v & 63] : '=' };
        fwrite(o, 1, 4, stdout);
    }
    printf("\n"); fflush(stdout);
}

static size_t data_size(int type) {
    switch (type) {
    case J_COMPLETE: case J_QUICK_SAVE: return 0;
    case J_INPUTS: return 5;
    case J_GHOST: return 1 + GHOST_FIELDS;
    case J_CARD: return CANVASS_CARD_SIZE;
    case J_FINGERPRINT: return 8;
    default: return (size_t)-1;
    }
}

/* How far ahead of real time a journal may run (frames): the game's own
 * pace, and slack for a slow start or a boot run unpaced (DQIX_BOOTSKIP).
 * Real time counts from when the player's game booted: DQIX_JOURNAL_SINCE
 * seconds before the replay starts (its title screen ran that long before
 * the Hero was picked, and the journal arrives with all of it at once). */
#define AHEAD_SLACK 6000
#define QUEUE_MAX   (1u << 16)
static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)t.tv_sec + t.tv_nsec / 1e9; }

/* Reads one record (blocking); 0 at the journal's end. A record cut off, or
 * a journal running faster than the game can be played, isn't one to check. */
static int read_rec(void) {
    static double start = -1;
    if (start < 0) {
        const char* since = getenv("DQIX_JOURNAL_SINCE");
        start = now_s() - (since ? atof(since) : 0);
    }
    uint8_t h[5];
    size_t got = fread(h, 1, 5, g_in);
    if (got == 0) return 0;
    Rec r = { .type = h[0] };
    size_t n = data_size(r.type);
    if (n == (size_t)-1) { say("error bad record type %u\n", (unsigned)r.type); exit(2); }
    if (got != 5 || (n && fread(r.data, 1, n, g_in) != n)) { say("error the journal was cut off\n"); exit(2); }
    memcpy(&r.frame, h + 1, 4);
    if (r.type == J_COMPLETE) {
        if (g_in == stdin && r.frame > (now_s() - start) * 60 * 1.05 + AHEAD_SLACK) {   /* (live: a file replays at any speed) */
            say("error the journal runs ahead of real time at frame %u\n", r.frame);
            exit(2);
        }
        g_upto = r.frame; g_have_upto = 1;
        return 1;
    }
    if (g_qn - g_qhead >= QUEUE_MAX) { say("error too much journal at once\n"); exit(2); }
    if (g_qn == g_qcap) { g_qcap = g_qcap ? g_qcap * 2 : 1024; g_q = realloc(g_q, sizeof(Rec) * g_qcap); }
    g_q[g_qn++] = r;
    return 1;
}

/* Waits until the journal has everything up to frame f; at its end, the session is over. */
static void need(uint32_t f) {
    while (!g_eof && (!g_have_upto || g_upto < f)) if (!read_rec()) g_eof = 1;
    if (g_have_upto && g_upto >= f) return;
    emit_save_if_changed();                      /* the card as the player left it */
    say("end %u\n", g_have_upto ? g_upto : 0);
    exit(0);
}

/* The next record, if it is for frame f and of one of these types (a mask). */
static Rec* next_for(uint32_t f, unsigned types) {
    if (g_qhead == g_qn) { g_qhead = g_qn = 0; return NULL; }
    Rec* r = &g_q[g_qhead];
    if (r->frame < f) { say("error a record for frame %u came too late\n", r->frame); exit(2); }
    if (r->frame != f || !(types & (1u << r->type))) return NULL;
    g_qhead++;
    return r;
}

/* ---------------------------------------------------------------- the frame's two points */
/* Tests: DQIX_CHEAT=frame:addr:value writes a word of main RAM directly at
 * that frame in the recording game, as an edit from the browser's devtools
 * would: the shadow must notice (engine/tests/shadow/run.sh). */
static void test_cheat(void) {
    static int init; static unsigned long long at; static unsigned addr, val;
    if (!init) { init = 1; const char* e = getenv("DQIX_CHEAT"); if (!e || sscanf(e, "%llu:%x:%u", &at, &addr, &val) != 3) at = 0; }
    if (at && g_frame == at && (addr >> 22) == (0x02000000u >> 22)) memcpy(&g_main_ram[addr & (MAIN_RAM_SIZE - 1)], &val, 4);
}

void journal_after_page(void) {
    int m = mode();
    if (m == 1) {
        test_cheat();
        for (int g = 0; g < GHOST_MAX; g++) {
            uint8_t now[GHOST_FIELDS]; ghost_fields(g, now);
            if (!memcmp(now, g_ghost_was[g], GHOST_FIELDS)) continue;
            memcpy(g_ghost_was[g], now, GHOST_FIELDS);
            uint8_t s = (uint8_t)g; head(J_GHOST); put(&s, 1); put(now, GHOST_FIELDS);
        }
    } else if (m == 2) {
        uint32_t f = (uint32_t)g_frame;
        need(f);
        for (Rec* r; (r = next_for(f, 1u << J_GHOST | 1u << J_QUICK_SAVE | 1u << J_CARD));) {
            if (r->type == J_QUICK_SAVE) autosave_request();
            else if (r->type == J_CARD) canvass_inject(r->data);
            else if (r->data[0] < GHOST_MAX) {
                Ghost* g = &g_ghosts[r->data[0]];
                memcpy(&g->on, r->data + 1, 4);
                memcpy(&g->pose, r->data + 5, sizeof(GhostPose));
                memcpy(g->look, r->data + 5 + sizeof(GhostPose), GHOST_LOOK_SIZE);
            }
        }
    }
}

void journal_inputs(uint16_t* keys, int* touch, int* x, int* y) {
    int m = mode();
    uint32_t f = (uint32_t)g_frame;
    if (m == 1) {
        static uint16_t k = 0xFFFF; static int t, tx, ty;
        if (*keys != k || *touch != t || (*touch && (*x != tx || *y != ty))) {
            k = *keys; t = *touch; tx = *x; ty = *y;
            uint8_t d[5] = { (uint8_t)k, (uint8_t)(k >> 8), (uint8_t)(t != 0), (uint8_t)tx, (uint8_t)ty };
            head(J_INPUTS); put(d, 5);
        }
        if (f && f % EVERY == 0) { uint64_t h = ram_hash(); head(J_FINGERPRINT); put(&h, 8); }
        g_complete = f;
        if (g_out) { uint32_t n = journal_take(); fwrite(g_taken, 1, n, g_out); fflush(g_out); }
    } else if (m == 2) {
        need(f);
        for (Rec* r; (r = next_for(f, 1u << J_INPUTS | 1u << J_FINGERPRINT));) {
            if (r->type == J_INPUTS) {
                g_keys = (uint16_t)(r->data[0] | r->data[1] << 8); g_touch = r->data[2]; g_tx = r->data[3]; g_ty = r->data[4];
                continue;
            }
            uint64_t theirs, mine = ram_hash(); memcpy(&theirs, r->data, 8);
            if (mine == theirs) say("ok %u\n", f);
            else say("mismatch %u %016llx %016llx\n", f, (unsigned long long)mine, (unsigned long long)theirs);
        }
        *keys = g_keys; *touch = g_touch; *x = g_tx; *y = g_ty;
        if (f % EVERY == 0) emit_save_if_changed();
    }
}
