/* A frame whose picture is the last one's draws nothing: gl_same.h says why.
 * gl_compose's picture comes from the 2D arrays it uploads, the 3D frame it
 * shows and a few numbers of its own; when all of them are what the last
 * composition had, final_tex (or direct 3D) holds this picture already. Each
 * is kept as it was then, and compared. */
#include <stdlib.h>
#include <string.h>
#include "gl_same.h"
#include "gpu2d_cache.h"
#include "langpack.h"
#include "text_hd.h"
#include "upstream_globals.h"

enum { FB_MAX = 2, STATE_MAX = 32 };
static unsigned g_gen[FB_MAX];          /* each 3D framebuffer's drawing: a new number each time */
static unsigned g_next_gen = 1;
static int g_on;                        /* the browser's (gl_same_on): a desktop window's buffers swap every frame */
static int g_check;                     /* DQIX_GLSAME_CHECK=1 (e2e/same-picture.ts): every frame drawn, telling which would have been left undrawn */
static int g_would;                     /* ...this frame would have been (its picture is the last one's) */
static int g_known;                     /* final_tex / direct-3D and the canvas hold what the kept inputs make */
static int g_known_eng[2];              /* g_kept holds engine 0/1's inputs from a previous frame */
static int g_uploaded_eng[2];           /* GPU 2D textures hold engine 0/1's g_kept inputs */
static int g_eng1_final_ok;             /* final_tex's engine 1 half holds g_kept's engine 1 picture */
static int g_eng1_final_meta[6];        /* a_on_top, lcd_on, fb3_w, fb_h, wside, hd_text for that half */
static int g_want = 3;                  /* engines gl_compose watches this frame (bit 0 = eng 0, bit 1 = eng 1) */
static int g_last_want;                 /* engines watched on the last composed frame */
static int g_same_compose;              /* this frame's composition is the last one's */
static int g_same_2d;                   /* ...or at least its 2D uploads are: the textures hold them already */
static int g_tex_same;                  /* per-texture unchanged bitmask (GL_SAME_*) */
static int g_presented = 1;             /* this frame's picture was drawn on the canvas */

/* `n` bytes at `now` kept in `keep` for the next frame. While `*same`
 * (nothing differed yet), compared first: a run of words until the first
 * difference, then a copy of the rest; once something differed, a copy. */
static void keep(int* same, void* keep, const void* now, size_t n) {
    if (!*same) { memcpy(keep, now, n); return; }
    const unsigned char* a = now; unsigned char* b = keep;
    size_t i = 0;
    for (uint64_t x, y; i + 8 <= n; i += 8) { memcpy(&x, a + i, 8); memcpy(&y, b + i, 8); if (x != y) break; }   /* (word loads, any alignment) */
    if (i + 8 > n && !memcmp(a + i, b + i, n - i)) return;
    memcpy(b + i, a + i, n - i);
    *same = 0;
}

/* What gl_compose reads, kept from the last composition. */
static struct {
    int state[STATE_MAX + 2], up[3];
    uint32_t out[2][256 * 192], c2[256 * 192], notext[2][256 * 192];
    uint8_t info[256 * 192 * 4], layer[256 * 192], layers[2][256 * 192], field[24][32];
    int rects[1 + 32 * 5];
    uint16_t slot[2][256 * 192][4];
    int tx_n[2];
    int32_t letters[2][TX_LIST_MAX][6];
} *g_kept;

/* Each letter HD text draws (gl_render.c hd_upload): which, where, its colour. */
static void letters(int eng, int n, int32_t (*out)[6]) {
    for (int i = 0; i < n; i++) {
        uint32_t k = g_tx_list[eng][i];
        const TxInst* in = tx_inst_at(k);
        out[i][0] = (int32_t)k; out[i][1] = in ? in->font | in->index << 8 : -1;
        out[i][2] = in ? in->ox[eng] : 0; out[i][3] = in ? in->oy[eng] : 0;
        out[i][4] = in ? (int32_t)in->ink[eng] : 0; out[i][5] = lang_hidden(k);
    }
}

