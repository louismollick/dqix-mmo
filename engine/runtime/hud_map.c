/* The browser's minimap (web_gl.c dqix_hud_map, apps/web/src/ui/hud-frame.ts):
 * with g_hud_map set, the top screen's BG0 each frame as RGBA (0 where it has
 * no pixel). In the field that is the game's map without its parchment
 * backdrop (BG1) and without its sprites (the party bar, the marks). Called
 * by gpu2d.c's compose_line for each line of each engine. */
#include <stdint.h>
#include <string.h>
#include "nds.h"
#include "hud_map.h"

int g_hud_map;
uint32_t g_hud_map_px[256 * 192];

/* col: BG0's line (raw 15-bit colour | 0x10000 opaque), NULL when BG0 is off or 3D */
void hud_map_line(int eng, int y, const uint32_t* col) {
    if (eng != ((g_io[0x305] & 0x80) ? 0 : 1)) return;          /* only the engine on the top screen */
    uint32_t* m = &g_hud_map_px[y * 256];
    for (int x = 0; x < 256; x++) {
        uint32_t c = col ? col[x] : 0;
        if (!(c & 0x10000u)) { m[x] = 0; continue; }
        uint32_t r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
        m[x] = 0xFF000000u | ((b << 19 | b << 14) & 0xFF0000u) | ((g << 11 | g << 6) & 0xFF00u) | (r << 3 | r >> 2);
    }
}
