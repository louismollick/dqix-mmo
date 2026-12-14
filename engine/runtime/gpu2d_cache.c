/* Per-engine 2D frame cache (gpu2d_cache.h). */
#include <string.h>
#include "gpu2d_cache.h"
#include "nds.h"
#include "journal.h"
#include "text_hd.h"
#include "langpack.h"
#include "pics.h"
#include "hud_map.h"
#include "upstream_globals.h"

int g_2d_reuse[2];
int g_2d_reused_last[2];
int g_2d_pure3d_rows;

static int g_dirty[2] = { 1, 1 };
static int g_valid[2];
static int g_label_new[2];
static int g_midframe_prev[2];
static int g_midframe_cur[2];
static int g_cached_comp_gl[2];
static int g_cached_tx_active[2];
static int g_cached_tx_shadows[2];
static int g_cached_hud_map[2];
static int g_cached_has3d;
static int g_cached_pure3d_rows;
static int g_cap_this_frame;
static int g_saved_tx_n[2];
static uint32_t g_saved_tx_list[2][TX_LIST_MAX];
static uint16_t g_saved_tx_count[2][192];
static TxSpan g_saved_span_now[2][192];
static TxSpan g_prev_span_near[2][192];
enum { LCONF_MAX = 256 };
static uint32_t g_lconf_list[2][LCONF_MAX];
static int g_lconf_n[2];

void gpu2d_cache_label_confirmed(int eng, uint32_t inst_idx, int is_new) {
    if (is_new) g_label_new[eng] = 1;
    for (int i = 0; i < g_lconf_n[eng]; i++) if (g_lconf_list[eng][i] == inst_idx) return;
    if (g_lconf_n[eng] < LCONF_MAX) g_lconf_list[eng][g_lconf_n[eng]++] = inst_idx;
}

void gpu2d_cache_tx_seen(const uint64_t seen[2]) {
    for (int e = 0; e < 2; e++) if (seen[e] + 4 >= g_frame + 1) gpu2d_cache_dirty(e);
}

void gpu2d_cache_line_done(int eng, int y) {
    if (g_tx_active && (unsigned)y < 192u) g_saved_tx_count[eng][y] = (uint16_t)g_tx_n[eng];
}

static void abort_reuse(int eng) {
    if (!g_2d_reuse[eng]) return;
    g_2d_reuse[eng] = 0;
    g_valid[eng] = 0;
    if (eng == 0) g_2d_pure3d_rows = 0;
    if (g_tx_active) {
        /* gpu_render_line(g_vcount) has already run for lines 0..g_vcount. */
        int vc = (int)g_vcount;
        int done = vc < 192 ? vc + 1 : 192;
        int keep = done > 0 ? (int)g_saved_tx_count[eng][done - 1] : 0;
        int n = g_saved_tx_n[eng];
        if (keep > n) keep = n;
        if (keep > 0) memcpy(g_tx_list[eng], g_saved_tx_list[eng], (size_t)keep * sizeof g_tx_list[eng][0]);
        for (int i = keep; i < n; i++) {
            TxInst* in = tx_inst_at(g_saved_tx_list[eng][i]);
            if (in) in->seen[eng] = 0;
        }
        g_tx_n[eng] = keep;
        memcpy(g_tx_span_now[eng], g_saved_span_now[eng], (size_t)done * sizeof g_tx_span_now[eng][0]);
        if (done < 192) memset(g_tx_span_now[eng] + done, 0, (size_t)(192 - done) * sizeof g_tx_span_now[eng][0]);
    }
}

void gpu2d_cache_dirty(int eng) {
    g_dirty[eng] = 1;
    if (g_vcount < 192) {
        g_midframe_cur[eng] = 1;
        abort_reuse(eng);
    }
}

void gpu2d_cache_invalidate(void) {
    gpu2d_cache_dirty(0);
    gpu2d_cache_dirty(1);
}

void gpu2d_cache_vram_addr(uint32_t addr) {
    uint32_t hi = (addr >> 20) & 0xFu;
    if (hi <= 1 || (hi >= 4 && hi <= 5)) gpu2d_cache_dirty(0);
    else if ((hi >= 2 && hi <= 3) || (hi >= 6 && hi <= 7)) gpu2d_cache_dirty(1);
    else gpu2d_cache_invalidate();
}

void gpu2d_cache_mem_slow(uint32_t addr) {
    uint32_t region = addr >> 24;
    if (region == 5 || region == 7) gpu2d_cache_dirty((addr & 0x7FFu) >= 0x400u ? 1 : 0);
    else if (region == 6) gpu2d_cache_vram_addr(addr);
}

