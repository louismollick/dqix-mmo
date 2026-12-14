/* Standalone check of gpu2d.c + text_hd.c (no game, no ROM):
 *  1. render_objs() clears objl.tag on every line, so stale TxTag* pointers
 *     never leak across scanlines or between Engine 0 and Engine 1.
 *  2. compose_line() + tx_frame_done() preserve and widen txa..txb from
 *     g_tx_span_near so HD text on adjacent rows (and glyphs whose ink starts
 *     below oy) keeps its visibility and slots even when another tagged pixel
 *     appears elsewhere on the scanline.
 *  3. A near row with no surviving tags of its own (untagged, or its only
 *     tagged sprite pixel occluded by a higher-priority untagged sprite) keeps
 *     full width so newly appearing glyphs on adjacent rows are not clipped.
 *   sh engine/tests/gpu2d/run.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gpu2d.c"
#include "text_hd.c"
#include "gpu2d_cache.c"

/* ---- minimal runtime state used by gpu2d.c and text_hd.c */
uint64_t g_frame;
uint32_t g_vcount = 192;
uint8_t g_main_ram[MAIN_RAM_SIZE];
uint8_t g_vram[0xA4000];
uint8_t g_palette[0x800];
uint8_t g_oam[0x800];
uint8_t g_io[0x2000];
uint8_t* g_tex_slot[4];
const uint8_t** g_pic_blk;
const PicCell* const** g_pic_map;
int g_hud_map;

/* Map each engine's BG and OBJ VRAM to a distinct 64 KB slice of g_vram. */
uint8_t* vram_ptr(uint32_t addr) {
    if (addr >= 0x06000000u && addr < 0x06010000u) return g_vram + 0x00000u + (addr - 0x06000000u);
    if (addr >= 0x06200000u && addr < 0x06210000u) return g_vram + 0x10000u + (addr - 0x06200000u);
    if (addr >= 0x06400000u && addr < 0x06410000u) return g_vram + 0x20000u + (addr - 0x06400000u);
    if (addr >= 0x06600000u && addr < 0x06610000u) return g_vram + 0x30000u + (addr - 0x06600000u);
    return NULL;
}
uint8_t* vram_bank(int b) { (void)b; return g_vram; }
uint8_t vram_bank_cnt(int b) { (void)b; return 0; }
uint8_t mem_read8(uint32_t a) { return g_main_ram[a & (MAIN_RAM_SIZE - 1)]; }
uint16_t mem_read16(uint32_t a) { uint16_t v; memcpy(&v, &g_main_ram[a & (MAIN_RAM_SIZE - 1)], 2); return v; }
uint32_t mem_read32(uint32_t a) { uint32_t v; memcpy(&v, &g_main_ram[a & (MAIN_RAM_SIZE - 1)], 4); return v; }
int quiet_frame(void) { return 0; }
void outhash_frame(void) {}
void pics_frame(void) {}
void lang_2d(void) {}
int lang_row_span(int eng, int y, int* x0, int* x1) { (void)eng; (void)y; (void)x0; (void)x1; return 0; }
int lang_box_layer(int eng, int x, int y) { (void)eng; (void)x; (void)y; return -1; }
int lang_label_full(int lab) { (void)lab; return 0; }
int lang_on(void) { return 0; }
void hud_map_line(int eng, int y, const uint32_t* col) { (void)eng; (void)y; (void)col; }
void gpu3d_render_line(int line) { (void)line; }
void gpu3d_capture_needs_3d(void) {}
int session_console(void) { return 0; }
char* rt_getenv(const char* name) { (void)name; return NULL; }
void tx_debug_render(const char* path, int scale, int a_top) { (void)path; (void)scale; (void)a_top; }
void wrap_glyph_tiled_orig(Cpu* c) { (void)c; }
void wrap_glyph_plain_orig(Cpu* c) { (void)c; }
void wrap_memcpy_orig(Cpu* c) { (void)c; }

static int g_fail;
#define CHECK(c, ...) do { if (!(c)) { g_fail++; fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); } } while (0)

static void w16(uint8_t* dst, uint16_t v) { memcpy(dst, &v, 2); }
static void w32(uint8_t* dst, uint32_t v) { memcpy(dst, &v, 4); }

