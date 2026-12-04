/* The browser's minimap (hud_map.c): the top screen's BG0 each frame. */
#pragma once
#include <stdint.h>

extern int g_hud_map;                         /* set: hud_map_line fills g_hud_map_px */
extern uint32_t g_hud_map_px[256 * 192];      /* RGBA, 0 where BG0 has no pixel */
void hud_map_line(int eng, int y, const uint32_t* col);
