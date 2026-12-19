/* Pictures for a language file (docs/language-files.md): the other game's own pictures (the Japanese
 * ROM's) drawn in place of the English ones, on this screen only.
 *
 * The file (made from the player's two ROMs) holds the English screen maps whose cells differ in the
 * other game, with each such cell's English entry and tile and the other game's pixels for it; and
 * the English sprite sheets the other game has at the same size, with their twins. Once a frame,
 * pics_frame() finds which English ones sit where in VRAM (by a 32-byte block only one of them has,
 * then all of its blocks there). The renderer then draws a map's cell from the file while the cell
 * still holds the English picture's tile (a cell the game writes text into stays the game's), and a
 * sheet's tiles from its twin (pic_ptr). Maps narrower than a screen's, which the game copies into one
 * itself a few rows at a time (a selected button, a menu's highlighted line), are found by their rows
 * instead (pics.c). The game's memory is never written. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "nds.h"

typedef struct PicCell {
    uint16_t entry;                            /* the English map entry the cell must still have */
    uint8_t bank, pad;                         /* the palette bank its pixels are in */
    uint8_t us[32];                            /* the English tile it must still show */
    uint8_t px[32];                            /* what is drawn instead (4-bit, rows of 8, not flipped) */
    const struct PicCell* next;                /* another cell for the same entry (the map with other tiles) */
} PicCell;

int pics_load(const uint8_t* data, size_t n);  /* a .pics file (copied); 0: not one */
void pics_frame(void);                         /* once a frame, before the first line is drawn */

#define PICS_VB (0xA4000 / 32)                 /* VRAM blocks */
extern const uint8_t** g_pic_blk;              /* per block: the twin's 32 bytes, or NULL (NULL: no file) */
extern const PicCell* const** g_pic_map;       /* per block of a found map: its 16 entries' cells (NULL: none) */

/* the cell drawn instead of a map entry (at map address p, with the BG's tiles at charbase), or NULL */
static inline const PicCell* pic_cell(const uint8_t* p, uint16_t ent, uint32_t charbase) {
    if (__builtin_expect(g_pic_map == NULL, 1) || !p) return NULL;
    size_t off = (size_t)(p - g_vram);
    if (off >= sizeof g_vram) return NULL;
    const PicCell* const* m = g_pic_map[off >> 5];
    const uint8_t* t = vram_ptr(charbase + (ent & 0x3FFu) * 32);
    if (!t) return NULL;
    for (const PicCell* c = m ? m[(off & 31) >> 1] : NULL; c; c = c->next)
        if (c->entry == ent && !memcmp(t, c->us, 32)) return c;
    return NULL;
}

/* what the renderer reads at p (a pointer into g_vram) */
static inline const uint8_t* pic_ptr(const uint8_t* p) {
    if (__builtin_expect(g_pic_blk != NULL, 0) && p) {
        size_t off = (size_t)(p - g_vram);
        if (off < sizeof g_vram) { const uint8_t* r = g_pic_blk[off >> 5]; if (r) return r + (off & 31); }
    }
    return p;
}
static inline int pic_swapped(const uint8_t* p) { return pic_ptr(p) != p; }
