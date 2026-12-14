/* The browser's front end for the GPU renderer: upstream's gl_render.c on
 * WebGL2, laid out by layout.c with Dynamic Widescreen (as frontend_sdl.c's
 * "widescreen dynamic" layout), drawn into a canvas the page owns. The page
 * still draws g_screen itself whenever this is off (Classic; or software after
 * a failure: no WebGL2, no GPU memory, the context lost): dqix_gl_enhanced()
 * and dqix_gl_layout() then return 0. Classic makes no WebGL context: the
 * first switch to Enhanced does.
 *
 * Environment (the page sets it):
 *   DQIX_GL=0            Classic: the software renderer, the DS's own picture (default: Enhanced)
 *   DQIX_GL_CANVAS=sel   the canvas (default "#dqix-gl"; in a Worker, Module.specialHTMLTargets)
 *   DQIX_SCALE3D=n       3D at n times the DS's resolution (default: Auto, from the canvas)
 *   DQIX_SCALE_MAX=n     ...Auto at most n (the page sets it on phones and tablets, for GPU memory)
 *   DQIX_HDTEXT=0        the game's own letters instead of HD text (fonts from /fonts)
 * The page sizes the canvas (window size times devicePixelRatio); the wide
 * side follows its aspect, 16:9 and wider. */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "journal.h"
#include "nds.h"
#include "frontend.h"
#include "gl_render.h"
#include "gl_same.h"
#include "gpu3d.h"
#include "layout.h"
#include "hud_map.h"
#include "dqix_ram.h"
#include "upstream_globals.h"
#include <math.h>
/* gl_render.c's texture packs and dumps need stb (frontend_sdl.c has them on the desktop) */
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

static EMSCRIPTEN_WEBGL_CONTEXT_HANDLE g_ctx;   /* made the first time Enhanced is asked for (Classic makes none) */
static int g_failed;                             /* no WebGL2 or its extension, the context lost, or no GPU memory: software from now on */
static int g_enhanced;                           /* the GPU renderer draws the canvas */
static int g_scale_max;                          /* Auto at most (0: what the GPU holds) */
static int g_res_auto = 1;
static int g_hd_text = 1;                        /* HD text (Enhanced only) */
static int g_own_hud;                            /* the page draws its own HUD (dqix_set_hud) */

static void drawable(int* w, int* h) { emscripten_webgl_get_drawing_buffer_size(g_ctx, w, h); }

/* The player's choices, as layout.c takes them: Dynamic Widescreen, as wide as the canvas. */
static const LayoutOpts* lopts(void) {
    static LayoutOpts o;
    int w = 0, h = 0;
    if (g_enhanced) drawable(&w, &h);
    o = (LayoutOpts){ .gl = g_enhanced, .classic = !g_enhanced, .wide = 1, .small_alpha = 0.5f,
                      .fit_w = w, .fit_h = h, .side_min = 43, .own_hud = g_own_hud };
    return &o;
}

/* Phones drop the context when the tab goes to the background or the GPU
 * resets. The game goes on with the software renderer (the page draws it). */
static int set_enhanced(int on);
static EM_BOOL context_lost(int type, const void* reserved, void* user) {
    (void)type; (void)reserved; (void)user;
    fprintf(stderr, "WebGL2: context lost: software renderer from now on\n");
    g_failed = 1;
    set_enhanced(0);
    return EM_TRUE;
}

/* The WebGL2 context on the page's canvas, the renderer and HD text's fonts,
 * once; 0 (and software from then on) without WebGL2, OES_draw_buffers_indexed
 * or GPU memory for the renderer. */
