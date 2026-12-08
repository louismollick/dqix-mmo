/* A frame whose picture is the last one's draws nothing: gl_same.h says why.
 * gl_compose's picture comes from the 2D arrays it uploads, the 3D frame it
 * shows and a few numbers of its own; when all of them are what the last
 * composition had, final_tex holds this picture already. Each is kept as it
 * was then, and compared. */
#include <stdlib.h>
#include <string.h>
#include "gl_same.h"
#include "langpack.h"
#include "text_hd.h"
#include "upstream_globals.h"

enum { FB_MAX = 2, STATE_MAX = 32 };
static unsigned g_gen[FB_MAX];          /* each 3D framebuffer's drawing: a new number each time */
static unsigned g_next_gen = 1;
static int g_on;                        /* the browser's (gl_same_on): a desktop window's buffers swap every frame */
static int g_check;                     /* DQIX_GLSAME_CHECK=1 (e2e/same-picture.ts): every frame drawn, telling which would have been left undrawn */
static int g_would;                     /* ...this frame would have been (its picture is the last one's) */
static int g_known;                     /* final_tex and the canvas hold what the kept inputs make */
static int g_same_compose;              /* this frame's composition is the last one's */
static int g_same_2d;                   /* ...or at least its 2D uploads are: the textures hold them already */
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

int gl_same_compose(const int* state, int n) {
    g_same_compose = g_same_2d = 0;
    if (!g_on) return 0;
    if (!g_kept && !(g_kept = calloc(1, sizeof *g_kept))) return 0;
    if (n > STATE_MAX) n = STATE_MAX;
    /* What the 2D uploads send, first: each input kept as this composition has it
     * (once one differs, the rest are copied, not compared) */
    int same = g_known;
    int up[3] = { g_comp_has3d, state[1], state[2] };          /* (which of them are sent: c2 and info with the 3D, HD text's) */
    keep(&same, g_kept->up, up, sizeof up);
    keep(&same, g_kept->tx_n, g_tx_n, sizeof g_tx_n);
    keep(&same, g_kept->out, g_engine_out, sizeof g_engine_out);
    keep(&same, g_kept->c2, g_comp_c2, sizeof g_comp_c2);
    keep(&same, g_kept->info, g_comp_info, sizeof g_comp_info);
    for (int eng = 0; eng < 2; eng++) {
        int k = g_tx_n[eng] < 0 ? 0 : g_tx_n[eng] > TX_LIST_MAX ? TX_LIST_MAX : g_tx_n[eng];
        if (!k) continue;                                         /* (no letters: hd_upload sends none of these) */
        static int32_t now_letters[TX_LIST_MAX][6];
        letters(eng, k, now_letters);
        keep(&same, g_kept->letters[eng], now_letters, (size_t)k * sizeof now_letters[0]);
        keep(&same, g_kept->notext[eng], g_tx_notext[eng], sizeof g_tx_notext[eng]);
        keep(&same, g_kept->slot[eng], g_tx_slot[eng], sizeof g_tx_slot[eng]);
    }
    if (lang_cells_waiting()) same = 0;                           /* a language file's line drawn again */
    g_same_2d = same && !g_check;                                 /* (the check sends every upload: a 2D input not watched shows) */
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
    keep(&same, g_kept->layer, g_comp_layer, sizeof g_comp_layer);
    keep(&same, g_kept->layers, g_comp_layers, sizeof g_comp_layers);
    g_known = 1;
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
void gl_same_forget(void) { g_known = 0; }
void gl_same_on(int on) {
    const char* e = getenv("DQIX_GLSAME");                        /* DQIX_GLSAME=0: every frame drawn whole */
    const char* c = getenv("DQIX_GLSAME_CHECK");
    g_on = on && !(e && !atoi(e)); g_check = c && atoi(c); g_known = 0;
}
int gl_same_would(void) { return g_would; }
int gl_same_presented(void) { return g_presented; }
