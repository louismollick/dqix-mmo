/* A frame whose picture is the last one's draws nothing (gl_same.c), for
 * the GPU renderer (gl_render.c). DQIX draws its 3D every other frame, and
 * the 2D around it rarely changes: about half the frames show exactly the
 * picture before them. Those skip the 2D's uploads, the composition and the
 * present; the canvas keeps showing the last picture (a WebGL canvas that
 * isn't drawn to in a frame isn't presented again). */
#ifndef GL_SAME_H
#define GL_SAME_H
#include "gl_render.h"

enum {
    GL_SAME_COL0 = 1 << 0,
    GL_SAME_COL1 = 1 << 1,
    GL_SAME_C2 = 1 << 2,
    GL_SAME_INFO = 1 << 3,
    GL_SAME_HD0 = 1 << 4,
    GL_SAME_HD1 = 1 << 5,
    GL_SAME_ENG1_FINAL = 1 << 6,
};

/* Which engines (bit 0 = engine A, bit 1 = engine B) gl_compose needs to watch
 * and draw on this frame (default 3 = both). */
void gl_same_set_want(int mask);
int gl_same_want(void);
/* Per-texture unchanged check after gl_same_compose (always 0 in check mode). */
int gl_same_tex(int bit);
/* Tell gl_same that engine `eng`'s 2D textures / Engine 1's final_tex half are now synced on the GPU. */
void gl_same_mark_uploaded(int eng);
void gl_same_forget_uploads(int mask);
void gl_same_mark_eng1_final(int a_on_top, int lcd_on, int fb3_w, int fb_h, int wside, int hd_text);
int gl_same_eng1_ready(void);
int gl_same_is_on(void);
/* Late materialization on a mode transition: do not skip gl_present on this frame. */
void gl_same_need_present(void);
/* 1 when DQIX_GLSAME_CHECK=1 is active. */
int gl_same_checking(void);

/* gl_compose's first line: 1 when final_tex holds this frame's picture
 * already (the same 2D, the same 3D frame, the same composition state in
 * `state`, n ints: gl_render.c's own statics, [0] the 3D framebuffer shown,
 * [1] whether it is valid, [2] HD text on), and gl_compose can return. */
int gl_same_compose(const int* state, int n);
/* After gl_same_compose, for the 2D uploads: 1 when what they would send is
 * what the textures got last time (only the 3D changed): they can be left out. */
int gl_same_2d(void);
/* gl_present's first line: 1 when the canvas shows this frame's picture already. */
int gl_same_present(const GlPresent* v);
/* A 3D frame drawn into framebuffer `fb` (gl_render.c's g_fb index). */
void gl_same_drawn(int fb);
/* The renderer's framebuffers were made again: nothing they hold is known. */
void gl_same_forget(void);
/* On (the browser: web_gl.c, unless DQIX_GLSAME=0) or off (default: a desktop window swaps its buffers every frame). */
void gl_same_on(int on);
/* 1 if this frame's picture was drawn on the canvas (0: it shows the last one,
 * and the drawing buffer is empty for readPixels). */
int gl_same_presented(void);
/* DQIX_GLSAME_CHECK=1 (every frame drawn): 1 if this frame would have been left undrawn. */
int gl_same_would(void);

#endif