/* Reset hardware state: both engines powered on, display mode 1, OBJ + BG0 on. */
static void reset_hw(void) {
    memset(g_vram, 0, sizeof g_vram);
    memset(g_palette, 0, sizeof g_palette);
    memset(g_oam, 0, sizeof g_oam);
    memset(g_io, 0, sizeof g_io);
    memset(g_tx_vis, 0, sizeof g_tx_vis);
    memset(g_tx_slot, 0, sizeof g_tx_slot);
    memset(g_tx_notext, 0, sizeof g_tx_notext);
    g_tx_n[0] = g_tx_n[1] = 0;
    g_tx_active = 1;
    tx_frame_done();
    tx_frame_done();
    for (unsigned i = 0; i < TX_VRAM_PAGES; i++) { free(g_vram_pages[i]); g_vram_pages[i] = NULL; }
    for (int e = 0; e < 2; e++) {
        w32(&g_io[e * 0x1000 + 0x00], 0x00011110u); /* mode 0, 1D OBJ, BG0 + OBJ on, display mode 1 */
        w16(&g_io[e * 0x1000 + 0x08], 0x0100u);     /* BG0: map base 1 (0x0800), char base 0, 4-bit */
        for (int i = 0; i < 128; i++) w16(&g_oam[e * 0x400 + i * 8], 0x0200u); /* hidden */
        /* non-zero colour 1 for BG and OBJ palettes */
        w16(&g_palette[e * 0x400 + 2], 0x7FFFu);
        w16(&g_palette[e * 0x400 + 0x200 + 2], 0x7FFFu);
    }
    w16(&g_io[0x304], 0x8203u); /* POWCNT1: LCDs + 2D engines A and B on */
    g_tx_active = 1;
    g_tx_any = 1;
    g_frame++;
}

/* Place an 8x8 4-bit OBJ sprite at (sx, sy) using tile `tile`, and tag one
 * pixel at (px, py) inside the tile with glyph instance `in` at glyph (col, row). */
static void put_tagged_obj(int eng, int slot, int sx, int sy, uint32_t tile, int px, int py, TxInst* in, int col, int row) {
    uint8_t* o = &g_oam[eng * 0x400 + slot * 8];
    w16(o + 0, (uint16_t)(sy & 0xFF));
    w16(o + 2, (uint16_t)(sx & 0x1FF));
    w16(o + 4, (uint16_t)(tile & 0x3FF));
    uint32_t addr = (eng == 0 ? 0x06400000u : 0x06600000u) + tile * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1);
    uint8_t* p = vram_ptr(addr);
    *p |= (uint8_t)(1u << ((px & 1) * 4));
    TxTag* t = tags_at(addr, 1);
    t[px & 1].inst = tx_inst_index(in) + 1;
    t[px & 1].gen = in->gen;
    t[px & 1].col = (uint8_t)col;
    t[px & 1].row = (uint8_t)row;
    t[px & 1].under = 0;
}

static TxInst* make_inst(uint32_t id, int w, int h) {
    TxInst* in = inst_get(0x02100000u, 0x02110000u + id * 8u, (int)id, 0, 1, 1);
    in->w = (uint8_t)w;
    in->h = (uint8_t)h;
    in->index = (uint16_t)('A' + (id % 26));
    return in;
}

/* Place an 8x8 4-bit BG0 tile at screen tile (sx/8, sy/8) and tag pixel
 * (sx, sy) with glyph instance `in` at glyph (col, row). */
static void put_tagged_bg0(int eng, int sx, int sy, uint32_t tile, TxInst* in, int col, int row) {
    uint32_t base = eng == 0 ? 0x06000000u : 0x06200000u;
    uint32_t eaddr = base + 0x0800u + (uint32_t)((sy >> 3) * 32 + (sx >> 3)) * 2u;
    w16(vram_ptr(eaddr), (uint16_t)(tile & 0x3FFu));
    uint32_t addr = base + tile * 32u + (uint32_t)(sy & 7) * 4u + (uint32_t)((sx & 7) >> 1);
    uint8_t* p = vram_ptr(addr);
    *p |= (uint8_t)(1u << ((sx & 1) * 4));
    TxTag* t = tags_at(addr, 1);
    t[sx & 1].inst = tx_inst_index(in) + 1;
    t[sx & 1].gen = in->gen;
    t[sx & 1].col = (uint8_t)col;
    t[sx & 1].row = (uint8_t)row;
    t[sx & 1].under = 0;
}

