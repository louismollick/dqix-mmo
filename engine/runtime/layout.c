/* How the screens are shown with the GPU renderer (layout.h). Moved out of
 * frontend_sdl.c unchanged in what it does, so the browser's frontend
 * (web_gl.c) shows the game the same way: it only reads LayoutOpts, the
 * game's state and the composed picture. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "frontend.h"
#include "gl_render.h"
#include "gpu3d.h"
#include "session.h"
#include "layout.h"

static int g_scene_stack;                                         /* this frame: show stacked (both screens are one picture) */
static int g_ui_plain;                                            /* dynamic widescreen: a menu screen of its own: the DS's picture as it is, 4:3 at the right */
static int g_small_blank;                                         /* widescreen: the small screen shows nothing (all black): not drawn */
static int g_hud_n, g_hud_band[8][2];                             /* battle HUD: the panels found on the commands screen: first row, end row */
static int g_hud_whole, g_hud_solo_h = 71;                        /* ...a submenu's windows across them (spells, items): the panels in one piece */
static int g_hud_win[4];                                          /* ...or a window alone there (experience, level up): x, y, w, h (w 0: none) */
static int g_hud_right, g_hud_top;                                /* the battle panels' right edge on the canvas (0: none) */
static uint64_t g_last_battle;                                    /* the frame the battle panels were last seen */
static int g_hud_active = -1;                                     /* ...the one choosing commands (the tall panel), in the party's order */
static int g_hud_cmd[4];                                          /* ...its commands' windows: x0, x1, y0, y1 (own_hud) */
static int g_hud_sub[4];                                          /* ...a submenu's windows below it, across the others: x0, y0, x1, y1 (x1 0: none) */

/* ---------------------------------------------------------------- scenes with their own widescreen
 * Some scenes are built only for the DS's width (beyond it the set ends: the
 * new game's starry sky, the Observatory): widescreen shows them with black
 * sides. A few use both screens as one picture (the great tree's movie):
 * widescreen shows them stacked while they play. The scene is the map or the
 * movie the game is loading (card.c). Built-in list below; players add their
 * own in widescreen.txt next to the game ("bars map NAME", "stacked movie NAME"),
 * or with Modern > "Widescreen: this place with black sides". */
extern char g_scene_map[32], g_scene_movie[32];
extern uint64_t g_scene_movie_frame;
typedef struct { char what, kind; char name[30]; } SceneRule;   /* what: 'b' bars, 's' stacked; kind: 'm' map, 'v' movie */
static const SceneRule SCENE_RULES[] = {
    { 'b', 'm', "M01M12" },                                       /* the starry sky (a new game's start, the story's turns) */
    { 'b', 'm', "X01M01" },                                       /* the way up to the Observatory: a painted sky that ends */
    { 0, 0, "" }                                                  /* (end) */
};
static SceneRule g_user_rules[128]; static int g_n_user_rules = -1;
static void scene_rules_load(void) {
    g_n_user_rules = 0;
    FILE* f = fopen("widescreen.txt", "r"); if (!f) return;
    char line[200];
    while (fgets(line, sizeof line, f) && g_n_user_rules < 128) {
        char w[16], k[16], n[64];
        if (line[0] == '#' || sscanf(line, "%15s %15s %63s", w, k, n) != 3) continue;
        SceneRule r = { !strcmp(w, "stacked") ? 's' : !strcmp(w, "bars") ? 'b' : !strcmp(w, "wide") ? 'w' : 0, !strcmp(k, "movie") ? 'v' : !strcmp(k, "map") ? 'm' : 0, "" };
        if (!r.what || !r.kind) continue;
        snprintf(r.name, sizeof r.name, "%s", n);
        g_user_rules[g_n_user_rules++] = r;
    }
    fclose(f);
}
static int scene_movie_playing(void) { return g_scene_movie[0] && g_frame - g_scene_movie_frame < 90; }
int layout_scene_rule(void) {
    if (g_n_user_rules < 0) scene_rules_load();
    for (int pass = 0; pass < 2; pass++) {                        /* a playing movie first, then the map */
        const char* name = pass == 0 ? (scene_movie_playing() ? g_scene_movie : NULL) : g_scene_map;
        char kind = pass == 0 ? 'v' : 'm';
        if (!name || !name[0]) continue;
        for (int i = 0; i < g_n_user_rules; i++) if (g_user_rules[i].kind == kind && !strcmp(g_user_rules[i].name, name)) return g_user_rules[i].what == 'w' ? 0 : g_user_rules[i].what;
        for (int i = 0; SCENE_RULES[i].what; i++) if (SCENE_RULES[i].kind == kind && !strcmp(SCENE_RULES[i].name, name)) return SCENE_RULES[i].what;
        /* A movie (the game's animated cutscenes) is one picture over both screens:
         * shown stacked, as on the DS, unless widescreen.txt says "wide movie NAME" */
        if (pass == 0) return 's';
    }
    return 0;
}
/* Modern > "Widescreen: black sides in this place": add or remove this map in widescreen.txt */
int layout_scene_toggle_bars(void) {
    if (g_n_user_rules < 0) scene_rules_load();
    if (!g_scene_map[0]) return -1;
    int found = -1, added = 0;
    for (int i = 0; i < g_n_user_rules; i++) if (g_user_rules[i].kind == 'm' && !strcmp(g_user_rules[i].name, g_scene_map)) found = i;
    if (found >= 0) g_user_rules[found] = g_user_rules[--g_n_user_rules];
    else if (g_n_user_rules < 128) {
        SceneRule r = { 'b', 'm', "" }; snprintf(r.name, sizeof r.name, "%s", g_scene_map);
        g_user_rules[g_n_user_rules++] = r; added = 1;
    }
    FILE* f = fopen("widescreen.txt", "w"); if (!f) return added;
    fprintf(f, "# Scenes with their own widescreen (Modern > Widescreen: black sides in this place).\n");
    fprintf(f, "# bars map NAME: black sides in that place; stacked movie NAME: both screens stacked while it plays\n# (movies are stacked anyway); wide movie NAME: that movie widescreen instead.\n");
    for (int i = 0; i < g_n_user_rules; i++)
        fprintf(f, "%s %s %s\n", g_user_rules[i].what == 's' ? "stacked" : "bars", g_user_rules[i].kind == 'v' ? "movie" : "map", g_user_rules[i].name);
    fclose(f);
    return added;
}