static int gl_start(void) {
    if (g_ctx) return 1;
    if (g_failed) return 0;
    g_failed = 1;
    const char* sel = getenv("DQIX_GL_CANVAS"); if (!sel) sel = "#dqix-gl";
    EmscriptenWebGLContextAttributes a;
    emscripten_webgl_init_context_attributes(&a);
    a.majorVersion = 2; a.minorVersion = 0;
    a.alpha = 0; a.depth = 0; a.stencil = 0; a.antialias = 0;
    a.premultipliedAlpha = 0; a.preserveDrawingBuffer = 0;
    a.enableExtensionsByDefault = 0;             /* only what gl_render.c needs (WebKit warns about the others) */
    a.powerPreference = EM_WEBGL_POWER_PREFERENCE_HIGH_PERFORMANCE;
    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx = emscripten_webgl_create_context(sel, &a);
    if (ctx <= 0) { fprintf(stderr, "WebGL2: no context on %s: software renderer\n", sel); return 0; }
    emscripten_webgl_make_context_current(ctx);
    if (!emscripten_webgl_enable_extension(ctx, "OES_draw_buffers_indexed")) {
        fprintf(stderr, "WebGL2: no OES_draw_buffers_indexed: software renderer\n");
        emscripten_webgl_destroy_context(ctx); return 0;
    }
    emscripten_webgl_enable_extension(ctx, "EXT_color_buffer_float");   /* (the DS Lite motion blur only) */
    emscripten_set_webglcontextlost_callback(sel, NULL, EM_FALSE, context_lost);
    gl_hd_fonts("/fonts");
    if (!gl_render_init(g_res_auto ? 2 : atoi(getenv("DQIX_SCALE3D")))) {
        fprintf(stderr, "WebGL2: renderer failed to start: software renderer\n");
        emscripten_webgl_destroy_context(ctx); return 0;
    }
    g_ctx = ctx; g_failed = 0;
    gl_same_on(1);                               /* a frame whose picture is the last one's draws nothing (gl_same.h) */
    return 1;
}

/* Classic, or Enhanced if it can be (the page's switch): 1 if Enhanced is on after it. */
static int set_enhanced(int on) {
    on = on && !g_failed && gl_start();
    g_enhanced = on;
    gl_same_forget();                            /* (the canvas shows nothing of the renderer's now, or soon won't) */
    g_renderer3d = on ? gl_renderer3d() : NULL;
    g_comp_gl = on;
    gl_set_hd_text(on && g_hd_text);             /* (the glyph tracking costs time: only while HD text shows) */
    if (!on) {                                   /* as if never on: nothing widened, nothing moved */
        static const LayoutOpts off;
        layout_update(&off, 0); layout_ui(&off); layout_state(&off);
    }
    return on;
}

/* At start (frontend_none.c): Enhanced unless the page says Classic. */
void web_gl_init(void) {
    const char* e = getenv("DQIX_GL");
    int want = !e || atoi(e);
    if (getenv("DQIX_SCALE3D")) g_res_auto = 0;
    if ((e = getenv("DQIX_SCALE_MAX"))) g_scale_max = atoi(e);
    if ((e = getenv("DQIX_HDTEXT"))) g_hd_text = atoi(e) != 0;
    set_enhanced(want);
}

/* Frames shown without the 3D they had (the DS's 2D picture alone), for tests (e2e: heroes.ts) */
static int g_missing_3d;
EMSCRIPTEN_KEEPALIVE int dqix_gl_missing_3d(void) { return g_missing_3d; }

/* Once a frame at VBlank (frontend_none.c), before the page's turn: compose and draw. */
void web_gl_frame(void) {
    if (!g_enhanced || unseen_frame()) return;
    const LayoutOpts* o = lopts();
    int w = o->fit_w, h = o->fit_h;
    GlPresent v;
    if (g_res_auto) { layout_canvas(o, &v, w, h); layout_auto_scale(layout_scale_need(&v), g_scale_max); }
    if (!gl_render_ok()) {                       /* not even 1x fits in the GPU's memory */
        fprintf(stderr, "WebGL2: no GPU memory for the 3D: software renderer\n");
        g_failed = 1; set_enhanced(0);
        return;
    }
    layout_state(o);
    layout_ui(o);
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    int a_top = (pow >> 15) & 1, lcd_on = pow & 1;
    gl_same_set_want((!g_own_hud || layout_mode(NULL, NULL) != LAYOUT_WORLD || !g_main_ram[NOT_BATTLE - 0x02000000u]) ? 3 : 1);
    gl_compose(a_top, lcd_on);
    g_missing_3d += gl_render_missing_3d();
    layout_update(o, a_top);
    layout_canvas(o, &v, w, h);
    gl_fast_ensure_present(&v, a_top, lcd_on);
    gl_present(&v);
}

/* For the page: where each screen is on the canvas, so it can place Ghosts'
 * nameplates. 20 floats: the top screen's rect in canvas pixels (x, y, w, h;
 * w 0 = not shown) and which part of the composed picture it shows (x offset,
 * width, in DS pixels; the DS's x 0 is at `side` there), then the same for
 * the bottom screen, then the 3D scale and `side`. A point at DS x on a
 * screen r lands at r.x + (x + side - off) * r.w / width.
 * Then what the window shows (layout.h): [14] the mode (LAYOUT_WORLD 0,
 * PAGES 1, SINGLE 2, STACKED 3), [15] SINGLE's screen (0 top, 1 bottom),
 * [16..19] PAGES' two pages (the top screen's left, the touch screen's
 * right), canvas pixels (x, y, w, h; w 0 none).
 * Valid until the next frame; 0 when the page draws the screens itself. */
