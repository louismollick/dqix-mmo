/* The browser's Enhanced mode (spike): upstream's GPU renderer (gl_render.c)
 * on WebGL2, with Dynamic Widescreen on, drawn into the page's canvas.
 *
 * On only when the page asks (DQIX_GL=1 in the engine's environment) and the
 * canvas DQIX_GL_CANVAS (default "#dqix-gl") gets a WebGL2 context; otherwise
 * the software renderer runs as before and the page draws g_screen.
 *
 * The layout code below is frontend_sdl.c's, cut down to the one layout the
 * browser uses (Dynamic Widescreen, no pop-out, no small-screen choices):
 * wide_side_target, canvas_layout_for, wide_update, hud_update, auto_scale,
 * present_gl_state and present_gl. Moving those into a shared layout.c that
 * both front ends call is phase 2 of the plan.
 *
 *   DQIX_GL=1             on
 *   DQIX_SCALE3D=n        3D at n times the DS's resolution (default: Auto)
 *   DQIX_WIDE=0           the DS's 4:3, stacked screens (Enhanced only)
 *   DQIX_WIDE_SIDE=n      DS pixels added each side (default: from the canvas, 16:9 at least) */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "frontend.h"
#include "gl_render.h"
#include "gpu3d.h"
#include "session.h"
/* gl_render.c's texture packs and dumps (frontend_sdl.c has these on the desktop) */
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

extern int g_comp_gl;
extern int g_wide_side, g_wide_cull;
extern uint8_t g_comp_info[256 * 192 * 4];
extern int g_comp_has3d;
extern uint32_t g_engine_out[2][256 * 192];

static EMSCRIPTEN_WEBGL_CONTEXT_HANDLE g_ctx;
static int g_on;                   /* the GPU renderer draws the page */
static int g_wide = 1;             /* Dynamic Widescreen */
static int g_res_auto = 1;
static int g_small_blank;
static int g_hud_n, g_hud_band[8][2], g_hud_whole, g_hud_solo_h = 71, g_hud_win[4];
static int g_hud_right, g_hud_top;
static uint64_t g_last_battle;
static int g_ui_plain, g_scene_stack;
static int g_krak_pot;

int web_gl_on(void) { return g_on; }

/* 0: no WebGL2 (the software renderer stays) */
int web_gl_init(void) {
    const char* e = getenv("DQIX_GL");
    if (!e || !atoi(e)) return 0;
    const char* sel = getenv("DQIX_GL_CANVAS"); if (!sel) sel = "#dqix-gl";
    EmscriptenWebGLContextAttributes a;
    emscripten_webgl_init_context_attributes(&a);
    a.majorVersion = 2; a.minorVersion = 0;
    a.alpha = 0; a.depth = 0; a.stencil = 0; a.antialias = 0;
    a.premultipliedAlpha = 0; a.preserveDrawingBuffer = 0;
    a.powerPreference = EM_WEBGL_POWER_PREFERENCE_HIGH_PERFORMANCE;
    g_ctx = emscripten_webgl_create_context(sel, &a);
    if (g_ctx <= 0) { fprintf(stderr, "WebGL2: no context on %s (%d): software renderer\n", sel, (int)g_ctx); return 0; }
    emscripten_webgl_make_context_current(g_ctx);
    emscripten_webgl_enable_extension(g_ctx, "OES_draw_buffers_indexed");
    if ((e = getenv("DQIX_SCALE3D"))) g_res_auto = 0;
    if ((e = getenv("DQIX_WIDE"))) g_wide = atoi(e) != 0;
    if (!gl_render_init(g_res_auto ? 2 : atoi(getenv("DQIX_SCALE3D")))) { fprintf(stderr, "WebGL2: renderer failed: software renderer\n"); return 0; }
    g_renderer3d = gl_renderer3d(); g_comp_gl = 1;
    g_on = 1;
    return 1;
}

static void drawable(int* w, int* h) { emscripten_webgl_get_drawing_buffer_size(g_ctx, w, h); }