/* Is the Alchemimicon (the recipe book, overlay 6) open? Its recipe list is on the
 * bottom screen: shown big instead (DQIX_NO_ALCHEMY_SWAP: tests, not). */
static int g_krak_pot;
static int alchemimicon_open(void) {
    static int off = -1; if (off < 0) off = getenv("DQIX_NO_ALCHEMY_SWAP") != NULL;
    if (off) return 0;
    extern uint64_t overlays_loaded_mask(void); extern int gpu3d_poly_count(void);
    return ((overlays_loaded_mask() >> 6) & 1) && gpu3d_poly_count() == 0 && !g_krak_pot;   /* (not the Krak Pot, which has it too) */
}
/* The Krak Pot loads the Alchemimicon too, but there the description (and the
 * pot) stay big and the list small: it opens straight from the field, Stella's
 * from her own screen. Once a frame (layout_ui). */
static void alchemy_track(void) {
    extern uint64_t overlays_loaded_mask(void); extern int gpu3d_poly_count(void);
    extern int g_ui_scene, g_ui_area3d;
    static uint64_t field_seen, loaded; static int was;
    int six = (overlays_loaded_mask() >> 6) & 1;
    if (!six && g_ui_scene >= 576 && g_ui_area3d < 1000) field_seen = g_frame;   /* the field (not a screen of its own) */
    if (six && !was) { loaded = g_frame; g_krak_pot = g_frame - field_seen <= 30; }
    if (six && g_frame - loaded >= 10 && gpu3d_poly_count() > 0) g_krak_pot = 1;   /* (and its pot is 3D) */
    if (!six) g_krak_pot = 0;
    was = six;
}

/* Widescreen: DS pixels to add left and right of the 3D picture. 16:9, or as
 * wide as fit_w x fit_h (fullscreen: the monitor, up to 2:1 more). Never more
 * than a fixed wide culling side (DQIX_WIDE_CULL, a session): past it the
 * game culls what a wider picture would show. */
static int wide_side_target(const LayoutOpts* o) {
    if (!(o->gl && o->wide && !o->side_by_side) || g_scene_stack) return 0;
    int side = 43;                                                /* (192 * 16 / 9 - 256) / 2 */
    if (o->fit_w > 0 && o->fit_h > 0) side = (int)lroundf(((float)o->fit_w / (float)o->fit_h * 192.0f - 256.0f) / 2.0f);
    if (side < o->side_min) side = o->side_min;
    int fixed = gpu3d_wide_cull_fixed();
    if (fixed >= 0 && side > fixed) side = fixed;
    return side < 0 ? 0 : side > 128 ? 128 : side;
}

/* The top screen shows the field's map: its BG0 (2D) at priority 1. An item's
 * card and the like draw their BG0 at priority 0 (Modern fork's mapmarks.c). */
int layout_top_map(void) {
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    uint32_t base = (pow & 0x8000) ? 0 : 0x1000, disp; uint16_t bg0;
    memcpy(&disp, &g_io[base], 4); memcpy(&bg0, &g_io[base + 8], 2);
    return (disp & 0x100) && !(disp & 8) && (bg0 & 3) == 1;
}
static int top_page(void) { return !layout_top_map() && !g_small_blank; }

/* Canvas (in DS pixels) for the current layout, and where the screens sit on it.
 * The DS Lite: 0.24 mm per pixel; the lid and base are 133 mm wide; the
 * screens are 90 pixels (21.5 mm) apart. */
