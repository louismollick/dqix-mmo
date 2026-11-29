/* The browser's front end for the GPU renderer: upstream's gl_render.c on
 * WebGL2, laid out by layout.c with Dynamic Widescreen (as frontend_sdl.c's
 * "widescreen dynamic" layout), drawn into a canvas the page owns. The page
 * still draws g_screen itself whenever this is off (Classic; or software after
 * a failure: no WebGL2, no GPU memory, the context lost): dqix_gl_enhanced()
 * and dqix_gl_layout() then return 0. Classic makes no WebGL context: the
 * first switch to Enhanced does.
 *
 * Environment (the page sets it; engine/docs/TECHNICAL.md):
 *   DQIX_GL=0            Classic: the software renderer, the DS's own picture (default: Enhanced)
 *   DQIX_GL_CANVAS=sel   the canvas (default "#dqix-gl"; in a Worker, Module.specialHTMLTargets)
 *   DQIX_SCALE3D=n       3D at n times the DS's resolution (default: Auto, from the canvas)
 *   DQIX_SCALE_MAX=n     ...Auto at most n (the page: 4 on phones and tablets, for GPU memory)
 *   DQIX_HDTEXT=0        the game's own letters instead of HD text (fonts from /fonts)
 * The page sizes the canvas (window size times devicePixelRatio); the wide
 * side follows its aspect, 16:9 and wider. */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "frontend.h"
#include "gl_render.h"
#include "gpu3d.h"
#include "layout.h"
/* gl_render.c's texture packs and dumps need stb (frontend_sdl.c has them on the desktop) */
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

extern int g_comp_gl;
static EMSCRIPTEN_WEBGL_CONTEXT_HANDLE g_ctx;   /* made the first time Enhanced is asked for (Classic makes none) */
static int g_failed;                             /* no WebGL2 or its extension, the context lost, or no GPU memory: software from now on */
static int g_enhanced;                           /* the GPU renderer draws the canvas */
static int g_scale_max;                          /* Auto at most (0: what the GPU holds) */
static int g_res_auto = 1;
static int g_hd_text = 1;                        /* HD text (Enhanced only) */

static void drawable(int* w, int* h) { emscripten_webgl_get_drawing_buffer_size(g_ctx, w, h); }

/* The player's choices, as layout.c takes them: Dynamic Widescreen, as wide as the canvas. */
static const LayoutOpts* lopts(void) {
    static LayoutOpts o;
    int w = 0, h = 0;
    if (g_enhanced) drawable(&w, &h);
    o = (LayoutOpts){ .gl = g_enhanced, .classic = !g_enhanced, .wide = 1, .wide_dyn = 1, .small_alpha = 0.5f,
                      .fit_w = w, .fit_h = h, .side_min = 43 };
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
    return 1;
}

/* Classic, or Enhanced if it can be (the page's switch): 1 if Enhanced is on after it. */
static int set_enhanced(int on) {
    on = on && !g_failed && gl_start();
    g_enhanced = on;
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

/* Once a frame at VBlank (frontend_none.c), before the page's turn: compose and draw. */
void web_gl_frame(void) {
    if (!g_enhanced) return;
    const LayoutOpts* o = lopts();
    int w = o->fit_w, h = o->fit_h;
    GlPresent v;
    if (g_res_auto) { layout_canvas(o, &v, w, h, 0); layout_auto_scale(layout_scale_need(&v), g_scale_max); }
    if (!gl_render_ok()) {                       /* not even 1x fits in the GPU's memory */
        fprintf(stderr, "WebGL2: no GPU memory for the 3D: software renderer\n");
        g_failed = 1; set_enhanced(0);
        return;
    }
    layout_state(o);
    layout_ui(o);
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    gl_compose((pow >> 15) & 1, pow & 1);
    layout_update(o, (pow >> 15) & 1);
    layout_canvas(o, &v, w, h, 0);
    gl_present(&v);
}

/* For the page: where each screen is on the canvas, so it can place Ghosts'
 * nameplates. 14 floats: the top screen's rect in canvas pixels (x, y, w, h;
 * w 0 = not shown) and which part of the composed picture it shows (x offset,
 * width, in DS pixels; the DS's x 0 is at `side` there), then the same for
 * the bottom screen, then the 3D scale and `side`. A point at DS x on a
 * screen r lands at r.x + (x + side - off) * r.w / width. Valid until the
 * next frame; 0 when the page draws the screens itself. */
EMSCRIPTEN_KEEPALIVE float* dqix_gl_layout(void) {
    static float out[14];
    if (!g_enhanced) return 0;
    int w, h; drawable(&w, &h);
    GlPresent v; layout_canvas(lopts(), &v, w, h, 0);
    int side = 0; gl_wide_shown(&side);
    for (int s = 0; s < 2; s++) {
        const float* r = s ? v.bot : v.top, *x = s ? v.botx : v.topx;
        float* q = out + 6 * s;
        q[0] = v.ox + r[0] * v.sc; q[1] = v.oy + r[1] * v.sc; q[2] = r[2] * v.sc; q[3] = r[3] * v.sc; q[4] = x[0]; q[5] = x[1];
    }
    out[12] = (float)gl_render_scale(); out[13] = (float)side;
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
    GlPresent v; layout_canvas(lopts(), &v, w, h, 0);
    int tx = 0, ty = 0;
    int on = down && layout_touch(lopts(), &v, (x + 0.5f - v.ox) / v.sc, (y + 0.5f - v.oy) / v.sc, &tx, &ty, dragging);
    dragging = on;
    g_fe_touch = on; g_fe_tx = tx; g_fe_ty = ty;
    return 1;
}

/* The page's Classic / Enhanced switch: 1 if Enhanced is on after it. */
EMSCRIPTEN_KEEPALIVE int dqix_set_enhanced(int on) { return set_enhanced(on); }
/* 1 while Enhanced draws the canvas (0: Classic, or software after a failure: the page draws g_screen). */
EMSCRIPTEN_KEEPALIVE int dqix_gl_enhanced(void) { return g_enhanced; }
#endif