/* ---- from frontend_sdl.c, Dynamic Widescreen only ---- */
extern char g_scene_map[32], g_scene_movie[32];
extern uint64_t g_scene_movie_frame;
static int scene_rule(void) {                                     /* 0, 'b' or 's' (no widescreen.txt in the browser) */
    if (g_scene_movie[0] && g_frame - g_scene_movie_frame < 90) return 's';
    if (!strcmp(g_scene_map, "M01M12") || !strcmp(g_scene_map, "X01M01")) return 'b';
    return 0;
}
static int alchemimicon_open(void) {
    extern uint64_t overlays_loaded_mask(void); extern int gpu3d_poly_count(void);
    return ((overlays_loaded_mask() >> 6) & 1) && gpu3d_poly_count() == 0 && !g_krak_pot;
}
static void alchemy_track(void) {
    extern uint64_t overlays_loaded_mask(void); extern int gpu3d_poly_count(void);
    extern int g_ui_scene, g_ui_area3d;
    static uint64_t field_seen, loaded; static int was;
    int six = (overlays_loaded_mask() >> 6) & 1;
    if (!six && g_ui_scene >= 576 && g_ui_area3d < 1000) field_seen = g_frame;
    if (six && !was) { loaded = g_frame; g_krak_pot = g_frame - field_seen <= 30; }
    if (six && g_frame - loaded >= 10 && gpu3d_poly_count() > 0) g_krak_pot = 1;
    if (!six) g_krak_pot = 0;
    was = six;
}
/* DS pixels added left and right: the canvas's aspect, at least 16:9, at most 2:1 more */
static int wide_side_target(void) {
    if (!g_wide || g_scene_stack) return 0;
    const char* e = getenv("DQIX_WIDE_SIDE"); if (e) return atoi(e);
    int w, h; drawable(&w, &h);
    int side = h > 0 ? (int)lroundf(((float)w / (float)h * 192.0f - 256.0f) / 2.0f) : 43;
    if (side < 43) side = 43;
    return side > 128 ? 128 : side;
}
static void canvas_layout(GlPresent* v, int ww, int wh) {
    memset(v, 0, sizeof *v);
    int wide = g_wide && !g_scene_stack;
    int side = 0, which = gl_wide_shown(&side);
    int flip = alchemimicon_open();
    v->topx[0] = v->botx[0] = (float)side; v->topx[1] = v->botx[1] = 256;
    if (wide) {
        float S = (float)wide_side_target();
        v->cw = 256 + 2 * S; v->ch = 192;
        int topbig = (which == 0) != flip;
        float* big = topbig ? v->top : v->bot, *small = topbig ? v->bot : v->top;
        float* bigx = topbig ? v->topx : v->botx;
        float wx0 = 2 * S, wtx0 = (float)side, w0 = 256;
        if (which >= 0 && !flip && !g_ui_plain) { wx0 = S - (float)side; wtx0 = 0; w0 = 256 + 2 * (float)side; }
        big[0] = wx0; big[2] = w0; bigx[0] = wtx0; bigx[1] = big[2]; big[1] = 0; big[3] = 192;
        if (which == 0 && g_last_battle && g_frame - g_last_battle < 60 * 10) small[2] = small[3] = 0;
        else { small[0] = 0; small[1] = 2; small[2] = 256.0f / 3; small[3] = 64; }
        if (g_small_blank) small[2] = small[3] = 0;
        v->front = small == v->bot;
        v->alpha = 0.5f;                                          /* (frontend_sdl's default opacity, 50%) */
        if (which == 0 && (g_hud_n > 0 || g_hud_win[2])) {        /* battle HUD: see frontend_sdl.c */
            small[0] = small[1] = small[2] = small[3] = 0;
            if (g_hud_win[2]) {
                float* q = v->piece[v->npiece++], w = (float)g_hud_win[2], h = (float)g_hud_win[3], kw = fminf(1.0f, fminf(200.0f / w, 110.0f / h));
                q[4] = 1; q[5] = (float)g_hud_win[0]; q[6] = (float)g_hud_win[1]; q[7] = w; q[8] = h;
                q[2] = w * kw; q[3] = h * kw; q[0] = (v->cw - q[2]) / 2; q[1] = 6; q[9] = 0.7f;
            }
            const float k = 0.5f, gap = 2, see = 0.7f;
            float total = 0; int tall = 0;
            for (int i = 0; i < g_hud_n; i++) { total += (float)(g_hud_band[i][1] - g_hud_band[i][0]) * k + gap; if (g_hud_band[i][1] - g_hud_band[i][0] >= 50) tall = 1; }
            if (tall && g_hud_whole) {
                float h = (float)(g_hud_band[g_hud_n - 1][1] - g_hud_band[0][0]);
                float* q = v->piece[v->npiece++];
                q[4] = 1; q[5] = 4; q[6] = (float)g_hud_band[0][0]; q[7] = 250; q[8] = h;
                q[0] = 4; q[1] = 192 - h * k - gap; q[2] = 250 * k; q[3] = h * k; q[9] = see;
                total = h * k + gap;
                if (g_hud_n == 1) { float t = 192 - g_hud_solo_h * k - gap - (40 * k + gap); if (t < q[1]) q[1] = t; total = 192 - q[1]; }
            } else if (g_hud_n == 1) total += 40 * k + gap;
            float y = 192 - total;
            if (!(tall && g_hud_whole))
                for (int i = 0; i < g_hud_n && v->npiece + 2 <= GL_MAX_PIECES; i++) {
                    float h = (float)(g_hud_band[i][1] - g_hud_band[i][0]);
                    float* q = v->piece[v->npiece++];
                    if (tall) { q[4] = 1; q[5] = 6; q[6] = (float)g_hud_band[i][0]; q[7] = 244; q[8] = h; q[0] = 4; q[1] = y; q[2] = 244 * k; q[3] = h * k; q[9] = see; }
                    else {
                        q[4] = 1; q[5] = 6; q[6] = (float)g_hud_band[i][0]; q[7] = 113; q[8] = h; q[0] = 4; q[1] = y; q[2] = 113 * k; q[3] = h * k; q[9] = see;
                        float* e = v->piece[v->npiece++];
                        e[4] = 1; e[5] = 241; e[6] = q[6]; e[7] = 9; e[8] = h; e[0] = q[0] + q[2]; e[1] = y; e[2] = 9 * k; e[3] = q[3]; e[9] = see;
                    }
                    y += q[3] + gap;
                }
            g_hud_right = 0; g_hud_top = 0;
            for (int i = 0; i < v->npiece; i++) if (v->piece[i][1] > 80 && v->piece[i][0] + v->piece[i][2] > g_hud_right) g_hud_right = (int)(v->piece[i][0] + v->piece[i][2]);
            if (tall) g_hud_top = (int)(192 - total);
        }
    } else {                                                      /* stacked, as on the DS */
        v->cw = 256; v->ch = 384;
        v->top[1] = 0; v->bot[1] = 192;
        v->top[2] = v->bot[2] = 256; v->top[3] = v->bot[3] = 192;
        if (flip) for (int i = 0; i < 4; i++) { float t = v->top[i]; v->top[i] = v->bot[i]; v->bot[i] = t; }
    }
    v->win_w = ww; v->win_h = wh;
    v->sc = fminf((float)ww / v->cw, (float)wh / v->ch);
    v->ox = floorf(((float)ww - v->cw * v->sc) / 2); v->oy = floorf(((float)wh - v->ch * v->sc) / 2);
}
static void wide_update(int a_on_top) {
    int side = 0, which = gl_wide_shown(&side);
    int small_top = which != 0, eng = small_top == a_on_top ? 0 : 1;
    const uint32_t* px = g_engine_out[eng];
    int blank = 1;
    for (int i = 0; i < 256 * 192 && blank; i += 7) if (px[i] & 0xFFFFFF) blank = 0;
    g_small_blank = blank;
}
static void hud_update(int a_on_top) {
    g_hud_n = 0; g_hud_win[2] = 0;
    if (!g_wide) return;
    int side = 0, which = gl_wide_shown(&side);
    if (which != 0) return;
    const uint32_t* px = g_engine_out[a_on_top ? 1 : 0];
    uint32_t c_sep = 0x515151, c_frame = 0xFBFBFB;
    {   uint16_t mb; memcpy(&mb, &g_io[(a_on_top ? 0x1000 : 0) + 0x6C], 2);
        uint32_t f = mb & 31; if (f > 16) f = 16;
        if ((mb >> 14) == 2 && f) {
            uint32_t v6[2] = { 0x51 >> 2, 0xFB >> 2 }, out[2];
            for (int k = 0; k < 2; k++) { uint32_t c = v6[k] - ((v6[k] * f + 15) >> 4); c = c << 2 | c >> 4; out[k] = c * 0x010101u; }
            c_sep = out[0]; c_frame = out[1];
        }
    }
    int sep[192], nsep = 0, crossed = 0;
    for (int y = 0; y < 192; y++) {
        int n = 0, nl = 0;
        for (int x = 10; x < 246; x++) if ((px[y * 256 + x] & 0xFFFFFF) == c_sep) { n++; nl += x < 100; }
        sep[y] = nl > 80; nsep += sep[y];
        if (sep[y] && n <= 200) crossed = 1;
    }
    if (nsep < 1) {
        if (!g_last_battle || g_frame - g_last_battle > 60 * 30) return;
        int x0 = 256, y0 = 192, x1 = -1, y1 = -1, n = 0;
        for (int y = 0; y < 192; y++) for (int x = 0; x < 256; x++)
            if ((px[y * 256 + x] & 0xFFFFFF) == 0x303030) { n++; if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y; }
        if (x1 - x0 < 100 || y1 - y0 < 40 || n * 10 < (x1 - x0 + 1) * (y1 - y0 + 1) * 7) return;
        x0 = x0 < 3 ? 0 : x0 - 3; y0 = y0 < 3 ? 0 : y0 - 3; x1 = x1 > 252 ? 255 : x1 + 3; y1 = y1 > 188 ? 191 : y1 + 3;
        g_hud_win[0] = x0; g_hud_win[1] = y0; g_hud_win[2] = x1 - x0 + 1; g_hud_win[3] = y1 - y0 + 1;
        return;
    }
    int n = 0, tall = 0;
    for (int y = 0; y < 192;) {
        if (sep[y]) { y++; continue; }
        int y0 = y;
        while (y < 192 && !sep[y]) y++;
        if (y - y0 < 8) continue;
        int solo_whole = 0;
        if (y - y0 > 80 && n == 0) {
            int line = -1;
            for (int yy = y0 + 30; yy < y0 + 80 && line < 0; yy++) {
                int nw = 0; for (int x = 0; x < 100; x++) nw += (px[yy * 256 + x] & 0xFFFFFF) == c_frame;
                if (nw > 80) line = yy;
            }
            if (line >= 0) {
                int last = line;
                for (int yy = line + 1; yy < 192; yy++) {
                    int nc = 0; for (int x = 0; x < 256; x++) { uint32_t c = px[yy * 256 + x] & 0xFFFFFF; nc += c == c_frame || c == 0x303030 || c == 0x414141; }
                    if (nc > 20) last = yy;
                }
                g_hud_solo_h = line - y0 + 1;
                y = last + 1;
                solo_whole = last > line;
            }
        }
        int h = y - y0, mid = (y0 + (solo_whole ? y0 + g_hud_solo_h : y)) / 2, framed = 0;
        for (int x = 0; x < 16; x++) if ((px[mid * 256 + x] & 0xFFFFFF) == c_frame) framed = 1;
        if (!framed) continue;
        if (solo_whole) { crossed = 1; tall = 1; g_hud_band[n][0] = y0; g_hud_band[n][1] = y; n++; break; }
        if (n == 8 || h < 30 || h > 80 || (h >= 50 && tall++)) return;
        g_hud_band[n][0] = y0; g_hud_band[n][1] = y; n++;
    }
    if (n >= 1) { g_hud_n = n; g_last_battle = g_frame; g_hud_whole = crossed; }
}
static void auto_scale(void) {
    if (!g_res_auto) return;
    int w, h; drawable(&w, &h);
    GlPresent v; canvas_layout(&v, w, h);
    float need = 0;
    for (int i = 0; i < 2; i++) {
        const float* r = i ? v.bot : v.top, *x = i ? v.botx : v.topx;
        if (r[2] > 0 && x[1] > 0) { float p = v.sc * r[2] / x[1]; if (p > need) need = p; }
    }
    int want = (int)ceilf(need * 1.5f - 0.05f), top = gl_render_max_scale();
    if (want < 2) want = 2;
    if (want > top) want = top;
    static int pending, frames;
    if (want == gl_render_scale()) { pending = 0; frames = 0; return; }
    if (want != pending) { pending = want; frames = 0; return; }
    if (++frames >= 30) { gl_render_set_scale(want); pending = frames = 0; }
}
static void present_gl_state(void) {
    int r = g_wide ? scene_rule() : 0;
    g_gl_bars = r == 'b'; g_scene_stack = r == 's';
    g_wide_side = wide_side_target();
    g_wide_cull = session_requested() ? 0 : g_wide_side;          /* (a Visit: every console must decide alike) */
}