EMSCRIPTEN_KEEPALIVE float* dqix_gl_layout(void) {
    static float out[20];
    if (!g_enhanced) return 0;
    int w, h; drawable(&w, &h);
    GlPresent v; layout_canvas(lopts(), &v, w, h);
    int side = 0; gl_wide_shown(&side);
    for (int s = 0; s < 2; s++) {
        const float* r = s ? v.bot : v.top, *x = s ? v.botx : v.topx;
        float* q = out + 6 * s;
        q[0] = v.ox + r[0] * v.sc; q[1] = v.oy + r[1] * v.sc; q[2] = r[2] * v.sc; q[3] = r[3] * v.sc; q[4] = x[0]; q[5] = x[1];
    }
    out[12] = (float)gl_render_scale(); out[13] = (float)side;
    int scr = 1; float p[4];
    out[14] = (float)layout_mode(&scr, p); out[15] = (float)scr;
    out[16] = v.ox + p[0] * v.sc; out[17] = v.oy + p[1] * v.sc; out[18] = p[2] * v.sc; out[19] = p[3] * v.sc;
    return out;
}

/* The mouse or a finger, at (x, y) canvas pixels: the stylus wherever the
 * layout shows the touch screen (moved windows and the battle panels back
 * where they are on it, layout_touch). A press that starts on it stays on
 * it while dragged, at the edge if need be. 0 when Enhanced is off (the page
 * maps its own picture then, dqix_set_touch). */
EMSCRIPTEN_KEEPALIVE int dqix_set_pointer(int down, float x, float y) {
    static int dragging;
    if (!g_enhanced) return 0;
    int w, h; drawable(&w, &h);
    GlPresent v; layout_canvas(lopts(), &v, w, h);
    int tx = 0, ty = 0;
    int on = down && layout_touch(lopts(), &v, (x + 0.5f - v.ox) / v.sc, (y + 0.5f - v.oy) / v.sc, &tx, &ty, dragging);
    dragging = on;
    g_fe_touch = on; g_fe_tx = tx; g_fe_ty = ty;
    return 1;
}

/* Enhanced: 1 if this frame drew the canvas, 0 if it shows the last frame's
 * picture (gl_same.h: the drawing buffer is empty then, nothing to read). */
EMSCRIPTEN_KEEPALIVE int dqix_gl_presented(void) { return !g_enhanced || (!unseen_frame() && gl_same_presented()); }
/* DQIX_GLSAME_CHECK=1 (e2e/same-picture.ts): every frame drawn; 1 if this one would have been skipped. */
EMSCRIPTEN_KEEPALIVE int dqix_gl_would_skip(void) { return g_enhanced && gl_same_would(); }
/* The canvas may have lost its picture (the page was hidden): the next frame draws it whole (gl_same.h). */
EMSCRIPTEN_KEEPALIVE void dqix_gl_redraw(void) { gl_same_forget(); }
/* At the page's turn (VBlank): 1 when the next frame shows a new 3D frame (drawn at this frame's
 * scanline 215), 0 when its 3D is this one's again (the battery saver leaves that picture out: engine.ts).
 * Always 0 in Classic (the software renderer's 3D isn't followed): the saver just alternates there. */
EMSCRIPTEN_KEEPALIVE int dqix_gl_new_3d(void) { return g_enhanced && gpu3d_new_3d(); }   /* (Classic leaves it as it was) */
/* The page's Classic / Enhanced switch: 1 if Enhanced is on after it. */
EMSCRIPTEN_KEEPALIVE int dqix_set_enhanced(int on) { return set_enhanced(on); }
/* 1 while Enhanced draws the canvas (0: Classic, or software after a failure: the page draws g_screen). */
EMSCRIPTEN_KEEPALIVE int dqix_gl_enhanced(void) { return g_enhanced; }
#endif

/* ---------------------------------------------------------------- the page's own HUD
 * (apps/web/src/ui/Social.tsx, its per-frame side ui/hud-frame.ts) instead of the second DS screen: the page draws
 * the minimap, the party's cards, who's here and the chat; the engine leaves
 * out the small screen (layout.c own_hud) and tells the page what it needs. */
