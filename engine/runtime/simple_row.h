/* gpu2d.c, Enhanced. When the only layer is the GPU's 3D and there are no
 * windows or letters, the CPU sees the same backdrop and blend settings
 * across the row. Use the normal compositor for the first pixel. */
#pragma once
#include <stdint.h>
#include <string.h>
#include "upstream_globals.h"
#include "gpu2d_cache.h"

static inline int repeat_3d_row(int y, uint32_t* line6, uint32_t* dst) {
#ifdef DQIX_PIXDBG
    return 0;  /* DQIX_PIX logs the layers at an arbitrary column. */
#endif
    int row = y * 256;
    uint8_t* info = g_comp_info + row * 4;
    uint32_t raw = line6[0], rgb = dst[0], under = g_comp_c2[row], blend;
    memcpy(&blend, info, sizeof blend);
    if (info[0] == 1 && (under >> 24) == 0) gpu2d_cache_pure3d_row();
    for (int x = 1; x < 256; x++) {
        line6[x] = raw;
        dst[x] = rgb;
        g_comp_c2[row + x] = under;
        memcpy(info + x * 4, &blend, sizeof blend);
    }
    memset(g_comp_layers[0] + row, g_comp_layers[0][row], 256);
    memset(g_eng_layer[0] + row, g_eng_layer[0][row], 256);
    memset(g_comp_layer + row, g_comp_layer[row], 256);
    return 1;
}