/* 1a: Engine 0's OBJ tags at x=200 must never leak into Engine 1's compose_line
 *     at y=10 when Engine 1 only has a tagged OBJ at x=20. */
static void test_objl_tag_no_cross_engine_leak(void) {
    reset_hw();
    TxInst* in0 = make_inst(1, 6, 12);
    TxInst* in1 = make_inst(2, 6, 12);
    put_tagged_obj(0, 0, 200, 10, 1, 0, 0, in0, 0, 0);
    put_tagged_obj(1, 0, 20, 10, 2, 0, 0, in1, 0, 0);

    /* Normal scanline order: Engine 0 renders y=10, then Engine 1 renders y=10. */
    render_engine_line(0, 10);
    render_engine_line(1, 10);
    uint8_t with_e0[256];
    memcpy(with_e0, &g_tx_vis[1][10 * 256], 256);

    /* Engine 0 skipped (e.g. 2D frame cache): only Engine 1 renders y=10. */
    g_frame++;
    g_tx_n[0] = g_tx_n[1] = 0;
    tx_frame_done();
    tx_frame_done();
    memset(g_tx_vis, 0, sizeof g_tx_vis);
    render_engine_line(1, 10);
    uint8_t without_e0[256];
    memcpy(without_e0, &g_tx_vis[1][10 * 256], 256);

    CHECK(with_e0[200] == 0, "Engine 0 objl.tag leaked into Engine 1 g_tx_vis at x=200 (got 0x%02x)", with_e0[200]);
    CHECK(memcmp(with_e0, without_e0, 256) == 0, "Engine 1 g_tx_vis depends on whether Engine 0 rendered");
}

/* 1b: A tagged OBJ on scanline y=10 at x=200 must never leak into scanline y=30
 *     on the same engine when y=30 only has a tagged OBJ at x=20. */
static void test_objl_tag_no_cross_scanline_leak(void) {
    reset_hw();
    TxInst* in_hi = make_inst(3, 6, 12);
    TxInst* in_lo = make_inst(4, 6, 12);
    put_tagged_obj(1, 0, 200, 10, 1, 0, 0, in_hi, 0, 0);
    put_tagged_obj(1, 1, 20, 30, 2, 0, 0, in_lo, 0, 0);

    render_engine_line(1, 10);
    render_engine_line(1, 30);
    CHECK(g_tx_vis[1][30 * 256 + 200] == 0, "y=10 objl.tag leaked into y=30 g_tx_vis at x=200 (got 0x%02x)", g_tx_vis[1][30 * 256 + 200]);
    CHECK(g_tx_vis[1][30 * 256 + 20] != 0, "y=30 tagged pixel at x=20 missing from g_tx_vis");
}

/* 2: Battle/menu-style layout (tested on both OBJ and BG0): left side (x=20)
 *    has a tagged pixel on row y=50, while right side (x=180) has a glyph whose
 *    oy=51 (so oy-1=50), AND another glyph whose oy=80 has its first ink pixel
 *    at row=2 (y=82, so oy-1=79 is 3 rows above its first ink pixel). On
 *    steady-state frame 2, neither glyph's top row (y=50, y=79) may be clipped
 *    by txa..txb narrowing. */
