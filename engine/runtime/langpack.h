/* Language files: the game's text in another language, drawn over the
 * English game on this screen only (langpack.c, docs/language-files.md).
 * Display-only: game memory is never written, so the other players' copies,
 * the server's copy and saves are the same with or without one. */
#pragma once
#include <stdint.h>
#include "gpu3d.h"

/* A language file is loaded (DQIX_LANGPACK) and its text can be drawn. */
int lang_on(void);

/* gl_frame (gpu3d.c), on the polygon list the GPU draws: drops the letters of
 * translated boxes from order (n polygons, *nop opaque ones first) and adds
 * one quad per box (bank LANG_BANK, its palette = the box). Returns the new n. */
#define LANG_BANK 0x4A50
#define LANG_BOXES 16                /* boxes a frame at most (an equipment list: 8 rows, each its own) */
int lang_gl(const Poly** order, int n, int* nop, int cap);
/* A box's picture (LANG_TW x LANG_TH DS pixels, s atlas pixels each, RGBA);
 * *stamp changes when it does. NULL: none. */
#define LANG_TW 256
#define LANG_TH 64
#define LANG_S 4                    /* its pixels per DS pixel */
const uint8_t* lang_box_pixels(int box, int s, uint32_t* stamp);
uint32_t lang_box_stamp(int box);

/* 2D letters (menus), before tx_frame_done (gpu2d.c): translated lines' letters
 * are drawn blank (lang_hidden) and one label cell holds each line (lang_cell_take). */
void lang_2d(void);
int lang_hidden(uint32_t inst);
/* A label cell to upload to HD text's atlas (its font, 2 or 3, index and TXG_LCW x TXG_LCH alpha); 0 when none. */
int lang_cell_take(int* font, int* index, const uint8_t** px);
/* 1 while a line's cell waits for lang_cell_take (gl_same.c: the picture changes). */
int lang_cells_waiting(void);
/* A label the game draws as a picture (text_hd.h), in the language file's words: drawn into its
 * atlas cell (TXG_LCW wide), in the box x0..x1, top..base (DS pixels). 0: none (the English is drawn). */
int lang_label(const char* en, int x0, int x1, int top, int base, uint8_t* cell);
/* A language file translates this label (text_hd.h): all of its box but the background is the label's, the
 * English word's outlines and shadows too (a shorter translation leaves none of them behind). */
int lang_label_full(int label);
/* The atlas was made again: every cell is drawn again when next used. */
void lang_forget_cells(void);
#define LANG_EMPTY_CELL 63
/* The letters' layer of a line translated last frame over DS pixel x,y of
 * engine eng, or -1 (gpu2d.c leaves that layer out of the text-free picture). */
int lang_box_layer(int eng, int x, int y);
/* From where to where translated lines (last frame's) cover row y of engine eng: 0 if none. */
int lang_row_span(int eng, int y, int* x0, int* x1);