/* Once a frame at VBlank (frontend_none.c), before the page's turn: compose and draw. */
void web_gl_frame(void) {
    if (!g_on) return;
    auto_scale();
    present_gl_state();
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    {   int side = 0; gl_wide_shown(&side);
        int on = g_wide;
        extern int g_ui_shift3d, g_ui_battle3d, g_ui_hold, g_ui_area3d, g_ui_battle_left, g_ui_battle_top;
        extern int g_ui_scene, g_ui_bg2d;
        g_ui_shift3d = on ? side : 0; g_ui_battle3d = g_hud_n > 0;
        g_ui_battle_left = g_hud_right > 0 ? g_hud_right - side + 4 : 0;
        g_ui_battle_top = g_hud_n > 0 ? g_hud_top : 0;
        gl_set_ui_shift(on ? side : 0, g_hud_n > 0);
        static int over, under;
        int menu_screen = on && !g_ui_battle3d && (g_ui_area3d >= 1000 || (g_ui_scene < 24 * 32 * 4 / 10 && g_ui_bg2d >= 160));
        if (menu_screen) { over++; under = 0; } else { under++; over = 0; }
        if (!on) g_ui_plain = 0;
        else if (!g_ui_plain && over >= 2) g_ui_plain = 1;
        else if (g_ui_plain && (under >= 6 || (under >= 1 && g_ui_scene >= 24 * 32 * 3 / 4))) g_ui_plain = 0;
        g_ui_hold = g_ui_plain; gl_set_ui_hold(g_ui_plain);
    }
    alchemy_track();
    gl_compose((pow >> 15) & 1, pow & 1);
    wide_update((pow >> 15) & 1);
    hud_update((pow >> 15) & 1);
    int w, h; drawable(&w, &h);
    GlPresent v; canvas_layout(&v, w, h);
    gl_present(&v);
}

