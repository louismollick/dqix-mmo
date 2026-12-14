/* Upstream's globals and functions that our files use and that no upstream
 * header declares (upstream declares them with `extern` where it uses them).
 * Declared once here, so our files don't each repeat them. Each is defined
 * where noted; frontend_none.c's are our additions to that upstream file. */
#pragma once
#include <stdint.h>

extern uint32_t g_mem_rwatch, g_mem_watch;    /* (mem.c) */
extern uint8_t g_comp_layers[2][256 * 192];   /* each engine's layers with a pixel drawn, per pixel (gpu2d.c) */
extern uint32_t g_engine_out[2][256 * 192];   /* each 2D engine's picture (gpu2d.c) */
extern int g_comp_gl;                         /* (gpu2d.c) */
extern uint32_t g_comp_c2[256 * 192];         /* Enhanced, the 3D screen: per pixel, the 2D under the 3D and the master brightness (0xMMRRGGBB, gpu2d.c) */
extern uint8_t g_comp_info[256 * 192 * 4];    /* Enhanced, engine A: per pixel, what the GPU renderer blends (gpu2d.c) */
extern int g_comp_has3d;                      /* (gpu2d.c) */
extern uint8_t g_comp_layer[256 * 192];       /* Enhanced, engine A: the layer on top, per pixel (gpu2d.c) */
extern uint8_t g_eng_layer[2][256 * 192];     /* each engine: the layer on top, per pixel (gpu2d.c) */
extern char g_scene_map[32], g_scene_movie[32];   /* the map and movie the game is loading (card.c) */
extern uint64_t g_scene_movie_frame;
uint64_t overlays_loaded_mask(void);          /* (dispatch.c) */
/* The 3D screen's 2D windows, as gpu3d.c classifies them */
int gpu3d_poly_count(void);
int gpu3d_ui_unshift(int*, int);
extern int g_ui_scene, g_ui_area3d, g_ui_windows3d, g_ui_bg2d, g_ui_npoly;
extern int g_ui_shift3d, g_ui_battle3d, g_ui_hold, g_ui_battle_left, g_ui_battle_top;
extern int g_ui_nwin, g_ui_win[32][4], g_ui_dialogue3d;
extern uint8_t g_ui_field[24][32];            /* 8x8 cells the 3D scene (not its windows) is drawn in (gpu3d.c) */
int gpu3d_new_3d(void);                       /* 1 when a new 3D frame is drawn at this frame's scanline 215, shown the next frame (gpu3d.c) */
const int* gpu3d_ui_rects(int* n);           /* the moved 3D windows (n of them, 5 ints each) the 2D's windows follow (gpu3d.c) */
extern unsigned g_box_tests, g_box_in, g_box_widened;
/* frontend_none.c: the browser's sound (web_export.c) and the name keyboard (name_keys.c) */
extern int16_t g_web_audio[];
extern uint32_t g_web_audio_frames;
extern int g_name_keys;