#ifdef __EMSCRIPTEN__

/* On (1) or off: the page's HUD, and the top screen's map for it (dqix_hud_map). */
EMSCRIPTEN_KEEPALIVE void dqix_set_hud(int on) { g_own_hud = on; g_hud_map = on; }

/* The game's own mark of the Hero on the top screen's map: an 8x8 sprite,
 * tile 0x140 in palette 4 (the party's other marks are see-through; the same
 * in towns and fields; found by the Modern fork, mapmarks.c). Its middle, or
 * 0 if there is none or two. */
static int hero_mark(int* x, int* y) {
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    const uint8_t* o = g_oam + ((pow & 0x8000) ? 0 : 0x400);   /* the top screen's engine */
    int found = -1;
    for (int i = 0; i < 128; i++) {
        uint16_t a0 = (uint16_t)(o[i * 8] | o[i * 8 + 1] << 8), a1 = (uint16_t)(o[i * 8 + 2] | o[i * 8 + 3] << 8), a2 = (uint16_t)(o[i * 8 + 4] | o[i * 8 + 5] << 8);
        if ((a0 & 0x300) == 0x200 || (a0 & 0xFC00) || (a1 & 0xC000) || a2 != 0x4140) continue;   /* hidden; see-through, mosaic, 256 colours or not square; not the smallest size (8x8); another sprite */
        if (found >= 0) return 0;
        found = i;
    }
    if (found < 0) return 0;
    *x = ((o[found * 8 + 2] | o[found * 8 + 3] << 8) & 0x1FF); *y = o[found * 8];
    if (*x >= 256) *x -= 512;
    if (*y >= 192) *y -= 256;
    *x += 4; *y += 4;
    return 1;
}

/* What the page's HUD needs this frame, as int32s:
 *   [0] flags: 1 the top screen shows the field's map, 2 the top screen is
 *       black (a cutscene, a fade), 4 a battle (its overlay is loaded),
 *       8 a dialogue box shows, 16 two pages (a menu screen of its own,
 *       LAYOUT_PAGES), 32 a movie or a 2D story screen (LAYOUT_SINGLE or
 *       STACKED); 8, 16 and 32 only in Enhanced; 64 a new character's
 *       name's keyboard shows (dqix_type types on it), 128 a scene of the
 *       story (black sides, or the 3D on the top screen outside a battle:
 *       the starry sky's narration; Enhanced)
 *   [1] [2] the Hero's mark on the top screen (DS pixels; -1 none: kept a
 *       second while it blinks)
 *   [3] the party member choosing commands in a battle (-1 none; Enhanced)
 *   [4] how many rects follow, then x, y, w, h each: where the game's own
 *       windows (and the DS screens shown whole) are on the canvas, in
 *       canvas pixels, for the HUD to keep clear of (Enhanced; none in Classic)
 * Valid until the next frame. */