void gl_same_set_want(int mask) { g_want = mask ? mask : 3; }
int gl_same_want(void) { return g_want; }
int gl_same_tex(int bit) { return !g_check && (g_tex_same & bit) != 0; }
int gl_same_checking(void) { return g_check; }
void gl_same_mark_uploaded(int eng) { if (eng == 0 || eng == 1) g_uploaded_eng[eng] = 1; }
void gl_same_forget_uploads(int mask) {
    if (mask & 1) g_uploaded_eng[0] = 0;
    if (mask & 2) g_uploaded_eng[1] = 0;
}
void gl_same_mark_eng1_final(int a_on_top, int lcd_on, int fb3_w, int fb_h, int wside, int hd_text) {
    g_eng1_final_ok = 1;
    g_eng1_final_meta[0] = a_on_top; g_eng1_final_meta[1] = lcd_on;
    g_eng1_final_meta[2] = fb3_w; g_eng1_final_meta[3] = fb_h;
    g_eng1_final_meta[4] = wside; g_eng1_final_meta[5] = hd_text;
}
int gl_same_eng1_ready(void) { return g_eng1_final_ok; }
int gl_same_is_on(void) { return g_on; }
void gl_same_need_present(void) { g_same_compose = 0; }

static int keep_hd(int eng, int known) {
    int k = g_tx_n[eng] < 0 ? 0 : g_tx_n[eng] > TX_LIST_MAX ? TX_LIST_MAX : g_tx_n[eng];
    int same = known && g_kept->tx_n[eng] == g_tx_n[eng];
    g_kept->tx_n[eng] = g_tx_n[eng];
    if (!k) return same;
    static int32_t now_letters[TX_LIST_MAX][6];
    letters(eng, k, now_letters);
    keep(&same, g_kept->letters[eng], now_letters, (size_t)k * sizeof now_letters[0]);
    keep(&same, g_kept->notext[eng], g_tx_notext[eng], sizeof g_tx_notext[eng]);
    keep(&same, g_kept->slot[eng], g_tx_slot[eng], sizeof g_tx_slot[eng]);
    return same;
}

int gl_same_compose(const int* state, int n) {
    g_same_compose = g_same_2d = g_tex_same = 0;
    if (!g_on) return 0;
    if (!g_kept && !(g_kept = calloc(1, sizeof *g_kept))) return 0;
    if (n > STATE_MAX) n = STATE_MAX;

    int want = g_want;
    int lang_wait = lang_cells_waiting();
    int up[3] = { g_comp_has3d, state[1], state[2] };          /* (which of them are sent: c2 and info with the 3D, HD text's) */
    int up_same = g_known && !memcmp(g_kept->up, up, sizeof up);
    memcpy(g_kept->up, up, sizeof up);

    /* Engine 0 2D inputs */
    int e0_same = 1;
    if (want & 1) {
        if (g_known_eng[0] && up_same && !lang_wait && gpu2d_cache_reused_last(0)) {
            if (g_uploaded_eng[0]) g_tex_same |= GL_SAME_COL0 | GL_SAME_C2 | GL_SAME_INFO | GL_SAME_HD0;
        } else {
            int col0 = g_known_eng[0], c2 = g_known_eng[0], info = g_known_eng[0];
            keep(&col0, g_kept->out[0], g_engine_out[0], sizeof g_engine_out[0]);
            keep(&c2, g_kept->c2, g_comp_c2, sizeof g_comp_c2);
            keep(&info, g_kept->info, g_comp_info, sizeof g_comp_info);
            int hd0 = keep_hd(0, g_known_eng[0] && up_same && !lang_wait);
            if (g_uploaded_eng[0] && up_same && !lang_wait) {
                if (col0) g_tex_same |= GL_SAME_COL0;
                if (c2) g_tex_same |= GL_SAME_C2;
                if (info) g_tex_same |= GL_SAME_INFO;
                if (hd0) g_tex_same |= GL_SAME_HD0;
            }
            e0_same = col0 && c2 && info && hd0 && up_same && !lang_wait;
            g_known_eng[0] = 1;
        }
    } else if (!gpu2d_cache_reused_last(0)) {
        g_known_eng[0] = g_uploaded_eng[0] = 0;
    }

    /* Engine 1 2D inputs */
    int e1_same = 1;
    if (want & 2) {
        if (g_known_eng[1] && up_same && !lang_wait && gpu2d_cache_reused_last(1)) {
            if (g_uploaded_eng[1]) g_tex_same |= GL_SAME_COL1 | GL_SAME_HD1;
        } else {
            int col1 = g_known_eng[1];
            keep(&col1, g_kept->out[1], g_engine_out[1], sizeof g_engine_out[1]);
            int hd1 = keep_hd(1, g_known_eng[1] && up_same && !lang_wait);
            if (g_uploaded_eng[1] && up_same && !lang_wait) {
                if (col1) g_tex_same |= GL_SAME_COL1;
                if (hd1) g_tex_same |= GL_SAME_HD1;
            }
            e1_same = col1 && hd1 && up_same && !lang_wait;
            g_known_eng[1] = 1;
        }
        if (e1_same && g_eng1_final_ok && n >= 8 &&
            g_eng1_final_meta[0] == state[3] && g_eng1_final_meta[1] == state[4] &&
            g_eng1_final_meta[2] == state[5] && g_eng1_final_meta[3] == state[6] &&
            g_eng1_final_meta[4] == state[7] && g_eng1_final_meta[5] == state[2]) {
            g_tex_same |= GL_SAME_ENG1_FINAL;
        }
    } else if (!gpu2d_cache_reused_last(1)) {
        g_known_eng[1] = g_uploaded_eng[1] = g_eng1_final_ok = 0;
    }

    int all_uploaded = (!(want & 1) || g_uploaded_eng[0]) && (!(want & 2) || g_uploaded_eng[1]);
    int same = g_known && (g_last_want & want) == want && e0_same && e1_same;
    g_same_2d = same && all_uploaded && !g_check;

    /* ...then the rest of what the composition reads: the 3D frame shown (state[0]: its framebuffer, -1 none) and how
     * it was drawn, the composition's own numbers, the layers' cells */
    int fb = state[0];
    int now[STATE_MAX + 2] = { 0 };
    memcpy(now, state, (size_t)n * sizeof *now);
    now[STATE_MAX] = fb >= 0 && fb < FB_MAX ? (int)g_gen[fb] : 0;
    now[STATE_MAX + 1] = g_ui_battle_left;
    keep(&same, g_kept->state, now, sizeof now);
    keep(&same, g_kept->field, g_ui_field, sizeof g_ui_field);
    {   int nr = 0; const int* r = gpu3d_ui_rects(&nr);           /* (the moved 3D windows: new with a new list, before its 3D shows) */
        int rects[1 + 32 * 5] = { nr };
        memcpy(rects + 1, r, (size_t)(nr < 0 ? 0 : nr > 32 ? 32 : nr) * 5 * sizeof(int));
        keep(&same, g_kept->rects, rects, sizeof rects); }
    if (!((want & 1) && g_known_eng[0] && gpu2d_cache_reused_last(0) && g_known))
        keep(&same, g_kept->layer, g_comp_layer, sizeof g_comp_layer);
    if (want & 1) {
        if (!(g_known_eng[0] && gpu2d_cache_reused_last(0) && g_known))
            keep(&same, g_kept->layers[0], g_comp_layers[0], sizeof g_comp_layers[0]);
    }
    if (want & 2) {
        if (!(g_known_eng[1] && gpu2d_cache_reused_last(1) && g_known))
            keep(&same, g_kept->layers[1], g_comp_layers[1], sizeof g_comp_layers[1]);
    }
    g_known = 1;
    g_last_want = want;
    g_same_compose = same;
    return same && !g_check;                                      /* (the check composes it anyway) */
}