void layout_canvas(const LayoutOpts* o, GlPresent* v, int ww, int wh, int second) {
    memset(v, 0, sizeof *v);
    int two = o->gl && o->two && !o->side_by_side && !o->single;
    int wide = o->gl && o->wide && !o->side_by_side && !two && !g_scene_stack;
    int single = o->single && !wide;                              /* one screen (in widescreen the left trigger hides the small one instead) */
    int corner = o->gl && o->corner && !o->side_by_side && !wide && !two && !single;
    int shell = o->gl && o->shell && !o->side_by_side && !corner && !wide && !two && !single && !(o->wide && g_scene_stack);   /* (a movie in widescreen: plain stacked, no console) */
    int side = 0, which = -1;
    if (o->gl) which = gl_wide_shown(&side);                      /* how the last picture was composed */
    int flip = alchemimicon_open();                               /* the Alchemimicon: its recipe list (the bottom screen) big */
    v->topx[0] = v->botx[0] = (float)side; v->topx[1] = v->botx[1] = 256;
    if (wide) {
        /* Modern: the screen with the 3D (the field, or the battle) fills the
         * window, wider than the DS's; the other screen sits small in a corner
         * over it, like a minimap (see-through: O).
         * Basic: in the corner the player picks (K) at the size they pick (I).
         * Dynamic (experimental): the map top left; the field never moves:
         * the game's windows move right instead (gpu3d.c, ui_shift_classify;
         * a screen without 3D sits at the right); in battles the party's
         * panels sit stacked in the bottom left (the battle HUD, always on),
         * cut to their names and HP/MP while the attacks play.
         * Left trigger / U hides the small screen; holding the swap button
         * shows it big in the middle (peek). */
        float S = (float)wide_side_target(o);
        int pop = o->wide_pop;                                    /* the small screen in the second window */
        int dyn = o->wide_dyn && !pop && !o->small_hide && !o->peek;
        float t = 1.0f;                                           /* (the field no longer slides: the game's windows move instead, gl_set_ui_shift) */
        v->cw = 256 + 2 * S; v->ch = 192;
        int topbig = (which == 0) != flip;
        float* big = topbig ? v->top : v->bot, *small = topbig ? v->bot : v->top;
        float* bigx = topbig ? v->topx : v->botx;
        float wx0 = dyn ? 2 * S : S, wtx0 = (float)side, ww0 = 256;   /* wide: the field (or, without 3D, the DS's picture: dynamic, at the right) */
        if (which >= 0 && !flip && !(dyn && g_ui_plain)) { wx0 = S - (float)side; wtx0 = 0; ww0 = 256 + 2 * (float)side; }   /* (a submenu: 4:3, at the right, black beside it) */
        float cx0 = v->cw - 256, ctx0 = (float)side, cww = 256;   /* corner: the DS's picture at the right */
        big[0] = cx0 + (wx0 - cx0) * t; big[2] = cww + (ww0 - cww) * t;
        bigx[0] = ctx0 + (wtx0 - ctx0) * t; bigx[1] = big[2];
        big[1] = 0; big[3] = 192;
        if (!o->wide_dyn) {
            static const float SW[3] = { 64, 256.0f / 3, 128 }, SH[3] = { 48, 64, 96 };
            int z = o->small_size < 0 || o->small_size > 2 ? 1 : o->small_size, c = o->small_corner & 3;
            small[2] = SW[z]; small[3] = SH[z];
            small[0] = c == 0 || c == 3 ? 2 : v->cw - small[2] - 2;
            small[1] = c < 2 ? 2 : 192 - small[3] - 2;
        } else if (which == 0 && !dyn) { small[2] = 128; small[3] = 96; small[0] = small[1] = 2; }   /* battles: top left, over the sky */
        else if (which == 0 && g_last_battle && g_frame - g_last_battle < 60 * 10) small[2] = small[3] = 0;   /* dynamic, battles: the panels only, no small screen */
        else { small[0] = 0; small[1] = 2; small[2] = 256.0f / 3; small[3] = 64; }   /* top left; the windows start right of it */
        if (g_small_blank && t > 0.99f) small[2] = small[3] = 0;   /* black (battle intros, fades): leave the field whole */
        if (o->own_hud && !(which == 1 && top_page())) small[2] = small[3] = 0;   /* the page's own map and party instead (a page still shows) */
        v->front = small == v->bot;                               /* the small one in front */
        v->alpha = 1.0f + (o->small_alpha - 1.0f) * t;            /* see-through (O) while it is over the field */
        if (o->small_hide && !pop) small[2] = small[3] = 0;
        if (o->peek && !pop) { small[0] = (v->cw - 256) / 2; small[1] = 0; small[2] = 256; small[3] = 192; v->alpha = 1.0f; }   /* the other screen, whole */
        if (pop) {                                                /* first window: the field alone; second: the small screen, whole */
            v->alpha = 1.0f;
            if (second) { v->cw = 256; v->ch = 192; big[0] = big[1] = big[2] = big[3] = 0; small[0] = small[1] = 0; small[2] = 256; small[3] = 192; }
            else small[0] = small[1] = small[2] = small[3] = 0;
        }
        if (which == 0 && (g_hud_n > 0 || g_hud_win[2]) && !o->peek && !(o->small_hide && !pop)) {
            /* Battle HUD: the commands screen cut into its panels, over the 3D,
             * stacked in the bottom left at half size: the one whose turn it
             * is (the tall panel, with the commands) on top, the others below
             * it in the party's order.
             * The map window keeps the last map (gl_hold() in layout_update). */
            if (second) {
                if (pop) { v->held = 1; v->bot[0] = v->bot[1] = v->bot[2] = v->bot[3] = 0; v->top[0] = v->top[1] = 0; v->top[2] = 256; v->top[3] = 192; v->topx[0] = (float)side; v->topx[1] = 256; v->front = 0; }
            } else {
                small[0] = small[1] = small[2] = small[3] = 0;
                if (g_hud_win[2]) {                                   /* a window alone: big, at the top in the middle */
                    float* q = v->piece[v->npiece++], w = (float)g_hud_win[2], h = (float)g_hud_win[3], kw = fminf(1.0f, fminf(200.0f / w, 110.0f / h));
                    q[4] = 1; q[5] = (float)g_hud_win[0]; q[6] = (float)g_hud_win[1]; q[7] = w; q[8] = h;
                    q[2] = w * kw; q[3] = h * kw; q[0] = (v->cw - q[2]) / 2; q[1] = 6; q[9] = 0.7f;   /* (see-through like the panels) */
                }
                if (o->own_hud) {                                     /* the page's own HUD has the party: only the commands' windows, */
                    g_hud_right = g_hud_top = 0;                      /* and a submenu's below them, at the bottom in the middle */
                    if (g_hud_active >= 0 && v->npiece + 2 <= GL_MAX_PIECES) {
                        float x0 = (float)g_hud_cmd[0], x1 = (float)g_hud_cmd[1], y0 = (float)g_hud_cmd[2], y1 = (float)g_hud_cmd[3];
                        float ux0 = x0, ux1 = x1, uy1 = y1;
                        if (g_hud_sub[2]) { ux0 = fminf(ux0, (float)g_hud_sub[0]); ux1 = fmaxf(ux1, (float)g_hud_sub[2]); uy1 = (float)g_hud_sub[3]; }
                        float k = fminf(0.75f, fminf(200.0f / (ux1 - ux0), 110.0f / (uy1 - y0)));
                        float ox = (v->cw - (ux1 - ux0) * k) / 2, oy = 192 - (uy1 - y0) * k - 2;
                        float* q = v->piece[v->npiece++];
                        q[4] = 1; q[5] = x0; q[6] = y0; q[7] = x1 - x0; q[8] = y1 - y0;
                        q[0] = ox + (x0 - ux0) * k; q[1] = oy; q[2] = q[7] * k; q[3] = q[8] * k; q[9] = 0.85f;
                        if (g_hud_sub[2]) {
                            q = v->piece[v->npiece++];
                            q[4] = 1; q[5] = (float)g_hud_sub[0]; q[6] = (float)g_hud_sub[1]; q[7] = (float)(g_hud_sub[2] - g_hud_sub[0]); q[8] = (float)(g_hud_sub[3] - g_hud_sub[1]);
                            q[0] = ox + (q[5] - ux0) * k; q[1] = oy + (q[6] - y0) * k; q[2] = q[7] * k; q[3] = q[8] * k; q[9] = 0.85f;
                        }
                    }
                } else {
                const float k = 0.5f, gap = 2, see = 0.7f;            /* half size; the fill 70% solid, white lines and letters solid */
                float total = 0;
                int tall = 0;
                for (int i = 0; i < g_hud_n; i++) { total += (float)(g_hud_band[i][1] - g_hud_band[i][0]) * k + gap; if (g_hud_band[i][1] - g_hud_band[i][0] >= 50) tall = 1; }
                if (tall && g_hud_whole) {                            /* a submenu over them (spells, items): all of it as on the DS, so its windows stay whole */
                    float h = (float)(g_hud_band[g_hud_n - 1][1] - g_hud_band[0][0]);
                    float* q = v->piece[v->npiece++];
                    q[4] = 1; q[5] = 4; q[6] = (float)g_hud_band[0][0]; q[7] = 250; q[8] = h;
                    q[0] = 4; q[1] = 192 - h * k - gap; q[2] = 250 * k; q[3] = h * k; q[9] = see;
                    total = h * k + gap;
                    if (g_hud_n == 1) { float tt = 192 - g_hud_solo_h * k - gap - (40 * k + gap); if (tt < q[1]) q[1] = tt; total = 192 - q[1]; }   /* alone: its top where the panel's is (higher only if the windows below need it) */
                }
                else if (g_hud_n == 1) total += 40 * k + gap;         /* alone in the party: a panel's height higher, easier to see */
                float y = 192 - total;
                if (!(tall && g_hud_whole))                           /* in the party's order, as on the DS (the one choosing stays in its place) */
                    for (int i = 0; i < g_hud_n && v->npiece + 2 <= GL_MAX_PIECES; i++) {
                        float h = (float)(g_hud_band[i][1] - g_hud_band[i][0]);
                        float* q = v->piece[v->npiece++];
                        if (tall) {                                   /* choosing commands: the whole panels */
                            q[4] = 1; q[5] = 6; q[6] = (float)g_hud_band[i][0]; q[7] = 244; q[8] = h;
                            q[0] = 4; q[1] = y; q[2] = 244 * k; q[3] = h * k; q[9] = see;
                        } else {                                      /* the attacks: each panel's name and HP/MP only (its third box left out), */
                            q[4] = 1; q[5] = 6; q[6] = (float)g_hud_band[i][0]; q[7] = 113; q[8] = h;   /* with the panel's own right edge after them */
                            q[0] = 4; q[1] = y; q[2] = 113 * k; q[3] = h * k; q[9] = see;
                            float* e = v->piece[v->npiece++];
                            e[4] = 1; e[5] = 241; e[6] = q[6]; e[7] = 9; e[8] = h;
                            e[0] = q[0] + q[2]; e[1] = y; e[2] = 9 * k; e[3] = q[3]; e[9] = see;
                        }
                        y += q[3] + gap;
                    }
                g_hud_right = 0; g_hud_top = 0;
                for (int i = 0; i < v->npiece; i++) if (v->piece[i][1] > 80 && v->piece[i][0] + v->piece[i][2] > g_hud_right) g_hud_right = (int)(v->piece[i][0] + v->piece[i][2]);
                if (tall) g_hud_top = (int)(192 - total);             /* (choosing commands: their top, for a message too wide to pass them) */
                }
            }
        }
    } else if (two || single) {
        v->cw = 256; v->ch = 192;                                /* one screen; the other is in the other window, or not shown */
    } else if (corner) {
        /* Modern: the bottom screen (the field) as big as the window allows, the
         * top screen (map, party) a third of its size in the top left corner:
         * the canvas is 16:9 */
        v->cw = 256 + 256.0f / 3; v->ch = 192;
        v->top[0] = 0; v->top[1] = 0; v->bot[0] = 256.0f / 3; v->bot[1] = 0;
    } else if (o->side_by_side && !single) {
        v->cw = 512; v->ch = 192;
        v->top[0] = 0; v->bot[0] = 256; v->top[1] = v->bot[1] = 0;
    } else if (shell && o->skin && o->skin()) {
        /* the photo: canvas units are DS pixels at the photo's top-screen scale */
        const LayoutSkin* k = o->skin();
        float kk = k->top[2] / 256.0f;
        v->cw = (float)k->w / kk; v->ch = (float)k->h / kk;
        v->top[0] = k->top[0] / kk; v->top[1] = k->top[1] / kk;
        v->bot[0] = k->bot[0] / kk; v->bot[1] = k->bot[1] / kk;
        v->skin = 1; v->skin_k = kk;
    } else if (shell) {
        v->cw = 560; v->ch = 630;
        v->top[0] = v->bot[0] = 152; v->top[1] = 78; v->bot[1] = 78 + 192 + 90;
    } else {
        int gap = o->gl && o->gap ? 90 : 0;
        v->cw = 256; v->ch = (float)(384 + gap);
        v->top[0] = v->bot[0] = 0; v->top[1] = 0; v->bot[1] = (float)(192 + gap);
    }
    if (!wide) { v->top[2] = v->bot[2] = 256; v->top[3] = v->bot[3] = 192; }
    if (corner) { v->top[2] = 256.0f / 3; v->top[3] = 64; }
    if (two || single) {                                         /* this window's screen: the bottom one in the first, unless swapped */
        int sw = o->swap != flip;
        float* off = (second ? !sw : sw) ? v->bot : v->top;
        off[0] = off[1] = off[2] = off[3] = 0;
    } else if ((o->swap != flip) && !wide) {                     /* F9: the screens trade places */
        for (int i = 0; i < 4; i++) { float tt = v->top[i]; v->top[i] = v->bot[i]; v->bot[i] = tt; }
        for (int i = 0; i < 2; i++) { float tt = v->topx[i]; v->topx[i] = v->botx[i]; v->botx[i] = tt; }
    }
    v->win_w = ww; v->win_h = wh;
    float sc = fminf((float)ww / v->cw, (float)wh / v->ch);
    if (o->actual_sc > 0) { if (o->actual_sc < sc) sc = o->actual_sc; }   /* real size (smaller if it doesn't fit) */
    else if (o->integer && sc >= 1.0f) sc = floorf(sc);
    v->sc = sc;
    v->ox = floorf(((float)ww - v->cw * sc) / 2); v->oy = floorf(((float)wh - v->ch * sc) / 2);
    v->shell = shell;
}

