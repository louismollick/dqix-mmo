/* How the two DS screens are shown with the GPU renderer (gl_render.c):
 * widescreen (dynamic), the battle HUD, the scene rules, the stacked
 * screens' geometry, and the way back from a point on the canvas to the
 * touch screen. No windowing code: web_gl.c calls it with its
 * LayoutOpts (lopts).
 *
 * Each frame, with the GPU renderer:
 *   layout_state(o)                  what the game depends on: the wide side, wide culling
 *   layout_ui(o)                     the game's windows moved (dynamic widescreen)
 *   gl_compose(...)
 *   layout_update(o, a_on_top)       what the composed picture shows (battle panels, a blank small screen)
 *   layout_canvas(o, &v, w, h)       where everything goes; then gl_present(&v)
 * and for the mouse, layout_touch() with the same GlPresent. */
#pragma once
#include "gl_render.h"

/* The player's choices, as web_gl.c's lopts() sets them. */
typedef struct {
    int gl;                     /* the GPU renderer composes the picture (else the software one, stacked) */
    int classic;                /* Classic: the DS's own 3D, at the DS's width */
    int wide;                   /* widescreen: the 3D screen wider than the DS's, the other small over it; the game's
                                 * windows move right, the map top left, the battle HUD */
    float small_alpha;          /* widescreen: how solid the small screen over the field is (0..1) */
    int fit_w, fit_h;           /* widescreen as wide as this (fullscreen, a browser canvas); 0: 16:9 */
    int side_min;               /* ...but at least this many DS pixels each side */
    int own_hud;                /* dynamic widescreen, the browser: the page draws its own map and party cards, so no small
                                 * screen (unless it shows a page: an item's card), and in battles only the command window
                                 * and its submenus, at the bottom in the middle (the battle messages stay where they are) */
} LayoutOpts;

int  layout_scene_rule(void);                       /* this scene: 0, 'b' black sides, 's' stacked */
void layout_state(const LayoutOpts* o);
void layout_ui(const LayoutOpts* o);
void layout_update(const LayoutOpts* o, int a_on_top);
void layout_canvas(const LayoutOpts* o, GlPresent* v, int ww, int wh);
/* 3D resolution Auto: the scale v needs (window pixels per 3D pixel shown);
 * layout_auto_scale(need, top) then sets 1.5 times that (at least 2x, at most
 * top or what the GPU holds) once it has stayed the same for half a second. */
float layout_scale_need(const GlPresent* v);
void layout_auto_scale(float need, int top);
/* For the browser's HUD: the party member choosing commands in a battle (0-3 in the party's order,
 * -1 none); the top screen shows the field's map (BG0 at priority 1: not a page such as an item's
 * card, not the battle). */
int  layout_battle_active(void);
int  layout_top_map(void);
/* The browser (own_hud): what the window shows, decided from what the game shows each frame
 * (layout.c, "one screen"). The second DS screen is never shown whole, except as one of
 * LAYOUT_PAGES' two pages or in LAYOUT_STACKED. */
enum {
    LAYOUT_WORLD,               /* the 3D screen fills the window (the other: hidden; in battles the commands' pieces) */
    LAYOUT_PAGES,               /* both screens side by side in one panel over the last world picture, dimmed */
    LAYOUT_SINGLE,              /* one screen alone, 4:3 (a movie, a 2D story screen: the other is black) */
    LAYOUT_STACKED              /* both screens as one picture (a movie over both) */
};
/* this frame's; *screen: LAYOUT_SINGLE's (0 top, 1 bottom); pages: LAYOUT_PAGES' two pages on the
 * canvas (DS pixels: x, y, w, h) */
int  layout_mode(int* screen, float pages[4]);
/* A point on the canvas of v (lx, ly in canvas units: DS pixels) -> the touch
 * screen's pixel; 0 when it isn't on it, unless clamp (a drag that started
 * on it stays on its edge, as a stylus would at the rim). */
int  layout_touch(const LayoutOpts* o, const GlPresent* v, float lx, float ly, int* tx, int* ty, int clamp);