/* For the page: where each screen is on the canvas, so it can map the mouse
 * and place nameplates. 14 floats: the top screen's rect in canvas pixels
 * (x, y, w, h; w 0 = not shown) and which part of the composed picture it
 * shows (x offset, width, in DS pixels; the DS's x 0 is at `side` there),
 * then the same for the bottom screen, then the 3D scale and `side`.
 * A point at DS x on a screen r lands at r.x + (x + side - off) * r.w / width.
 * Valid until the next frame; 0 when the GPU renderer is off. */
EMSCRIPTEN_KEEPALIVE float* dqix_gl_layout(void) {
    static float out[14];
    if (!g_on) return 0;
    int w, h; drawable(&w, &h);
    GlPresent v; canvas_layout(&v, w, h);
    int side = 0; gl_wide_shown(&side);
    for (int s = 0; s < 2; s++) {
        const float* r = s ? v.bot : v.top, *x = s ? v.botx : v.topx;
        float* o = out + 6 * s;
        o[0] = v.ox + r[0] * v.sc; o[1] = v.oy + r[1] * v.sc; o[2] = r[2] * v.sc; o[3] = r[3] * v.sc; o[4] = x[0]; o[5] = x[1];
    }
    out[12] = (float)gl_render_scale(); out[13] = (float)side;
    return out;
}
#endif