/* Widescreen: does the small screen show anything? From the engine that
 * draws it: all black (battle intros, fades) is left out. */
extern uint32_t g_engine_out[2][256 * 192];
static void small_update(const LayoutOpts* o, int a_on_top) {
    if (!o->wide) return;
    int side = 0, which = gl_wide_shown(&side);
    int small_top = which != 0;                                   /* the small screen: the one without the 3D (engine B), or the top one */
    int eng = small_top == a_on_top ? 0 : 1;
    const uint32_t* px = g_engine_out[eng];
    int blank = 1;
    for (int i = 0; i < 256 * 192 && blank; i += 7) if (px[i] & 0xFFFFFF) blank = 0;
    g_small_blank = blank;
}

/* Widescreen battles (3D on the top screen): find the party's panels on the
 * commands screen. They are stacked across it, each framed in white with a
 * grey line (0x515151) between them; the one whose turn it is is taller and
 * holds the commands. Anything else there (no such lines) keeps the usual
 * small screen. In the field, keep the map for the map window. */
static void hud_update(const LayoutOpts* o, int a_on_top) {
    g_hud_n = 0; g_hud_win[2] = 0;
    if (!o->gl || !(o->hud || o->wide_dyn) || !o->wide || o->side_by_side || (o->two && !o->single)) return;   /* (dynamic widescreen: always) */
    int side = 0, which = gl_wide_shown(&side);
    if (which == 1 && o->wide_pop) {                              /* the field: the map the window keeps during battles */
        uint16_t mb; memcpy(&mb, &g_io[(a_on_top ? 0 : 0x1000) + 0x6C], 2);   /* the top screen's engine (the map) */
        static unsigned n;                                        /* a copy of the whole picture: a few times a second is enough */
        if (n++ % 10 == 0 && !g_small_blank && (!(mb >> 14) || !(mb & 0x1F))) gl_hold();   /* not while it fades out (into a battle) */
        return;
    }
    if (which != 0) return;
    const uint32_t* px = g_engine_out[a_on_top ? 1 : 0];          /* the bottom screen's engine */
    uint32_t c_sep = 0x515151, c_frame = 0xFBFBFB;                /* dynamic widescreen: also while they fade in from black */
    if (o->wide_dyn) {                                            /* (master brightness: those colours dimmed the same way) */
        uint16_t mb; memcpy(&mb, &g_io[(a_on_top ? 0x1000 : 0) + 0x6C], 2);
        uint32_t f = mb & 31; if (f > 16) f = 16;
        if ((mb >> 14) == 2 && f) {
            uint32_t v6[2] = { 0x51 >> 2, 0xFB >> 2 }, out[2];
            for (int k = 0; k < 2; k++) { uint32_t c = v6[k] - ((v6[k] * f + 15) >> 4); c = c << 2 | c >> 4; out[k] = c * 0x010101u; }
            c_sep = out[0]; c_frame = out[1];
        }
    }
    int sep[192], nsep = 0, crossed = 0, cut[192];                /* (on the left: the names, never covered; a submenu's */
    for (int y = 0; y < 192; y++) {                               /* windows on the right may cross the lines) */
        int n = 0, nl = 0;
        for (int x = 10; x < 246; x++) if ((px[y * 256 + x] & 0xFFFFFF) == c_sep) { n++; nl += x < 100; }
        sep[y] = nl > 80; nsep += sep[y];
        cut[y] = sep[y] && n <= 200;
        if (cut[y]) crossed = 1;
    }
    g_hud_active = -1; g_hud_sub[2] = 0;
    if (nsep < 1) {                                               /* no panels: one window alone (experience, level up)? */
        if (!g_last_battle || g_frame - g_last_battle > 60 * 30) return;   /* only just after a battle (not the field's own windows) */
        int x0 = 256, y0 = 192, x1 = -1, y1 = -1, n = 0;              /* its inside: dark grey 0x303030, in both styles */
        for (int y = 0; y < 192; y++)
            for (int x = 0; x < 256; x++)
                if ((px[y * 256 + x] & 0xFFFFFF) == 0x303030) { n++; if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y; }
        if (x1 - x0 < 100 || y1 - y0 < 40 || n * 10 < (x1 - x0 + 1) * (y1 - y0 + 1) * 7) return;   /* (mostly that grey: one window) */
        x0 = x0 < 3 ? 0 : x0 - 3; y0 = y0 < 3 ? 0 : y0 - 3; x1 = x1 > 252 ? 255 : x1 + 3; y1 = y1 > 188 ? 191 : y1 + 3;   /* its frame */
        g_hud_win[0] = x0; g_hud_win[1] = y0; g_hud_win[2] = x1 - x0 + 1; g_hud_win[3] = y1 - y0 + 1;
        return;
    }
    int n = 0, tall = 0;
    for (int y = 0; y < 192;) {
        if (sep[y]) { y++; continue; }
        int y0 = y;
        while (y < 192 && !sep[y]) y++;
        if (y - y0 < 8) continue;                                 /* a border, not a panel */
        /* a member's panel: 30-45 rows (the one whose turn it is: up to 80), framed in white */
        int solo_whole = 0;
        if (y - y0 > 80 && n == 0) {                              /* alone in the party: one panel, then the wood (no line below it) */
            int line = -1;                                        /* it ends at its white bottom line (on the left: a submenu can cover the rest) */
            for (int yy = y0 + 30; yy < y0 + 80 && line < 0; yy++) {
                int nw = 0; for (int x = 0; x < 100; x++) nw += (px[yy * 256 + x] & 0xFFFFFF) == c_frame;
                if (nw > 80) line = yy;
            }
            if (line >= 0) {
                int last = line;                                  /* a submenu's windows below it (over the wood): down to the last of them */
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
        if (!framed) continue;                                    /* the wood around the panels (above them in the attacks, below a party of 3) */
        if (solo_whole) { crossed = 1; tall = 1; g_hud_band[n][0] = y0; g_hud_band[n][1] = y; n++; break; }   /* (one piece, as with a submenu) */
        if (n == 8 || h < 30 || h > 80 || (h >= 50 && tall++)) return;
        g_hud_band[n][0] = y0; g_hud_band[n][1] = y; n++;
    }
    if (n >= 1) { g_hud_n = n; g_last_battle = g_frame; g_hud_whole = crossed; }   /* (alone in the party: one) */
    /* The page's own HUD (own_hud): the one choosing commands (the tall panel); its commands'
     * windows, right of its name and HP/MP (x 70 on): the columns with their dark insides (the
     * panel's fill is light), and their frames; a submenu's windows across the panels below it:
     * from where they cut the grey lines down to their bottom frame line (or that panel's end) */
    for (int i = 0; i < n; i++) if (g_hud_band[i][1] - g_hud_band[i][0] >= 50) g_hud_active = i;
    if (g_hud_active < 0) return;
    const int* b = g_hud_band[g_hud_active];
    #define DARK(c) ((((c) >> 16) & 0xFF) < 0x50 && (((c) >> 8) & 0xFF) < 0x50 && ((c) & 0xFF) < 0x50)
    int x0 = 256, x1 = -1;
    for (int x = 70; x < 256; x++) {
        int d = 0; for (int y = b[0]; y < b[1]; y++) d += DARK(px[y * 256 + x]);
        if (d >= 8) { if (x < x0) x0 = x; x1 = x; }
    }
    g_hud_cmd[0] = x1 >= x0 ? x0 - 3 : 70; g_hud_cmd[1] = x1 >= x0 ? (x1 + 4 > 256 ? 256 : x1 + 4) : 256;
    int y0 = 192, y1 = -1;
    for (int y = b[0]; y < b[1]; y++) {
        int d = 0; for (int x = g_hud_cmd[0]; x < g_hud_cmd[1]; x++) d += DARK(px[y * 256 + x]);
        if (d >= 4) { if (y < y0) y0 = y; y1 = y; }
    }
    g_hud_cmd[2] = y1 >= y0 ? (y0 - 3 < b[0] ? b[0] : y0 - 3) : b[0]; g_hud_cmd[3] = y1 >= y0 ? (y1 + 4 > b[1] ? b[1] : y1 + 4) : b[1];
    int sx0 = 256, last = -1;
    for (int y = b[1]; y < 192; y++) {
        if (!cut[y]) continue;
        last = y;
        for (int x = 100; x < 246; x++) if ((px[y * 256 + x] & 0xFFFFFF) != c_sep) { if (x < sx0) sx0 = x; break; }
    }
    if (last < 0 || sx0 > 240) return;
    int y = last + 1, end = -1;
    for (; y < 192 && end < 0; y++) {
        int w = 0; for (int x = sx0 + 4; x < 250; x++) w += (px[y * 256 + x] & 0xFFFFFF) == c_frame;
        if (w * 10 >= (250 - sx0 - 4) * 8) end = y + 2;
        else if (sep[y] && !cut[y]) end = y;                       /* (no frame line: down to the panel's end) */
    }
    g_hud_sub[1] = g_hud_cmd[3]; g_hud_sub[2] = 256; g_hud_sub[3] = end < 0 ? 192 : end > 192 ? 192 : end;
    g_hud_sub[0] = sx0 - 2;                                        /* (from its white left frame line: not the panel beside it) */
    for (int x = sx0 - 4 < 0 ? 0 : sx0 - 4, found = 0, rows = g_hud_sub[3] - g_hud_sub[1]; x < 250 && !found; x++) {
        int w = 0; for (int yy = g_hud_sub[1]; yy < g_hud_sub[3]; yy++) w += (px[yy * 256 + x] & 0xFFFFFF) == c_frame;
        if (w * 10 >= rows * 7) { g_hud_sub[0] = x - 1; found = 1; }
    }
    #undef DARK
}
int layout_battle_active(void) { return g_hud_n > 0 ? g_hud_active : -1; }
int layout_menu_page(void) { return g_ui_plain; }

void layout_update(const LayoutOpts* o, int a_on_top) {
    small_update(o, a_on_top);
    hud_update(o, a_on_top);
}

float layout_scale_need(const GlPresent* v) {
    float need = 0;
    for (int i = 0; i < 2; i++) {
        const float* r = i ? v->bot : v->top, *x = i ? v->botx : v->topx;
        if (r[2] > 0 && x[1] > 0) { float p = v->sc * r[2] / x[1]; if (p > need) need = p; }
    }
    return need;
}

/* 3D resolution Auto: render at 1.5 times the size the 3D is shown at (at
 * least 2x, at most what the GPU holds), so it is never stretched and the
 * extra detail smooths the edges. Changes after the size has stayed the same
 * for half a second (resizing a window doesn't rebuild it every frame). */
void layout_auto_scale(float need, int top) {
    int want = (int)ceilf(need * 1.5f - 0.05f), most = gl_render_max_scale();
    if (top > 0 && top < most) most = top;
    if (want < 2) want = 2;
    if (want > most) want = most;
    static int pending, frames;
    if (want == gl_render_scale()) { pending = 0; frames = 0; return; }
    if (want != pending) { pending = want; frames = 0; return; }
    if (++frames >= 30) { gl_render_set_scale(want); pending = frames = 0; }
}

/* What the game itself depends on, worked out each frame even when nothing is
 * shown (DQIX_PRESENT_FROM): the widescreen width, and so what counts as in view. */
void layout_state(const LayoutOpts* o) {
    {   int r = o->wide && !o->classic ? layout_scene_rule() : 0;
        g_gl_bars = r == 'b';
        g_scene_stack = r == 's';
    }
    g_wide_side = o->classic ? 0 : wide_side_target(o);          /* the next 3D frames (only the picture changes) */
    {   static long long off_from = -2;                           /* DQIX_WIDE_OFF_FROM=frame: the DS's width from then (tests) */
        if (off_from == -2) { const char* e = getenv("DQIX_WIDE_OFF_FROM"); off_from = e ? atoll(e) : -1; }
        if (off_from >= 0 && g_frame >= (uint64_t)off_from) g_wide_side = 0;
    }
    {   /* ...and what the game counts as in view (in a session every PC must decide alike:
         * a side fixed for all of them, DQIX_WIDE_CULL, or none) */
        static int off = -1; if (off < 0) off = getenv("DQIX_NO_WIDE_CULL") != NULL;
        g_wide_cull = gpu3d_wide_cull_fixed() >= 0 ? gpu3d_wide_cull_fixed() : off || session_requested() ? 0 : g_wide_side;
        extern unsigned g_box_tests, g_box_in, g_box_widened;
        static int lg = -1; if (lg < 0) lg = getenv("DQIX_BOXLOG") != NULL;
        if (lg && g_frame % 60 == 0) fprintf(stderr, "box: frame %llu tests %u in %u widened %u\n", (unsigned long long)g_frame, g_box_tests, g_box_in, g_box_widened);
        if (lg && g_frame % 60 == 0) g_box_tests = g_box_in = g_box_widened = 0;
    }
}

/* Dynamic widescreen: the game's windows move right (the field doesn't); in
 * battles only the messages (gpu3d.c). Before gl_compose. */
void layout_ui(const LayoutOpts* o) {
    int side = 0; gl_wide_shown(&side);
    int on = o->gl && o->wide && o->wide_dyn && !o->wide_pop && !o->side_by_side && !(o->two && !o->single);
    extern int g_ui_shift3d, g_ui_battle3d, g_ui_hold, g_ui_area3d, g_ui_battle_left, g_ui_battle_top;
    int battle = g_hud_n > 0 ? (o->own_hud ? 2 : 1) : 0;                                                 /* (2: the messages stay, own_hud) */
    g_ui_shift3d = on ? side : 0; g_ui_battle3d = battle;                                                  /* (gpu3d.c) */
    g_ui_battle_left = g_hud_right > 0 ? g_hud_right - side + 4 : 0;   /* the battle messages start right of the panels */
    g_ui_battle_top = g_hud_n > 0 ? g_hud_top : 0;
    gl_set_ui_shift(on ? side : 0, battle);                                                               /* (2D ones) */
    /* a menu screen of its own (Stella's, Equipment: its own background over the whole picture):
     * the DS's picture as it is, 4:3 at the right, nothing moved; back once it's the field again.
     * Windows over the field (the menu, its lists) keep moving right instead. */
    static int over, under;
    extern int g_ui_scene, g_ui_windows3d;
    extern int g_ui_bg2d;
    int menu_screen = on && !g_ui_battle3d && (g_ui_area3d >= 1000 ||                     /* a 3D picture over the whole screen (Stella's) */
                      (g_ui_scene < 24 * 32 * 4 / 10 && g_ui_bg2d >= 160));             /* hardly any scene, and a 2D picture of its own
                                                                                           * around it (the quest list), not black */
    if (menu_screen) { over++; under = 0; } else { under++; over = 0; }
    if (!on) g_ui_plain = 0;
    else if (!g_ui_plain && over >= 2) g_ui_plain = 1;
    else if (g_ui_plain && (under >= 6 || (under >= 1 && g_ui_scene >= 24 * 32 * 3 / 4))) g_ui_plain = 0;   /* (the field back: at once) */
    g_ui_hold = g_ui_plain; gl_set_ui_hold(g_ui_plain);
    {   static int lg = -1; if (lg < 0) lg = getenv("DQIX_UILOG") != NULL;     /* tests: what the menu-screen test sees */
        extern int g_ui_npoly;
        if (lg && on) fprintf(stderr, "ui f%llu scene %d win3d %d area3d %d area2d %d battle %d plain %d n %d bg2d %d\n", (unsigned long long)g_frame,
                              g_ui_scene, g_ui_windows3d, g_ui_area3d, gl_ui_area(), g_ui_battle3d, g_ui_plain, g_ui_npoly, g_ui_bg2d); }
    alchemy_track();
}

int layout_touch(const LayoutOpts* o, const GlPresent* v, float lx, float ly, int* tx, int* ty, int clamp) {
    if (v->npiece) {                                              /* the battle HUD's panels: back to where they are on the touch screen */
        static int last;                                          /* the panel last touched: a drag off it stays on its edge */
        int hit = -1;
        for (int i = v->npiece - 1; i >= 0 && hit < 0; i--) {
            const float* q = v->piece[i];
            if (lx >= q[0] && lx < q[0] + q[2] && ly >= q[1] && ly < q[1] + q[3]) hit = i;
        }
        if (hit < 0 && !(clamp && last < v->npiece)) return 0;   /* the rest of the commands screen isn't shown */
        if (hit >= 0) last = hit;
        const float* q = v->piece[last];
        float px = fminf(fmaxf(lx, q[0]), q[0] + q[2] - 0.01f), py = fminf(fmaxf(ly, q[1]), q[1] + q[3] - 0.01f);
        int x = (int)floorf(q[5] + (px - q[0]) * q[7] / q[2]), y = (int)floorf(q[6] + (py - q[1]) * q[8] / q[3]);
        if (x < 0 || x > 255 || y < 0 || y > 191) return 0;
        *tx = x; *ty = y;
        return 1;
    }
    if (v->front == 0 && v->top[2] < 256 && lx >= v->top[0] && lx < v->top[0] + v->top[2] && ly >= v->top[1] && ly < v->top[1] + v->top[3])
        return 0;                                                 /* on the small top screen in front of it */
    int side = 0; if (o->gl) gl_wide_shown(&side);
    if (o->gl && v->bot[2] <= 0) return 0;                       /* not shown */
    float bw = v->bot[2] > 0 ? v->bot[2] : 256, bh = v->bot[3] > 0 ? v->bot[3] : 192, bx = v->botx[1] > 0 ? v->botx[1] : 256;
    int x = (int)floorf((lx - v->bot[0]) * bx / bw + (o->gl ? v->botx[0] - (float)side : 0)), y = (int)floorf((ly - v->bot[1]) * 192.0f / bh);
    if (o->gl && gl_wide_shown(&side) == 1 && y >= 0 && y < 192) {   /* dynamic widescreen: a window moved right is touched where it really is */
        extern int gpu3d_ui_unshift(int*, int);
        if (!gpu3d_ui_unshift(&x, y)) gl_ui_unshift(&x, y);
    }
    if (clamp) { x = x < 0 ? 0 : x > 255 ? 255 : x; y = y < 0 ? 0 : y > 191 ? 191 : y; }
    if (x < 0 || x > 255 || y < 0 || y > 191) return 0;
    *tx = x; *ty = y;
    return 1;
}