void gpu2d_cache_io(uint32_t off, const void* oldp, const void* newp, int size) {
    int eng;
    if (off < 0x70u) eng = 0;
    else if (off >= 0x1000u && off < 0x1070u) eng = 1;
    else if (off == 0x304u || off == 0x305u) {
        if (memcmp(oldp, newp, (size_t)size) != 0) gpu2d_cache_invalidate();
        return;
    } else return;
    /* Ignore non-2D registers in 0x000..0x06F: DISPSTAT/VCOUNT (0x04..0x07), DISP3DCNT/DISPCAPCNT/etc (0x58..0x6B). */
    uint32_t lo = off & 0xFFFu;
    if ((lo >= 0x04u && lo < 0x08u) || (lo >= 0x58u && lo < 0x6Cu)) return;
    /* Affine reference point writes latch refx/refy even when writing the same value. */
    int affine_latch = g_vcount < 192 && ((lo >= 0x28u && lo < 0x30u) || (lo >= 0x38u && lo < 0x40u));
    if (affine_latch || memcmp(oldp, newp, (size_t)size) != 0) gpu2d_cache_dirty(eng);
}

static void touch_cached_glyphs(int eng) {
    if (!g_tx_active) return;
    int n = g_tx_n[eng];
    if (n > TX_LIST_MAX) n = TX_LIST_MAX;
    for (int i = 0; i < n; i++) {
        TxInst* in = tx_inst_at(g_tx_list[eng][i]);
        if (in) in->seen[eng] = g_frame + 1;
    }
    for (int i = 0; i < g_lconf_n[eng]; i++) {
        TxInst* in = tx_inst_at(g_lconf_list[eng][i]);
        if (in && in->font == 2) in->lconf = g_frame + 1;
    }
}

void gpu2d_cache_frame_start(int cap_active, int draw_skip) {
    g_cap_this_frame = cap_active;
    if (cap_active) gpu2d_cache_invalidate();
    for (int eng = 0; eng < 2; eng++) {
        g_midframe_cur[eng] = 0;
        g_2d_reuse[eng] = 0;
#ifdef DQIX_PIXDBG
        continue;
#endif
        if (draw_skip || quiet_frame() || lang_on() || g_pic_blk != NULL) continue;
        if (eng == 0 && cap_active) continue;
        if (g_dirty[eng] || g_midframe_prev[eng] || !g_valid[eng]) continue;
        if (g_comp_gl != g_cached_comp_gl[eng] || g_tx_active != g_cached_tx_active[eng] ||
            g_tx_shadows != g_cached_tx_shadows[eng] || g_hud_map != g_cached_hud_map[eng])
            continue;
        uint32_t disp;
        memcpy(&disp, &g_io[eng * 0x1000], 4);
        int dmode = (int)((disp >> 16) & 3u);
        if (eng == 0 && dmode == 2) continue;
        if (eng == 0 && !g_comp_gl && (disp & 8u)) continue;   /* Classic 3D: software 3D changes per frame */
        g_2d_reuse[eng] = 1;
        touch_cached_glyphs(eng);
    }
    for (int eng = 0; eng < 2; eng++) {
        if (!g_2d_reuse[eng]) { g_lconf_n[eng] = 0; g_label_new[eng] = 0; }
    }
    if (g_2d_reuse[0]) { g_comp_has3d = g_cached_has3d; g_2d_pure3d_rows = g_cached_pure3d_rows; }
    else g_2d_pure3d_rows = 0;
}

void gpu2d_cache_before_outlines(int eng) {
    int n = g_tx_n[eng];
    if (n > TX_LIST_MAX) n = TX_LIST_MAX;
    g_saved_tx_n[eng] = n;
    if (n > 0) memcpy(g_saved_tx_list[eng], g_tx_list[eng], (size_t)n * sizeof g_tx_list[eng][0]);
    memcpy(g_saved_span_now[eng], g_tx_span_now[eng], sizeof g_saved_span_now[eng]);
}

void gpu2d_cache_frame_done(int draw_skip) {
    for (int eng = 0; eng < 2; eng++) {
        g_2d_reused_last[eng] = g_2d_reuse[eng];
        if (g_2d_reuse[eng]) {
            if (g_midframe_cur[eng]) g_valid[eng] = 0;
        } else {
            int near_changed = g_tx_active && memcmp(g_prev_span_near[eng], g_tx_span_near[eng], sizeof g_prev_span_near[eng]) != 0;
            if (g_tx_active) memcpy(g_prev_span_near[eng], g_tx_span_near[eng], sizeof g_prev_span_near[eng]);
            if (!draw_skip && !quiet_frame() && !g_midframe_cur[eng] &&
                !g_cap_this_frame && !lang_on() && g_pic_blk == NULL && !near_changed && !g_label_new[eng]) {
                g_valid[eng] = 1;
                g_dirty[eng] = 0;
                g_cached_comp_gl[eng] = g_comp_gl;
                g_cached_tx_active[eng] = g_tx_active;
                g_cached_tx_shadows[eng] = g_tx_shadows;
                g_cached_hud_map[eng] = g_hud_map;
                if (eng == 0) { g_cached_has3d = g_comp_has3d; g_cached_pure3d_rows = g_2d_pure3d_rows; }
            } else {
                g_valid[eng] = 0;
                g_dirty[eng] = 1;
            }
        }
        g_midframe_prev[eng] = g_midframe_cur[eng];
        g_2d_reuse[eng] = 0;
    }
}