int gl_same_2d(void) { return g_same_2d; }

int gl_same_present(const GlPresent* v) {
    static GlPresent kept;
    int composed_same = g_same_compose;
    g_same_compose = 0;                                           /* (a present without a composition before it: drawn) */
    g_presented = 1;
    if (!g_on) return 0;
    /* only the browser's plain picture: no held picture, motion blur, console, backdrop or overlays */
    int plain = !v->held && !v->ghost && !v->shell && !v->skin && v->bd_alpha <= 0 && v->bd_white <= 0 &&
                !v->fill_on && !v->overlay && v->chat[2] <= 0 && v->badge[2] <= 0 && !v->again;
    int same = composed_same && plain && !memcmp(&kept, v, sizeof kept);
    kept = *v;
    g_would = same;
    if (g_check) return 0;
    g_presented = !same;
    return same;
}

void gl_same_drawn(int fb) { if (fb >= 0 && fb < FB_MAX) g_gen[fb] = g_next_gen++; }
void gl_same_forget(void) {
    g_known = g_known_eng[0] = g_known_eng[1] = g_uploaded_eng[0] = g_uploaded_eng[1] = g_eng1_final_ok = g_last_want = 0;
}
void gl_same_on(int on) {
    const char* e = getenv("DQIX_GLSAME");                        /* DQIX_GLSAME=0: every frame drawn whole */
    const char* c = getenv("DQIX_GLSAME_CHECK");
    g_on = on && !(e && !atoi(e)); g_check = c && atoi(c);
    gl_same_forget();
}
int gl_same_would(void) { return g_would; }
int gl_same_presented(void) { return g_presented; }