enum { HUD_RECTS = 64 };
static int32_t g_hud[5 + 4 * HUD_RECTS];
static void hud_rect(float x, float y, float w, float h) {
    if (g_hud[4] >= HUD_RECTS || w <= 0 || h <= 0) return;
    int32_t* r = &g_hud[5 + 4 * g_hud[4]++];
    r[0] = (int32_t)floorf(x); r[1] = (int32_t)floorf(y); r[2] = (int32_t)ceilf(w); r[3] = (int32_t)ceilf(h);
}
static void hud_rects(void) {
    int w, h; drawable(&w, &h);
    const LayoutOpts* o = lopts();
    GlPresent v; layout_canvas(o, &v, w, h);
    int side = 0, which = gl_wide_shown(&side);
    for (int i = 0; i < v.npiece; i++) { const float* q = v.piece[i]; hud_rect(v.ox + q[0] * v.sc, v.oy + q[1] * v.sc, q[2] * v.sc, q[3] * v.sc); }
    const float* big = which == 0 ? v.top : v.bot, *bigx = which == 0 ? v.topx : v.botx;
    const float* small = which == 0 ? v.bot : v.top;
    int mode = layout_mode(NULL, NULL);
    if (mode == LAYOUT_PAGES) return;                             /* the pages (pieces, above): the world behind them is a picture */
    if (which < 0 || mode != LAYOUT_WORLD) {                      /* no field: the screens shown are the game's */
        for (int s = 0; s < 2; s++) { const float* r = s ? v.bot : v.top; hud_rect(v.ox + r[0] * v.sc, v.oy + r[1] * v.sc, r[2] * v.sc, r[3] * v.sc); }
        return;
    }
    if (small[2] > 0) hud_rect(v.ox + small[0] * v.sc, v.oy + small[1] * v.sc, small[2] * v.sc, small[3] * v.sc);
    float kx = big[2] / bigx[1] * v.sc, ky = big[3] / 192.0f * v.sc;
    float bx = v.ox + (big[0] + ((float)side - bigx[0]) * big[2] / bigx[1]) * v.sc, by = v.oy + big[1] * v.sc;   /* the DS's x 0, y 0 */
    for (int i = 0; i < g_ui_nwin; i++) {                         /* windows drawn by the 3D engine */
        const int* q = g_ui_win[i];
        hud_rect(bx + (float)q[0] * kx, by + (float)q[1] * ky, (float)(q[2] - q[0] + 1) * kx, (float)(q[3] - q[1] + 1) * ky);
    }
    static uint8_t cells[24][32];                                 /* ...and on the 2D layers: runs of 8x8 cells, joined down */
    int sh = gl_ui_cells(cells);
    if (sh < 0) return;
    int prev[16][4], nprev = 0;                                   /* the last row's runs: first cell, end, kind, rect (joined ones too) */
    for (int cy = 0; cy < 24; cy++) {
        int cur[16][4], ncur = 0;
        for (int cx = 0; cx < 32;) {
            int k = cells[cy][cx];
            if (!k) { cx++; continue; }
            int a = cx; while (cx < 32 && cells[cy][cx] == k) cx++;
            int idx = -1;
            for (int j = 0; j < nprev && idx < 0; j++)
                if (prev[j][0] == a && prev[j][1] == cx && prev[j][2] == k) idx = prev[j][3];
            if (idx >= 0) { int32_t* r = &g_hud[5 + 4 * idx]; r[3] = (int32_t)ceilf(by + (float)(cy + 1) * 8 * ky) - r[1]; }
            else if (g_hud[4] < HUD_RECTS) { idx = g_hud[4]; hud_rect(bx + (float)(a * 8 + (k == 2 ? sh : 0)) * kx, by + (float)(cy * 8) * ky, (float)((cx - a) * 8) * kx, 8 * ky); }
            if (idx >= 0 && ncur < 16) { cur[ncur][0] = a; cur[ncur][1] = cx; cur[ncur][2] = k; cur[ncur][3] = idx; ncur++; }
        }
        memcpy(prev, cur, sizeof cur); nprev = ncur;
    }
}
EMSCRIPTEN_KEEPALIVE int32_t* dqix_hud(void) {
    int32_t f = 0;
    int blank = 1;
    for (int i = 0; i < 256 * 192 && blank; i += 7) if (g_screen[0][i] & 0xFFFFFF) blank = 0;
    if (layout_top_map() && !blank) f |= 1;
    if (blank) f |= 2;
    if (overlays_loaded_mask() & 1) f |= 4;
    {   if (g_name_keys) f |= 64; }
    g_hud[3] = -1; g_hud[4] = 0;
    if (g_enhanced) {
        if (g_ui_dialogue3d || gl_ui_dialogue()) f |= 8;
        int mode = layout_mode(NULL, NULL);
        if (mode == LAYOUT_PAGES) f |= 16;
        if (mode == LAYOUT_SINGLE || mode == LAYOUT_STACKED) f |= 32;
        int side = 0;
        if (mode == LAYOUT_WORLD && (g_gl_bars || (gl_wide_shown(&side) == 0 && !(overlays_loaded_mask() & 1)))) f |= 128;
        g_hud[3] = layout_battle_active();
        hud_rects();
    }
    g_hud[0] = f;
    static int x = -1, y = -1, missed;
    int mx, my;
    if (hero_mark(&mx, &my)) { x = mx; y = my; missed = 0; }
    else if (++missed > 60) x = y = -1;
    g_hud[1] = x; g_hud[2] = y;
    return g_hud;
}
/* Enhanced: what the GPU renderer reads with the 3D screen's 2D, per pixel (g_comp_c2: its top byte the
 * line's master brightness), for e2e/layout.ts's check that no pixel keeps an older frame's. */
EMSCRIPTEN_KEEPALIVE uint32_t* dqix_comp_c2(void) { return g_comp_c2; }
/* The top screen's BG0 as RGBA, 256x192 (with dqix_set_hud on): in the field, the map. */
EMSCRIPTEN_KEEPALIVE uint32_t* dqix_hud_map(void) { return g_hud_map_px; }
#endif