static void test_tx_span_near_preserves_glyph_tops(int use_bg) {
    reset_hw();
    TxInst* left_a = make_inst(use_bg ? 15 : 5, 6, 12);
    TxInst* right_a = make_inst(use_bg ? 16 : 6, 6, 12);
    TxInst* left_b = make_inst(use_bg ? 17 : 7, 6, 12);
    TxInst* right_b = make_inst(use_bg ? 18 : 8, 6, 12);

    if (use_bg) {
        put_tagged_bg0(1, 20, 50, 1, left_a, 0, 0);
        put_tagged_bg0(1, 180, 51, 2, right_a, 0, 0);
        put_tagged_bg0(1, 20, 79, 3, left_b, 0, 0);
        put_tagged_bg0(1, 180, 82, 4, right_b, 0, 2);
    } else {
        put_tagged_obj(1, 0, 20, 50, 1, 0, 0, left_a, 0, 0);
        put_tagged_obj(1, 1, 180, 51, 2, 0, 0, right_a, 0, 0);
        put_tagged_obj(1, 2, 20, 79, 3, 0, 0, left_b, 0, 0);
        put_tagged_obj(1, 3, 180, 82, 4, 0, 0, right_b, 0, 2);
    }

    /* Frame 1 populates g_tx_span_near; Frame 2 uses it. */
    for (int f = 0; f < 2; f++) {
        g_frame++;
        for (int y = 0; y < 192; y++) render_engine_line(1, y);
        tx_frame_done();
    }

    const char* kind = use_bg ? "BG0" : "OBJ";
    CHECK(g_tx_vis[1][50 * 256 + 180] != 0, "%s: y=50 (oy-1 of right_a) clipped from g_tx_vis by left_a", kind);
    CHECK(g_tx_slot[1][50 * 256 + 180][0] != 0, "%s: y=50 (oy-1 of right_a) missing from g_tx_slot", kind);

    CHECK(g_tx_vis[1][79 * 256 + 180] != 0, "%s: y=79 (oy-1 of right_b, 3 rows above ink) clipped from g_tx_vis", kind);
    CHECK(g_tx_slot[1][79 * 256 + 180][0] != 0, "%s: y=79 (oy-1 of right_b, 3 rows above ink) missing from g_tx_slot", kind);
}

/* 3: On a row near last frame's text that has no surviving tags of its own
 *    (either no tags or a higher-priority untagged sprite occludes the only
 *    tagged sprite pixel), compose_line() keeps full-width visibility so a
 *    glyph newly appearing outside last frame's x-span on the adjacent row
 *    gets its top slot immediately without a 1-frame clip. */
static void test_untagged_near_row_keeps_full_width(void) {
    reset_hw();
    TxInst* first = make_inst(25, 6, 12);
    TxInst* added = make_inst(26, 6, 12);
    TxInst* hidden = make_inst(27, 6, 12);

    /* Frame 1: glyph at (20, 51) -> row 50 near; glyph at (20, 91) -> row 90 near. */
    put_tagged_bg0(1, 20, 51, 1, first, 0, 0);
    put_tagged_bg0(1, 20, 91, 3, make_inst(28, 6, 12), 0, 0);
    g_frame++;
    for (int y = 0; y < 192; y++) render_engine_line(1, y);
    tx_frame_done();

    /* Frame 2: new glyphs appear at x=180 on both rows; row 50 has no tags at
     * all, while row 90 has an occluded tagged OBJ at (100, 90). */
    put_tagged_bg0(1, 180, 51, 2, added, 0, 0);
    put_tagged_bg0(1, 180, 91, 4, make_inst(29, 6, 12), 0, 0);
    put_tagged_obj(1, 0, 100, 90, 1, 0, 0, hidden, 0, 0);
    w16(&g_oam[1 * 0x400 + 0 * 8 + 4], (uint16_t)(1u | (2u << 10)));
    uint8_t* o = &g_oam[1 * 0x400 + 1 * 8];
    w16(o + 0, 90);
    w16(o + 2, 100);
    w16(o + 4, 2);
    *vram_ptr(0x06600000u + 2u * 32u) = 0x01;

    g_frame++;
    for (int y = 0; y < 192; y++) render_engine_line(1, y);
    tx_frame_done();

    CHECK(g_tx_vis[1][50 * 256 + 180] != 0, "y=50 (oy-1 of newly appearing glyph at x=180) clipped on frame 2");
    CHECK(g_tx_slot[1][50 * 256 + 180][0] != 0, "y=50 top slot missing on frame 2 for newly appearing glyph");
    CHECK(g_tx_vis[1][90 * 256 + 180] != 0, "y=90 (occluded tagged OBJ) clipped newly appearing glyph at x=180");
    CHECK(g_tx_slot[1][90 * 256 + 180][0] != 0, "y=90 top slot missing after occluded tagged OBJ");
}

int main(void) {
    test_objl_tag_no_cross_engine_leak();
    test_objl_tag_no_cross_scanline_leak();
    test_tx_span_near_preserves_glyph_tops(0);
    test_tx_span_near_preserves_glyph_tops(1);
    test_untagged_near_row_keeps_full_width();
    if (g_fail) { fprintf(stderr, "%d failed\n", g_fail); return 1; }
    printf("gpu2d: all passed\n");
    return 0;
}
