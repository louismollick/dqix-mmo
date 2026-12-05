/* DQIX_OUTHASH=file: one line a frame, "FRAME OUT", and every 120 frames
 * "FRAME OUT RAM MAP BATTLE" (hashes in hex; MAP the map the Hero is on,
 * BATTLE 1 in a battle, so the test can tell its script played out), for
 * engine/tests/same/run.sh to compare two builds frame by frame. OUT covers
 * the two screens as shown (g_screen), what each 2D engine composited and
 * everything the GPU renderer (gl_render.c) uploads from it: the per-pixel
 * layer and blend info, the 2D under the 3D, and HD text's picture without
 * the letters, its letters (where, which glyph, what colour) and which are
 * over each pixel; and with DQIX_NO3D, every 3D frame handed to the GPU
 * renderer so far (its polygons as the GPU gets them, and the 3D registers
 * gl_render.c reads). RAM: all of main RAM. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "outhash.h"
#include "dqix_ram.h"
#include "text_hd.h"
#include "upstream_globals.h"

static FILE* g_f;
static int g_on = -1;
static int on(void) {
    if (g_on < 0) { const char* e = getenv("DQIX_OUTHASH"); g_f = e && *e ? fopen(e, "w") : NULL; g_on = g_f != NULL; }
    return g_on;
}

/* 8 bytes at a time, then the rest byte by byte. FNV's step, folded (h ^= h >> 32)
 * so a word's high bits reach the low ones: without it, two words that each
 * differ only in bit 63 (a float's sign) would cancel out. */
static void mix(uint64_t* h, const void* p, size_t n) {
    const uint8_t* b = p;
    uint64_t x = *h;
    for (size_t i = 0; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, b + i, 8); x = (x ^ w) * 0x100000001b3ull; x ^= x >> 32; }
    for (size_t i = n & ~(size_t)7; i < n; i++) { x = (x ^ b[i]) * 0x100000001b3ull; x ^= x >> 32; }
    *h = x;
}

static uint64_t g_3d;   /* every 3D frame so far, chained */
void outhash_3d(const Frame3D* f) {
    if (!on()) return;
    int head[4] = { f->n, f->n_opaque, f->wbuf, f->width };
    mix(&g_3d, head, sizeof head);
    for (int i = 0; i < f->n; i++) {
        const Poly* p = f->order[i];
        int32_t v[6] = { p->n, (int32_t)p->attr, (int32_t)p->teximg, (int32_t)p->pltt, p->bank, p->translucent };
        mix(&g_3d, v, sizeof v);
        mix(&g_3d, p->v, sizeof p->v[0] * (size_t)p->n);
    }
    mix(&g_3d, &g_io[0x060], 2);            /* DISP3DCNT */
    mix(&g_3d, &g_io[0x330], 0x400 - 0x330);   /* edge colours, alpha test, clear, fog, the fog and toon tables */
}

void outhash_frame(void) {
    if (!on()) return;
    uint64_t h = 0xcbf29ce484222325ull;
    mix(&h, g_screen, sizeof g_screen);
    mix(&h, &g_io[0x304], 2);               /* POWCNT1: which engine is on top, the screens on */
    mix(&h, g_engine_out, sizeof g_engine_out);
    mix(&h, g_comp_info, sizeof g_comp_info);
    mix(&h, g_comp_c2, sizeof g_comp_c2);
    mix(&h, &g_comp_has3d, sizeof g_comp_has3d);
    mix(&h, g_comp_layer, sizeof g_comp_layer);
    mix(&h, g_comp_layers, sizeof g_comp_layers);
    mix(&h, g_eng_layer, sizeof g_eng_layer);
    mix(&h, g_tx_notext, sizeof g_tx_notext);
    mix(&h, g_tx_vis, sizeof g_tx_vis);
    mix(&h, g_tx_slot, sizeof g_tx_slot);
    for (int e = 0; e < 2; e++) {
        mix(&h, &g_tx_n[e], sizeof g_tx_n[e]);
        for (int i = 0; i < g_tx_n[e]; i++) {   /* (as hd_upload, gl_render.c, sends each letter) */
            const TxInst* in = tx_inst_at(g_tx_list[e][i]);
            if (!in) continue;
            int32_t v[5] = { in->font, in->index, in->ox[e], in->oy[e], (int32_t)in->ink[e] };
            mix(&h, v, sizeof v);
        }
    }
    mix(&h, &g_3d, sizeof g_3d);
    if (g_frame % 120 == 0) {
        uint64_t ram = 0xcbf29ce484222325ull;
        mix(&ram, g_main_ram, MAIN_RAM_SIZE);
        uint16_t map; memcpy(&map, &g_main_ram[PLACE & (MAIN_RAM_SIZE - 1)], 2);
        int battle = !g_main_ram[NOT_BATTLE & (MAIN_RAM_SIZE - 1)];
        fprintf(g_f, "%llu %016llx %016llx %u %d\n", (unsigned long long)g_frame, (unsigned long long)h, (unsigned long long)ram, map, battle);
    } else fprintf(g_f, "%llu %016llx\n", (unsigned long long)g_frame, (unsigned long long)h);
    fflush(g_f);   /* (a run that crashes still shows how far it got) */
}
