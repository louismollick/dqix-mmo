/* A frame whose picture is the last one's draws nothing (gl_same.c), for
 * the GPU renderer (gl_render.c). DQIX draws its 3D every other frame, and
 * the 2D around it rarely changes: about half the frames show exactly the
 * picture before them. Those skip the 2D's uploads, the composition and the
 * present; the canvas keeps showing the last picture (a WebGL canvas that
 * isn't drawn to in a frame isn't presented again). */
#ifndef GL_SAME_H
#define GL_SAME_H
#include "gl_render.h"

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
/* 3D frames drawn so far. */
unsigned gl_same_3d_frames(void);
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
